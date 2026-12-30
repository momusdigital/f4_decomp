// Functions of bsplatform/BSEntitlement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdexcept>
#include <intrin.h>
#include <windows.h>
#include <vector>
#include <memory>
#include <new>
#include <utility>
#include <type_traits>
#include <stdint.h>
#include "BSSpinLock.h"
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <string.h>
#include <xmemory>
#include "BSTArray.h"
#include <atomic>
#include <xutility>
#include <stdio.h>
#include <stdarg.h>
#include <cassert>
#include <assert.h>
#include <stddef.h>
#include <bitset>
#include <Windows.h>
#include <chrono>
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/NonscalarPtrIteratorTag.h"
#include "shared/Pointer.h"
#include "shared/TargetStruct.h"
#include "shared/Alloc.h"

// @f4 0x1425f6880
namespace ns_std_vector_Reallocate_BNetErrorResult {
// The library's allocation hooks (the unit allocates through these pointers).
extern void* (*bnet_impl_Memory_s_allocator)(size_t stSize);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* pMem);


// Reasoned layout: a 0x118-byte element with a user copy and no destructor.
struct Element118 {
    Element118(const Element118& other);

    uint8_t data[0x118];
};

// An allocator that routes the vector's storage through the hooks.
template <class T>
struct HookAllocator {
    T* allocate(size_t n) { return static_cast<T*>(bnet_impl_Memory_s_allocator(n * sizeof(T))); }
    void deallocate(T* p, size_t) { bnet_impl_detail_ToValue_ctor_helper_address(p); }
};

// std::_Uninit_move over the elements (the instantiation the original calls; its element type is not known).
Element118* std_Uninit_move_BNetErrorResult(Element118* first, Element118* last, Element118* dest, HookAllocator<Element118>& al,
                          Element118* valType, std::_Nonscalar_ptr_iterator_tag tag);

// Reasoned layout: std::vector<Element118, HookAllocator<Element118> > (VS2012).
struct Element118Vector {
    void Reallocate(size_t count);

    Element118* pFirst;  // 00
    Element118* pLast;   // 08
    Element118* pEnd;    // 10
};

// src: inferred 0x1425f6880 (std::vector<Element118>::_Reallocate, VS2012 body)
void Element118Vector::Reallocate(size_t count)
{
    HookAllocator<Element118> al;
    Element118* pNew = al.allocate(count);
    try {
        std::_Nonscalar_ptr_iterator_tag tag;
        std_Uninit_move_BNetErrorResult(pFirst, pLast, pNew, al, nullptr, tag);
    } catch (...) {
        al.deallocate(pNew, count);
        throw;
    }

    const size_t size = pLast - pFirst;
    if (pFirst) {
        al.deallocate(pFirst, pEnd - pFirst);
    }
    pEnd = pNew + count;
    pLast = pNew + size;
    pFirst = pNew;
}
}   // namespace ns_std_vector_Reallocate_BNetErrorResult

// @f4 0x1425f6940
namespace ns_std_vector_Reallocate_bnet {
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
void** std_Uninit_move_uint64_bnet(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void std_vector_Reallocate_bnet(size_t newCapacity);
};

void PointerVector::std_vector_Reallocate_bnet(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        std_Uninit_move_uint64_bnet(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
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
}   // namespace ns_std_vector_Reallocate_bnet

// @f4 0x1425f6a00
namespace ns_std_vector_Reserve_OneToManyObserver {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void std_vector_Reallocate_OneToManyObserver(std::vector<void*>* vec, unsigned __int64 newCapacity);

void std_vector_Reserve_OneToManyObserver(std::vector<void*>* vec, unsigned __int64 count)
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
        std_vector_Reallocate_OneToManyObserver(vec, cap);
    }
}
}   // namespace ns_std_vector_Reserve_OneToManyObserver

// @f4 0x1425f6a90
namespace ns_std_vector_Reserve_BaseCallback {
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
void std_vector_Reallocate_BaseCallback(Vector* vector, size_t capacity);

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

// Makes room for count more 0x10-byte elements (reallocation by std_vector_Reallocate_BaseCallback).
void std_vector_Reserve_BaseCallback(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0xFFFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_BaseCallback(vector, GrowTo(vector, size + count));
    }
}
}   // namespace ns_std_vector_Reserve_BaseCallback

// @f4 0x1425f6b20
namespace ns_std_vector_Reserve_BNetErrorResult {
// std::vector<bnet::BNetErrorResult,bnet::_impl::StdAllocator<bnet::BNetErrorResult>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_BNetErrorResult_bnet_impl_StdAllocator_bnet_BNetErrorResult_Vector {
    // bnet::BNetErrorResult,bnet::_impl::StdAllocator<bnet::BNetErrorResult>: 280 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[280];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_BNetErrorResult(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_BNetErrorResult(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_BNetErrorResult_bnet_impl_StdAllocator_bnet_BNetErrorResult_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_BNetErrorResult(std_vector_Grow_to_BNetErrorResult(size() + count));
    }
}
}   // namespace ns_std_vector_Reserve_BNetErrorResult

// @f4 0x1425f6bc0
namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Reserve {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void std_vector_Reallocate_bnet(std::vector<void*>* vec, unsigned __int64 newCapacity);

void std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Reserve(std::vector<void*>* vec, unsigned __int64 count)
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
        std_vector_Reallocate_bnet(vec, cap);
    }
}
}   // namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Reserve

// @f4 0x1425f6c50
namespace ns_std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Reset0 {
struct RefCounted {
    void** vtable;
    volatile long refCount;
    volatile long refCount2;
};

struct Holder {
    void* ptr;
    RefCounted* ref;
};

extern "C" void std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Reset0(Holder* self, void* a, RefCounted* b)
{
    RefCounted* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*VFunc)(void*);
            reinterpret_cast<VFunc>(ref->vtable[0])(ref);
            if (_InterlockedDecrement(&ref->refCount2) == 0) {
                reinterpret_cast<VFunc>(ref->vtable[1])(ref);
            }
        }
    }
    self->ref = b;
    self->ptr = a;
}
}   // namespace ns_std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Reset0

// @f4 0x1425f6cd0
namespace ns_std_Ptr_base_HINSTANCE_Reset0 {
struct RefCounted {
    void** vtable;
    volatile long refCount;
    volatile long refCount2;
};

struct Holder {
    void* ptr;
    RefCounted* ref;
};

extern "C" void std_Ptr_base_HINSTANCE_Reset0(Holder* self, void* a, RefCounted* b)
{
    RefCounted* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*VFunc)(void*);
            reinterpret_cast<VFunc>(ref->vtable[0])(ref);
            if (_InterlockedDecrement(&ref->refCount2) == 0) {
                reinterpret_cast<VFunc>(ref->vtable[1])(ref);
            }
        }
    }
    self->ref = b;
    self->ptr = a;
}
}   // namespace ns_std_Ptr_base_HINSTANCE_Reset0

// @f4 0x1425f6d60
namespace ns_std_Ptr_base_HINSTANCE_Reset {
void std_Ptr_base_HINSTANCE_Reset0(void* _This, const void* _Other_ptr, std::_Ref_count_base* _Other_rep);

// Assigns a shared_ptr from another owner and its control block: takes the block over again when it is still live,
// and otherwise either leaves the target untouched or raises bad_weak_ptr.
void std_Ptr_base_HINSTANCE_Reset(void* _This, const void* _Other_ptr, std::_Ref_count_base* _Other_rep, bool _Throw)
{
	if (_Other_rep && _Other_rep->_Incref_nz())
	{
		std_Ptr_base_HINSTANCE_Reset0(_This, _Other_ptr, _Other_rep);
	}
	else if (_Throw)
	{
		throw std::bad_weak_ptr(0);
	}
}
}   // namespace ns_std_Ptr_base_HINSTANCE_Reset

// @f4 0x1425f6e00
namespace ns_std_vector_Tidy_BaseCallback {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;

struct Element {
    void* ptr;
    void (*dtor)(void*);
};

struct Container {
    Element* begin;
    Element* end;
    uint64_t unk10;
};

extern "C" void std_vector_Tidy_BaseCallback(Container* self)
{
    Element* begin = self->begin;
    if (begin != nullptr) {
        Element* end = self->end;
        Element* p = begin;
        while (p != end) {
            if (p != nullptr) {
                void (*dtor)(void*) = p->dtor;
                if (dtor != nullptr) {
                    dtor(p->ptr);
                }
                p->ptr = nullptr;
            }
            ++p;
        }
        void (*freeFn)(void*) = reinterpret_cast<void (*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address);
        freeFn(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->unk10 = 0;
    }
}
}   // namespace ns_std_vector_Tidy_BaseCallback

// @f4 0x1425f6e80
namespace ns_std_vector_Tidy_BNetErrorResult {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy_BNetErrorResult(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_BNetErrorResult

// @f4 0x1425f6eb0
namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Tidy {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Tidy(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Tidy

// @f4 0x1425f6f50
// std_vector_Xlen_OneToManyObserver: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_OneToManyObserver()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x1425f6f70
// std_vector_Xlen_BaseCallback: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_BaseCallback()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x1425f6f90
// std_vector_Xlen_BNetErrorResult: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_BNetErrorResult()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x1425f6fb0
// std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x1425f7b10
namespace ns_std_vector_erase_BaseCallback {
struct CallbackOwner
{
	void* m_object;
	void (*m_deleter)(void*);
	~CallbackOwner()
	{
		if (m_deleter)
			m_deleter(m_object);
		m_object = 0;
	}
};

struct MoveTag
{
};

struct CallbackIterator
{
	CallbackOwner* m_ptr;
	CallbackIterator(CallbackOwner* a_ptr) : m_ptr(a_ptr) {}
};

CallbackOwner* std_Move_UniquePtr(CallbackOwner* a_first, CallbackOwner* a_last, CallbackOwner* a_dest, MoveTag a_tag);

struct CallbackVector
{
	CallbackOwner* m_first;
	CallbackOwner* m_last;
	CallbackOwner* m_end;

	CallbackIterator std_vector_erase_BaseCallback(CallbackIterator a_where);
};

CallbackIterator CallbackVector::std_vector_erase_BaseCallback(CallbackIterator a_where)
{
	MoveTag tag;
	std_Move_UniquePtr(a_where.m_ptr + 1, m_last, a_where.m_ptr, tag);
	CallbackOwner* last = m_last;
	for (CallbackOwner* current = last - 1; current != last; ++current) {
		if (current)
			current->~CallbackOwner();
	}
	--m_last;
	return a_where;
}
}   // namespace ns_std_vector_erase_BaseCallback

// @f4 0x1425f7ba0
namespace ns_std_vector_erase_BNetErrorResult {
struct Vec {
    void* begin;
    void* end;
};
struct LocalIt { void* p; };
// Empty iterator-category tag (std::_Ptr_cat style), passed by value to the move helper.
struct Tag { };
inline Tag PtrCat(void*, void*) { Tag t; return t; }

void* std_Move_bnet_BNetErrorResult_bnet_BNetErrorResult(void* last, void* end, void* first, Tag tag);

// vector erase(first, last)
void** std_vector_erase_BNetErrorResult(Vec* self, void** result, LocalIt first, void* last) {
    if (first.p == self->begin && last == self->end) {
        self->end = self->begin;
    } else if (first.p != last) {
        self->end = std_Move_bnet_BNetErrorResult_bnet_BNetErrorResult(last, self->end, first.p, PtrCat(last, first.p));
    }
    *result = first.p;
    return result;
}
}   // namespace ns_std_vector_erase_BNetErrorResult

// @f4 0x1425f7c10
namespace ns_std_vector_erase_BNetErrorResult_2 {
struct Record;
struct MovePolicy {};
struct RecordConstIterator
{
    Record* position;
};
struct RecordIterator
{
    Record* position;

    explicit RecordIterator(Record* record) : position(record) {}
};

struct RecordStorage
{
    Record* begin;
    Record* end;
    RecordIterator std_vector_erase_BNetErrorResult_2(RecordConstIterator where);
};

Record* std_Move_bnet_BNetErrorResult_bnet_BNetErrorResult(Record* first, Record* last, Record* destination, MovePolicy policy);

RecordIterator RecordStorage::std_vector_erase_BNetErrorResult_2(RecordConstIterator where)
{
    const size_t recordSize = 0x118;
    Record* next = reinterpret_cast<Record*>(reinterpret_cast<char*>(where.position) + recordSize);
    MovePolicy policy;
    std_Move_bnet_BNetErrorResult_bnet_BNetErrorResult(next, end, where.position, policy);
    end = reinterpret_cast<Record*>(reinterpret_cast<char*>(end) - recordSize);
    return RecordIterator(where.position);
}
}   // namespace ns_std_vector_erase_BNetErrorResult_2

// @f4 0x1425f7d50
void std_Ptr_base_HINSTANCE_Reset0(__int64, __int64, __int64);

__int64 std_weak_ptr_HINSTANCE_lock(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    __int64 value;
    unsigned int value2;
    *(__int64*)obj2 = 0;
    *(__int64*)(obj2 + 8) = 0;
    ptr = *(__int64*)(obj + 8);
    value = *(__int64*)obj;
    if (ptr != 0) {
        value2 = *(int*)(ptr + 8);
        if (value2 != 0) {
            again:
            if (_InterlockedCompareExchange((long*)(ptr + 8), (long)(int)(value2 + 1), (long)(int)value2) != (int)value2) {
                value2 = *(int*)(ptr + 8);
                if (value2 != 0) goto again;
                return obj2;
            }
            std_Ptr_base_HINSTANCE_Reset0(obj2, value, ptr);
        }
    }
    return obj2;
}

// @f4 0x1425f8160
namespace ns_std_vector_push_back_bnet_OneToManyObserver_ConfigurationEntry {
extern void std_vector_Reserve_OneToManyObserver(void* self, uint32_t count);

// A growable array of pointer-sized elements, with a write cursor.
struct ElementStack {
    uint64_t* begin; // +0
    uint64_t* write; // +8
    uint64_t* end;   // +0x10
};

// Inserts an element at the write cursor.  When ptr points inside the live
// portion of the array the existing element at that index is copied, otherwise
// the value at ptr is taken.
void std_vector_push_back_bnet_OneToManyObserver_ConfigurationEntry(ElementStack* self, uint64_t* ptr)
{
    uint64_t* write = self->write;
    if (ptr >= write || self->begin > ptr) {
        if (write == self->end)
            std_vector_Reserve_OneToManyObserver(self, 1);
        if (self->write)
            *self->write = *ptr;
        self->write++;
    } else {
        uint64_t index = ptr - self->begin;
        if (write == self->end)
            std_vector_Reserve_OneToManyObserver(self, 1);
        if (self->write)
            *self->write = self->begin[index];
        self->write++;
    }
}
}   // namespace ns_std_vector_push_back_bnet_OneToManyObserver_ConfigurationEntry

// @f4 0x1425f81f0
namespace ns_std_vector_push_back_bnet_OneToManyObserver_ConfigurationEntry_2 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_Reserve_OneToManyObserver(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_push_back_bnet_OneToManyObserver_ConfigurationEntry_2(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_Reserve_OneToManyObserver(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_Reserve_OneToManyObserver(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace ns_std_vector_push_back_bnet_OneToManyObserver_ConfigurationEntry_2

// @f4 0x1425f8280
namespace ns_std_vector_push_back_BaseCallback {
extern "C" void std_vector_Reserve_BaseCallback(void* self, int32_t flag);

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void std_vector_push_back_BaseCallback(Container* self, uint64_t param)
{
    uint64_t end = self->unk08;
    uint64_t ptr;

    if (param < end && self->unk00 <= param) {
        ptr = param - self->unk00;
        if (end == self->unk10) {
            std_vector_Reserve_BaseCallback(self, 1);
        }
        ptr = (ptr & 0xFFFFFFFFFFFFFFF0ULL) + self->unk00;
    } else {
        if (end == self->unk10) {
            std_vector_Reserve_BaseCallback(self, 1);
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
}   // namespace ns_std_vector_push_back_BaseCallback

// @f4 0x1425f8310
struct VectorEntry
{
    uint8_t storage[0x118];
};

struct EntryVector
{
    VectorEntry* first;
    VectorEntry* last;
    VectorEntry* endOfStorage;

    void std_vector_push_back_bnet_BNetErrorResult(const VectorEntry& value);
};

void std_vector_Reserve_BNetErrorResult(EntryVector* vector, size_t extraEntries);
void bnet_impl_Memory_PlacementNew_bnet_BNetErrorResult_bnet_BNetErrorResult_2(VectorEntry* destination, const VectorEntry& source);

void EntryVector::std_vector_push_back_bnet_BNetErrorResult(const VectorEntry& value)
{
    const VectorEntry* source = &value;
    if (source < last && first <= source)
    {
        const size_t index = source - first;
        if (last == endOfStorage)
        {
            std_vector_Reserve_BNetErrorResult(this, 1);
        }
        bnet_impl_Memory_PlacementNew_bnet_BNetErrorResult_bnet_BNetErrorResult_2(last, first[index]);
        ++last;
    }
    else
    {
        if (last == endOfStorage)
        {
            std_vector_Reserve_BNetErrorResult(this, 1);
        }
        bnet_impl_Memory_PlacementNew_bnet_BNetErrorResult_bnet_BNetErrorResult_2(last, value);
        ++last;
    }
}

// @f4 0x1425f83b0
namespace ns_std_vector_push_back_bnet_BNetErrorResult_2 {
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Expand, bool Terminate, class Alloc> class FixedString;
template<class C, size_t N, class Alloc>
class FixedString<C,N,false,false,Alloc> {
    unsigned long long field0;
    size_t length;
    C text[N];
    void Append(const C* source, size_t count);
public:
    FixedString(const FixedString& source) : length(0) {
        text[0] = 0;
        Append(source.text, source.length);
    }
};
}
}}
namespace bnet {
struct BNetErrorResult {
    unsigned long long field0;
    _impl::_detail::FixedString<char,256,false,false,_impl::StdAllocator<char> > message;
};
}
typedef bnet::BNetErrorResult Element;
static_assert(sizeof(Element) == 0x118, "error result stride");
class bnet_BNetErrorResult_bnet_impl_StdAllocator_bnet_BNetErrorResult_Vector {
public:
    Element* first;
    Element* last;
    Element* limit;

    void _Reserve(size_t extra);
    void std_vector_push_back_bnet_BNetErrorResult_2(const Element& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void bnet_BNetErrorResult_bnet_impl_StdAllocator_bnet_BNetErrorResult_Vector::std_vector_push_back_bnet_BNetErrorResult_2(const Element& entry)
{
    std::allocator<Element> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, first[index]);
    } else {
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, entry);
    }
    ++last;
}
}   // namespace ns_std_vector_push_back_bnet_BNetErrorResult_2

// @f4 0x1425f84b0
namespace ns_std_vector_push_back_uint64_bnet {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Reserve(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_push_back_uint64_bnet(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace ns_std_vector_push_back_uint64_bnet

// @f4 0x1425f8540
namespace ns_std_vector_push_back_uint64_bnet_2 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Reserve(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_push_back_uint64_bnet_2(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace ns_std_vector_push_back_uint64_bnet_2

// @f4 0x1425f8690
namespace ns_std_vector_reserve_OneToManyObserver {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector {
    void** first;
    void** last;
    void** end;
};
void std_vector_Reallocate_OneToManyObserver(Vector* vector, size_t count);

// Reserves room for count pointers.
void std_vector_reserve_OneToManyObserver(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_OneToManyObserver(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_OneToManyObserver

// @f4 0x1425f86d0
namespace ns_std_vector_reserve_BNetErrorResult {
struct Item {
    uint8_t data[0x118];
};

extern "C" void __fastcall std_vector_Reallocate_BNetErrorResult(void* v, size_t n);


struct Vec {
    Item* first;
    Item* last;
    Item* end;

    // src: reasoned name
    void Reserve(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void Vec::Reserve(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0xea0ea0ea0ea0eaull) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_BNetErrorResult(this, n);
    }
}
}   // namespace ns_std_vector_reserve_BNetErrorResult

// @f4 0x1425f8730
namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_reserve {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector {
    void** first;
    void** last;
    void** end;
};
void std_vector_Reallocate_bnet(Vector* vector, size_t count);

// Reserves room for count pointers.
void std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_reserve(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_bnet(vector, count);
    }
}
}   // namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_reserve

// @f4 0x1425f89d0
// src: reasoned name

extern unsigned char str_bad_weak_ptr[];

void* std_bad_weak_ptr_what()
{
    return str_bad_weak_ptr;
}

// @f4 0x1425f89e0
Pointer* std_chrono_duration_int64_std_ratio_1_1000_zero(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x1425f89f0
// Does nothing (an empty override or callback).
void DoNothing()
{
}

// @f4 0x1425f8a00
// Copies the tracked counter into this cell and returns the cell.
unsigned int* std_chrono_duration_int_std_ratio_60_1_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1425f8a10
namespace ns_std_chrono_duration_int64_std_ratio_1_1_ctor {
struct Arg1;
struct Object;

struct Arg1
{
	int u0;
};

struct Object
{
	unsigned __int64 u0;
};

Object* std_chrono_duration_int64_std_ratio_1_1_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	return apThis;
}
}   // namespace ns_std_chrono_duration_int64_std_ratio_1_1_ctor

// @f4 0x1425f8a20
// Reasoned: a duration in milliseconds, built from minutes.
struct std_chrono_duration_int64_std_ratio_1_1000_ctor_Duration
{
    std_chrono_duration_int64_std_ratio_1_1000_ctor_Duration* std_chrono_duration_int64_std_ratio_1_1000_ctor(const int32_t& minutes);
    int64_t milliseconds;
};

std_chrono_duration_int64_std_ratio_1_1000_ctor_Duration* std_chrono_duration_int64_std_ratio_1_1000_ctor_Duration::std_chrono_duration_int64_std_ratio_1_1000_ctor(const int32_t& minutes)
{
    milliseconds = (int64_t)minutes * 60000;
    return this;
}

// @f4 0x1425f8a40
namespace ns_std_chrono_duration_double_std_ratio_1_1_ctor {
struct Object
{
    Object& std_chrono_duration_double_std_ratio_1_1_ctor(const Object& other);

    void* value; // 0x00
};

// Assignment.
Object& Object::std_chrono_duration_double_std_ratio_1_1_ctor(const Object& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_std_chrono_duration_double_std_ratio_1_1_ctor

// @f4 0x142606630  bsplatform/BSEntitlement.cpp:35
namespace ns_BSPlatform_BSEntitlement_ctor {
template <class T, int N, class Policy>
class BSStringT
{
public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    BSStringT(const T* apString)
        : pString(0)
        , sLen(0)
        , sMaxLen(0)
    {
        Set(apString, 0);
    }
    ~BSStringT();

    bool Set(const T* apString, unsigned __int64 auiLength);
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform
{
class BSEntitlement
{
public:
    enum Status
    {
        kStatus_Unknown = 3
    };

    int iEntitlementId;
    int iMappingId;
    Status eStatus;
    BSString sName;
    BSString sDescription;

    BSEntitlement();
};

// src: PC_PDB_2019 0x142606630
BSEntitlement::BSEntitlement()
    : iEntitlementId(0)
    , iMappingId(0)
    , eStatus(kStatus_Unknown)
    , sName("")
    , sDescription("")
{
}
}
}   // namespace ns_BSPlatform_BSEntitlement_ctor

// @f4 0x1426066a0  bsplatform/BSEntitlement.cpp:48
namespace ns_BSPlatform_BSEntitlement_ctor_bnet {

template <typename T, int Size, typename Policy>
class BSStringT
{
public:
    BSStringT();
    ~BSStringT();

    bool Set(const char* string, size_t length);

    char* m_data;
    uint16_t m_dataLen;
    uint16_t m_bufLen;
};

namespace bnet
{
namespace Entitlements
{
class Item;
}
}

namespace BSPlatform
{
class BSEntitlement
{
public:
    enum Status
    {
        kStatus_Invalid = 0
    };

    BSEntitlement(const bnet::Entitlements::Item& arItem);
    void SetEntitlement(const bnet::Entitlements::Item& arItem);

    int64_t iEntitlementId;
    Status eStatus;
    BSStringT<char, -1, DynamicMemoryManagementPol> sName;
    BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;
};
}

extern const char str_empty;

template <typename T, int Size, typename Policy>
BSStringT<T, Size, Policy>::BSStringT()
{
    m_data = 0;
    *(uint32_t*)&m_dataLen = 0;
    Set(&str_empty, 0);
}

// src: PC_PDB_2019 0x1426066a0
BSPlatform::BSEntitlement::BSEntitlement(const bnet::Entitlements::Item& arItem)
    : iEntitlementId(0),
      eStatus((Status)3),
      sName(),
      sDescription()
{
    SetEntitlement(arItem);
}
}   // namespace ns_BSPlatform_BSEntitlement_ctor_bnet

// @f4 0x142606730  bsplatform/BSEntitlement.cpp:57
namespace ns_BSPlatform_BSEntitlement_SetEntitlement {
struct Item {
    uint32_t a;
    uint32_t pad04;
    uint32_t b;
    char pad0c[0x120 - 0x0c];
    const char* name1;
    char pad128[8];
    const char* end1;
    char pad138[8];
    char buf1[0x38];
    const char* name2;
    char pad180[8];
    const char* end2;
    char pad190[8];
    char buf2[0x138];
    uint32_t mode;
};

extern const char str_empty[];

void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* dst, const char* src, int flags);

struct BSEntitlement {
    uint32_t a;
    uint32_t b;
    uint32_t eStatus;
    uint32_t pad;
    char first[0x10];
    char second[0x10];
    void SetEntitlement(const Item* src);
};

void BSEntitlement::SetEntitlement(const Item* arItem)
{
    *(uint64_t*)&a = 0;
    eStatus = 3;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(first, str_empty, 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(second, str_empty, 0);
    a = arItem->a;
    b = arItem->b;
    switch (arItem->mode) {
    case 0:
        eStatus = 0;
        break;
    case 1:
        eStatus = 1;
        break;
    case 2:
        eStatus = 2;
        break;
    default:
        eStatus = 3;
        break;
    }
    const char* n1 = arItem->name1;
    if (arItem->end1 == n1)
        n1 = arItem->buf1;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(first, n1, 0);
    const char* n2 = arItem->name2;
    if (arItem->end2 == n2)
        n2 = arItem->buf2;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(second, n2, 0);

}
}   // namespace ns_BSPlatform_BSEntitlement_SetEntitlement

// @f4 0x142606820  bsplatform/BSEntitlement.cpp:98
namespace ns_BSPlatform_BSEntitlement_Clear {

// Minimal stand-in for the engine string: 16 bytes, with the Set entry point
// declared so calls bind to the shared symbol.
template <class CharT, int Capacity, class Allocator>
class BSStringT {
public:
    bool Set(const char* src, unsigned __int64 count);
    char storage[16];
};

extern "C" char str_empty[];

// The object holds two 32-bit descriptors at +0/+4, a tag at +8 and two
// strings at +0x10/+0x20.
struct BSEntitlement {
    uint32_t iEntitlementId;
    uint32_t iMappingId;
    uint32_t eStatus;
    char padding[4];
    BSStringT<char, -1, DynamicMemoryManagementPol> first;
    BSStringT<char, -1, DynamicMemoryManagementPol> second;
    bool Clear();
};

// BSPlatform_BSEntitlement_Clear
bool BSEntitlement::Clear()
{
    iEntitlementId = 0;
    iMappingId = 0;
    eStatus = 3;
    first.Set(str_empty, 0);
    return second.Set(str_empty, 0);
}
}   // namespace ns_BSPlatform_BSEntitlement_Clear

// @f4 0x1426095b0
namespace ns_std_Destroy_range_HttpHeader {
struct Vec {
    void* first;
    void* last;
    void* end;
};

struct Elem {
    Vec a;
    uint8_t pad18[0x68];
    Vec b;
    uint8_t pad_tail[0x1fa8];
};

extern "C" {
extern void (* const bnet_impl_detail_ToValue_ctor_helper)(void*);
}

static __forceinline void ClearVec(Vec* v) {
    if (v->first) {
        bnet_impl_detail_ToValue_ctor_helper(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem(Elem* e) {
    if (e) {
        ClearVec(&e->b);
        ClearVec(&e->a);
    }
}

// Destroys vector pairs across [0x80] stride 0x2040.
// src: reasoned name
void DestroyRange(Elem* first, Elem* last) {
    for (; first != last; ++first) {
        DestroyElem(first);
    }
}
}   // namespace ns_std_Destroy_range_HttpHeader

// @f4 0x142609700
namespace ns_std_Alloc_destroy_Fn_HttpHeader {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

struct Buffer
{
    void* begin;
    void* end;
    void* capacityEnd;

    void Clear()
    {
        if (begin)
        {
            bnet_impl_detail_ToValue_ctor_helper(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct Buffers
{
    Buffer primary;

    Buffer& Secondary()
    {
        const size_t secondaryOffset = 0x80;
        return *reinterpret_cast<Buffer*>(reinterpret_cast<char*>(this) + secondaryOffset);
    }
};

void std_Alloc_destroy_Fn_HttpHeader(void* context, void* event, Buffers* buffers)
{
    if (buffers)
    {
        buffers->Secondary().Clear();
        buffers->primary.Clear();
    }
}
}   // namespace ns_std_Alloc_destroy_Fn_HttpHeader

// @f4 0x142609760
namespace ns_std_Alloc_construct_Fn_HttpHeader {
// src: reasoned name unknown; kept as the placeholder.
// Copy-constructs a two-part element in place (the element construct step of a container).

struct Half;

void bnet_impl_detail_FixedString_ctor_wchar_t_48(Half* apDst, const Half* apSrc);   // copies the first half
void bnet_impl_detail_FixedString_ctor_wchar_t_4048(Half* apDst, const Half* apSrc);   // copies the second half

struct Half
{
    uint8_t data[0x80];
};

struct First : Half
{
    ~First();
    First(const First& other) { bnet_impl_detail_FixedString_ctor_wchar_t_48(this, &other); }
};

struct Second : Half
{
    Second(const Second& other) { bnet_impl_detail_FixedString_ctor_wchar_t_4048(this, &other); }
};

struct Pair
{
    First first;
    Second second;
};

void std_Alloc_construct_Fn_HttpHeader(void* apAlloc, void* apUnused, Pair* apPtr, const Pair& arValue)
{
    ::new (apPtr) Pair(arValue);
}
}   // namespace ns_std_Alloc_construct_Fn_HttpHeader

// @f4 0x142609800
namespace ns_std_vector_Insert_wchar_t {
// src: reasoned - VC11 std::vector<2-byte element>::_Insert(where, first, last, forward_iterator_tag)
typedef unsigned short Elem2;            // src: reasoned (2-byte scalar element)
struct Elem2Alloc { };                 // src: reasoned (stateless StdAllocator)
struct ScalarPtrTag { };                  // src: reasoned
inline ScalarPtrTag PtrCat(Elem2*&, Elem2*&) { ScalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
struct Elem2Iter { Elem2* ptr; };   // src: reasoned (vector iterator)
struct Elem2Vector { Elem2* first; Elem2* last; Elem2* end; };
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
Elem2* std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_2(Elem2* first, Elem2* last, Elem2* dest, Elem2Alloc& al, Elem2* valType, ScalarPtrTag tag);
Elem2* std_Uninit_copy_wchar_t(Elem2Iter first, Elem2Iter last, Elem2* dest, Elem2Alloc& al, ScalarPtrTag tag);
void std_Rotate_wchar_t_int64_wchar_t(Elem2* first, Elem2* mid, Elem2* last, long long* dist, Elem2* valType);
inline void Rotate(Elem2* first, Elem2* mid, Elem2* last) { if (first != mid && mid != last) std_Rotate_wchar_t_int64_wchar_t(first, mid, last, 0, 0); }  // src: reasoned (inlined std::rotate)
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void std_vector_Insert_wchar_t(Elem2Vector* self, Elem2Iter where, Elem2Iter first, Elem2Iter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x7fffffffffffffffull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t need = (size_t)(self->last - self->first) + count;
    size_t capacity = self->end - self->first;
    capacity = 0x7fffffffffffffffull - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < need)
      capacity = need;
    Elem2* newvec = (Elem2*)bnet_impl_Memory_s_allocator(capacity * sizeof(Elem2));
    Elem2* ptr = newvec;
    try
    {
      Elem2Alloc al;
      ptr = std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_2(self->first, where.ptr, newvec, al, 0, ScalarPtrTag());
      ptr = std_Uninit_copy_wchar_t(first, last, ptr, al, PtrCat(first.ptr, ptr));
      std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_2(where.ptr, self->last, ptr, al, 0, ScalarPtrTag());
    }
    catch (...)
    {
      bnet_impl_detail_ToValue_ctor_helper(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
      bnet_impl_detail_ToValue_ctor_helper(self->first);
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    Elem2Alloc al;
    std_Uninit_copy_wchar_t(first, last, self->last, al, PtrCat(first.ptr, self->last));
    Rotate(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace ns_std_vector_Insert_wchar_t

// @f4 0x1426099f0
uint16_t* std_Move_wchar_t_wchar_t(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    memmove(destination, sourceBegin, count * sizeof(uint16_t));
    return destination + count;
}

// @f4 0x142609a30
uint16_t* std_Move_wchar_t_wchar_t_Scalar_ptr_iterator_tag(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    memmove(destination, sourceBegin, count * sizeof(uint16_t));
    return destination + count;
}

// @f4 0x142609ab0
namespace ns_std_Rotate_wchar_t {
void std_Rotate_wchar_t_int64_wchar_t(void* apA, void* apB, void* apC, int aiD, void* apE);

void std_Rotate_wchar_t(void* apA, void* apB, void* apC)
{
	std_Rotate_wchar_t_int64_wchar_t(apA, apB, apC, 0, 0);
}
}   // namespace ns_std_Rotate_wchar_t

// @f4 0x142609b90
namespace ns_std_vector_Ucopy_wchar_t {
struct ByteIterator
{
	const char* m_ptr;
};

struct NonscalarTag
{
};

struct ByteAllocator
{
	ByteAllocator() {}
	ByteAllocator(const ByteAllocator&) {}
};

char* std_Uninit_copy_wchar_t(ByteIterator a_first, ByteIterator a_last, char* a_dest, ByteAllocator& a_allocator, NonscalarTag a_tag);

inline NonscalarTag PtrCat(ByteIterator&, char*&)
{
	NonscalarTag tag;
	return tag;
}

inline char* UninitializedCopy(ByteIterator a_first, ByteIterator a_last, char* a_dest, ByteAllocator& a_allocator)
{
	return std_Uninit_copy_wchar_t(a_first, a_last, a_dest, a_allocator, PtrCat(a_first, a_dest));
}

struct ByteVector
{
	ByteAllocator GetAllocator() const { return ByteAllocator(); }

	char* std_vector_Ucopy_wchar_t(ByteIterator a_first, ByteIterator a_last, char* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator, using the non-scalar path.
char* ByteVector::std_vector_Ucopy_wchar_t(ByteIterator a_first, ByteIterator a_last, char* a_dest)
{
	ByteAllocator allocator(GetAllocator());
	return UninitializedCopy(a_first, a_last, a_dest, allocator);
}
}   // namespace ns_std_vector_Ucopy_wchar_t

// @f4 0x142609bd0
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Umove_wchar_t {
struct WrappedAllocator {};

void* std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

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
    return std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Umove_wchar_t

// @f4 0x142609c00
namespace ns_std_vector_Umove_NetString {
struct Tag
{
};
void std_Uninit_move_NetString(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_NetString(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_NetString(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_NetString

// @f4 0x142609c40
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Umove_wchar_t_2 {
struct WrappedAllocator {};

void* std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_2(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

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
    return std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_2(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Umove_wchar_t_2

// @f4 0x142609c80
uint16_t* std_Uninit_copy_wchar_t(uint16_t* begin, uint16_t* end, uint16_t* out)
{
    try
    {
        for (; begin != end; ++begin)
        {
            if (out)
                *out = *begin;
            ++out;
        }
        return out;
    }
    catch (...)
    {
        if (begin)
            throw;
        throw;
    }
}

// @f4 0x142609cc0
namespace ns_std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag {
// Zero each word in the buffer while the count remains, tolerating a null pointer.
void std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag(uint16_t* buffer, size_t count)
{
    try {
        for (; count; --count, ++buffer) {
            if (buffer) *buffer = 0;
        }
    } catch (...) {
        throw;
    }
}
}   // namespace ns_std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag

// @f4 0x142609cf0
namespace ns_std_Uninit_def_fill_n_wchar_t_Scalar_ptr_iterator_tag {
// The tag that picks the non-scalar form of the fill.
struct NonscalarTag
{
};

void std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag(void* a_first, size_t a_count, void* a_value, void* a_type, NonscalarTag a_tag);

// The short form of the default fill std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag: no value type given, the non-scalar form.
void std_Uninit_def_fill_n_wchar_t_Scalar_ptr_iterator_tag(void* a_first, size_t a_count, void* a_value)
{
	std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag(a_first, a_count, a_value, 0, NonscalarTag());
}
}   // namespace ns_std_Uninit_def_fill_n_wchar_t_Scalar_ptr_iterator_tag

// @f4 0x142609d10
namespace ns_std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_Nonscalar_ptr_iterator_tag {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t(const uint64_t* begin, const uint64_t* end, uint64_t* output)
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
}   // namespace ns_std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_Nonscalar_ptr_iterator_tag

// @f4 0x142609d50
namespace ns_std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_Scalar_ptr_iterator_tag {
void* std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_Scalar_ptr_iterator_tag

// @f4 0x142609d70
namespace ns_std_Uninit_move_NetString {
// std::_Uninit_move<T*, T*, _Wrap_alloc<bnet::_impl::StdAllocator<T>>, T> (src: STL <xmemory>, VS2012) for a 0x2040-byte
// Bethesda.net record made of two wide FixedString buffers (layout reasoned from the two member move constructors it
// calls, which empty their source): move-constructs [first, last) into raw storage at dest, as a vector grows.

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);   // the Bethesda.net free function

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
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
        void deallocate(T* p, size_t) { bnet_impl_detail_ToValue_ctor_helper(p); }
        void destroy(T* p);
    };

    // src: RTTI (bnet::_impl::FixedString<N, ..., Alloc>, wide, reduced)
    template <unsigned int N>
    class FixedWString
    {
    public:
        FixedWString(FixedWString&& other);

        ~FixedWString()
        {
            if (m_begin)
            {
                bnet_impl_detail_ToValue_ctor_helper(m_begin);
                m_begin = 0;
                m_end = 0;
                m_capacity = 0;
            }
        }

        wchar_t* m_begin;      // 00 heap text once it no longer fits m_local
        wchar_t* m_end;        // 08
        wchar_t* m_capacity;   // 10
        size_t m_length;       // 18
        wchar_t m_local[N];    // 20
    };
}
}

// The two buffers' move constructors (not inlined in the game).
void bnet_impl_detail_FixedString_ctor_wchar_t_48(bnet::_impl::FixedWString<48>* self, bnet::_impl::FixedWString<48>* other);
void bnet_impl_detail_FixedString_ctor_wchar_t_4048(bnet::_impl::FixedWString<4048>* self, bnet::_impl::FixedWString<4048>* other);

namespace bnet
{
namespace _impl
{
    template <>
    inline FixedWString<48>::FixedWString(FixedWString&& other)
    {
        bnet_impl_detail_FixedString_ctor_wchar_t_48(this, &other);
    }

    template <>
    inline FixedWString<4048>::FixedWString(FixedWString&& other)
    {
        bnet_impl_detail_FixedString_ctor_wchar_t_4048(this, &other);
    }
}

    // A name/value pair of wide strings (reasoned name).
    class WideStringPair
    {
    public:
        WideStringPair(WideStringPair&& other)
            : m_name(static_cast<_impl::FixedWString<48>&&>(other.m_name)),
              m_value(static_cast<_impl::FixedWString<4048>&&>(other.m_value))
        {
        }

        _impl::FixedWString<48> m_name;      // 0000
        _impl::FixedWString<4048> m_value;   // 0080
    };
}

// The allocator's destroy for this record: runs the destructor, freeing the value buffer, then the name (not inlined in
// the game). The catch handler of the move loop calls it for every record already built.
void std_Wrap_alloc_destroy_HttpHeader(bnet::_impl::StdAllocator<bnet::WideStringPair>* self, bnet::WideStringPair* p);

namespace bnet
{
namespace _impl
{
    template <>
    inline void StdAllocator<WideStringPair>::destroy(WideStringPair* p)
    {
        std_Wrap_alloc_destroy_HttpHeader(this, p);
    }
}
}

template bnet::WideStringPair* std::_Uninit_move<bnet::WideStringPair*, bnet::WideStringPair*,
    bnet::_impl::StdAllocator<bnet::WideStringPair>, bnet::WideStringPair>(
    bnet::WideStringPair*, bnet::WideStringPair*, bnet::WideStringPair*,
    std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::WideStringPair> >&, bnet::WideStringPair*,
    std::_Nonscalar_ptr_iterator_tag);
}   // namespace ns_std_Uninit_move_NetString

// @f4 0x142609df0
unsigned short* std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_2(unsigned short* first, unsigned short* last, unsigned short* dest)
{
    unsigned short* next = dest;
    try {
        for (; first != last; ++next, ++first)
            ::new (next) unsigned short(*first);
    } catch (...) {
        throw;
    }
    return next;
}

// @f4 0x142609e30
namespace ns_std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_Scalar_ptr_iterator_tag_2 {
void* std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_2(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_2(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_Scalar_ptr_iterator_tag_2

// @f4 0x142609e50
namespace ns_std_Uninitialized_copy_move_iterator_wchar_t {
struct Tag
{
};
void std_Uninit_copy_wchar_t(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_move_iterator_wchar_t(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	std_Uninit_copy_wchar_t(apA, apB, apC, apD, kTag);
}
}   // namespace ns_std_Uninitialized_copy_move_iterator_wchar_t

// @f4 0x142609e70
namespace ns_std_Uninitialized_default_fill_n_wchar_t {
struct Tag
{
};
void std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void std_Uninitialized_default_fill_n_wchar_t(void* apA, void* apB, void* apC)
{
	std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag(apA, apB, apC, 0, Tag());
}
}   // namespace ns_std_Uninitialized_default_fill_n_wchar_t

// @f4 0x142609e90
namespace ns_std_Uninitialized_move_wchar_t_bnet {
void* std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_Uninitialized_move_wchar_t_bnet

// @f4 0x142609eb0
namespace ns_std_Uninitialized_move_NetString {
// std_Uninitialized_move_NetString: passes its four arguments on to std_Uninit_move_NetString with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_NetString(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_NetString(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_NetString(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_NetString

// @f4 0x142609ed0
namespace ns_std_Uninitialized_move_wchar_t_bnet_2 {
void* std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_2(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_2(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_Uninitialized_move_wchar_t_bnet_2

// @f4 0x142609f60
#pragma push_macro("PRE")
namespace ns_std_vector_assign_wchar_t {
// src: PDB 1.10.155 0x142609f60 std::vector<wchar_t,bnet::_impl::StdAllocator<wchar_t> >::assign<move_iterator>
struct Vec
{
    void* begin;
    void* finish;
    void* end;
};
struct FwdTag
{
};
struct Iter
{
    void* ptr;
};
extern "C" void std_vector_Insert_wchar_t(Vec*, void*, Iter, Iter, FwdTag);
#define PRE unsigned __int64 raw = *(unsigned __int64*)&first; FwdTag tag = (FwdTag&)raw;
struct Holder { void* p; };
void std_vector_assign_wchar_t(Vec* self, Iter first, Iter last)
{
    PRE
    Holder h; h.p = self->begin;
    self->finish = h.p;
    std_vector_Insert_wchar_t(self, h.p, first, last, tag);
}
}   // namespace ns_std_vector_assign_wchar_t
#pragma pop_macro("PRE")

// @f4 0x142609ff0
namespace ns_std_Wrap_alloc_construct_HttpHeader {
// std::allocator-style construct: copy-constructs a bnet value in place.
void bnet_impl_detail_FixedString_ctor_wchar_t_48(void* self, const void* other); // copy-constructs the base part
void bnet_impl_detail_FixedString_ctor_wchar_t_4048(void* self, const void* other);  // copy-constructs the member

struct Base
{
    char data[0x80];
    Base(const Base& other) { bnet_impl_detail_FixedString_ctor_wchar_t_48(this, &other); }
    ~Base();
};

struct Member
{
    void* data[2];
    Member(const Member& other) { bnet_impl_detail_FixedString_ctor_wchar_t_4048(this, &other); }
    ~Member();
};

struct Value : Base
{
    Member member;
    Value(const Value& other) : Base(other), member(other.member)
    {
    }
};

struct Allocator
{
    void std_Wrap_alloc_construct_HttpHeader(Value* p, const Value& value);
};

void Allocator::std_Wrap_alloc_construct_HttpHeader(Value* p, const Value& value)
{
    ::new (p) Value(value);
}
}   // namespace ns_std_Wrap_alloc_construct_HttpHeader

// @f4 0x14260a050
namespace ns_std_allocator_traits_construct_HttpHeader {
// std::allocator-style construct: copy-constructs a bnet value in place.
void bnet_impl_detail_FixedString_ctor_wchar_t_48(void* self, const void* other); // copy-constructs the base part
void bnet_impl_detail_FixedString_ctor_wchar_t_4048(void* self, const void* other);  // copy-constructs the member

struct Base
{
    char data[0x80];
    Base(const Base& other) { bnet_impl_detail_FixedString_ctor_wchar_t_48(this, &other); }
    ~Base();
};

struct Member
{
    void* data[2];
    Member(const Member& other) { bnet_impl_detail_FixedString_ctor_wchar_t_4048(this, &other); }
    ~Member();
};

struct Value : Base
{
    Member member;
    Value(const Value& other) : Base(other), member(other.member)
    {
    }
};

struct Allocator
{
    void std_allocator_traits_construct_HttpHeader(Value* p, const Value& value);
};

void Allocator::std_allocator_traits_construct_HttpHeader(Value* p, const Value& value)
{
    ::new (p) Value(value);
}
}   // namespace ns_std_allocator_traits_construct_HttpHeader

// @f4 0x14260a120
namespace ns_std_Wrap_alloc_destroy_HttpHeader {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* allocation);

struct Buffer
{
    void* storage;
    size_t size;
    size_t capacity;

    void Release()
    {
        if (storage)
        {
            bnet_impl_detail_ToValue_ctor_helper(storage);
            storage = 0;
            size = 0;
            capacity = 0;
        }
    }
};

struct Workspace
{
    Buffer primary;
    uint8_t workspaceState[0x68];
    Buffer scratch;
};

struct BufferManager;

void std_Wrap_alloc_destroy_HttpHeader(BufferManager* manager, Workspace* workspace)
{
    if (workspace)
    {
        workspace->scratch.Release();
        workspace->primary.Release();
    }
}
}   // namespace ns_std_Wrap_alloc_destroy_HttpHeader

// @f4 0x14260a180
namespace ns_std_allocator_traits_destroy_HttpHeader {
extern "C" void (__fastcall *bnet_impl_detail_ToValue_ctor_helper)(void* ptr);

struct Vec {
    void* ptr;
    void* end;
    void* cap;
};

struct Pair {
    Vec a;
    uint8_t pad18[0x68];
    Vec b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair(void* unused, Pair* p) {
    if (p) {
        if (p->b.ptr) {
            bnet_impl_detail_ToValue_ctor_helper(p->b.ptr);
            p->b.ptr = 0;
            p->b.end = 0;
            p->b.cap = 0;
        }
        if (p->a.ptr) {
            bnet_impl_detail_ToValue_ctor_helper(p->a.ptr);
            p->a.ptr = 0;
            p->a.end = 0;
            p->a.cap = 0;
        }
    }
}
}   // namespace ns_std_allocator_traits_destroy_HttpHeader

// @f4 0x14260a360
namespace ns_std_vector_insert_wchar_t {
struct InsertTag
{
};

struct WideIterator
{
	wchar_t* m_ptr;
	WideIterator(wchar_t* a_ptr) : m_ptr(a_ptr) {}
};

struct MoveIterator
{
	wchar_t* m_current;
};

struct WideVector
{
	wchar_t* m_first;
	wchar_t* m_last;
	wchar_t* m_end;

	void std_vector_Insert_wchar_t(WideIterator a_where, MoveIterator a_first, MoveIterator a_last, InsertTag a_tag);
	WideIterator std_vector_insert_wchar_t(WideIterator a_where, MoveIterator a_first, MoveIterator a_last);
};

WideIterator WideVector::std_vector_insert_wchar_t(WideIterator a_where, MoveIterator a_first, MoveIterator a_last)
{
	unsigned long long offset = a_where.m_ptr - m_first;
	InsertTag tag;
	std_vector_Insert_wchar_t(a_where, a_first, a_last, tag);
	return WideIterator(m_first + offset);
}
}   // namespace ns_std_vector_insert_wchar_t

// @f4 0x14260a500
uint64_t std_Rotate_wchar_t_int64_wchar_t(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);

uint64_t std_rotate_wchar_t(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == arg2)) {
        if (!(arg2 == arg3)) {
            std_Rotate_wchar_t_int64_wchar_t(arg1, arg2, arg3, 0, 0);
        }
    }
    return arg1 + (static_cast<uint64_t>((static_cast<int64_t>((arg3 - arg2)) >> 1)) * 2);
}

// @f4 0x14260bf90
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_dtor_2 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_dtor_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_dtor_2

// @f4 0x14260bfc0
namespace ns_std_vector_dtor_JsonBuilder {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_dtor_JsonBuilder(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_dtor_JsonBuilder

// @f4 0x14260bff0
namespace ns_std_vector_dtor_NetString {
typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

struct Buffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern void std_vector_Destroy_NetString(Buffer* object, void* data, uint64_t count);

void std_vector_dtor_NetString(Buffer* object)
{
    if (object->data != NULL)
    {
        std_vector_Destroy_NetString(object, object->data, object->unknown008);
        bnet_impl_detail_ToValue_ctor_helper_address(object->data);
        object->data = NULL;
        object->unknown008 = 0;
        object->unknown010 = 0;
    }
}
}   // namespace ns_std_vector_dtor_NetString

// @f4 0x14260c570
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign {
struct Buffer
{
    void* data;
    void* end;
    void* capacity;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

Buffer* std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign(Buffer* object, Buffer* source)
{
    if (object != source)
    {
        void* data = object->data;
        if (data != NULL)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(data);
            object->data = NULL;
            object->end = NULL;
            object->capacity = NULL;
        }
        object->data = source->data;
        object->end = source->end;
        object->capacity = source->capacity;
        source->data = NULL;
        source->end = NULL;
        source->capacity = NULL;
    }
    return object;
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_operator_assign

// @f4 0x14260f3f0
extern "C" void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Assign_rv(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}

// @f4 0x14260f420
// Does nothing (an empty override or callback).
void std_Vector_alloc_Change_alloc()
{
}

// @f4 0x14260f430
// Does nothing (an empty override or callback).
void std_Vector_const_iterator_std_Vector_val_std_Simple_types_wchar_t_Compat()
{
}

// @f4 0x14260f440
// Does nothing (an empty override or callback).
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Destroy()
{
}

// @f4 0x14260f450
// Does nothing (an empty override or callback).
void std_vector_Destroy_JsonBuilder()
{
}

// @f4 0x14260f460
namespace ns_std_vector_Destroy_NetString {
struct Vec {
    void* first;
    void* last;
    void* end;
};

struct Elem {
    Vec a;
    uint8_t pad18[0x68];
    Vec b;
    uint8_t pad_tail[0x1fa8];
};

extern "C" {
extern void (* const bnet_impl_detail_ToValue_ctor_helper_address)(void*);
}

static __forceinline void ClearVec(Vec* v) {
    if (v->first) {
        bnet_impl_detail_ToValue_ctor_helper_address(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem(Elem* e) {
    if (e) {
        ClearVec(&e->b);
        ClearVec(&e->a);
    }
}

// Destroys vector pairs across [0x80] stride 0x2040.
// src: reasoned name
void DestroyRange(void* unused, Elem* first, Elem* last) {
    for (; first != last; ++first) {
        DestroyElem(first);
    }
}
}   // namespace ns_std_vector_Destroy_NetString

// @f4 0x14260f560
namespace ns_std_vector_Grow_to_NetString {
size_t std_vector_Grow_to_NetString(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 8256);
    const size_t maxSize = 0x7f01fc07f01fcULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace ns_std_vector_Grow_to_NetString

// @f4 0x14260f5c0
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Grow_to {
struct Buffer
{
    uint16_t* begin;
    uint8_t unknown008[0x8];
    uint16_t* end;
};

uint64_t std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Grow_to(const Buffer* buffer, uint64_t value)
{
    uint64_t capacity = buffer->end - buffer->begin;
    uint64_t half = capacity >> 1;
    uint64_t limit = 0x7fffffffffffffffULL - half;
    if (limit < capacity)
        capacity = 0;
    else
        capacity += half;
    if (capacity < value)
        capacity = value;
    return capacity;
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Grow_to

// @f4 0x14260f600
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Inside {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Inside(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Inside

// @f4 0x14260f620
namespace ns_std_vector_Inside_NetString {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_NetString(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_NetString

// @f4 0x14260f640
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Make_iter {
// std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Make_iter: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result {
    Result(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object {
    uint64_t unk00;  // 00

    Result std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Make_iter(void* a_value);
};

Result Object::std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Make_iter(void* a_value)
{
    return Result(a_value);
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Make_iter

// @f4 0x14260f650
// Does nothing (an empty override or callback).
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Orphan_range()
{
}

// @f4 0x14260f660
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_NetString()
{
}

// @f4 0x14260f670
// Does nothing (an empty override or callback).
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Orphan_range_2()
{
}

// @f4 0x14260f680
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate {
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
void** std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate(size_t newCapacity);
};

void PointerVector::std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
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
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate

// @f4 0x14260f710
namespace ns_std_vector_Reallocate_NetString {
extern "C" {
    extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long);
    extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);
}

namespace bnet {

class WideStringPair {
public:
    WideStringPair(WideStringPair&& o);
    ~WideStringPair();
    char pad[0x2040];
};

namespace _impl {
template <class T>
class StdAllocator : public std::allocator<T> {
public:
    StdAllocator() throw() {}
};
}
}

typedef bnet::WideStringPair WSP;
typedef bnet::_impl::StdAllocator<WSP> WSPAlloc;
typedef std::_Wrap_alloc<WSPAlloc> WSPWrap;

struct Elem;
void DestroyRange(void* a, Elem* first, Elem* last);

struct Vec {
    WSP* m0;
    WSP* m1;
    WSP* m2;
};

void std_vector_Reallocate_NetString(Vec* v, unsigned __int64 count)
{
    WSP* p = (WSP*)bnet_impl_Memory_s_allocator(count * sizeof(WSP));
    std::_Nonscalar_ptr_iterator_tag tag;
    WSPWrap al;
    try {
        std::_Uninit_move(v->m0, v->m1, p, al, (WSP*)0, tag);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper_address(p);
        throw;
    }
    WSP* last = v->m1;
    WSP* first = v->m0;
    long long n = last - first;
    if (first) {
        DestroyRange(v, (Elem*)first, (Elem*)last);
        bnet_impl_detail_ToValue_ctor_helper_address(v->m0);
    }
    v->m2 = p + count;
    v->m1 = p + n;
    v->m0 = p;
}

template WSP* std::_Uninit_move<WSP*, WSP*, WSPAlloc, WSP>(
    WSP*, WSP*, WSP*, WSPWrap&, WSP*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace ns_std_vector_Reallocate_NetString

// @f4 0x14260f7e0
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2 {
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
inline wchar_t* bnet::_impl::StdAllocator<wchar_t>::allocate(size_t count)
{
    return (wchar_t*)bnet_impl_Memory_s_allocator(count * sizeof(wchar_t));
}
template <>
inline void bnet::_impl::StdAllocator<wchar_t>::deallocate(wchar_t* ptr, size_t)
{
    bnet_impl_detail_ToValue_ctor_helper_address(ptr);
}

typedef std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > WideVec;

void std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag(wchar_t* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> >& al, wchar_t* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> > WideAlloc;

inline void UninitDefFillN(wchar_t* first, size_t count, WideAlloc& al, wchar_t* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

wchar_t* std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_2(wchar_t* first, wchar_t* last, wchar_t* dest, WideAlloc& al, wchar_t* val,
                      std::_Nonscalar_ptr_iterator_tag tag);

inline wchar_t* _Uninit_move(wchar_t* first, wchar_t* last, wchar_t* dest, WideAlloc& al, wchar_t* val,
                             std::_Scalar_ptr_iterator_tag)
{
    return std_Uninit_move_wchar_t_wchar_t_bnet_impl_StdAllocator_wchar_t_wchar_t_2(first, last, dest, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct WideVector : WideVec
{
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(size_t count);
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(size_t _Newsize);

};


void WideVector::std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(size_t count)
{
    _Alty _Alval(this->_Getal());
    pointer _Ptr = _Alval.allocate(count);
    try
    {
        _Uninit_move(this->_Myfirst, this->_Mylast, _Ptr, _Alval, std::_Val_type(this->_Myfirst), std::_Ptr_cat(this->_Myfirst, _Ptr));
    }
    catch (...)
    {
        _Alval.deallocate(_Ptr, count);
        throw;
    }
    size_type _Size = size();
    if (this->_Myfirst != 0)
    {
        _Destroy(this->_Myfirst, this->_Mylast);
        _Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
    }
    this->_Myend = _Ptr + count;
    this->_Mylast = _Ptr + _Size;
    this->_Myfirst = _Ptr;
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2

// @f4 0x14260f870
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reserve {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate(std::vector<void*>* vec, unsigned __int64 newCapacity);

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reserve(std::vector<void*>* vec, unsigned __int64 count)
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
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate(vec, cap);
    }
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reserve

// @f4 0x14260f900
namespace ns_std_vector_Reserve_NetString {
// std::vector<bnet::HttpHeader<bnet::NetString<48,1,1>,bnet::NetString<4048,1,1>>,bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48,1,1>,bnet::NetString<4048,1,1>>>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_bnet_impl_StdAllocator_bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_Vector {
    // bnet::HttpHeader<bnet::NetString<48,1,1>,bnet::NetString<4048,1,1>>,bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48,1,1>,bnet::NetString<4048,1,1>>>: 8256 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[8256];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_NetString(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_NetString(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_bnet_impl_StdAllocator_bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_NetString(std_vector_Grow_to_NetString(size() + count));
    }
}
}   // namespace ns_std_vector_Reserve_NetString

// @f4 0x14260f9a0
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reserve_2 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element {
    char data[0x2];
};
struct Vector {
    Element* first;
    Element* last;
    Element* end;
};
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(Vector* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo(const Vector* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x2-byte elements (reallocation by std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2).
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reserve_2(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x7FFFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(vector, GrowTo(vector, size + count));
    }
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reserve_2

// @f4 0x14260fa30
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Tidy_2 {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Tidy_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Tidy_2

// @f4 0x14260fa60
namespace ns_std_vector_Tidy_JsonBuilder {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy_JsonBuilder(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_JsonBuilder

// @f4 0x14260fa90
namespace ns_std_vector_Tidy_NetString {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* apMemory);
void std_vector_Destroy_NetString(void* apThis, void* apFirst, void* apLast);

void std_vector_Tidy_NetString(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy_NetString(apThis, apThis[0], apThis[1]);
		bnet_impl_detail_ToValue_ctor_helper_address(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace ns_std_vector_Tidy_NetString

// @f4 0x14260fb20
// std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x14260fb40
// std_vector_Xlen_NetString: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_NetString()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x14260fb60
// std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Xlen_2: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Xlen_2()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x14260ffd0
namespace ns_std_vector_clear_HttpHeader {
extern "C" {
    void std_vector_Destroy_NetString(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void std_vector_clear_HttpHeader(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;

    std_vector_Destroy_NetString(self, arg_rdx, arg_r8);

    self->unk_field_0 = self->unk_field_0;

    self->unk_field_1 = self->unk_field_0;
}
}   // namespace ns_std_vector_clear_HttpHeader

// @f4 0x1426102a0
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_erase {
// std::vector<uint16_t>; the member below is its range erase (VS2012 <vector>).
struct WordVector : std::vector<uint16_t>
{
    iterator std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_erase(const_iterator first_arg, const_iterator last_arg);
};

// erase(first, last): clears when the range is the whole vector, else moves the tail down over the hole.
WordVector::iterator WordVector::std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_erase(const_iterator first_arg, const_iterator last_arg)
{
    if (first_arg == begin() && last_arg == end())
        clear();
    else if (first_arg != last_arg)
    {
        iterator first = _Make_iter(first_arg);
        iterator last = _Make_iter(last_arg);

        if (first != last)
        {
            pointer ptr = std::_Move(last._Ptr, this->_Mylast, first._Ptr);
            _Destroy(ptr, this->_Mylast);
            this->_Mylast = ptr;
        }
    }
    return _Make_iter(first_arg);
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_erase

// @f4 0x1426105b0
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reserve(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back

// @f4 0x142610640
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reserve(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_push_back_2

// @f4 0x1426106d0
namespace ns_std_vector_push_back_NetString {
// src: vector reserve symbol and element constructors in the target.

namespace bnet {
template <size_t Capacity>
struct NetStringStorage {
    wchar_t* begin;
    wchar_t* end;
    wchar_t* limit;
    size_t length;
    wchar_t local[Capacity];
};
struct HeaderName : NetStringStorage<48> {
    void bnet_impl_detail_FixedString_ctor_wchar_t_48(HeaderName& source);
    HeaderName(HeaderName&& source) { bnet_impl_detail_FixedString_ctor_wchar_t_48(source); }
    void bnet_NetString_48_1_1_dtor();
    ~HeaderName() { bnet_NetString_48_1_1_dtor(); }
};
struct HeaderValue : NetStringStorage<4048> {
    void bnet_impl_detail_FixedString_ctor_wchar_t_4048(HeaderValue& source);
    HeaderValue(HeaderValue&& source) { bnet_impl_detail_FixedString_ctor_wchar_t_4048(source); }
};
struct HttpHeader {
    HeaderName name;
    HeaderValue value;
    HttpHeader(HttpHeader&& source)
        : name(std::move(source.name)), value(std::move(source.value)) {}
};
}
static_assert(sizeof(bnet::HttpHeader) == 8256, "HTTP header stride");

class bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_bnet_impl_StdAllocator_bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_Vector {
public:
    bnet::HttpHeader* first;
    bnet::HttpHeader* last;
    bnet::HttpHeader* limit;

    void _Reserve(size_t extra);
    void push_back(bnet::HttpHeader&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_bnet_impl_StdAllocator_bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_Vector::push_back(bnet::HttpHeader&& entry)
{
    std::allocator<bnet::HttpHeader> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<bnet::HttpHeader> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<bnet::HttpHeader> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace ns_std_vector_push_back_NetString

// @f4 0x1426107e0
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_reserve {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector {
    void** first;
    void** last;
    void** end;
};
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate(Vector* vector, size_t count);

// Reserves room for count pointers.
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_reserve(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate(vector, count);
    }
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_reserve

// @f4 0x142610820
namespace ns_std_vector_reserve_NetString {
struct Item {
    uint8_t data[0x2040];
};

extern "C" void __fastcall std_vector_Reallocate_NetString(void* v, size_t n);


struct Vec {
    Item* first;
    Item* last;
    Item* end;

    // src: reasoned name
    void Reserve(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void Vec::Reserve(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x7f01fc07f01fcull) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_NetString(this, n);
    }
}
}   // namespace ns_std_vector_reserve_NetString

// @f4 0x142610b40
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize {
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

typedef std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > WideVec;

void std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag(wchar_t* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> >& al, wchar_t* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> > WideAlloc;

inline void UninitDefFillN(wchar_t* first, size_t count, WideAlloc& al, wchar_t* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n_wchar_t_Nonscalar_ptr_iterator_tag(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct WideVector : WideVec
{
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Tidy();  // _Tidy
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(size_t count);
    void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(size_t newSize);

};

// src: PDB 1.10.155
// std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> >::resize
void WideVector::std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize(size_t newSize)
{
    if (newSize < size())
        erase(begin() + newSize, end());
    else if (size() < newSize)
    {
        _Alty allocator(this->_Getal());
        size_t additional = newSize - size();
        if (_Unused_capacity() < additional)
        {
            if (max_size() - size() < additional)
                _Xlen();
            size_t wanted = size() + additional;
            size_t newCapacity = capacity();
            newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
            if (newCapacity < wanted)
                newCapacity = wanted;
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Reallocate_2(newCapacity);
        }
        try
        {
            UninitDefFillN(this->_Mylast, newSize - size(), allocator, std::_Val_type(this->_Mylast), std::_Ptr_cat(this->_Mylast, this->_Mylast));
        }
        catch (...)
        {
            std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Tidy();
            throw;
        }
        this->_Mylast += newSize - size();
    }
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_resize

// @f4 0x142614d00
void bnet_impl_detail_FixedString_Append_char_512_0_uint64(__int64, __int64, __int64);

void bnet_CallbackWrapper_Call_helper_2(__int64 obj, __int64 unused, __int64 unused2, __int64 value, __int64 obj2)
{
    *(__int64*)((char*)*(__int64*)((char*)*(__int64*)obj + 0x148) + 0x18) = value;
    __int64 ptr = *(__int64*)obj;
    __int64 value2 = obj2 + 24;
    __int64 ptr2 = *(__int64*)(ptr + 0x148);
    *(int*)(ptr2 + 0x20) = (unsigned int)*(int*)obj2;
    unsigned int value3 = *(int*)(obj2 + 4);
    __int64 ptr3 = ptr2 + 40;
    *(int*)(ptr2 + 0x24) = value3;
    *(__int64*)(ptr3 + 8) = 0;
    *(unsigned char*)(ptr3 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(ptr3, value2, *(__int64*)(obj2 + 0x10));
    __int64 ptr4 = ptr2 + 568;
    __int64 value4 = obj2 + 552;
    *(__int64*)(ptr4 + 8) = 0;
    *(unsigned char*)(ptr4 + 0x10) = 0;
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(ptr4, value4, *(__int64*)(obj2 + 0x220));
    __int64 ptr5 = *(__int64*)obj;
    *(float*)(ptr5 + 0x160) = *(float*)(ptr5 + 0x164) + *(float*)(ptr5 + 0x160);
    _InterlockedExchangeAdd((long*)((char*)*(__int64*)obj + 0x168), (long)(int)((unsigned int)ptr5 | -1));
}

// @f4 0x14261a010
extern "C" void* imp_memmove;

extern "C" void* std_Copy_impl_unsigned_char_unsigned_char(void* dst, void* src, void* end)
{
    size_t count = reinterpret_cast<uint8_t*>(src) - reinterpret_cast<uint8_t*>(dst);
    void* result = reinterpret_cast<uint8_t*>(end) + count;
    memmove(end, dst, count);
    return result;
}

// @f4 0x14261a050
// Copies the half-open byte range [a1, a2) to the destination a3 and returns
// the address just past the end of the copied destination range.
char* std_Copy_impl_unsigned_char_unsigned_char_Scalar_ptr_iterator_tag(char* a1, char* a2, char* a3) {
    size_t n = static_cast<size_t>(a2 - a1);
    memmove(a3, a1, n);
    return a3 + n;
}

// @f4 0x14261a100
namespace ns_std_Move_unsigned_char_unsigned_char {
extern "C" void* imp_memmove;

extern "C" void* std_Move_unsigned_char_unsigned_char(void* dst, void* src, void* end)
{
    size_t count = reinterpret_cast<uint8_t*>(src) - reinterpret_cast<uint8_t*>(dst);
    void* result = reinterpret_cast<uint8_t*>(end) + count;
    memmove(end, dst, count);
    return result;
}
}   // namespace ns_std_Move_unsigned_char_unsigned_char

// @f4 0x14261a140
namespace ns_std_Move_unsigned_char_unsigned_char_Scalar_ptr_iterator_tag {
extern "C" void* imp_memmove;

extern "C" void* std_Move_unsigned_char_unsigned_char_Scalar_ptr_iterator_tag(void* dst, void* src, void* end)
{
    size_t count = reinterpret_cast<uint8_t*>(src) - reinterpret_cast<uint8_t*>(dst);
    void* result = reinterpret_cast<uint8_t*>(end) + count;
    memmove(end, dst, count);
    return result;
}
}   // namespace ns_std_Move_unsigned_char_unsigned_char_Scalar_ptr_iterator_tag

// @f4 0x14261a180
namespace ns_std_vector_Ucopy_uchar {
// The result block the callee fills in; this caller does not read it.
struct Result1a180
{
	void* m_first;   // 00
	void* m_second;  // 08
};

// An empty tag passed by value.
struct Tag1a180
{
};

int std_Uninit_copy_uchar_Nonscalar_ptr_iterator_tag(void* a_first, void* a_second, void* a_third, Result1a180* a_result, Tag1a180 a_tag);

// Drops its first argument and calls std_Uninit_copy_uchar_Nonscalar_ptr_iterator_tag with the other three, a local result block and a tag.
int std_vector_Ucopy_uchar(void* a_context, void* a_first, void* a_second, void* a_third)
{
	Result1a180 result;
	return std_Uninit_copy_uchar_Nonscalar_ptr_iterator_tag(a_first, a_second, a_third, &result, Tag1a180());
}
}   // namespace ns_std_vector_Ucopy_uchar

// @f4 0x14261a1b0
namespace ns_std_vector_Umove_uchar {
struct WrappedAllocator {};

void* std_Uninit_move_uchar(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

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
    return std_Uninit_move_uchar(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_vector_Umove_uchar

// @f4 0x14261a1e0
unsigned char* std_Uninit_copy_uchar_Nonscalar_ptr_iterator_tag(const unsigned char* first, const unsigned char* last, unsigned char* dest)
{
    unsigned char* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            ::new (dest) unsigned char(*first);
    }
    catch (...)
    {
        throw;
    }
    return dest;
}

// @f4 0x14261a210
namespace ns_std_Uninit_copy_uchar_Scalar_ptr_iterator_tag {
struct Tag
{
};
void std_Uninit_copy_uchar_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninit_copy_uchar_Scalar_ptr_iterator_tag(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy_uchar_Nonscalar_ptr_iterator_tag(apA, apB, apC, apD, Tag());
}
}   // namespace ns_std_Uninit_copy_uchar_Scalar_ptr_iterator_tag

// @f4 0x14261a230
namespace ns_std_Uninit_def_fill_n_uchar_Nonscalar_ptr_iterator_tag {
// std_Uninit_def_fill_n_uchar_Nonscalar_ptr_iterator_tag: clears n bytes at p, ignoring a null pointer.
void std_Uninit_def_fill_n_uchar_Nonscalar_ptr_iterator_tag(unsigned char *p, unsigned long long n)
{
    try
    {
        while (n)
        {
            if (p)
                *p = 0;
            ++p;
            --n;
        }
    }
    catch (...)
    {
        throw;
    }
}
}   // namespace ns_std_Uninit_def_fill_n_uchar_Nonscalar_ptr_iterator_tag

// @f4 0x14261a260
namespace ns_std_Uninit_def_fill_n_uchar_Scalar_ptr_iterator_tag {
struct Tag
{
};
void std_Uninit_def_fill_n_uchar_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void std_Uninit_def_fill_n_uchar_Scalar_ptr_iterator_tag(void* apA, void* apB, void* apC)
{
	std_Uninit_def_fill_n_uchar_Nonscalar_ptr_iterator_tag(apA, apB, apC, 0, Tag());
}
}   // namespace ns_std_Uninit_def_fill_n_uchar_Scalar_ptr_iterator_tag

// @f4 0x14261a280
namespace ns_std_Uninit_move_uchar_Nonscalar_ptr_iterator_tag {
unsigned char* std_Uninit_move_uchar(const unsigned char* first, const unsigned char* last, unsigned char* dest)
{
    unsigned char* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            ::new (dest) unsigned char(*first);
    }
    catch (...)
    {
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_uchar_Nonscalar_ptr_iterator_tag

// @f4 0x14261a2b0
namespace ns_std_Uninit_move_uchar_Scalar_ptr_iterator_tag {
void* std_Uninit_move_uchar(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_uchar(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_Uninit_move_uchar_Scalar_ptr_iterator_tag

// @f4 0x14261a2d0
namespace ns_std_Uninitialized_copy_uchar {
struct Tag
{
};
void std_Uninit_copy_uchar_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_uchar(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy_uchar_Nonscalar_ptr_iterator_tag(apA, apB, apC, apD, Tag());
}
}   // namespace ns_std_Uninitialized_copy_uchar

// @f4 0x14261a2f0
namespace ns_std_Uninitialized_default_fill_n_uchar {
struct Tag
{
};
void std_Uninit_def_fill_n_uchar_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void std_Uninitialized_default_fill_n_uchar(void* apA, void* apB, void* apC)
{
	std_Uninit_def_fill_n_uchar_Nonscalar_ptr_iterator_tag(apA, apB, apC, 0, Tag());
}
}   // namespace ns_std_Uninitialized_default_fill_n_uchar

// @f4 0x14261a310
void* std_Uninit_move_uchar(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_uchar(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}

// @f4 0x14261b9b0
namespace ns_std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* buffer);

struct Buffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;

    void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_dtor();
};

void Buffer::std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_dtor()
{
    if (begin)
    {
        bnet_impl_detail_ToValue_ctor_helper(begin);
        begin = 0;
        end = 0;
        capacityEnd = 0;
    }
}
}   // namespace ns_std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_dtor

// @f4 0x14261bda0
namespace ns_std_vector_operator_assign_uchar {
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
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* a_ptr);

template <>
inline unsigned char* bnet::_impl::StdAllocator<unsigned char>::allocate(size_t count)
{
    return (unsigned char*)bnet_impl_Memory_s_allocator(count);
}
template <>
inline void bnet::_impl::StdAllocator<unsigned char>::deallocate(unsigned char* ptr, size_t)
{
    bnet_impl_detail_ToValue_ctor_helper(ptr);
}

typedef std::vector<unsigned char, bnet::_impl::StdAllocator<unsigned char> > BytesVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<unsigned char> > BytesAlloc;

unsigned char* std_Uninit_move_uchar(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                             unsigned char* val, std::_Nonscalar_ptr_iterator_tag tag);

inline unsigned char* _Uninit_move(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                                   unsigned char* val, std::_Scalar_ptr_iterator_tag)
{
    return std_Uninit_move_uchar(first, last, dest, al, val, std::_Nonscalar_ptr_iterator_tag());
}

unsigned char* std_Copy_impl_unsigned_char_unsigned_char(unsigned char* first, unsigned char* last, unsigned char* dest);
unsigned char* std_Uninit_copy_uchar_Nonscalar_ptr_iterator_tag(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                             std::_Scalar_ptr_iterator_tag tag);

inline unsigned char* _Uninit_copy(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                                   std::_Scalar_ptr_iterator_tag tag)
{
    return std_Uninit_copy_uchar_Nonscalar_ptr_iterator_tag(first, last, dest, al, tag);
}

struct BytesVectorAssign : BytesVec
{
    bool std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Buy(size_t count);
    BytesVectorAssign& std_vector_operator_assign_uchar(const BytesVectorAssign& _Right);
};

BytesVectorAssign& BytesVectorAssign::std_vector_operator_assign_uchar(const BytesVectorAssign& _Right)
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
            unsigned char* _Ptr = _Right._Myfirst + size();
            std_Copy_impl_unsigned_char_unsigned_char(_Right._Myfirst, _Ptr, this->_Myfirst);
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
            if (std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Buy(_Right.size()))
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
}   // namespace ns_std_vector_operator_assign_uchar

// @f4 0x14261e5f0
namespace ns_std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Buy {
extern void* (*bnet_impl_Memory_s_allocator)(size_t bytes);

template<class Element>
struct GameAllocator : std::allocator<Element>
{
    template<class Other>
    struct rebind
    {
        typedef GameAllocator<Other> other;
    };

    Element* allocate(size_t count)
    {
        return static_cast<Element*>(bnet_impl_Memory_s_allocator(count * sizeof(Element)));
    }
};

struct ByteVector : std::vector<uint8_t, GameAllocator<uint8_t> >
{
    bool std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Buy(size_t capacity);
};

bool ByteVector::std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Buy(size_t capacity)
{
    return _Buy(capacity);
}
}   // namespace ns_std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Buy

// @f4 0x14261e710
namespace ns_std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate {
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
inline unsigned char* bnet::_impl::StdAllocator<unsigned char>::allocate(size_t count)
{
    return (unsigned char*)bnet_impl_Memory_s_allocator(count);
}
template <>
inline void bnet::_impl::StdAllocator<unsigned char>::deallocate(unsigned char* ptr, size_t)
{
    bnet_impl_detail_ToValue_ctor_helper_address(ptr);
}

typedef std::vector<unsigned char, bnet::_impl::StdAllocator<unsigned char> > BytesVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<unsigned char> > BytesAlloc;

unsigned char* std_Uninit_move_uchar(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                             unsigned char* val, std::_Nonscalar_ptr_iterator_tag tag);

inline unsigned char* _Uninit_move(unsigned char* first, unsigned char* last, unsigned char* dest, BytesAlloc& al,
                                   unsigned char* val, std::_Scalar_ptr_iterator_tag)
{
    return std_Uninit_move_uchar(first, last, dest, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct BytesVector : BytesVec
{
    void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(size_t count);
};

void BytesVector::std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(size_t count)
{
    _Alty _Alval(this->_Getal());
    pointer _Ptr = _Alval.allocate(count);
    try
    {
        _Uninit_move(this->_Myfirst, this->_Mylast, _Ptr, _Alval, std::_Val_type(this->_Myfirst), std::_Ptr_cat(this->_Myfirst, _Ptr));
    }
    catch (...)
    {
        _Alval.deallocate(_Ptr, count);
        throw;
    }
    size_type _Size = size();
    if (this->_Myfirst != 0)
    {
        _Destroy(this->_Myfirst, this->_Mylast);
        _Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
    }
    this->_Myend = _Ptr + count;
    this->_Mylast = _Ptr + _Size;
    this->_Myfirst = _Ptr;
}
}   // namespace ns_std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate

// @f4 0x14261e7a0
namespace ns_std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve {
// std::vector<uchar,bnet::_impl::StdAllocator<uchar>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct uchar_bnet_impl_StdAllocator_uchar_Vector {
    // uchar,bnet::_impl::StdAllocator<uchar>: 1 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // Grows by half, or at least to count.  src: modding community (Buffout 4 PDB)
    size_t _Grow_to(size_t count) const
    {
        size_t newCapacity = capacity();
        newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
        if (newCapacity < count)
            newCapacity = count;
        return newCapacity;
    }
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void uchar_bnet_impl_StdAllocator_uchar_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(_Grow_to(size() + count));
    }
}
}   // namespace ns_std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve

// @f4 0x14261e820
namespace ns_std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Tidy {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Tidy(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Tidy

// @f4 0x14261e860
// std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x14261eb30
namespace ns_std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_push_back {
extern "C" void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(void* self, uint32_t count);

struct Buffer {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_push_back(Buffer* self, uint8_t* pos)
{
    uint8_t* end = self->end;
    if (pos < end && self->begin <= pos) {
        uint64_t offset = (uint64_t)(pos - self->begin);
        if (end == self->capacity) {
            std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(self, 1);
        }
        uint8_t* write = self->end;
        if (write == nullptr) {
            goto tail;
        }
        *write = *(self->begin + offset);
        ++self->end;
        return;
    }
    if (end == self->capacity) {
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reserve(self, 1);
    }
    uint8_t* write = self->end;
    if (write == nullptr) {
        goto tail;
    }
    *write = *pos;
tail:
    ++self->end;
}
}   // namespace ns_std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_push_back

// @f4 0x14261ebc0
namespace ns_std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_reserve {
uint64_t std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate();

extern unsigned char str_vector_T_too_long[];

uint64_t std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_reserve(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!((value1 - value2) >= arg2)) {
        if (!(arg2 <= 0xffffffffffffffffULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(str_vector_T_too_long)));
        }
        return std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate();
    }
    return (value1 - value2);
}
}   // namespace ns_std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_reserve

// @f4 0x14261eea0
namespace ns_std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize {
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

typedef std::vector<unsigned char, bnet::_impl::StdAllocator<unsigned char> > ByteVec;

void std_Uninit_def_fill_n_uchar_Nonscalar_ptr_iterator_tag(unsigned char* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<unsigned char> >& al, unsigned char* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<unsigned char> > ByteAlloc;

inline void UninitDefFillN(unsigned char* first, size_t count, ByteAlloc& al, unsigned char* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n_uchar_Nonscalar_ptr_iterator_tag(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct ByteVector : ByteVec
{
    void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(size_t count);
    void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Tidy();
    void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(size_t _Newsize);
};

// src: reasoned from std::vector<unsigned char, bnet::_impl::StdAllocator<unsigned char>> resize
void ByteVector::std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(size_t _Newsize)
{
    if (_Newsize < size())
        erase(begin() + _Newsize, end());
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
            std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Reallocate(capacity);
        }
        try
        {
            UninitDefFillN(this->_Mylast, _Newsize - size(), _Alval, std::_Val_type(this->_Mylast), std::_Ptr_cat(this->_Mylast, this->_Mylast));
        }
        catch (...)
        {
            std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_Tidy();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace ns_std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize

// @f4 0x142621120
namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);
void std_vector_Tidy_MediaImageFile(void* self);
void std_vector_clear_MediaImageFile(void* self);

struct RawVec
{
	void* m_begin;
	void* m_end;
	void* m_cap;

	__forceinline void Tidy()
	{
		if (m_begin) {
			bnet_impl_detail_ToValue_ctor_helper_address(m_begin);
			m_begin = nullptr;
			m_end = nullptr;
			m_cap = nullptr;
		}
	}
};

struct Vec : RawVec
{
	__forceinline ~Vec() { Tidy(); }
};

struct Entry
{
	RawVec data;
	char body[0x178 - sizeof(RawVec)];
};

struct TableBase
{
	__forceinline ~TableBase() { std_vector_Tidy_MediaImageFile(this); }
};

struct Table : TableBase
{
	void* first;
	void* last;
	char pad10[0x8];
	uint64_t count;
	Entry entries[1];

	__forceinline ~Table()
	{
		if (first == last) {
			for (uint64_t i = 0; i < count; ++i)
				entries[i].data.Tidy();
		} else {
			std_vector_clear_MediaImageFile(this);
		}
		count = 0;
	}
};

struct Record
{
	Vec data;
	char head[0x68 - sizeof(RawVec)];
	Table table;
	char tail[0x4f0 - 0x68 - sizeof(Table)];
	__forceinline ~Record() {}
};

// src: PC_PDB_2019 0x142621120
void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(Record* first, Record* last)
{
	for (; first != last; ++first) {
		if (first)
			first->~Record();
	}
}
}   // namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage

// @f4 0x142621200
namespace ns_std_Destroy_range_bnet_MediaImageFile {
// One entry of the array walked by std_Destroy_range_bnet_MediaImageFile: a reference-counted block whose
// first three pointers are cleared once its payload has been released.  src: reasoned name
struct Entry
{
    void* m_pPayload;       // +0x00
    void* m_pUnknown08;     // +0x08
    void* m_pUnknown10;     // +0x10
    uint8_t m_unknown18[0x160];
};

// Releases the payload of one entry.  src: reasoned name
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

// Releases the payloads of an array of entries.  src: reasoned name
void std_Destroy_range_bnet_MediaImageFile(Entry* first, Entry* last)
{
    for (Entry* entry = first; entry != last; ++entry)
    {
        if (entry != NULL && entry->m_pPayload != NULL)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(entry->m_pPayload);
            entry->m_pPayload = NULL;
            entry->m_pUnknown08 = NULL;
            entry->m_pUnknown10 = NULL;
        }
    }
}
}   // namespace ns_std_Destroy_range_bnet_MediaImageFile

// @f4 0x142621260
struct BufferOwner
{
    char* begin;
    char* end;
    char* capacityEnd;

    void Release()
    {
        if (begin)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }

    static void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);
};

void std_Destroy_range_MediaImageFile_Nonscalar_ptr_iterator_tag(char* first, char* last)
{
    const size_t recordSize = 0x178;
    for (; first != last; first += recordSize)
    {
        BufferOwner* buffer = reinterpret_cast<BufferOwner*>(first);
        if (buffer)
            buffer->Release();
    }
}

// @f4 0x1426212d0
namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaLink {
struct Vec {
    void* first;
    void* last;
    void* end;
};

struct Elem {
    Vec a;
    uint8_t pad18[0x58];
    Vec b;
    uint8_t pad_tail[0x138];
};

extern "C" {
extern void (* const bnet_impl_detail_ToValue_ctor_helper_address)(void*);
}

static __forceinline void ClearVec(Vec* v) {
    if (v->first) {
        bnet_impl_detail_ToValue_ctor_helper_address(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem(Elem* e) {
    if (e) {
        ClearVec(&e->b);
        ClearVec(&e->a);
    }
}

// Destroys vector pairs across [0x70] stride 0x1c0.
// src: reasoned name
void DestroyRange(Elem* first, Elem* last) {
    for (; first != last; ++first) {
        DestroyElem(first);
    }
}
}   // namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaLink

// @f4 0x142621370
namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* allocation);

struct BufferStorage
{
    ~BufferStorage() throw() // Q14: The buffer release is nonthrowing.
    {
        if (begin)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* begin;
    void* end;
    void* capacity;
};

struct InlineItem;
struct InlineItemStorage;
struct ItemStorage;

void bnet_impl_FixedVector_ClearStaticBuffer_AssociatedMedia(InlineItemStorage* storage, InlineItem* first, InlineItem* last);
void std_vector_Destroy_AssociatedMedia(ItemStorage* storage, InlineItem* first, InlineItem* last);

struct ItemStorage
{
    ~ItemStorage()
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

    InlineItem* first;
    InlineItem* last;
    InlineItem* limit;
};

struct InlineItemStorage : ItemStorage
{
    ~InlineItemStorage()
    {
        InlineItem* begin = first;
        InlineItem* end = last;
        if (begin == end)
            bnet_impl_FixedVector_ClearStaticBuffer_AssociatedMedia(this, begin, end);
        else
        {
            std_vector_Destroy_AssociatedMedia(this, begin, end);
            last = first;
        }
        inlineCount = 0;
    }

    size_t inlineCount;
    uint64_t inlineStorage[0x4F8 / sizeof(uint64_t)];
};

struct OptionalBuffers
{
    BufferStorage firstBuffer;
    char pad18[0x18];
    BufferStorage secondBuffer;
    char pad48[0x20];
    BufferStorage thirdBuffer;
    char pad80[0x58];
};

template <class T>
struct OptionalStorage
{
    ~OptionalStorage()
    {
        if (engaged)
        {
            reinterpret_cast<T*>(storage)->~T();
            engaged = false;
        }
    }

    uint64_t storage[sizeof(T) / sizeof(uint64_t)];
    bool engaged;
};

struct RangeElement
{
    char pad00[0x20];
    BufferStorage buffer;
    char pad38[0xE0];
    InlineItemStorage items;
    OptionalStorage<OptionalBuffers> optionalBuffers;
};

void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(RangeElement* first, RangeElement* last)
{
    for (; first != last; ++first)
    {
        if (first)
            first->~RangeElement();
    }
}
}   // namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price

// @f4 0x1426214d0
namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_UgcContent {
typedef uint8_t SlotStorageBFE0[0xbfe0];
extern void bnet_UgcContent_dtor(SlotStorageBFE0*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStrideBFE0(SlotStorageBFE0* begin, SlotStorageBFE0* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_UgcContent_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_UgcContent

// @f4 0x142621510
namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_UgcContent_Nonscalar_ptr_iterator_tag {
typedef uint8_t SlotStorageBFE0[0xbfe0];
extern void bnet_UgcContent_dtor(SlotStorageBFE0*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStrideBFE0(SlotStorageBFE0* begin, SlotStorageBFE0* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_UgcContent_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_UgcContent_Nonscalar_ptr_iterator_tag

// @f4 0x142621550
namespace ns_std_Destroy_range_bnet_UgcReleaseNote {
typedef uint8_t SlotStorage330[0x330];
extern void bnet_UgcReleaseNote_dtor(SlotStorage330*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride330(SlotStorage330* begin, SlotStorage330* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_UgcReleaseNote_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_bnet_UgcReleaseNote

// @f4 0x142621590
namespace ns_std_Destroy_range_UgcReleaseNote_Nonscalar_ptr_iterator_tag {
typedef uint8_t SlotStorage330[0x330];
extern void bnet_UgcReleaseNote_dtor(SlotStorage330*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride330(SlotStorage330* begin, SlotStorage330* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_UgcReleaseNote_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_UgcReleaseNote_Nonscalar_ptr_iterator_tag

// @f4 0x1426215d0
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct std_Alloc_destroy_Fn_AssociatedMedia_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20[0x1a];
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
};

extern "C" void std_Alloc_destroy_Fn_AssociatedMedia(std_Alloc_destroy_Fn_AssociatedMedia_Struct* self, void* param_rdx, std_Alloc_destroy_Fn_AssociatedMedia_Struct* param_r8)
{
    if (param_r8 == nullptr)
        return;

    uint64_t ptr = param_r8->unkF0;
    if (ptr != 0)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(reinterpret_cast<void*>(ptr));
        param_r8->unkF0 = 0;
        param_r8->unkF8 = 0;
        param_r8->unk100 = 0;
    }

    uint64_t ptr2 = param_r8->unk08;
    if (ptr2 != 0)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(reinterpret_cast<void*>(ptr2));
        param_r8->unk08 = 0;
        param_r8->unk10 = 0;
        param_r8->unk18 = 0;
    }
}

// @f4 0x142621650
namespace ns_std_Alloc_destroy_Fn_MediaImageFile {
struct ArrayBuffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

void std_Alloc_destroy_Fn_MediaImageFile(void* object, void* context, ArrayBuffer* buffer)
{
    if (buffer != NULL)
    {
        if (buffer->data != NULL)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(buffer->data);
            buffer->data = NULL;
            buffer->unknown008 = 0;
            buffer->unknown010 = 0;
        }
    }
}
}   // namespace ns_std_Alloc_destroy_Fn_MediaImageFile

// @f4 0x142621680
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct std_Alloc_destroy_Fn_MediaLink_Struct
{
    uint64_t unk00;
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
};

extern "C" void std_Alloc_destroy_Fn_MediaLink(std_Alloc_destroy_Fn_MediaLink_Struct* self, void* param_rdx, std_Alloc_destroy_Fn_MediaLink_Struct* param_r8)
{
    if (param_r8 == nullptr)
        return;

    void* p70 = reinterpret_cast<void*>(param_r8->unk70);
    if (p70 != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(p70);
        param_r8->unk70 = 0;
        param_r8->unk78 = 0;
        param_r8->unk80 = 0;
    }

    void* p00 = reinterpret_cast<void*>(param_r8->unk00);
    if (p00 != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(p00);
        param_r8->unk00 = 0;
        param_r8->unk08 = 0;
        param_r8->unk10 = 0;
    }
}

// @f4 0x142621780
namespace ns_std_Wrap_alloc_destroy_AssociatedMedia {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    void* ptr18;
    uint8_t unk20[0xd0];
    void* ptrf0;
    void* ptrf8;
    void* ptr100;
};

extern "C" void std_Wrap_alloc_destroy_AssociatedMedia(Cls* self, Cls* obj)
{
    if (obj == nullptr) {
        return;
    }
    void* p = obj->ptrf0;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(p);
        obj->ptrf0 = nullptr;
        obj->ptrf8 = nullptr;
        obj->ptr100 = nullptr;
    }
    void* q = obj->ptr08;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(q);
        obj->ptr08 = nullptr;
        obj->ptr10 = nullptr;
        obj->ptr18 = nullptr;
    }
}
}   // namespace ns_std_Wrap_alloc_destroy_AssociatedMedia

// @f4 0x1426217f0
namespace ns_std_allocator_traits_destroy_AssociatedMedia {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    void* ptr18;
    uint8_t unk20[0xd0];
    void* ptrf0;
    void* ptrf8;
    void* ptr100;
};

extern "C" void std_allocator_traits_destroy_AssociatedMedia(Cls* self, Cls* obj)
{
    if (obj == nullptr) {
        return;
    }
    void* p = obj->ptrf0;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(p);
        obj->ptrf0 = nullptr;
        obj->ptrf8 = nullptr;
        obj->ptr100 = nullptr;
    }
    void* q = obj->ptr08;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(q);
        obj->ptr08 = nullptr;
        obj->ptr10 = nullptr;
        obj->ptr18 = nullptr;
    }
}
}   // namespace ns_std_allocator_traits_destroy_AssociatedMedia

// @f4 0x142621880
namespace ns_std_Wrap_alloc_destroy_MediaImageFile {
typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

struct ArrayBuffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
};

void std_Wrap_alloc_destroy_MediaImageFile(void* userData, ArrayBuffer* buffer)
{
    if (buffer != NULL)
    {
        if (buffer->data != NULL)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(buffer->data);
            buffer->data = NULL;
            buffer->unknown008 = 0;
            buffer->unknown010 = 0;
        }
    }
}
}   // namespace ns_std_Wrap_alloc_destroy_MediaImageFile

// @f4 0x1426218b0
namespace ns_std_allocator_traits_destroy_MediaImageFile {
extern void* bnet_impl_detail_ToValue_ctor_helper_address;

void std_allocator_traits_destroy_MediaImageFile(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper_address);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace ns_std_allocator_traits_destroy_MediaImageFile

// @f4 0x1426218e0
namespace ns_std_Wrap_alloc_destroy_MediaLink {
// The heap release routine reached through this global slot.
extern unsigned __int64 bnet_impl_detail_ToValue_ctor_helper_address;

// A heap block owned by the object: the allocation plus its bookkeeping.
struct OwnedBlock
{
    void* data;
    unsigned __int64 count;
    unsigned __int64 capacity;
};

struct OwnerObject
{
    OwnedBlock primary;                // 0x000
    char pad_18[0x58];                 // 0x018
    OwnedBlock secondary;              // 0x070
};

// Clears both owned blocks; a null object is ignored.
void std_Wrap_alloc_destroy_MediaLink(void* a1, OwnerObject* self)
{
    if (self != nullptr)
    {
        if (self->secondary.data != nullptr)
        {
            ((void (*)(void*))bnet_impl_detail_ToValue_ctor_helper_address)(self->secondary.data);
            self->secondary.data = nullptr;
            self->secondary.count = 0;
            self->secondary.capacity = 0;
        }
        if (self->primary.data != nullptr)
        {
            ((void (*)(void*))bnet_impl_detail_ToValue_ctor_helper_address)(self->primary.data);
            self->primary.data = nullptr;
            self->primary.count = 0;
            self->primary.capacity = 0;
        }
    }
}
}   // namespace ns_std_Wrap_alloc_destroy_MediaLink

// @f4 0x142621940
namespace ns_std_allocator_traits_destroy_MediaLink {
extern "C" void (__fastcall *bnet_impl_detail_ToValue_ctor_helper_address)(void* ptr);

struct Vec {
    void* ptr;
    void* end;
    void* cap;
};

struct Pair {
    Vec a;
    uint8_t pad18[0x58];
    Vec b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair(void* unused, Pair* p) {
    if (p) {
        if (p->b.ptr) {
            bnet_impl_detail_ToValue_ctor_helper_address(p->b.ptr);
            p->b.ptr = 0;
            p->b.end = 0;
            p->b.cap = 0;
        }
        if (p->a.ptr) {
            bnet_impl_detail_ToValue_ctor_helper_address(p->a.ptr);
            p->a.ptr = 0;
            p->a.end = 0;
            p->a.cap = 0;
        }
    }
}
}   // namespace ns_std_allocator_traits_destroy_MediaLink

// @f4 0x1426224d0
namespace ns_std_vector_dtor_AssociatedMedia {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* apMemory);
void std_vector_Destroy_AssociatedMedia(void* apThis, void* apFirst, void* apLast);

void std_vector_dtor_AssociatedMedia(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy_AssociatedMedia(apThis, apThis[0], apThis[1]);
		bnet_impl_detail_ToValue_ctor_helper_address(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace ns_std_vector_dtor_AssociatedMedia

// @f4 0x142622510
namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_dtor {
// Storage whose first pointer is released here.  The three pointers are
// cleared once the block has been handed back.
struct Block
{
    void* data;
    void* end;
    void* capacity;
};

// One-byte value handed to the release helper by address and by value.
struct FlagByte
{
    uint8_t value;
    FlagByte() {}
};

extern void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(void* data, void* end, uint8_t* flag, uint8_t value);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* data);

void std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_dtor(Block* block)
{
    if (block->data)
    {
        FlagByte flag;
        std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(block->data, block->end, &flag.value, flag.value);
        bnet_impl_detail_ToValue_ctor_helper_address(block->data);
        block->data = 0;
        block->end = 0;
        block->capacity = 0;
    }
}
}   // namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_dtor

// @f4 0x142622560
void std_vector_Tidy_MediaImageFile();

void std_vector_dtor_MediaImageFile(void)
{
    std_vector_Tidy_MediaImageFile();
    return;
}

// @f4 0x142622570
namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* apMemory);
void std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(void* apThis, void* apFirst, void* apLast);

void std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_dtor(void** apThis)
{
	if (apThis[0])
	{
		std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(apThis, apThis[0], apThis[1]);
		bnet_impl_detail_ToValue_ctor_helper_address(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_dtor

// @f4 0x1426225b0
namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* block); // frees vector storage

// The vector's (empty) allocator and the pointer-category tag.
struct Allocator
{
};

struct Tag
{
};

void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(void* first, void* last, Allocator& allocator, Tag tag); // destroy range

// A std::vector-shaped buffer.
struct Vector
{
    void std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_dtor(); // tidy

    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
};

void Vector::std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_dtor()
{
    if (first)
    {
        Allocator allocator;
        Tag tag;
        std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(first, last, allocator, tag);
        bnet_impl_detail_ToValue_ctor_helper_address(first);
        first = NULL;
        last = NULL;
        end = NULL;
    }
}
}   // namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_dtor

// @f4 0x142622600
namespace ns_std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_dtor {
// src: reasoned name -- destroys the elements of a large-object array holder,
// releases its storage through the registered allocator callback, then clears it.
void bnet_UgcContent_dtor(void* object);

typedef void (*CleanupFn)(void*);
extern CleanupFn bnet_impl_detail_ToValue_ctor_helper_address;

struct Element {
    char bytes[0xbfe0];
};

class ObjectArrayHolder {
public:
    void* object;
    void* field08;
    void* field10;

    void release();
};

void ObjectArrayHolder::release()
{
    if (this->object) {
        Element* p = static_cast<Element*>(this->object);
        Element* end = static_cast<Element*>(this->field08);
        for (; p != end; ++p) {
            if (p) bnet_UgcContent_dtor(p);
        }
        bnet_impl_detail_ToValue_ctor_helper_address(this->object);
        this->object = nullptr;
        this->field08 = nullptr;
        this->field10 = nullptr;
    }
}
}   // namespace ns_std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_dtor

// @f4 0x142622670
namespace ns_std_vector_dtor_UgcReleaseNote {
struct Record;

struct RecordStorage
{
    unsigned char* begin;
    unsigned char* end;
    unsigned char* capacityEnd;
};

void bnet_UgcReleaseNote_dtor(Record* record);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* buffer);

void std_vector_dtor_UgcReleaseNote(RecordStorage* storage)
{
    if (storage->begin)
    {
        const size_t recordSize = 0x330;
        unsigned char* end = storage->end;
        for (unsigned char* current = storage->begin; current != end; current += recordSize)
        {
            if (current)
                bnet_UgcReleaseNote_dtor(reinterpret_cast<Record*>(current));
        }

        bnet_impl_detail_ToValue_ctor_helper_address(storage->begin);
        storage->begin = 0;
        storage->end = 0;
        storage->capacityEnd = 0;
    }
}
}   // namespace ns_std_vector_dtor_UgcReleaseNote

// @f4 0x142623e20
namespace ns_std_vector_Destroy_MediaImageFile {
extern "C" void (__fastcall* bnet_impl_detail_ToValue_ctor_helper)(void* p);

struct Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x160];
};

// src: reasoned name
void __fastcall DestroyRange(Item* unused, Item* first, Item* last) {
    for (Item* it = first; it != last; ++it) {
        if (it && it->a) {
            bnet_impl_detail_ToValue_ctor_helper(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace ns_std_vector_Destroy_MediaImageFile

// @f4 0x142623e80
namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy {
struct Vec {
    void* first;
    void* last;
    void* end;
};

struct Elem {
    Vec a;
    uint8_t pad18[0x58];
    Vec b;
    uint8_t pad_tail[0x138];
};

extern "C" {
extern void (* const bnet_impl_detail_ToValue_ctor_helper)(void*);
}

static __forceinline void ClearVec(Vec* v) {
    if (v->first) {
        bnet_impl_detail_ToValue_ctor_helper(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem(Elem* e) {
    if (e) {
        ClearVec(&e->b);
        ClearVec(&e->a);
    }
}

// Destroys vector pairs across [0x70] stride 0x1c0.
// src: reasoned name
void DestroyRange(void* unused, Elem* first, Elem* last) {
    for (; first != last; ++first) {
        DestroyElem(first);
    }
}
}   // namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy

// @f4 0x142623f30
namespace ns_std_vector_Destroy_UgcContent {
extern "C" void bnet_UgcContent_dtor(void* self);

extern "C" void std_vector_Destroy_UgcContent(void* unused, uint8_t* begin, uint8_t* end)
{
    if (begin == end) {
        return;
    }
    uint8_t* p = begin;
    do {
        if (p != nullptr) {
            bnet_UgcContent_dtor(p);
        }
        p += 0xBFE0;
    } while (p != end);
}
}   // namespace ns_std_vector_Destroy_UgcContent

// @f4 0x142623f70
namespace ns_std_vector_Destroy_UgcReleaseNote {
extern "C" void bnet_UgcReleaseNote_dtor(void* self);

extern "C" void std_vector_Destroy_UgcReleaseNote(void* self, void* begin, void* end)
{
    if (begin == end) {
        return;
    }
    void* p = begin;
    do {
        if (p != nullptr) {
            bnet_UgcReleaseNote_dtor(p);
        }
        p = reinterpret_cast<uint8_t*>(p) + 0x330;
    } while (p != end);
}
}   // namespace ns_std_vector_Destroy_UgcReleaseNote

// @f4 0x142624020
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);
void std_vector_Destroy_AssociatedMedia(void* apThis, void* apFirst, void* apLast);

void std_vector_Tidy_AssociatedMedia(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy_AssociatedMedia(apThis, apThis[0], apThis[1]);
		bnet_impl_detail_ToValue_ctor_helper(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}

// @f4 0x142624060
namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_Tidy {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block); // frees vector storage

// The vector's (empty) allocator and the pointer-category tag.
struct Allocator
{
};

struct Tag
{
};

void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(void* first, void* last, Allocator& allocator, Tag tag); // destroy range

// A std::vector-shaped buffer.
struct Vector
{
    void std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_Tidy(); // tidy

    void* first; // 0x00
    void* last;  // 0x08
    void* end;   // 0x10
};

void Vector::std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_Tidy()
{
    if (first)
    {
        Allocator allocator;
        Tag tag;
        std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(first, last, allocator, tag);
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = NULL;
        last = NULL;
        end = NULL;
    }
}
}   // namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_Tidy

// @f4 0x1426240b0
namespace ns_std_vector_Tidy_MediaImageFile {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Cls {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void std_vector_Tidy_MediaImageFile(Cls* self)
{
    uint8_t* rbx = self->begin;
    if (rbx != nullptr) {
        uint8_t* rsi = self->end;
        if (rbx != rsi) {
            do {
                if (rbx != nullptr) {
                    void* rcx = *reinterpret_cast<void**>(rbx);
                    if (rcx != nullptr) {
                        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(rcx);
                        *reinterpret_cast<void**>(rbx) = nullptr;
                        *reinterpret_cast<void**>(rbx + 8) = nullptr;
                        *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
                    }
                }
                rbx += 0x178;
            } while (rbx != rsi);
        }
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_MediaImageFile

// @f4 0x142624140
namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Tidy {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);
void std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(void* apThis, void* apFirst, void* apLast);

void std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Tidy(void** apThis)
{
	if (apThis[0])
	{
		std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(apThis, apThis[0], apThis[1]);
		bnet_impl_detail_ToValue_ctor_helper(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Tidy

// @f4 0x142624180
namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Tidy {
// Memory release hook used by this allocator.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

struct Element;

// Stateless allocator that frees through the release hook.
struct Allocator {
    void deallocate(void* memory) { bnet_impl_detail_ToValue_ctor_helper(memory); }
};

// Iterator category tag passed to the range destroy.
struct NonscalarTag {
};


// Destroys every element of [first, last).
void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(Element* first, Element* last, Allocator& allocator, NonscalarTag tag);

// Vector of elements: first, last and end of storage.
struct LocalVector {
    Element* first;
    Element* last;
    Element* end;

    void std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Tidy();
};

// Destroys the elements, frees the block and empties the vector.
void LocalVector::std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Tidy()
{
    if (first) {
        Allocator allocator;
        NonscalarTag tag;
        std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(first, last, allocator, tag);
        allocator.deallocate(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Tidy

// @f4 0x1426241d0
namespace ns_std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_Tidy {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Elem {
    uint64_t raw[0xbfe0 / 8];
};

struct Vec {
    Elem* first;
    Elem* last;
    Elem* end;

    void std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_Tidy();
};

void bnet_UgcContent_dtor(Elem* p);

// src: reasoned name (destroy and free element range)
void Vec::std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_Tidy() {
    Elem* p = first;
    if (p) {
        for (Elem* q = last; p != q; ++p) {
            if (p) {
                bnet_UgcContent_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_Tidy

// @f4 0x142624240
namespace ns_std_vector_Tidy_UgcReleaseNote {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Elem {
    uint64_t raw[0x330 / 8];
};

struct Vec {
    Elem* first;
    Elem* last;
    Elem* end;

    void std_vector_Tidy_UgcReleaseNote();
};

void bnet_UgcReleaseNote_dtor(Elem* p);

// src: reasoned name (destroy and free element range)
void Vec::std_vector_Tidy_UgcReleaseNote() {
    Elem* p = first;
    if (p) {
        for (Elem* q = last; p != q; ++p) {
            if (p) {
                bnet_UgcReleaseNote_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_Tidy_UgcReleaseNote

// @f4 0x142624530
namespace ns_std_vector_clear_AssociatedMedia {
extern "C" {
    void std_vector_Destroy_AssociatedMedia(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void std_vector_clear_AssociatedMedia(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;

    std_vector_Destroy_AssociatedMedia(self, arg_rdx, arg_r8);

    self->unk_field_0 = self->unk_field_0;

    self->unk_field_1 = self->unk_field_0;
}
}   // namespace ns_std_vector_clear_AssociatedMedia

// @f4 0x142624560
namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_clear {
struct ListItem;

// The allocator tag of a std::vector (empty).
struct ItemAllocator {
};

void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(ListItem* first, ListItem* last, ItemAllocator& allocator, ItemAllocator tag);

// The begin/end pair of a std::vector.
struct ItemVector {
    void std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_clear();

    ListItem* first;
    ListItem* last;
};

// Destroys every item and empties the vector.
void ItemVector::std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_clear() {
    ItemAllocator allocator;
    std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_MediaImage(first, last, allocator, allocator);
    last = first;
}
}   // namespace ns_std_vector_bnet_MediaImage_bnet_impl_StdAllocator_bnet_MediaImage_clear

// @f4 0x142624590
namespace ns_std_vector_clear_MediaImageFile {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

struct Record_std_vector_clear_MediaImageFile {
    void* data00;
    void* field08;
    void* field10;
    void* field018;
    void* field020;
    void* field028;
    void* field030;
    void* field038;
    void* field040;
    void* field048;
    void* field050;
    void* field058;
    void* field060;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0a0;
    void* field0a8;
    void* field0b0;
    void* field0b8;
    void* field0c0;
    void* field0c8;
    void* field0d0;
    void* field0d8;
    void* field0e0;
    void* field0e8;
    void* field0f0;
    void* field0f8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    void* field138;
    void* field140;
    void* field148;
    void* field150;
    void* field158;
    void* field160;
    void* field168;
    void* field170;
};

struct Records_std_vector_clear_MediaImageFile {
    Record_std_vector_clear_MediaImageFile* first;
    Record_std_vector_clear_MediaImageFile* last;
    void std_vector_clear_MediaImageFile();
};

void Records_std_vector_clear_MediaImageFile::std_vector_clear_MediaImageFile()
{
    Record_std_vector_clear_MediaImageFile* end = last;
    Record_std_vector_clear_MediaImageFile* it = first;
    if (it != end) {
        do {
            if (it && it->data00) {
                bnet_impl_detail_ToValue_ctor_helper(it->data00);
                it->data00 = 0;
                it->field08 = 0;
                it->field10 = 0;
            }
            ++it;
        } while (it != end);
        last = first;
    } else {
        last = it;
    }
}
}   // namespace ns_std_vector_clear_MediaImageFile

// @f4 0x142624610
namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_clear {
extern "C" {
    void std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_clear(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;

    std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_Destroy(self, arg_rdx, arg_r8);

    self->unk_field_0 = self->unk_field_0;

    self->unk_field_1 = self->unk_field_0;
}
}   // namespace ns_std_vector_bnet_MediaLink_bnet_impl_StdAllocator_bnet_MediaLink_clear

// @f4 0x142624640
namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_clear {
// The object whose two words are compared.  src: reasoned name
struct LinkOwner {
    void* field0;  // 0x00
    void* field8;  // 0x08
};

// Walks the link chain and reports whether the target was reached.
// src: traced callee
extern "C" void std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(void* from, void* to, bool* reached, bool flag);

#pragma warning(push)
#pragma warning(disable: 4700)

// Re-points the second word at the first after the walk.
// src: reasoned name
void LinkOwner_Relink(LinkOwner* self)
{
    bool reached;
    std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_VCCS_Price(self->field0, self->field8, &reached, reached);
    self->field8 = self->field0;
}

#pragma warning(pop)
}   // namespace ns_std_vector_bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_clear

// @f4 0x142624670
namespace ns_std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_clear {
extern "C" void bnet_UgcContent_dtor(void* self);

struct Container {
    uint8_t* begin;
    uint8_t* end;
};

extern "C" void std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_clear(Container* self)
{
    uint8_t* end = self->end;
    uint8_t* begin = self->begin;
    if (begin != end) {
        do {
            if (begin != nullptr) {
                bnet_UgcContent_dtor(begin);
            }
            begin += 0xbfe0;
        } while (begin != end);
        self->end = self->begin;
    } else {
        self->end = begin;
    }
}
}   // namespace ns_std_vector_bnet_UgcContent_bnet_impl_StdAllocator_bnet_UgcContent_clear

// @f4 0x1426246e0
namespace ns_std_vector_clear_UgcReleaseNote {
extern "C" void bnet_UgcReleaseNote_dtor(void* self);

struct Cls {
    uint8_t* begin;
    uint8_t* end;
};

extern "C" void std_vector_clear_UgcReleaseNote(Cls* self)
{
    uint8_t* end = self->end;
    uint8_t* it = self->begin;
    if (it != end) {
        do {
            if (it != nullptr) {
                bnet_UgcReleaseNote_dtor(it);
            }
            it += 0x330;
        } while (it != end);
        self->end = self->begin;
    } else {
        self->end = it;
    }
}
}   // namespace ns_std_vector_clear_UgcReleaseNote

// @f4 0x1426252a0
namespace ns_std_Destroy_range_bnet_Count {
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct Element {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x50];
};

extern "C" void std_Destroy_range_bnet(Element* begin, Element* end)
{
    if (begin == end) {
        return;
    }
    do {
        if (begin != nullptr) {
            void* p = begin->ptr;
            if (p != nullptr) {
                bnet_impl_detail_ToValue_ctor_helper_address(p);
                begin->ptr = nullptr;
                begin->unk08 = 0;
                begin->unk10 = 0;
            }
        }
        begin = reinterpret_cast<Element*>(reinterpret_cast<uint8_t*>(begin) + 0x68);
    } while (begin != end);
}
}   // namespace ns_std_Destroy_range_bnet_Count

// @f4 0x142625300
namespace ns_std_Destroy_range_bnet_Count_FixedString_64_1_char_Nonscalar_ptr_iterator_tag {
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct Element {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x50];
};

extern "C" void std_Destroy_range_bnet_Count_FixedString_64_1_char_Nonscalar_ptr_iterator_tag(Element* begin, Element* end)
{
    if (begin == end) {
        return;
    }
    do {
        if (begin != nullptr) {
            void* p = begin->ptr;
            if (p != nullptr) {
                bnet_impl_detail_ToValue_ctor_helper_address(p);
                begin->ptr = nullptr;
                begin->unk08 = 0;
                begin->unk10 = 0;
            }
        }
        begin = reinterpret_cast<Element*>(reinterpret_cast<uint8_t*>(begin) + 0x68);
    } while (begin != end);
}
}   // namespace ns_std_Destroy_range_bnet_Count_FixedString_64_1_char_Nonscalar_ptr_iterator_tag

// @f4 0x1426253a0
namespace ns_std_Alloc_destroy_Fn_Count {
struct ArrayBuffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

void std_Alloc_destroy_Fn_Count(void* object, void* context, ArrayBuffer* buffer)
{
    if (buffer != NULL)
    {
        if (buffer->data != NULL)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(buffer->data);
            buffer->data = NULL;
            buffer->unknown008 = 0;
            buffer->unknown010 = 0;
        }
    }
}
}   // namespace ns_std_Alloc_destroy_Fn_Count

// @f4 0x1426253d0
namespace ns_std_Alloc_construct_Fn_Count {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, int A, int B, class Al>
class FixedString
{
public:
    FixedString(FixedString&& other);
    char buf[0x60];
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > FS;

struct W : public FS
{
    int len;
    W(W&& o) : FS(static_cast<FS&&>(o)), len(o.len) {}
};

void std_Alloc_construct_Fn_Count(void* a, void* b, W* dest, W* src)
{
    new (dest) W(static_cast<W&&>(*src));
}
}   // namespace ns_std_Alloc_construct_Fn_Count

// @f4 0x142625440
namespace ns_std_vector_Umove_ElementNode {
struct Allocator {};
struct NonscalarTag {};
void** std_Uninit_move_ElementNode(void** first, void** last, void** dest, Allocator& al, void** valueType, NonscalarTag tag);
struct Vector
{
    void** std_vector_Umove_ElementNode(void** first, void** last, void** dest);
};
// STL-style _Uninitialized_copy wrapper: stateless allocator, _Val_type null pointer and an empty iterator tag.
void** Vector::std_vector_Umove_ElementNode(void** first, void** last, void** dest)
{
    Allocator al;
    return std_Uninit_move_ElementNode(first, last, dest, al, (void**)0, NonscalarTag());
}
}   // namespace ns_std_vector_Umove_ElementNode

// @f4 0x142625470
namespace ns_std_vector_Umove_Count {
struct Tag
{
};
void std_Uninit_move_Count(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_Count(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_Count(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_Count

// @f4 0x1426254b0
namespace ns_std_Uninit_move_ElementNode_Nonscalar_ptr_iterator_tag {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_move_ElementNode(const uint64_t* begin, const uint64_t* end, uint64_t* output)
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
}   // namespace ns_std_Uninit_move_ElementNode_Nonscalar_ptr_iterator_tag

// @f4 0x1426254f0
namespace ns_std_Uninit_move_ElementNode_Scalar_ptr_iterator_tag {
void* std_Uninit_move_ElementNode(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_ElementNode(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_Uninit_move_ElementNode_Scalar_ptr_iterator_tag

// @f4 0x142625510
namespace ns_std_Uninit_move_Count {
// src: PC_PDB_2019 0x14258dec0
namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

namespace _detail {
template <class C, int N, bool A, bool B, class Al>
class FixedString {
public:
    __int64 data[12];
    FixedString(FixedString&& other);
    ~FixedString();
};
}

// src: PDB 1.10.155
template <int N, bool A, bool B, class Al>
class FixedString : public _detail::FixedString<char, N, A, B, Al> {
    typedef _detail::FixedString<char, N, A, B, Al> Base;
public:
    FixedString(FixedString&& other) : Base(static_cast<Base&&>(other)) {}
};
}

// src: PDB 1.10.155
template <class T>
class Count {
public:
    T value;
    int count;

    Count(Count&& other) : value(static_cast<T&&>(other.value)), count(other.count) {}
};
}

typedef bnet::_impl::FixedString<64, true, true, bnet::_impl::StdAllocator<char> > Str;
typedef bnet::Count<Str> Entry;

// src: PDB 1.10.155
namespace std {
template <class Alloc> struct _Wrap_alloc;
struct _Nonscalar_ptr_iterator_tag {};
}

typedef bnet::_impl::StdAllocator<Entry> Alloc;
typedef std::_Wrap_alloc<Alloc> EntryAllocator;

// src: reasoned from destruction of the constructed prefix
extern "C" void std_Wrap_alloc_destroy_Count(EntryAllocator* allocator, Entry* entry);

inline void construct(Entry* where, Entry&& entry)
{
    ::new (where) Entry(static_cast<Entry&&>(entry));
}

// src: PDB 1.10.155
// The name std::_Uninit_move is shared by another copy of this specialization.
Entry* std_Uninit_move_Count(Entry* first, Entry* last, Entry* dest, EntryAllocator& al,
                     Entry*, std::_Nonscalar_ptr_iterator_tag)
{
    Entry* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, static_cast<Entry&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            std_Wrap_alloc_destroy_Count(&al, next);
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_Count

// @f4 0x142625580
namespace ns_std_Uninitialized_move_ElementNode {
struct Entry;
struct EntryAllocator;
struct ElementwiseCopy {};

Entry** std_Uninit_move_ElementNode(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator, Entry** iteratorTag, ElementwiseCopy category);

Entry** std_Uninitialized_move_ElementNode(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator)
{
    return std_Uninit_move_ElementNode(first, last, destination, allocator, 0, ElementwiseCopy());
}
}   // namespace ns_std_Uninitialized_move_ElementNode

// @f4 0x1426255a0
namespace ns_std_Uninitialized_move_Count {
// std_Uninitialized_move_Count: passes its four arguments on to std_Uninit_move_Count with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_Count(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_Count(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_Count(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_Count

// @f4 0x142625620
namespace ns_std_Wrap_alloc_construct_Count {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, int A, int B, class Al>
class FixedString
{
public:
    FixedString(FixedString&& other);
    char buf[0x60];
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > FS;

struct W : public FS
{
    int len;
    W(W&& o) : FS(static_cast<FS&&>(o)), len(o.len) {}
};

void std_Wrap_alloc_construct_Count(void* a, W* dest, W* src)
{
    new (dest) W(static_cast<W&&>(*src));
}
}   // namespace ns_std_Wrap_alloc_construct_Count

// @f4 0x142625670
namespace ns_std_allocator_traits_construct_Count {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { char pad; };
namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString {
public:
    FixedString(FixedString&& other);
    char data[0x60];
};
} } }

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > Str64;

struct Entry {
    Str64 name;
    int value;
    Entry(Entry& o) : name((Str64&&)o.name), value(o.value) {}
};

void std_allocator_traits_construct_Count(void* self, Entry* dst, Entry& src)
{
    new (dst) Entry(src);
}
}   // namespace ns_std_allocator_traits_construct_Count

// @f4 0x1426256e0
namespace ns_std_Wrap_alloc_destroy_Count {
extern void* bnet_impl_detail_ToValue_ctor_helper_address;

void std_Wrap_alloc_destroy_Count(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper_address);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace ns_std_Wrap_alloc_destroy_Count

// @f4 0x142625710
namespace ns_std_allocator_traits_destroy_Count {
extern void* bnet_impl_detail_ToValue_ctor_helper_address;

void std_allocator_traits_destroy_Count(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper_address);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace ns_std_allocator_traits_destroy_Count

// @f4 0x142625d00
namespace ns_std_vector_bnet_ElementNode_bnet_impl_StdAllocator_bnet_ElementNode_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_bnet_ElementNode_bnet_impl_StdAllocator_bnet_ElementNode_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_bnet_ElementNode_bnet_impl_StdAllocator_bnet_ElementNode_dtor

// @f4 0x142625d30
void std_vector_Tidy_Count();

void std_vector_dtor_Count(void)
{
    std_vector_Tidy_Count();
    return;
}

// @f4 0x1426269d0
// Does nothing (an empty override or callback).
void std_vector_Destroy_ElementNode()
{
}

// @f4 0x1426269e0
namespace ns_std_vector_Destroy_Count {
extern "C" void (__fastcall* bnet_impl_detail_ToValue_ctor_helper_address)(void* p);

struct Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x50];
};

// src: reasoned name
void __fastcall DestroyRange(Item* unused, Item* first, Item* last) {
    for (Item* it = first; it != last; ++it) {
        if (it && it->a) {
            bnet_impl_detail_ToValue_ctor_helper_address(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace ns_std_vector_Destroy_Count

// @f4 0x142626aa0
namespace ns_std_vector_Grow_to_Count {
size_t std_vector_Grow_to_Count(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 104);
    const size_t maxSize = 0x276276276276276ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace ns_std_vector_Grow_to_Count

// @f4 0x142626b00
namespace ns_std_vector_Inside_ElementNode {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_ElementNode(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_ElementNode

// @f4 0x142626b20
namespace ns_std_vector_Inside_Count {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_Count(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_Count

// @f4 0x142626b40
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_ElementNode()
{
}

// @f4 0x142626b50
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_Count()
{
}

// @f4 0x142626b60
namespace ns_std_vector_Reallocate_ElementNode {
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
void** std_Uninit_move_ElementNode(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void std_vector_Reallocate_ElementNode(size_t newCapacity);
};

void PointerVector::std_vector_Reallocate_ElementNode(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        std_Uninit_move_ElementNode(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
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
}   // namespace ns_std_vector_Reallocate_ElementNode

// @f4 0x142626bf0
namespace ns_std_vector_Reallocate_Count {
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
struct StringAllocator {};
struct MoveTag {};
Element* std_Uninit_move_Count(Element* first, Element* last,
    Element* destination, StringAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    StringAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_Count(begin,end,out,alloc,nullptr,tag);
}
struct Vector {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_Count(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector::std_vector_Reallocate_Count(size_t count) {
    Element* replacement = static_cast<Element*>(bnet_impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first,last,replacement);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper_address(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        bnet_impl_detail_ToValue_ctor_helper_address(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace ns_std_vector_Reallocate_Count

// @f4 0x142626cf0
namespace ns_std_vector_Reserve_ElementNode {
namespace std {
__declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*);
}

struct std_vector_Reserve_ElementNode_Vector {
    void** first;
    void** last;
    void** end;

    size_t size() const { return last - first; }
    size_t capacity() const { return end - first; }
    size_t max_size() const { return 0x1fffffffffffffff; }
    size_t unused() const { return end - last; }
    size_t grow_to(size_t count) const
    {
        size_t cap = capacity();
        cap = max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < count) {
            cap = count;
        }
        return cap;
    }
};

void std_vector_Reallocate_ElementNode(std_vector_Reserve_ElementNode_Vector* vector, size_t capacity);

// vector::_Reserve: ensures room for count more elements, growing by half at least.
void std_vector_Reserve_ElementNode(std_vector_Reserve_ElementNode_Vector* vector, size_t count)
{
    if (vector->unused() < count) {
        if (vector->max_size() - vector->size() < count) {
            std::_Xlength_error("vector<T> too long");
        } else {
            std_vector_Reallocate_ElementNode(vector, vector->grow_to(vector->size() + count));
        }
    }
}
}   // namespace ns_std_vector_Reserve_ElementNode

// @f4 0x142626d80
namespace ns_std_vector_Reserve_Count {
// std::vector<bnet::Count<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>,bnet::_impl::StdAllocator<bnet::Count<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector {
    // bnet::Count<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>,bnet::_impl::StdAllocator<bnet::Count<bnet::_impl::FixedString<64,1,1,bnet::_impl::StdAllocator<char>>>>: 104 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[104];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_Count(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_Count(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_Count(std_vector_Grow_to_Count(size() + count));
    }
}
}   // namespace ns_std_vector_Reserve_Count

// @f4 0x142626e20
namespace ns_std_vector_bnet_ElementNode_bnet_impl_StdAllocator_bnet_ElementNode_Tidy {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_bnet_ElementNode_bnet_impl_StdAllocator_bnet_ElementNode_Tidy(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_bnet_ElementNode_bnet_impl_StdAllocator_bnet_ElementNode_Tidy

// @f4 0x142626e50
namespace ns_std_vector_Tidy_Count {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;

struct Element {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x50];
};

struct Container {
    Element* begin;
    Element* end;
    Element* capacity;
};

extern "C" void std_vector_Tidy_Count(Container* self)
{
    Element* begin = self->begin;
    if (begin != nullptr) {
        Element* end = self->end;
        while (begin != end) {
            if (begin != nullptr) {
                void* p = begin->ptr;
                if (p != nullptr) {
                    typedef void (*FreeFunc)(void*);
                    FreeFunc freeFunc = reinterpret_cast<FreeFunc>(bnet_impl_detail_ToValue_ctor_helper_address);
                    freeFunc(p);
                    begin->ptr = nullptr;
                    begin->unk08 = 0;
                    begin->unk10 = 0;
                }
            }
            begin = reinterpret_cast<Element*>(reinterpret_cast<uint8_t*>(begin) + 0x68);
        }
        typedef void (*FreeFunc)(void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(bnet_impl_detail_ToValue_ctor_helper_address);
        freeFunc(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_Count

// @f4 0x142626f10
// std_vector_bnet_ElementNode_bnet_impl_StdAllocator_bnet_ElementNode_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_bnet_ElementNode_bnet_impl_StdAllocator_bnet_ElementNode_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142626f30
// std_vector_Xlen_Count: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_Count()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142627130
namespace ns_std_vector_clear_Count {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct Elem {
    void* a;
    void* b;
    void* c;
    char pad[0x68 - 0x18];
};

struct Vec {
    Elem* first;
    Elem* last;

    void std_vector_clear_Count();
};

void Vec::std_vector_clear_Count()
{
    Elem* end = last;
    Elem* it = first;
    if (it != end) {
        for (; it != end; ++it) {
            if (it && it->a) {
                bnet_impl_detail_ToValue_ctor_helper_address(it->a);
                it->a = 0;
                it->b = 0;
                it->c = 0;
            }
        }
        last = first;
        return;
    }
    last = it;
}
}   // namespace ns_std_vector_clear_Count

// @f4 0x1426274d0
namespace ns_std_vector_push_back_ElementNode {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_Reserve_ElementNode(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_push_back_ElementNode(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_Reserve_ElementNode(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_Reserve_ElementNode(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace ns_std_vector_push_back_ElementNode

// @f4 0x142627560
namespace ns_std_vector_push_back_Count {
// src: reasoned from disassembly and VS2012 std::vector::push_back(value_type&&)

namespace bnet {
namespace _impl {
template <class T>
class StdAllocator : public std::allocator<T> {
public:
    StdAllocator() throw() {}
};

namespace _detail {
template <class Char, int N1, int N2, int N3, class Alloc>
class FixedString {
public:
    void* ptr;
    char pad[0x58];
    FixedString(FixedString&&);
    ~FixedString();
};
}

template <int N1, int N2, int N3, class Alloc>
class FixedString : public _detail::FixedString<char, N1, N2, N3, Alloc> {
public:
    FixedString(FixedString&& o) : _detail::FixedString<char, N1, N2, N3, Alloc>((_detail::FixedString<char, N1, N2, N3, Alloc>&&)o) {}
};
}

template <class T>
struct Count {
    T value;
    unsigned int count;
    Count(Count&& o) : value((T&&)o.value), count(o.count) {}
};
}

typedef bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > FixedString64;
typedef bnet::Count<FixedString64> Elem;
typedef bnet::_impl::StdAllocator<Elem> ElemAlloc;

class bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector {
public:
    Elem* _Myfirst;
    Elem* _Mylast;
    Elem* _Myend;

    void _Reserve(size_t _Count);

    bool _Inside(const Elem* _Ptr) const {
        return (_Ptr < _Mylast && _Myfirst <= _Ptr);
    }

    std::_Wrap_alloc<ElemAlloc> _Getal() const {
        return std::_Wrap_alloc<ElemAlloc>();
    }

    void push_back(Elem&& _Val);
};

void bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_Count_bnet_impl_FixedString_64_1_1_bnet_impl_StdAllocator_char_Vector::push_back(Elem&& _Val) {
    if (_Inside(&_Val)) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend)
            _Reserve(1);
        this->_Getal().construct(this->_Mylast,
            std::forward<Elem>(this->_Myfirst[_Idx]));
        ++_Mylast;
    } else {
        if (_Mylast == _Myend)
            _Reserve(1);
        this->_Getal().construct(this->_Mylast,
            std::forward<Elem>(_Val));
        ++_Mylast;
    }
}
}   // namespace ns_std_vector_push_back_Count

// @f4 0x1426276a0
namespace ns_std_vector_reserve_ElementNode {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector {
    void** first;
    void** last;
    void** end;
};
void std_vector_Reallocate_ElementNode(Vector* vector, size_t count);

// Reserves room for count pointers.
void std_vector_reserve_ElementNode(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_ElementNode(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_ElementNode

// @f4 0x1426276e0
namespace ns_std_vector_reserve_Count {
struct Item {
    uint8_t data[0x68];
};

extern "C" void __fastcall std_vector_Reallocate_Count(void* v, size_t n);


struct Vec {
    Item* first;
    Item* last;
    Item* end;

    // src: reasoned name
    void Reserve(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void Vec::Reserve(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x276276276276276ull) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_Count(this, n);
    }
}
}   // namespace ns_std_vector_reserve_Count

// @f4 0x14262f2b0
namespace ns_std_Move_FixedString_64 {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

template<class Char> struct DynamicCharacters {
    Char* first;
    Char* last;
    Char* limit;

    void Release() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper_address(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class Char, size_t N, bool Expand, bool Terminate, class Alloc>
class FixedString {
public:
    DynamicCharacters<Char> heap;
    size_t length;
    Char local[N];
    private:
    void Append(const Char*, size_t);
public:
    size_t Capacity() const { return heap.limit - heap.first; }
    const Char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    FixedString& operator=(FixedString&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            Append(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
}}}
typedef bnet::_impl::_detail::FixedString<char, 64, true, true, bnet::_impl::StdAllocator<char> > String;
static_assert(sizeof(String) == 96, "fixed string stride");

// src: the bound append helper and the forward traversal of consecutive string objects.
String* std_Move_FixedString_64(String* first, String* last, String* destination)
{
    for (; first != last; ++first, ++destination)
        *destination = std::move(*first);
    return destination;
}
}   // namespace ns_std_Move_FixedString_64

// @f4 0x14262f3a0
namespace ns_std_vector_Umove_JsonSubString {
struct Entry;
struct EntryAllocator {};
struct CopyCategory {};
struct EntryStorage;

Entry* std_Uninit_move_JsonSubString(const Entry* first, const Entry* last, Entry* destination,
                     EntryAllocator& allocator, Entry* entryType, CopyCategory category);

Entry* std_vector_Umove_JsonSubString(EntryStorage*, const Entry* first, const Entry* last, Entry* destination)
{
    EntryAllocator allocator;
    CopyCategory category;
    return std_Uninit_move_JsonSubString(first, last, destination, allocator, nullptr, category);
}
}   // namespace ns_std_vector_Umove_JsonSubString

// @f4 0x14262f3e0
namespace ns_std_Uninit_def_fill_n_FixedString_64 {
extern "C" void std_Wrap_alloc_destroy_FixedString_64(void*, void*);

struct Buffer
{
    void* first;
    void* last;
    void* end;
    Buffer() : first(0), last(0), end(0) {}
    ~Buffer();
};

struct String
{
    Buffer buffer;
    void* extra;
    char flags;
    char storage[0x3f];
    String() : extra(0), flags(0) { buffer.last = buffer.first; }
};

struct Allocator
{
    void construct(String* p) { ::new (p) String(); }
    void destroy(String* p) { std_Wrap_alloc_destroy_FixedString_64(this, p); }
};

void std_Uninit_def_fill_n_FixedString_64(String* first, unsigned __int64 count, Allocator& allocator)
{
    String* next = first;
    try
    {
        for (; 0 < count; --count, ++first)
            allocator.construct(first);
    }
    catch (...)
    {
        for (; next != first; ++next)
            allocator.destroy(next);
        throw;
    }
}
}   // namespace ns_std_Uninit_def_fill_n_FixedString_64

// @f4 0x14262f440
namespace ns_std_Uninit_move_JsonSubString {
struct Elem16
{
    uint64_t a;
    uint64_t b;
};


Elem16* std_Uninit_move_JsonSubString(Elem16* first, Elem16* last, Elem16* dest, Alloc& al)
{
    Elem16* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            if (dest)
                *dest = *first;
        }
    }
    catch (...)
    {
        for (; start != dest; ++start)
            ;
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_JsonSubString

// @f4 0x14262f480
namespace ns_std_Uninitialized_default_fill_n_FixedString_64 {
struct Tag
{
};
void std_Uninit_def_fill_n_FixedString_64(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n_FixedString_64(void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_def_fill_n_FixedString_64(apA, apB, apC, 0, kTag);
}
}   // namespace ns_std_Uninitialized_default_fill_n_FixedString_64

// @f4 0x14262f4a0
namespace ns_std_Uninitialized_move_JsonSubString {
// std_Uninitialized_move_JsonSubString: passes its four arguments on to std_Uninit_move_JsonSubString with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_JsonSubString(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_JsonSubString(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_JsonSubString(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_JsonSubString

// @f4 0x14262f9e0
namespace ns_std_vector_dtor_JsonSubString {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_dtor_JsonSubString(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_dtor_JsonSubString

// @f4 0x1426305c0
// Does nothing (an empty override or callback).
void std_Vector_const_iterator_Compat_FixedString_64()
{
}

// @f4 0x1426305d0
// Does nothing (an empty override or callback).
void std_vector_Destroy_JsonSubString()
{
}

// @f4 0x1426305e0
void* std_Vector_alloc_Getal_JsonSubString(const void* context, void* value)
{
    return value;
}

// @f4 0x1426305f0
namespace ns_std_vector_Grow_to_JsonSubString {
struct Cls {
    uint8_t unk00[0x10];
    uint8_t* end;
};

extern "C" uint64_t std_vector_Grow_to_JsonSubString(Cls* self, uint64_t requested)
{
    int64_t count = self->end - *reinterpret_cast<uint8_t**>(self);
    count >>= 4;
    uint64_t r8 = static_cast<uint64_t>(count);
    uint64_t half = r8 >> 1;
    uint64_t max = 0xfffffffffffffffULL - half;
    if (max < r8) {
        r8 = 0;
    } else {
        r8 += half;
    }
    if (r8 < requested) {
        r8 = requested;
    }
    return r8;
}
}   // namespace ns_std_vector_Grow_to_JsonSubString

// @f4 0x142630630
namespace ns_std_vector_Inside_JsonSubString {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_JsonSubString(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_JsonSubString

// @f4 0x142630650
namespace ns_std_vector_Make_iter_FixedString_64 {
// std_vector_Make_iter_FixedString_64: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result {
    Result(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object {
    uint64_t unk00;  // 00

    Result std_vector_Make_iter_FixedString_64(void* a_value);
};

Result Object::std_vector_Make_iter_FixedString_64(void* a_value)
{
    return Result(a_value);
}
}   // namespace ns_std_vector_Make_iter_FixedString_64

// @f4 0x142630660
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_JsonSubString()
{
}

// @f4 0x142630670
namespace ns_std_vector_Reallocate_JsonSubString {
struct Elem
{
    uint64_t lo;
    uint64_t hi;
};

struct Alloc
{
};

struct Vec
{
    Elem* begin;
    Elem* end;
    Elem* capacityEnd;
};

extern void* (*bnet_impl_Memory_s_allocator)(uint64_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

void std_Uninit_move_JsonSubString(Elem* first, Elem* last, Elem* dest, Alloc& al,
                   Elem* valType, Alloc tag);

void std_vector_Reallocate_JsonSubString(Vec* vec, uint64_t count)
{
    Elem* newData = static_cast<Elem*>(bnet_impl_Memory_s_allocator(count << 4));
    try
    {
        Alloc al;
        std_Uninit_move_JsonSubString(vec->begin, vec->end, newData, al, nullptr, al);
    }
    catch (...)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(newData);
        throw;
    }
    Elem* oldData = vec->begin;
    uint64_t oldBytes = reinterpret_cast<uint8_t*>(vec->end) - reinterpret_cast<uint8_t*>(oldData);
    if (oldData)
        bnet_impl_detail_ToValue_ctor_helper_address(oldData);
    vec->capacityEnd = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(newData) + (count << 4));
    vec->end = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(newData) + (oldBytes & 0xfffffffffffffff0));
    vec->begin = newData;
}
}   // namespace ns_std_vector_Reallocate_JsonSubString

// @f4 0x142630710
namespace ns_std_vector_Reserve_JsonSubString {
struct VectorElem { char data[16]; };

namespace std {
    __declspec(noreturn) __declspec(dllimport) void _Xlength_error(const char* message);
}

extern "C" void std_vector_Reallocate_JsonSubString(void* self, size_t capacity);

struct Vector {
    VectorElem* _Myfirst;   // +0x00
    VectorElem* _Mylast;    // +0x08
    VectorElem* _Myend;     // +0x10

    size_t size() const { return _Mylast - _Myfirst; }
    size_t capacity() const { return _Myend - _Myfirst; }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t max_size() const { return ((size_t)-1) / sizeof(VectorElem); }

    size_t _Grow_to(size_t count) const
    {
        size_t cap = capacity();
        cap = max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < count)
            cap = count;
        return cap;
    }

    void _Reserve(size_t count);
};

void Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_JsonSubString(this, _Grow_to(size() + count));
    }
}
}   // namespace ns_std_vector_Reserve_JsonSubString

// @f4 0x1426307a0
namespace ns_std_vector_Tidy_JsonSubString {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy_JsonSubString(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_Tidy_JsonSubString

// @f4 0x1426307e0
// std_vector_Xlen_JsonSubString: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_JsonSubString()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142630950
namespace ns_std_vector_erase_FixedString_64 {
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
    Iterator std_vector_erase_FixedString_64(Iterator from, Iterator to);
};

Entry* std_Move_FixedString_64(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void std_vector_Destroy_FixedString_64(EntryArray* array, Entry* from, Entry* to);
void std_vector_clear_FixedString_64(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::std_vector_erase_FixedString_64(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        std_vector_clear_FixedString_64(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = std_Move_FixedString_64(to.position, last, from.position, from);
        std_vector_Destroy_FixedString_64(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace ns_std_vector_erase_FixedString_64

// @f4 0x142630ac0
namespace ns_std_vector_push_back_bnet_JsonSubString {
struct Pair_std_vector_push_back_bnet_JsonSubString {
    uint64_t first;
    uint64_t second;
};

struct Vector {
    Pair_std_vector_push_back_bnet_JsonSubString* first;
    Pair_std_vector_push_back_bnet_JsonSubString* last;
    Pair_std_vector_push_back_bnet_JsonSubString* end;
    void _Reserve(size_t count);
    void std_vector_push_back_bnet_JsonSubString(const Pair_std_vector_push_back_bnet_JsonSubString* value);
};

void Vector::std_vector_push_back_bnet_JsonSubString(const Pair_std_vector_push_back_bnet_JsonSubString* value)
{
    if (value < last && first <= value) {
        size_t index = value - first;
        if (last == end)
            _Reserve(1);
        value = first + index;
    } else {
        if (last == end)
            _Reserve(1);
    }
    Pair_std_vector_push_back_bnet_JsonSubString* slot = last;
    if (slot) {
        slot->first = value->first;
        slot->second = value->second;
    }
    ++last;
}
}   // namespace ns_std_vector_push_back_bnet_JsonSubString

// @f4 0x142630b40
namespace ns_std_vector_push_back_bnet_JsonSubString_2 {
struct Item
{
    uint64_t a;
    uint64_t b;
};

struct Vector
{
    Item* first;      // 0x00
    Item* last;       // 0x08
    Item* end;        // 0x10

    bool Inside(const Item* p) const { return p < last && first <= p; }
    void std_vector_Reserve_JsonSubString(size_t count);
    void std_vector_push_back_bnet_JsonSubString_2(const Item* value);
};

void Vector::std_vector_push_back_bnet_JsonSubString_2(const Item* value)
{
    if (Inside(value))
    {
        size_t index = value - first;
        if (last == end)
            std_vector_Reserve_JsonSubString(1);
        value = first + index;
    }
    else if (last == end)
    {
        std_vector_Reserve_JsonSubString(1);
    }
    new (last) Item(*value);
    ++last;
}
}   // namespace ns_std_vector_push_back_bnet_JsonSubString_2

// @f4 0x142630c20
namespace ns_std_vector_reserve_JsonSubString {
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
void std_vector_Reallocate_JsonSubString(Vector* vector, size_t count);

// Reserves room for count 16-byte elements.
void std_vector_reserve_JsonSubString(Vector* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0xFFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_JsonSubString(vector, count);
    }
}
}   // namespace ns_std_vector_reserve_JsonSubString

// @f4 0x142630dd0
namespace ns_std_vector_resize_FixedString_64 {
// src: PDB 1.10.155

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

template <size_t Capacity, bool Grow, bool Terminate, class Allocator>
class FixedString
{
public:
    std::vector<char, Allocator> m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[Capacity];
};
}

typedef _impl::FixedString<64, true, true, _impl::StdAllocator<char> > FixedString64;
}

typedef std::vector<bnet::FixedString64, bnet::_impl::StdAllocator<bnet::FixedString64> > StringVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::FixedString64> > StringAlloc;

bnet::FixedString64* std_Move_FixedString_64(bnet::FixedString64* first, bnet::FixedString64* last, bnet::FixedString64* dest,
                                   std::_Nonscalar_ptr_iterator_tag tag);
void std_Uninit_def_fill_n_FixedString_64(bnet::FixedString64* first, size_t count, StringAlloc& al, bnet::FixedString64* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitializedDefaultFillN(bnet::FixedString64* first, size_t count, StringAlloc& al)
{
    std_Uninit_def_fill_n_FixedString_64(first, count, al, std::_Val_type(first), std::_Ptr_cat(first, first));
}

// src: PDB 1.10.155 vector operations clear, _Destroy and _Reserve
void std_vector_clear_FixedString_64(StringVec* strings);
void std_vector_Destroy_FixedString_64(StringVec* strings, bnet::FixedString64* first, bnet::FixedString64* last);
void std_vector_Reserve_FixedString_64(StringVec* strings, size_t count);

// src: reasoned from the vector cleanup on failed construction
void std_vector_Tidy_FixedString_64(StringVec* strings);

// src: PDB 1.10.155 std::vector::resize
struct StringVector : StringVec
{
    void std_vector_resize_FixedString_64(size_t _Newsize);
};

void StringVector::std_vector_resize_FixedString_64(size_t _Newsize)
{
    if (_Newsize < size())
    {
        bnet::FixedString64* newLast = this->_Myfirst + _Newsize;
        if (newLast == this->_Myfirst)
            std_vector_clear_FixedString_64(this);
        else if (newLast != this->_Mylast)
        {
            bnet::FixedString64* ptr = std_Move_FixedString_64(
                this->_Mylast, this->_Mylast, newLast, std::_Ptr_cat(this->_Mylast, newLast));
            std_vector_Destroy_FixedString_64(this, ptr, this->_Mylast);
            this->_Mylast = ptr;
        }
    }
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        std_vector_Reserve_FixedString_64(this, _Newsize - size());
        try
        {
            UninitializedDefaultFillN(this->_Mylast, _Newsize - size(), _Alval);
        }
        catch (...)
        {
            std_vector_Tidy_FixedString_64(this);
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace ns_std_vector_resize_FixedString_64

// @f4 0x1426315f0
namespace ns_std_Alloc_construct_Fn_FixedString_32 {
// A bnet string with a 32-character inline buffer (FixedString<char, 32>); its move constructor is bnet_impl_detail_FixedString_ctor_char_32.
struct FixedString32;

FixedString32* bnet_impl_detail_FixedString_ctor_char_32(FixedString32* a_this, FixedString32& a_source);

struct FixedString32 {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString32(FixedString32&& a_source) { bnet_impl_detail_FixedString_ctor_char_32(this, a_source); }
};

// The string's allocator (stateless, without a construct member of its own).
struct StringAllocator
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the string at
// a_where, moved from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_FixedString_32(std::_Wrap_int, StringAllocator&, FixedString32* a_where, FixedString32&& a_value)
{
    ::new (a_where) FixedString32(std::forward<FixedString32>(a_value));
}
}   // namespace ns_std_Alloc_construct_Fn_FixedString_32

// @f4 0x142631630
namespace ns_std_Move_FixedString_32 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

template<class Char> struct DynamicCharacters {
    Char* first;
    Char* last;
    Char* limit;

    void Release() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class Char, size_t N, bool Expand, bool Terminate, class Alloc>
class FixedString {
public:
    DynamicCharacters<Char> heap;
    size_t length;
    Char local[N];
    private:
    void Append(const Char*, size_t);
public:
    size_t Capacity() const { return heap.limit - heap.first; }
    const Char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    FixedString& operator=(FixedString&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            Append(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
}}}
typedef bnet::_impl::_detail::FixedString<char, 32, true, true, bnet::_impl::StdAllocator<char> > String;
static_assert(sizeof(String) == 64, "fixed string stride");

// src: the bound append helper and the forward traversal of consecutive string objects.
String* std_Move_FixedString_32(String* first, String* last, String* destination)
{
    for (; first != last; ++first, ++destination)
        *destination = std::move(*first);
    return destination;
}
}   // namespace ns_std_Move_FixedString_32

// @f4 0x142631710
namespace ns_std_vector_Umove_FixedString_32 {
struct Tag
{
};
void std_Uninit_move_FixedString_32(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_FixedString_32(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_FixedString_32(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_FixedString_32

// @f4 0x142631750
void std_Wrap_alloc_destroy_FixedString_32(void*, uint64_t*);

void std_Uninit_def_fill_n_FixedString_32(uint64_t* first, uint64_t count, void* alloc)
{
    uint64_t* last = first;
    try
    {
        for (; 0 < count; first = first + 8, --count)
        {
            if (first != 0)
            {
                *first = 0;
                first[1] = 0;
                first[2] = 0;
                first[3] = 0;
                *(uint8_t*)(first + 4) = 0;
                *(first + 1) = *first;
            }
        }
    }
    catch (...)
    {
        for (; last != first; last = last + 8)
        {
            std_Wrap_alloc_destroy_FixedString_32(alloc, last);
        }
        throw;
    }
}

// @f4 0x1426317b0
namespace ns_std_Uninit_move_FixedString_32 {
// Move-constructs a range of fixed-size strings into uninitialized storage (uninitialized move),
// destroying the already built strings if a constructor throws. Returns the end of the destination.
// src: names from shared map: bnet::_impl::_detail::FixedString<char,32,1,1,StdAllocator<char>> move ctor; reasoned: std_Uninit_move_FixedString_32
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, bool A, bool B, class Al> class FixedString {
public:
    __int64 data[8];
    FixedString(FixedString&& o);
    ~FixedString();
};
}
} }
typedef bnet::_impl::_detail::FixedString<char, 32, true, true, bnet::_impl::StdAllocator<char> > Str;
void std_Wrap_alloc_destroy_FixedString_32(void* al, Str* p);
inline void construct(Str* where, Str&& v) { ::new (where) Str(static_cast<Str&&>(v)); }

Str* std_Uninit_move_FixedString_32(Str* first, Str* last, Str* dest, void* al)
{
    Str* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, static_cast<Str&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            std_Wrap_alloc_destroy_FixedString_32(al, next);
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_FixedString_32

// @f4 0x142631810
namespace ns_std_Uninitialized_default_fill_n_FixedString_32 {
struct Tag
{
};
void std_Uninit_def_fill_n_FixedString_32(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n_FixedString_32(void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_def_fill_n_FixedString_32(apA, apB, apC, 0, kTag);
}
}   // namespace ns_std_Uninitialized_default_fill_n_FixedString_32

// @f4 0x142631830
namespace ns_std_Uninitialized_move_FixedString_32 {
// std_Uninitialized_move_FixedString_32: passes its four arguments on to std_Uninit_move_FixedString_32 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_FixedString_32(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_FixedString_32(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_FixedString_32(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_FixedString_32

// @f4 0x1426318a0
namespace ns_std_Wrap_alloc_construct_FixedString_32 {
class Value_bnet_impl_detail_FixedString_ctor_char_32
{
public:
    Value_bnet_impl_detail_FixedString_ctor_char_32(const Value_bnet_impl_detail_FixedString_ctor_char_32& other);
    char data[0x40];
};

class Allocator
{
public:
    void std_Wrap_alloc_construct_FixedString_32(Value_bnet_impl_detail_FixedString_ctor_char_32* p, const Value_bnet_impl_detail_FixedString_ctor_char_32& v);
};

void Allocator::std_Wrap_alloc_construct_FixedString_32(Value_bnet_impl_detail_FixedString_ctor_char_32* p, const Value_bnet_impl_detail_FixedString_ctor_char_32& v)
{
    ::new (p) Value_bnet_impl_detail_FixedString_ctor_char_32(v);
}
}   // namespace ns_std_Wrap_alloc_construct_FixedString_32

// @f4 0x1426318d0
namespace ns_std_allocator_traits_construct_FixedString_32 {
namespace bnet {
namespace _impl {
template <typename T>
class StdAllocator {};
namespace _detail {
template <typename CharT, int N, int A, int B, typename Alloc>
class FixedString {
public:
    FixedString(FixedString&& other);
};
}
}
}

void std_allocator_traits_construct_FixedString_32(void*, bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >* dest,
                   bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >&& src) {
    ::new (dest) bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >(static_cast<bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >&&>(src));
}
}   // namespace ns_std_allocator_traits_construct_FixedString_32

// @f4 0x142632900
// Does nothing (an empty override or callback).
void std_Vector_const_iterator_Compat_FixedString_32()
{
}

// @f4 0x142632910
namespace ns_std_vector_Grow_to_FixedString_32 {
struct Range
{
    int64_t begin;
    uint8_t unknown008[0x8];
    int64_t end;
};

uint64_t std_vector_Grow_to_FixedString_32(const Range* range, uint64_t value)
{
    uint64_t count = (range->end - range->begin) >> 6;
    uint64_t half = count >> 1;
    uint64_t limit = 0x3ffffffffffffffULL - half;
    if (limit < count)
        count = 0;
    else
        count += half;
    if (count < value)
        count = value;
    return count;
}
}   // namespace ns_std_vector_Grow_to_FixedString_32

// @f4 0x142632950
namespace ns_std_vector_Inside_FixedString_32 {
struct Range { uint64_t lo; uint64_t hi; };
// Tests whether v lies in [lo, hi).
bool std_vector_Inside_FixedString_32(Range* r, uint64_t v)
{
    return v < r->hi && r->lo <= v;
}
}   // namespace ns_std_vector_Inside_FixedString_32

// @f4 0x142632970
namespace ns_std_vector_Make_iter_FixedString_32 {
// std_vector_Make_iter_FixedString_32: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result {
    Result(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object {
    uint64_t unk00;  // 00

    Result std_vector_Make_iter_FixedString_32(void* a_value);
};

Result Object::std_vector_Make_iter_FixedString_32(void* a_value)
{
    return Result(a_value);
}
}   // namespace ns_std_vector_Make_iter_FixedString_32

// @f4 0x142632980
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_FixedString_32()
{
}

// @f4 0x142632990
namespace ns_std_vector_Reallocate_FixedString_32 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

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
            bnet_impl_detail_ToValue_ctor_helper(first);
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

// The packet's move helper calls the fixed string constructor with 32 inline chars.
typedef bnet::_impl::FixedString<32,true,true,bnet::_impl::StdAllocator<char> > Element;
static_assert(sizeof(Element) == 64, "string stride");
struct StringAllocator {};
struct MoveTag {};
Element* std_Uninit_move_FixedString_32(Element* first, Element* last,
    Element* destination, StringAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    StringAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_FixedString_32(begin,end,out,alloc,nullptr,tag);
}
struct Vector {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_FixedString_32(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector::std_vector_Reallocate_FixedString_32(size_t count) {
    Element* replacement = static_cast<Element*>(bnet_impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first,last,replacement);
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
}   // namespace ns_std_vector_Reallocate_FixedString_32

// @f4 0x142632a70
namespace ns_std_vector_Reserve_FixedString_32 {
extern "C" void std_vector_Reallocate_FixedString_32(void* vec, uint64_t newCap);

struct Elem { uint8_t bytes[64]; };

struct VectorBuffer {
    Elem* first;
    Elem* last;
    Elem* end;

    void ReserveCapacity(uint64_t count);
};

// Ensures vector buffer has space for at least count additional elements.
// src: reasoned name
void VectorBuffer::ReserveCapacity(uint64_t count) {
    if ((uint64_t)(end - last) < count) {
        if (0x3ffffffffffffffULL - (uint64_t)(last - first) < count) {
            std::_Xlength_error("vector<T> too long");
        }
        uint64_t needed = (uint64_t)(last - first) + count;
        uint64_t cap = (uint64_t)(end - first);
        if (0x3ffffffffffffffULL - (cap >> 1) < cap) {
            cap = 0;
        } else {
            cap = cap + (cap >> 1);
        }
        if (cap < needed) {
            cap = needed;
        }
        std_vector_Reallocate_FixedString_32(this, cap);
    }
}
}   // namespace ns_std_vector_Reserve_FixedString_32

// @f4 0x142632b10
// std_vector_Xlen_FixedString_32: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_FixedString_32()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142632c60
namespace ns_std_vector_erase_FixedString_32 {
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
    Iterator std_vector_erase_FixedString_32(Iterator from, Iterator to);
};

Entry* std_Move_FixedString_32(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void std_vector_Destroy_FixedString_32(EntryArray* array, Entry* from, Entry* to);
void std_vector_clear_FixedString_32(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::std_vector_erase_FixedString_32(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        std_vector_clear_FixedString_32(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = std_Move_FixedString_32(to.position, last, from.position, from);
        std_vector_Destroy_FixedString_32(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace ns_std_vector_erase_FixedString_32

// @f4 0x142632dd0
namespace ns_std_vector_push_back_FixedString_32 {
struct Elem_bnet_impl_detail_FixedString_ctor_char_32
{
    Elem_bnet_impl_detail_FixedString_ctor_char_32(const Elem_bnet_impl_detail_FixedString_ctor_char_32& src);
    char data[0x40];
};

inline void Construct(Elem_bnet_impl_detail_FixedString_ctor_char_32* where, const Elem_bnet_impl_detail_FixedString_ctor_char_32& v)
{
    new (where) Elem_bnet_impl_detail_FixedString_ctor_char_32(v);
}

struct VectorBuffer
{
    void ReserveCapacity(size_t n);
    void std_vector_push_back_FixedString_32(const Elem_bnet_impl_detail_FixedString_ctor_char_32& v);

    Elem_bnet_impl_detail_FixedString_ctor_char_32* first;
    Elem_bnet_impl_detail_FixedString_ctor_char_32* last;
    Elem_bnet_impl_detail_FixedString_ctor_char_32* end;
};

void VectorBuffer::std_vector_push_back_FixedString_32(const Elem_bnet_impl_detail_FixedString_ctor_char_32& v)
{
    if (&v < last && first <= &v)
    {
        size_t offset = (const char*)&v - (const char*)first;
        if (last == end)
            ReserveCapacity(1);
        const Elem_bnet_impl_detail_FixedString_ctor_char_32* src = (const Elem_bnet_impl_detail_FixedString_ctor_char_32*)((char*)first + (offset & ~(size_t)0x3f));
        Construct(last, *src);
    }
    else
    {
        if (last == end)
            ReserveCapacity(1);
        Construct(last, v);
    }
    ++last;
}
}   // namespace ns_std_vector_push_back_FixedString_32

// @f4 0x142632ee0
uint64_t std_vector_Reallocate_FixedString_32();

extern unsigned char str_vector_T_too_long[];

uint64_t std_vector_reserve_FixedString(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 6)) >= arg2)) {
        if (!(arg2 <= 0x3ffffffffffffffULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(str_vector_T_too_long)));
        }
        return std_vector_Reallocate_FixedString_32();
    }
    return static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 6));
}

// @f4 0x1426330e0
namespace ns_std_vector_resize_FixedString_32 {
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

namespace _impl
{
// src: PDB 1.10.155
template <int Capacity, int, int, class Allocator>
class FixedString
{
public:
    std::vector<char, Allocator> m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[Capacity];
};
}
typedef _impl::FixedString<32, 1, 1, _impl::StdAllocator<char> > FixedString32;
}

typedef std::vector<bnet::FixedString32, bnet::_impl::StdAllocator<bnet::FixedString32> > StringVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::FixedString32> > StringAlloc;

bnet::FixedString32* std_Move_FixedString_32(bnet::FixedString32* first, bnet::FixedString32* last, bnet::FixedString32* dest,
                                   std::_Nonscalar_ptr_iterator_tag tag);
void std_Uninit_def_fill_n_FixedString_32(bnet::FixedString32* first, size_t count, StringAlloc& al, bnet::FixedString32* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitializedDefaultFillN(bnet::FixedString32* first, size_t count, StringAlloc& al)
{
    std_Uninit_def_fill_n_FixedString_32(first, count, al, std::_Val_type(first), std::_Ptr_cat(first, first));
}

struct StringVector : StringVec
{
    void std_vector_Tidy_FixedString_32(); // src: reasoned name: vector storage cleanup (_Tidy)
    void std_vector_clear_FixedString_32();
    void std_vector_Destroy_FixedString_32(bnet::FixedString32* first, bnet::FixedString32* last);
    void std_vector_Reallocate_FixedString_32(size_t count);
    void resize(size_t _Newsize);
};

// src: PDB 1.10.155
void StringVector::resize(size_t _Newsize)
{
    if (_Newsize < size())
    {
        bnet::FixedString32* newLast = this->_Myfirst + _Newsize;
        if (newLast == this->_Myfirst)
            std_vector_clear_FixedString_32();
        else if (newLast != this->_Mylast)
        {
            bnet::FixedString32* ptr = std_Move_FixedString_32(this->_Mylast, this->_Mylast, newLast, std::_Ptr_cat(this->_Mylast, newLast));
            std_vector_Destroy_FixedString_32(ptr, this->_Mylast);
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
            std_vector_Reallocate_FixedString_32(capacity);
        }
        try
        {
            UninitializedDefaultFillN(this->_Mylast, _Newsize - size(), _Alval);
        }
        catch (...)
        {
            std_vector_Tidy_FixedString_32();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace ns_std_vector_resize_FixedString_32

// @f4 0x1426337f0
namespace ns_std_Uninit_def_fill_n_Platform_Nonscalar_ptr_iterator_tag {
// src: PDB 1.10.155 0x1426337f0
void std_Uninit_def_fill_n_Platform_Nonscalar_ptr_iterator_tag(unsigned int* first, unsigned __int64 count)
{
    try {
        for (; count != 0; --count, ++first) {
            if (first != 0)
                *first = 0;
        }
    } catch (...) {
        throw;
    }
}
}   // namespace ns_std_Uninit_def_fill_n_Platform_Nonscalar_ptr_iterator_tag

// @f4 0x142633820
namespace ns_std_Uninit_def_fill_n_Platform_Scalar_ptr_iterator_tag {
struct Tag
{
};
void std_Uninit_def_fill_n_Platform_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void std_Uninit_def_fill_n_Platform_Scalar_ptr_iterator_tag(void* apA, void* apB, void* apC)
{
	std_Uninit_def_fill_n_Platform_Nonscalar_ptr_iterator_tag(apA, apB, apC, 0, Tag());
}
}   // namespace ns_std_Uninit_def_fill_n_Platform_Scalar_ptr_iterator_tag

// @f4 0x142633840
namespace ns_std_Uninitialized_default_fill_n_Platform {
struct Tag
{
};
void std_Uninit_def_fill_n_Platform_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void std_Uninitialized_default_fill_n_Platform(void* apA, void* apB, void* apC)
{
	std_Uninit_def_fill_n_Platform_Nonscalar_ptr_iterator_tag(apA, apB, apC, 0, Tag());
}
}   // namespace ns_std_Uninitialized_default_fill_n_Platform

// @f4 0x1426338a0
struct Empty {};

void* std_Transform_bnet_JsonSubString_bnet_Platform_lambda_30ad5363(void* a, void* b, void* c, Empty d);

void* std_transform_bnet_JsonSubString_bnet_Platform_lambda_30ad5363(void* a, void* b, void* c, Empty d)
{
    if (a != b)
    {
        return std_Transform_bnet_JsonSubString_bnet_Platform_lambda_30ad5363(a, b, c, d);
    }
    return c;
}

// @f4 0x142634820
// Reasoned: an allocator's construct for 32-bit values (zero; the storage may be NULL).
struct std_Wrap_alloc_bnet_impl_StdAllocator_bnet_Platform_construct_Allocator
{
    void std_Wrap_alloc_bnet_impl_StdAllocator_bnet_Platform_construct(uint32_t* storage);
};

void std_Wrap_alloc_bnet_impl_StdAllocator_bnet_Platform_construct_Allocator::std_Wrap_alloc_bnet_impl_StdAllocator_bnet_Platform_construct(uint32_t* storage)
{
    if (storage)
        *storage = 0;
}

// @f4 0x142634830
__int64 std_vector_data_JsonSubString(const __int64* value)
{
    return *value;
}

// @f4 0x142634a80
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_resize {
namespace bnet
{
enum Platform
{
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

typedef std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform> > PlatformVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::Platform> > PlatformAlloc;

void std_Uninit_def_fill_n_Platform_Nonscalar_ptr_iterator_tag(bnet::Platform* first, size_t count, PlatformAlloc& al, bnet::Platform* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitDefFillN(bnet::Platform* first, size_t count, PlatformAlloc& al, bnet::Platform* val, std::_Scalar_ptr_iterator_tag)
{
    std_Uninit_def_fill_n_Platform_Nonscalar_ptr_iterator_tag(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct PlatformVector : PlatformVec
{
    void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Tidy();
    void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_resize(size_t _Newsize);
};

// src: reasoned (std::vector<bnet::Platform, StdAllocator>::resize with _Tidy std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Tidy on unwind)
void PlatformVector::std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_resize(size_t _Newsize)
{
    if (_Newsize < size())
        erase(begin() + _Newsize, end());
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        _Reserve(_Newsize - size());
        try
        {
            UninitDefFillN(this->_Mylast, _Newsize - size(), _Alval, std::_Val_type(this->_Mylast), std::_Ptr_cat(this->_Mylast, this->_Mylast));
        }
        catch (...)
        {
            std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Tidy();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_resize

// @f4 0x142634c50
namespace ns_std_Transform_helper_caller {
struct Payload {
    uint64_t first;
    uint64_t second;
};

struct Local {
    uint32_t flags;
    Payload data;
};

void std_Transform_helper(uint32_t mode, void* destination, Payload* data);

void* std_Transform_helper_caller(void* destination, Payload* source)
{
    Local local;
    local.data.first = source->first;
    local.flags = 0;
    local.data.second = source->second;
    std_Transform_helper(0, destination, &local.data);
    return destination;
}
}   // namespace ns_std_Transform_helper_caller

// @f4 0x142635150
namespace ns_std_Alloc_construct_Fn_FixedString_128 {
class Object;
void bnet_impl_detail_FixedString_ctor_char_128(Object* self, void* arg);

class Object
{
public:
    Object(void* arg) { bnet_impl_detail_FixedString_ctor_char_128(this, arg); }
};

void std_Alloc_construct_Fn_FixedString_128(void* unused0, void* unused1, Object* where, void* arg)
{
    ::new (where) Object(arg);
}
}   // namespace ns_std_Alloc_construct_Fn_FixedString_128

// @f4 0x142635190
namespace ns_std_Move_FixedString_128 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

template<class Char> struct DynamicCharacters {
    Char* first;
    Char* last;
    Char* limit;

    void Release() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class Char, size_t N, bool Expand, bool Terminate, class Alloc>
class FixedString {
public:
    DynamicCharacters<Char> heap;
    size_t length;
    Char local[N];
    private:
    void Append(const Char*, size_t);
public:
    size_t Capacity() const { return heap.limit - heap.first; }
    const Char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    FixedString& operator=(FixedString&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            Append(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
}}}
typedef bnet::_impl::_detail::FixedString<char, 128, true, true, bnet::_impl::StdAllocator<char> > String;
static_assert(sizeof(String) == 160, "fixed string stride");

// src: the bound append helper and the forward traversal of consecutive string objects.
String* std_Move_FixedString_128(String* first, String* last, String* destination)
{
    for (; first != last; ++first, ++destination)
        *destination = std::move(*first);
    return destination;
}
}   // namespace ns_std_Move_FixedString_128

// @f4 0x1426353d0
namespace ns_std_vector_Umove_FixedString_128 {
struct Tag
{
};
void std_Uninit_move_FixedString_128(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_FixedString_128(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_FixedString_128(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_FixedString_128

// @f4 0x142635410
namespace ns_std_Uninit_def_fill_n_FixedString_128 {
extern "C" void std_Wrap_alloc_destroy_FixedString_128(void*, void*);

struct Buffer
{
    void* first;
    void* last;
    void* end;
    Buffer() : first(0), last(0), end(0) {}
    ~Buffer();
};

struct String
{
    Buffer buffer;
    void* extra;
    char flags;
    char storage[0x7f];
    String() : extra(0), flags(0) { buffer.last = buffer.first; }
};

struct Allocator
{
    void construct(String* p) { ::new (p) String(); }
    void destroy(String* p) { std_Wrap_alloc_destroy_FixedString_128(this, p); }
};

void std_Uninit_def_fill_n_FixedString_128(String* first, unsigned __int64 count, Allocator& allocator)
{
    String* next = first;
    try
    {
        for (; 0 < count; --count, ++first)
            allocator.construct(first);
    }
    catch (...)
    {
        for (; next != first; ++next)
            allocator.destroy(next);
        throw;
    }
}
}   // namespace ns_std_Uninit_def_fill_n_FixedString_128

// @f4 0x142635470
namespace ns_std_Uninit_move_FixedString_128 {
// src: PDB 1.10.155

struct Elem {
    uint8_t unk00[0xa0];
    __forceinline Elem(Elem& o);
    ~Elem();
};
void bnet_impl_detail_FixedString_ctor_char_128(Elem* dst, Elem* src);
inline Elem::Elem(Elem& o) { bnet_impl_detail_FixedString_ctor_char_128(this, &o); }

struct Alloc {
    // src: rollback invokes the allocator with the element slot.
    void std_Wrap_alloc_destroy_FixedString_128_(Elem* p);
};

Elem* UninitMove(Elem* _First, Elem* _Last, Elem* _Dest, Alloc& _Al) {
    Elem* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.std_Wrap_alloc_destroy_FixedString_128_(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace ns_std_Uninit_move_FixedString_128

// @f4 0x1426354e0
namespace ns_std_Uninitialized_default_fill_n_FixedString_128 {
struct Tag
{
};
void std_Uninit_def_fill_n_FixedString_128(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_default_fill_n_FixedString_128(void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_def_fill_n_FixedString_128(apA, apB, apC, 0, kTag);
}
}   // namespace ns_std_Uninitialized_default_fill_n_FixedString_128

// @f4 0x142635500
namespace ns_std_Uninitialized_move_FixedString_128 {
// std_Uninitialized_move_FixedString_128: passes its four arguments on to std_Uninit_move_FixedString_128 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_FixedString_128(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_FixedString_128(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_FixedString_128(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_FixedString_128

// @f4 0x142635570
namespace ns_std_Wrap_alloc_construct_FixedString_128 {
// src: PC_PDB_2019 0x142635570 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_impl_detail_FixedString_ctor_char_128(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_impl_detail_FixedString_ctor_char_128(this, &other); }
};

void std_Wrap_alloc_construct_FixedString_128(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_std_Wrap_alloc_construct_FixedString_128

// @f4 0x1426355a0
namespace ns_std_allocator_traits_construct_FixedString_128 {
// src: placeholder name std_allocator_traits_construct_FixedString_128 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_impl_detail_FixedString_ctor_char_128(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_impl_detail_FixedString_ctor_char_128(this, &other); }
};

void std_allocator_traits_construct_FixedString_128(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_std_allocator_traits_construct_FixedString_128

// @f4 0x142635680
namespace ns_std_transform {
struct Tag {};

void* std_Transform(void*, void*, void*);

void* std_transform(void* a, void* b, void* c, Tag)
{
    if (a != b) {
        return std_Transform(a, b, c);
    }
    return c;
}
}   // namespace ns_std_transform

// @f4 0x142635c60
namespace ns_std_Transform_helper {
void bnet_JsonSubString_str_128_1(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 std_Transform_helper(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	bnet_JsonSubString_str_128_1(auiArg2, auiArg1, auiArg2, auiArg3, 0);
	return auiArg1;
}
}   // namespace ns_std_Transform_helper

// @f4 0x1426365a0
// Empty stub: performs no work and returns to the caller.
void __stdcall std_Vector_const_iterator_Compat_FixedString_128() {}

// @f4 0x1426365b0
namespace ns_std_vector_Grow_to_FixedString_128 {
// 160-byte element; its fields are not touched here.
struct ReservedElement
{
    uint64_t m_words[20];
};

// src: reasoned name. The caller is the bound ReservedElementVector::Reserve, which grows the storage to
// the size this returns (the std::vector _Grow_to rule: capacity * 1.5, at least count).
class ReservedElementVector
{
public:
    size_t capacity() const { return m_end - m_first; }
    size_t max_size() const { return (size_t)-1 / sizeof(ReservedElement); }

    size_t GrowTo(size_t count) const;

    ReservedElement* m_first;  // 0x00
    ReservedElement* m_last;   // 0x08
    ReservedElement* m_end;    // 0x10
};

size_t ReservedElementVector::GrowTo(size_t count) const
{
    size_t newCapacity = capacity();
    newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
    if (newCapacity < count)
        newCapacity = count;
    return newCapacity;
}
}   // namespace ns_std_vector_Grow_to_FixedString_128

// @f4 0x142636610
namespace ns_std_vector_Inside_FixedString_128 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_FixedString_128(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_FixedString_128

// @f4 0x142636630
namespace ns_std_vector_Make_iter_FixedString_128 {
// An eight-byte result returned through memory.
struct Result
{
    Result(void* value) : value(value) {}

    void* value;
};

struct Object
{
    Result std_vector_Make_iter_FixedString_128(void* value);
};

// Wraps the value.
Result Object::std_vector_Make_iter_FixedString_128(void* value)
{
    return Result(value);
}
}   // namespace ns_std_vector_Make_iter_FixedString_128

// @f4 0x142636640
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_FixedString_128()
{
}

// @f4 0x142636650
namespace ns_std_vector_Reallocate_FixedString_128 {
// src: reasoned name (STL vector reallocation instantiated for the engine's block allocator)
//
// The engine's block allocate/free pair, held in global function pointers.
extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t size);
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

// The stateless block allocator this array is instantiated with.
class BlockAllocator
{
};

// The 1-byte pointer-category tag the move helper dispatches on.
struct NonscalarTag
{
};

// Out-of-line move-construct loop: (first, last, dest, allocator, value type, tag).
extern void* std_Uninit_move_FixedString_128(void* first, void* last, void* dest,
                           BlockAllocator& allocator, void* valueType, BlockAllocator tag);

// One element: a block-backed array in its first 0x18 bytes plus inline payload.
struct Item
{
    void* begin;
    void* end;
    void* cap;
    char storage[0x88];

    ~Item()
    {
        if (begin) {
            bnet_impl_detail_ToValue_ctor_helper(begin);
            begin = 0;
            end = 0;
            cap = 0;
        }
    }
};

// Destroy the elements of [first, last).
inline void destroyItems(Item* first, Item* last)
{
    for (; first != last; ++first)
        if (first)
            first->~Item();
}

// An array of items, with the allocator as an empty base.
struct ItemArray : public BlockAllocator
{
    Item* first;
    Item* last;
    Item* end;

    BlockAllocator& getAllocator() { return *this; }

    // Move-construct the live elements into a raw block.
    Item* moveItems(Item* from, Item* to, Item* dest)
    {
        BlockAllocator allocator(getAllocator());
        return (Item*)std_Uninit_move_FixedString_128(from, to, dest, allocator, 0, allocator);
    }

    void reallocate(size_t count);
};

void ItemArray::reallocate(size_t count)
{
    Item* block = (Item*)bnet_impl_Memory_s_allocator(count * sizeof(Item));

    try {
        moveItems(this->first, this->last, block);
    }
    catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(block);
        throw;
    }

    size_t size = (size_t)(this->last - this->first);
    if (this->first) {
        destroyItems(this->first, this->last);
        bnet_impl_detail_ToValue_ctor_helper(this->first);
    }

    this->end = block + count;
    this->last = block + size;
    this->first = block;
}
}   // namespace ns_std_vector_Reallocate_FixedString_128

// @f4 0x142636760
namespace ns_std_vector_Reserve_FixedString_128 {
namespace std
{
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char* message);
}

struct ReservedElement160 {
    char data[160];
};

class ReservedElementVector;
size_t std_vector_Grow_to_FixedString_128(const ReservedElementVector* vector, size_t count); // _Grow_to
void std_vector_Reallocate_FixedString_128(ReservedElementVector* vector, size_t count);         // _Reallocate

class ReservedElementVector
{
public:
    size_t size() const { return last - first; }
    size_t max_size() const { return static_cast<size_t>(-1) / sizeof(ReservedElement160); }
    size_t UnusedCapacity() const { return end - last; }

    void Reserve(size_t count);

    ReservedElement160* first;
    ReservedElement160* last;
    ReservedElement160* end;
};

// src: reasoned name (std::vector<T>::_Reserve for a 160-byte element; STRING "vector<T> too long")
void ReservedElementVector::Reserve(size_t count)
{
    if (UnusedCapacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_FixedString_128(this, std_vector_Grow_to_FixedString_128(this, size() + count));
    }
}
}   // namespace ns_std_vector_Reserve_FixedString_128

// @f4 0x142636830
// std_vector_Xlen_FixedString_128: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_FixedString_128()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x1426369c0
namespace ns_std_vector_erase_FixedString_128 {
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
    Iterator std_vector_erase_FixedString_128(Iterator from, Iterator to);
};

Entry* std_Move_FixedString_128(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void std_vector_Destroy_FixedString_128(EntryArray* array, Entry* from, Entry* to);
void std_vector_clear_FixedString_128(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::std_vector_erase_FixedString_128(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        std_vector_clear_FixedString_128(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = std_Move_FixedString_128(to.position, last, from.position, from);
        std_vector_Destroy_FixedString_128(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace ns_std_vector_erase_FixedString_128

// @f4 0x142636ab0
namespace ns_std_vector_push_back_FixedString_128 {
namespace bnet {
namespace _impl {
template <class T>
class StdAllocator {
};
namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString {
public:
    FixedString(FixedString&& other);
    char buf[0xa0];
};
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> > FixedString128;

class ReservedElementVector {
public:
    void Reserve(size_t count);
};

struct FixedStringVector {
    FixedString128* first;
    FixedString128* last;
    FixedString128* end;

    bool Inside(const FixedString128* p) const { return p < last && first <= p; }
    void Construct(FixedString128* p, FixedString128&& v) { ::new (p) FixedString128(static_cast<FixedString128&&>(v)); }

    void std_vector_push_back_FixedString_128(FixedString128&& v);
};

void FixedStringVector::std_vector_push_back_FixedString_128(FixedString128&& v)
{
    if (Inside(&v)) {
        size_t idx = &v - first;
        if (last == end)
            reinterpret_cast<ReservedElementVector*>(this)->Reserve(1);
        Construct(last, static_cast<FixedString128&&>(first[idx]));
        ++last;
    } else {
        if (last == end)
            reinterpret_cast<ReservedElementVector*>(this)->Reserve(1);
        Construct(last, static_cast<FixedString128&&>(v));
        ++last;
    }
}
}   // namespace ns_std_vector_push_back_FixedString_128

// @f4 0x142636b80
namespace ns_std_vector_reserve_FixedString_128 {
struct Item {
    uint8_t data[0xa0];
};

extern "C" void __fastcall std_vector_Reallocate_FixedString_128(void* v, size_t n);


struct Vec {
    Item* first;
    Item* last;
    Item* end;

    // src: reasoned name
    void Reserve(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void Vec::Reserve(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x199999999999999ull) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_FixedString_128(this, n);
    }
}
}   // namespace ns_std_vector_reserve_FixedString_128

// @f4 0x142636dd0
namespace ns_std_vector_resize_FixedString_128 {
struct AllocWrap {
    char unused;
};

struct FixedVectorImpl {
    char* first;
    char* last;
    char* allocatedEnd;

    unsigned __int64 size() const { return (last - first) / 0xa0; }
};

extern "C" {
void std_vector_Tidy_FixedString_128(FixedVectorImpl* self);
void std_vector_clear_FixedString_128(FixedVectorImpl* self);
char* std_Move_FixedString_128(char* first, char* last, char* dest, NonscalarPtrIteratorTag tag);
void std_vector_Destroy_FixedString_128(FixedVectorImpl* self, char* first, char* last);
void std_vector_Reserve_FixedString_128(FixedVectorImpl* self, unsigned __int64 extra);
void std_Uninit_def_fill_n_FixedString_128(char* dest, unsigned __int64 count, AllocWrap* alloc, char* value, NonscalarPtrIteratorTag tag);
}

static inline void UninitDefFillN(char* first, unsigned __int64 count, char* val, AllocWrap& alloc)
{
    NonscalarPtrIteratorTag tag;
    std_Uninit_def_fill_n_FixedString_128(first, count, &alloc, val, tag);
}

// src: reasoned (std::vector resize with 0xa0-byte element stride and _Tidy std_vector_Tidy_FixedString_128 on unwind)
void std_vector_resize_FixedString_128(FixedVectorImpl* self, unsigned __int64 newSize)
{
    unsigned __int64 curSize = self->size();

    if (newSize < curSize) {
        char* newLast = self->first + 0xa0 * newSize;
        if (newLast == self->first) {
            std_vector_clear_FixedString_128(self);
        } else if (newLast != self->last) {
            NonscalarPtrIteratorTag tag;
            char* result = std_Move_FixedString_128(self->last, self->last, newLast, tag);
            std_vector_Destroy_FixedString_128(self, result, self->last);
            self->last = result;
        }
    } else if (curSize < newSize) {
        std_vector_Reserve_FixedString_128(self, newSize - curSize);
        AllocWrap alloc;
        try {
            UninitDefFillN(self->last, newSize - self->size(), nullptr, alloc);
        } catch (...) {
            std_vector_Tidy_FixedString_128(self);
            throw;
        }
        self->last = self->last + 0xa0 * (newSize - self->size());
    }
}
}   // namespace ns_std_vector_resize_FixedString_128

// @f4 0x142637170
namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_UgcAuthor {
extern "C" void (__fastcall* bnet_impl_detail_ToValue_ctor_helper_address)(void* p);

struct Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x30];
};

// src: reasoned name
void __fastcall DestroyRange(Item* first, Item* last) {
    for (Item* it = first; it != last; ++it) {
        if (it && it->a) {
            bnet_impl_detail_ToValue_ctor_helper_address(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_UgcAuthor

// @f4 0x1426371d0
namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_UgcAuthor_Nonscalar_ptr_iterator_tag {
extern "C" void (__fastcall* bnet_impl_detail_ToValue_ctor_helper_address)(void* p);

struct Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x30];
};

// src: reasoned name
void __fastcall DestroyRange(Item* first, Item* last) {
    for (Item* it = first; it != last; ++it) {
        if (it && it->a) {
            bnet_impl_detail_ToValue_ctor_helper_address(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace ns_std_Destroy_range_std_Wrap_alloc_bnet_impl_StdAllocator_bnet_UgcAuthor_Nonscalar_ptr_iterator_tag

// @f4 0x142637230
namespace ns_std_Alloc_destroy_Fn_UgcAuthor {
extern unsigned __int64 bnet_impl_detail_ToValue_ctor_helper_address;

// src: reasoned
// Returns a fixed-capacity vector's buffer to the allocator and empties its header.
void ReleaseFixedVectorStorage(unsigned __int64 param1, unsigned __int64 param2, __int64* fields)
{
    if (fields != nullptr && fields[0] != 0)
    {
        ((void (*)(__int64))bnet_impl_detail_ToValue_ctor_helper_address)(fields[0]);
        fields[0] = 0;
        fields[1] = 0;
        fields[2] = 0;
    }
}
}   // namespace ns_std_Alloc_destroy_Fn_UgcAuthor

// @f4 0x142637270
namespace ns_std_Wrap_alloc_destroy_UgcAuthor {
extern void* bnet_impl_detail_ToValue_ctor_helper_address;

void std_Wrap_alloc_destroy_UgcAuthor(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper_address);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace ns_std_Wrap_alloc_destroy_UgcAuthor

// @f4 0x1426372a0
namespace ns_std_allocator_traits_destroy_UgcAuthor {
extern void* bnet_impl_detail_ToValue_ctor_helper_address;

void std_allocator_traits_destroy_UgcAuthor(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper_address);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace ns_std_allocator_traits_destroy_UgcAuthor

// @f4 0x142637650
void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Tidy();

void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_dtor(void)
{
    std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Tidy();
    return;
}

// @f4 0x142637f40
namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Destroy {
extern "C" void (__fastcall* bnet_impl_detail_ToValue_ctor_helper_address)(void* p);

struct Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x30];
};

// src: reasoned name
void __fastcall DestroyRange(Item* unused, Item* first, Item* last) {
    for (Item* it = first; it != last; ++it) {
        if (it && it->a) {
            bnet_impl_detail_ToValue_ctor_helper_address(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Destroy

// @f4 0x142637fb0
namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Tidy {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;

struct Cls {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Tidy(Cls* self)
{
    uint8_t* it = self->begin;
    if (it != nullptr) {
        uint8_t* end = self->end;
        while (it != end) {
            if (it != nullptr) {
                void* p = *reinterpret_cast<void**>(it);
                if (p != nullptr) {
                    reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(p);
                    *reinterpret_cast<void**>(it) = nullptr;
                    *reinterpret_cast<void**>(it + 8) = nullptr;
                    *reinterpret_cast<void**>(it + 0x10) = nullptr;
                }
            }
            it += 0x48;
        }
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_Tidy

// @f4 0x142638070
namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_clear {
struct bnet_UgcAuthor {  // src: PDB 1.10.155
    void* field_00;
    void* field_08;
    void* field_10;
    char pad_18[0x30];
};

struct bnet_vector_UgcAuthor {  // src: PDB 1.10.155
    bnet_UgcAuthor* start;
    bnet_UgcAuthor* end;
};

typedef void (*FreeFn)(void*);
extern FreeFn bnet_impl_detail_ToValue_ctor_helper_address;

void std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_clear(bnet_vector_UgcAuthor* pVector) {  // src: PDB 1.10.155 std::vector<bnet::UgcAuthor,...>::clear
    bnet_UgcAuthor* end = pVector->end;
    bnet_UgcAuthor* start = pVector->start;
    if (start != end) {
        do {
            if (start != NULL && start->field_00 != NULL) {
                bnet_impl_detail_ToValue_ctor_helper_address(start->field_00);
                start->field_00 = NULL;
                start->field_08 = NULL;
                start->field_10 = NULL;
            }
            start++;
        } while (start != end);
        pVector->end = pVector->start;
    } else {
        pVector->end = start;
    }
}
}   // namespace ns_std_vector_bnet_UgcAuthor_bnet_impl_StdAllocator_bnet_UgcAuthor_clear

// @f4 0x1426383d0
namespace ns_std_Destroy_range_bnet_UgcNotification {
typedef uint8_t SlotStorage200[0x200];
extern void bnet_UgcNotification_dtor(SlotStorage200*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride200(SlotStorage200* begin, SlotStorage200* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_UgcNotification_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_bnet_UgcNotification

// @f4 0x142638410
namespace ns_std_Destroy_range_UgcNotification_Nonscalar_ptr_iterator_tag {
typedef uint8_t SlotStorage200[0x200];
extern void bnet_UgcNotification_dtor(SlotStorage200*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride200(SlotStorage200* begin, SlotStorage200* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_UgcNotification_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_UgcNotification_Nonscalar_ptr_iterator_tag

// @f4 0x1426389a0
namespace ns_std_vector_dtor_UgcNotification {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct Elem {
    uint64_t raw[0x200 / 8];
};

struct Vec {
    Elem* first;
    Elem* last;
    Elem* end;

    void std_vector_dtor_UgcNotification();
};

void bnet_UgcNotification_dtor(Elem* p);

// src: reasoned name (destroy and free element range)
void Vec::std_vector_dtor_UgcNotification() {
    Elem* p = first;
    if (p) {
        for (Elem* q = last; p != q; ++p) {
            if (p) {
                bnet_UgcNotification_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper_address(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_dtor_UgcNotification

// @f4 0x142639480
namespace ns_std_vector_Destroy_UgcNotification {
struct Element {
    char data[0x200];
};
void bnet_UgcNotification_dtor(Element* element);

// Destroys the element (when there is one).
inline void Destroy(Element* element)
{
    if (element) {
        bnet_UgcNotification_dtor(element);
    }
}

// Destroys the elements of [first, last).
void std_vector_Destroy_UgcNotification(void* allocator, Element* first, Element* last)
{
    for (; first != last; ++first) {
        Destroy(first);
    }
}
}   // namespace ns_std_vector_Destroy_UgcNotification

// @f4 0x1426394d0
namespace ns_std_vector_Tidy_UgcNotification {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Elem {
    uint64_t raw[0x200 / 8];
};

struct Vec {
    Elem* first;
    Elem* last;
    Elem* end;

    void std_vector_Tidy_UgcNotification();
};

void bnet_UgcNotification_dtor(Elem* p);

// src: reasoned name (destroy and free element range)
void Vec::std_vector_Tidy_UgcNotification() {
    Elem* p = first;
    if (p) {
        for (Elem* q = last; p != q; ++p) {
            if (p) {
                bnet_UgcNotification_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_Tidy_UgcNotification

// @f4 0x1426395c0
namespace ns_std_vector_clear_UgcNotification {
struct BlockRange {
    uint8_t* begin;
    uint8_t* end;
};

void bnet_UgcNotification_dtor(void* block);

void std_vector_clear_UgcNotification(BlockRange* range)
{
    uint8_t* end = range->end;
    uint8_t* cursor = range->begin;
    if (cursor != end) {
        do {
            if (cursor != 0)
                bnet_UgcNotification_dtor(cursor);
            cursor += 0x200;
        } while (cursor != end);
        range->end = range->begin;
    } else {
        range->end = cursor;
    }
}
}   // namespace ns_std_vector_clear_UgcNotification

// @f4 0x142639c60
namespace ns_std_Alloc_construct_Fn_FixedString_10 {
// src: placeholder name std_Alloc_construct_Fn_FixedString_10 (no PDB entry for this address)
// Construct one element in place (placement new, so the slot is null-tested).
void bnet_impl_detail_FixedString_ctor_char_10(void *dst, void *src);

struct Element {
	Element(Element &other) { bnet_impl_detail_FixedString_ctor_char_10(this, &other); }
};

void std_Alloc_construct_Fn_FixedString_10(void *allocator, void *unused, Element *ptr, Element *value)
{
	::new (ptr) Element(*value);
}
}   // namespace ns_std_Alloc_construct_Fn_FixedString_10

// @f4 0x14263a2b0
namespace ns_std_Median_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char {
struct Entry {
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28;
};
void std_Med3_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(Entry*, Entry*, Entry*);

void std_Median_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(Entry* first, Entry* middle, Entry* last)
{
    if (last - first > 40) {
        __int64 step = (last - first + 1) / 8;
        std_Med3_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(first, first + step, first + 2 * step);
        std_Med3_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(middle - step, middle, middle + step);
        std_Med3_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(last - 2 * step, last - step, last);
        std_Med3_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(first + step, middle, last - step);
    } else {
        std_Med3_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(first, middle, last);
    }
}
}   // namespace ns_std_Median_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char

// @f4 0x14263a3b0
namespace ns_std_Move_backward_bnet {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

template<class Char> struct DynamicCharacters {
    Char* first;
    Char* last;
    Char* limit;

    void Release() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class Char, size_t N, bool Expand, bool Terminate, class Alloc>
class FixedString {
public:
    DynamicCharacters<Char> heap;
    size_t length;
    Char local[N];
    private:
    void Append(const Char*, size_t);
public:
    size_t Capacity() const { return heap.limit - heap.first; }
    const Char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    FixedString& operator=(FixedString&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            Append(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
}}}
typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > String;
static_assert(sizeof(String) == 48, "fixed string stride");


// src: the ten-character append helper and the backward traversal in the target.
String* std_Move_backward_bnet(String* first, String* last, String* destinationEnd)
{
    while (first != last)
        *--destinationEnd = std::move(*--last);
    return destinationEnd;
}
}   // namespace ns_std_Move_backward_bnet

// @f4 0x14263a4a0
namespace ns_std_Pop_heap_FixedString {
struct Buffer;
struct BufferLess;

void std_vector_char_bnet_impl_StdAllocator_char_operator_assign(Buffer* dest, Buffer* source);
void bnet_impl_detail_FixedString_Append_10_uint64(Buffer* dest, const char* data, size_t size);
void std_Adjust_heap_FixedString(Buffer* first, ptrdiff_t hole, ptrdiff_t count, BufferLess* less);

// Growable byte buffer with a small inline store.
struct Buffer
{
    char* data;          // 0x00
    char* cursor;        // 0x08
    char* end;           // 0x10
    size_t size;         // 0x18
    char inlineData[16]; // 0x20

    // Bytes of heap storage owned; zero while the inline store is in use.
    ptrdiff_t HeapCapacity() const { return end - data; }

    // Empties the buffer, keeping its storage.
    void Clear()
    {
        size = 0;
        inlineData[0] = 0;
        cursor = data;
    }
};

// Moves the first element of a heap out into value and restores the heap
// over the remaining range.
void std_Pop_heap_FixedString(Buffer* first, Buffer* last, Buffer* value, BufferLess* less)
{
    value->Clear();
    if (first->HeapCapacity())
    {
        std_vector_char_bnet_impl_StdAllocator_char_operator_assign(value, first);
        value->size = first->size;
    }
    else
    {
        bnet_impl_detail_FixedString_Append_10_uint64(value, first->inlineData, first->size);
    }
    first->Clear();
    std_Adjust_heap_FixedString(first, 0, last - first, less);
}
}   // namespace ns_std_Pop_heap_FixedString

// @f4 0x14263aa10
// A 48-byte heap element (its layout is used only by the pop step).
struct HeapEntry
{
    char m_pad[0x30];
};

// The pop step; its third argument is the value-type tag pointer (always null), as in the standard library's heap code.
void std_Pop_heap_0_FixedString(HeapEntry* first, HeapEntry* last, HeapEntry* valueTypeTag);

// src: reasoned name (std::_Sort_heap shape): pops the heap's top to the back until one element is left.
void SortHeapEntries(HeapEntry* first, HeapEntry* last)
{
    for (; 1 < last - first; --last)
        std_Pop_heap_0_FixedString(first, last, 0);
}

// @f4 0x14263aab0
namespace ns_std_vector_Umove_FixedString_10 {
struct Tag
{
};
void std_Uninit_move_FixedString_10(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_FixedString_10(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_FixedString_10(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_FixedString_10

// @f4 0x14263ab00
namespace ns_std_Unguarded_partition_FixedString {
// src: PDB 1.10.155 - bnet::_impl::FixedString<10,1,1,StdAllocator<char> >
struct GameString
{
    char* m_begin;        // m_dynamicBuffer._Myfirst, 0x00
    char* m_last;         // m_dynamicBuffer._Mylast, 0x08
    char* m_end;          // m_dynamicBuffer._Myend, 0x10
    size_t m_length;      // 0x18
    char m_buffer[16];    // 0x20

    const char* data() const { return m_end == m_begin ? m_buffer : m_begin; }
    size_t size() const { return m_length; }
};

extern "C"
{
    int bnet_impl_StringUtil_Compare_char_uint64(const char* a, const char* b, size_t count);
    void std_Median_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(GameString* first, GameString* mid, GameString* last);
    void std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(GameString* a, GameString* b);
}

// src: PDB 1.10.155 - the sort predicate compares string contents.
struct StringLess
{
    bool operator()(const GameString& a, const GameString& b) const
    {
        return bnet_impl_StringUtil_Compare_char_uint64(a.data(), b.data(),
                    (std::min)(a.size() + 1, b.size() + 1)) < 0;
    }
};

// src: PDB 1.10.155 - std::_Unguarded_partition for FixedString iterators.
void* std_Unguarded_partition_FixedString(std::pair<GameString*, GameString*>* result,
                   GameString* first, GameString* last)
{
    GameString* mid = first + (last - first) / 2;
    std_Median_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(first, mid, last - 1);
    GameString* pfirst = mid;
    GameString* plast = pfirst + 1;
    StringLess pred;

    while (first < pfirst && !pred(*(pfirst - 1), *pfirst)
                          && !pred(*pfirst, *(pfirst - 1)))
        --pfirst;

    while (plast < last && !pred(*plast, *pfirst)
                        && !pred(*pfirst, *plast))
        ++plast;

    GameString* gfirst = plast;
    GameString* glast = pfirst;

    for (;;)
    {
        for (; gfirst < last; ++gfirst)
        {
            if (!pred(*pfirst, *gfirst))
            {
                if (pred(*gfirst, *pfirst))
                    break;
                GameString* swapWith = plast++;
                std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(swapWith, gfirst);
            }
        }

        for (; first < glast; --glast)
        {
            if (!pred(*(glast - 1), *pfirst))
            {
                if (pred(*pfirst, *(glast - 1)))
                    break;
                std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(--pfirst, glast - 1);
            }
        }

        if (glast == first && gfirst == last)
        {
            result->first = pfirst;
            result->second = plast;
            return result;
        }

        if (glast == first)
        {
            if (plast != gfirst)
                std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(pfirst, plast);
            ++plast;
            GameString* swapLast = gfirst;
            GameString* swapFirst = pfirst;
            ++pfirst;
            ++gfirst;
            std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(swapFirst, swapLast);
        }
        else if (gfirst == last)
        {
            if (--glast != --pfirst)
                std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(glast, pfirst);
            std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(pfirst, --plast);
        }
        else
        {
            std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(gfirst++, --glast);
        }
    }
}
}   // namespace ns_std_Unguarded_partition_FixedString

// @f4 0x14263af20
namespace ns_std_Uninit_move_FixedString_10 {
void bnet_impl_detail_FixedString_ctor_char_10(void* dst, void* src);
extern "C" void std_Wrap_alloc_destroy_FixedString_10(void* alloc, void* elem);

struct Elem {
    uint8_t data[0x30];
    __forceinline Elem(Elem& other) { bnet_impl_detail_FixedString_ctor_char_10(this, &other); }
};

struct Alloc {
    void destroy(Elem* p) { std_Wrap_alloc_destroy_FixedString_10(this, p); }
};

Elem* std_Uninit_move_FixedString_10(Elem* first, Elem* last, Elem* dest, Alloc& alloc) {
    Elem* next = dest;
    try {
        for (; first != last; ++dest, ++first) {
            ::new (dest) Elem(*first);
        }
    } catch (...) {
        for (; next != dest; ++next) {
            alloc.destroy(next);
        }
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_move_FixedString_10

// @f4 0x14263af80
namespace ns_std_Uninitialized_move_FixedString_10 {
// std_Uninitialized_move_FixedString_10: passes its four arguments on to std_Uninit_move_FixedString_10 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_FixedString_10(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_FixedString_10(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_FixedString_10(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_FixedString_10

// @f4 0x14263afd0
namespace ns_std_Wrap_alloc_construct_FixedString_10 {
// src: placeholder name std_Wrap_alloc_construct_FixedString_10 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_impl_detail_FixedString_ctor_char_10(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_impl_detail_FixedString_ctor_char_10(this, &other); }
};

void std_Wrap_alloc_construct_FixedString_10(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_std_Wrap_alloc_construct_FixedString_10

// @f4 0x14263b000
namespace ns_std_allocator_traits_construct_FixedString_10 {
// src: placeholder name std_allocator_traits_construct_FixedString_10 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_impl_detail_FixedString_ctor_char_10(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_impl_detail_FixedString_ctor_char_10(this, &other); }
};

void std_allocator_traits_construct_FixedString_10(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_std_allocator_traits_construct_FixedString_10

// @f4 0x14263c0a0
namespace ns_std_vector_Grow_to_FixedString_10 {
struct Elem { uint64_t a, b, c, d, e, f; };
struct Vec {
    Elem* first;
    Elem* last;
    Elem* endCap;
    size_t std_vector_Grow_to_FixedString_10(size_t count) const;
};
size_t Vec::std_vector_Grow_to_FixedString_10(size_t count) const {
    size_t cap = (size_t)(endCap - first);
    size_t maxSz = 0x555555555555555ULL;
    cap = (maxSz - (cap >> 1) < cap) ? 0 : (cap + (cap >> 1));
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace ns_std_vector_Grow_to_FixedString_10

// @f4 0x14263c100
namespace ns_std_vector_Inside_FixedString_10 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_FixedString_10(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_FixedString_10

// @f4 0x14263c120
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_FixedString_10()
{
}

// @f4 0x14263c130
namespace ns_std_vector_Reallocate_FixedString_10 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct SmallString {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[10];
    ~SmallString() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
};
static_assert(sizeof(SmallString) == 48, "fixed string stride");
struct StringAllocator {};
struct MoveTag {};
SmallString* std_Uninit_move_FixedString_10(SmallString* first, SmallString* last,
    SmallString* destination, StringAllocator& alloc, SmallString*, MoveTag);

inline SmallString* MoveRange(SmallString* begin, SmallString* end, SmallString* out) {
    StringAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_FixedString_10(begin,end,out,alloc,nullptr,tag);
}
struct FixedStringVector {
    SmallString* first;
    SmallString* last;
    SmallString* limit;
    void std_vector_Reallocate_FixedString_10(size_t count);
};
// src: the move helper calls the bound bnet fixed string constructor for ten inline characters.
void FixedStringVector::std_vector_Reallocate_FixedString_10(size_t count) {
    typedef SmallString String;
    String* replacement = static_cast<String*>(bnet_impl_Memory_s_allocator(count * sizeof(String)));
    try {
        MoveRange(first,last,replacement);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        String* stop = last;
        for (String* item = first; item != stop; ++item)
            if (item) item->~String();
        bnet_impl_detail_ToValue_ctor_helper(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace ns_std_vector_Reallocate_FixedString_10

// @f4 0x14263c240
namespace ns_std_vector_Reserve_FixedString_10 {
// std::vector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char>>,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char>>>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_Vector {
    // bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char>>,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char>>>: 48 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[48];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_FixedString_10(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_FixedString_10(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_FixedString_10(std_vector_Grow_to_FixedString_10(size() + count));
    }
}
}   // namespace ns_std_vector_Reserve_FixedString_10

// @f4 0x14263c310
// std_vector_Xlen_FixedString_10: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_FixedString_10()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x14263c590
namespace ns_std_vector_push_back_FixedString_10 {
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
class bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_Vector {
public:
    Element* first;
    Element* last;
    Element* limit;

    void _Reserve(size_t extra);
    void push_back(Element&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_Vector::push_back(Element&& entry)
{
    std::allocator<Element> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace ns_std_vector_push_back_FixedString_10

// @f4 0x14263c660
namespace ns_std_vector_reserve_FixedString_10 {
struct Item {
    uint8_t data[0x30];
};

extern "C" void __fastcall std_vector_Reallocate_FixedString_10(void* v, size_t n);


struct Vec {
    Item* first;
    Item* last;
    Item* end;

    // src: reasoned name
    void Reserve(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void Vec::Reserve(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x555555555555555ull) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_FixedString_10(this, n);
    }
}
}   // namespace ns_std_vector_reserve_FixedString_10

// @f4 0x14263fdf0
namespace ns_sha256_init {
struct sha256_state {
    unsigned long long length;
    unsigned int state[8];
    unsigned int curlen;
};

extern void crypt_argchk(const char*, const char*, int);

void __fastcall LocalFn(sha256_state* md) {
    if (!md) {
        crypt_argchk("md != NULL", "src\\hashes\\sha2\\sha256.c", 0xd0);
    }
    md->curlen = 0;
    md->length = 0;
    md->state[0] = 0x6a09e667u;
    md->state[1] = 0xbb67ae85u;
    md->state[2] = 0x3c6ef372u;
    md->state[3] = 0xa54ff53au;
    md->state[4] = 0x510e527fu;
    md->state[5] = 0x9b05688cu;
    md->state[6] = 0x1f83d9abu;
    md->state[7] = 0x5be0cd19u;
}
}   // namespace ns_sha256_init

// @f4 0x14263fe60
namespace ns_sha256_process {
// src: reasoned  (libtomcrypt sha256_process)
struct sha256_state {
    unsigned __int64 length;
    unsigned int state[8];
    unsigned int curlen;
    unsigned char buf[64];
};
union hash_state {
    sha256_state sha256;
    unsigned char pad[0x110];
};
void crypt_argchk(const char* expr, const char* file, int line);
int sha256_compress(hash_state* md, const unsigned char* buf);

int sha256_process(hash_state* md, const unsigned char* in, unsigned long inlen)
{
    int err;
    if (md == 0)
        crypt_argchk("md != NULL", "src" "\x5c" "hashes" "\x5c" "sha2" "\x5c" "sha256.c", 0xe6);
    if (in == 0)
        crypt_argchk("in != NULL", "src" "\x5c" "hashes" "\x5c" "sha2" "\x5c" "sha256.c", 0xe6);
    if (md->sha256.curlen > sizeof(md->sha256.buf))
        return 16;
    if ((md->sha256.length + inlen) < md->sha256.length)
        return 25;
    while (inlen > 0) {
        if (md->sha256.curlen == 0 && inlen >= 64) {
            if ((err = sha256_compress(md, in)) != 0)
                return err;
            md->sha256.length += 64 * 8;
            in += 64;
            inlen -= 64;
        } else {
            unsigned long n = 64 - md->sha256.curlen;
            if (inlen < n)
                n = inlen;
            memcpy(md->sha256.buf + md->sha256.curlen, in, n);
            md->sha256.curlen += n;
            in += n;
            inlen -= n;
            if (md->sha256.curlen == 64) {
                if ((err = sha256_compress(md, md->sha256.buf)) != 0)
                    return err;
                md->sha256.length += 64 * 8;
                md->sha256.curlen = 0;
            }
        }
    }
    return 0;
}
}   // namespace ns_sha256_process

// @f4 0x14263ff90
#pragma push_macro("LTC_ARGCHK")
#pragma push_macro("STORE32H")
#pragma push_macro("STORE64H")
namespace ns_sha256_done {
// LibTomCrypt SHA-256 finalisation.
// src: strings in the executable ("src\hashes\sha2\sha256.c", "md != NULL", "out != NULL").

struct sha256_state
{
    unsigned __int64 length;     // 00 total message length in bits
    unsigned int state[8];       // 08
    unsigned int curlen;         // 28 bytes currently in buf
    unsigned char buf[64];       // 2C
};

union hash_state
{
    sha256_state sha256;
};

void crypt_argchk(const char* expression, const char* file, int line);  // crypt_argchk
int sha256_compress(hash_state* md, unsigned char* block);                // sha256_compress

enum
{
    CRYPT_OK = 0,
    CRYPT_INVALID_ARG = 16
};

// The original passes __LINE__ of sha256.c; the line numbers are written out here.
#define LTC_ARGCHK(x, line) if (!(x)) { crypt_argchk(#x, "src\\hashes\\sha2\\sha256.c", line); }

#define STORE32H(x, y) { (y)[0] = (unsigned char)(((x) >> 24) & 255); (y)[1] = (unsigned char)(((x) >> 16) & 255); (y)[2] = (unsigned char)(((x) >> 8) & 255); (y)[3] = (unsigned char)((x) & 255); }

#define STORE64H(x, y) { (y)[0] = (unsigned char)(((x) >> 56) & 255); (y)[1] = (unsigned char)(((x) >> 48) & 255); (y)[2] = (unsigned char)(((x) >> 40) & 255); (y)[3] = (unsigned char)(((x) >> 32) & 255); (y)[4] = (unsigned char)(((x) >> 24) & 255); (y)[5] = (unsigned char)(((x) >> 16) & 255); (y)[6] = (unsigned char)(((x) >> 8) & 255); (y)[7] = (unsigned char)((x) & 255); }

// Pads the message, compresses the last block and writes the 32-byte digest to out.
int sha256_done(hash_state* md, unsigned char* out)
{
    int i;

    LTC_ARGCHK(md != NULL, 242);
    LTC_ARGCHK(out != NULL, 243);

    if (md->sha256.curlen >= sizeof(md->sha256.buf)) {
        return CRYPT_INVALID_ARG;
    }

    // increase the length of the message
    md->sha256.length += md->sha256.curlen * 8;

    // append the '1' bit
    md->sha256.buf[md->sha256.curlen++] = (unsigned char)0x80;

    // if the length is above 56 bytes, pad with zeros and compress first
    if (md->sha256.curlen > 56) {
        while (md->sha256.curlen < 64) {
            md->sha256.buf[md->sha256.curlen++] = (unsigned char)0;
        }
        sha256_compress(md, md->sha256.buf);
        md->sha256.curlen = 0;
    }

    // pad up to 56 bytes of zeros
    while (md->sha256.curlen < 56) {
        md->sha256.buf[md->sha256.curlen++] = (unsigned char)0;
    }

    // store length
    STORE64H(md->sha256.length, md->sha256.buf + 56);
    sha256_compress(md, md->sha256.buf);

    // copy output
    for (i = 0; i < 8; i++) {
        STORE32H(md->sha256.state[i], out + (4 * i));
    }
    return CRYPT_OK;
}
}   // namespace ns_sha256_done
#pragma pop_macro("LTC_ARGCHK")
#pragma pop_macro("STORE32H")
#pragma pop_macro("STORE64H")

// @f4 0x142641bb0
namespace ns_sha224_init {
struct sha256_state {
    unsigned long long length;
    unsigned int state[8];
    unsigned int curlen;
};

extern void crypt_argchk(const char*, const char*, int);

void __fastcall LocalFn(sha256_state* md) {
    if (!md) {
        crypt_argchk("md != NULL", "src\\hashes\\sha2\\sha224.c", 0x2e);
    }
    md->curlen = 0;
    md->length = 0;
    md->state[0] = 0xc1059ed8u;
    md->state[1] = 0x367cd507u;
    md->state[2] = 0x3070dd17u;
    md->state[3] = 0xf70e5939u;
    md->state[4] = 0xffc00b31u;
    md->state[5] = 0x68581511u;
    md->state[6] = 0x64f98fa7u;
    md->state[7] = 0xbefa4fa4u;
}
}   // namespace ns_sha224_init

// @f4 0x142641e00
namespace ns_sha1_init {
extern "C" void crypt_argchk(const char* msg, const char* file, int line);
extern "C" const char str_src_hashes_sha1_c[];
extern "C" const char str_md_NULL[];

struct Sha1Ctx {
    uint64_t count;
    uint32_t state[5];
    uint32_t unk1c;
};

extern "C" void sha1_init(Sha1Ctx* md)
{
    if (md == nullptr) {
        crypt_argchk(str_md_NULL, str_src_hashes_sha1_c, 0xa7);
    }
    md->state[0] = 0x67452301U;
    md->state[1] = 0xefcdab89U;
    md->state[2] = 0x98badcfeU;
    md->state[3] = 0x10325476U;
    md->state[4] = 0xc3d2e1f0U;
    md->unk1c = 0;
    md->count = 0;
}
}   // namespace ns_sha1_init

// @f4 0x142641e60
namespace ns_sha1_process {
// src: reasoned  (libtomcrypt sha1_process)
struct sha1_state {
    unsigned __int64 length;
    unsigned int state[5];
    unsigned int curlen;
    unsigned char buf[64];
};
union hash_state {
    sha1_state sha1;
    unsigned char pad[0x110];
};
void crypt_argchk(const char* expr, const char* file, int line);
int sha1_compress(hash_state* md, const unsigned char* buf);

int sha1_process(hash_state* md, const unsigned char* in, unsigned long inlen)
{
    int err;
    if (md == 0)
        crypt_argchk("md != NULL", "src" "\x5c" "hashes" "\x5c" "sha1.c", 0xb9);
    if (in == 0)
        crypt_argchk("in != NULL", "src" "\x5c" "hashes" "\x5c" "sha1.c", 0xb9);
    if (md->sha1.curlen > sizeof(md->sha1.buf))
        return 16;
    if ((md->sha1.length + inlen) < md->sha1.length)
        return 25;
    while (inlen > 0) {
        if (md->sha1.curlen == 0 && inlen >= 64) {
            if ((err = sha1_compress(md, in)) != 0)
                return err;
            md->sha1.length += 64 * 8;
            in += 64;
            inlen -= 64;
        } else {
            unsigned long n = 64 - md->sha1.curlen;
            if (inlen < n)
                n = inlen;
            memcpy(md->sha1.buf + md->sha1.curlen, in, n);
            md->sha1.curlen += n;
            in += n;
            inlen -= n;
            if (md->sha1.curlen == 64) {
                if ((err = sha1_compress(md, md->sha1.buf)) != 0)
                    return err;
                md->sha1.length += 64 * 8;
                md->sha1.curlen = 0;
            }
        }
    }
    return 0;
}
}   // namespace ns_sha1_process

// @f4 0x142641f90
namespace ns_sha1_done {
// src: PC_PDB_2019 0x142641f90 (declaration types; members are read and written at byte offsets)

extern uint8_t str_md_NULL[];
extern uint8_t str_out_NULL[];
extern uint8_t str_src_hashes_sha1_c[];
void sha1_compress(uint64_t, uint64_t);
void crypt_argchk(uint8_t*, uint8_t*, uint32_t);

uint32_t sha1_done(uint64_t a0, uint64_t a1)
{
    uint64_t v0;
    uint64_t v1;
    uint32_t v2;
    uint32_t v3;
    uint32_t t0;
    uint32_t t1;
    if ((a0 == (uint64_t)0)) {
        crypt_argchk(str_md_NULL, str_src_hashes_sha1_c, 0xc5);
        v0 = (uint64_t)0;
    } else {
        v0 = a0;
    }
    if ((a1 == (uint64_t)0)) {
        crypt_argchk(str_out_NULL, str_src_hashes_sha1_c, 0xc6);
        v1 = (uint64_t)0;
    } else {
        v1 = a1;
    }
    t0 = *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c);
    if ((t0 >= 0x40)) {
        return 0x10;
    } else {
        *(uint64_t*)((uint8_t*)(uint8_t*)v0) = (*(uint64_t*)((uint8_t*)(uint8_t*)v0) + (uint64_t)(t0 * 8));
        *(uint8_t*)(((uint8_t*)(uint8_t*)t0 + v0) + 0x20) = (uint8_t)0x80;
        *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) + 1);
        t1 = *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c);
        if ((t1 > 0x38)) {
            if ((t1 < 0x40)) {
                v2 = t1;
                do {
                    *(uint8_t*)(((uint8_t*)(uint8_t*)v2 + v0) + 0x20) = (uint8_t)0x0;
                    *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) + 1);
                    v2 = *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c);
                } while ((v2 < 0x40));
                v3 = v2;
            } else {
                v3 = t1;
            }
            sha1_compress(v0, (v0 + (uint64_t)0x20));
            *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) = 0;
        }
        if ((*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) < 0x38)) {
            do {
                *(uint8_t*)(((uint8_t*)(uint8_t*)*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) + v0) + 0x20) = (uint8_t)0x0;
                *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) + 1);
            } while ((*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x1c) < 0x38));
        }
        *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x58) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x7);
        *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x59) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x6);
        *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x5a) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x5);
        *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x5b) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x4);
        *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x5c) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x3);
        *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x5d) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x2);
        *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x5e) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x1);
        *(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x5f) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0);
        sha1_compress(v0, (v0 + (uint64_t)0x20));
        *(uint8_t*)((uint8_t*)(uint8_t*)v1) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0xb);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x1) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0xa);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x2) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x9);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x3) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x8);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x4) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0xf);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x5) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0xe);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x6) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0xd);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x7) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0xc);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x8) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x13);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x9) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x12);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0xa) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x11);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0xb) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x10);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0xc) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x17);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0xd) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x16);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0xe) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x15);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0xf) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x14);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x1b);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x11) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x1a);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x12) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x19);
        *(uint8_t*)((uint8_t*)(uint8_t*)v1 + 0x13) = (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)v0 + 0x18);
        return 0;
    }
}
}   // namespace ns_sha1_done

// @f4 0x1426426c0
// Reasoned: formats into a 1024-byte buffer.
int vsnprintf_s_1024(char* buffer, size_t count, const char* format, va_list args)
{
    return _vsnprintf_s(buffer, 0x400, count, format, args);
}

// @f4 0x1426427a0
// src: reasoned - atomically stores a 64-bit value and returns the supplied value.
__int64 ExchangeAndReturnValue(volatile __int64* destination, __int64 value)
{
    _InterlockedExchange64(destination, value);
    return value;
}

// @f4 0x142642920
namespace ns_std_Atomic_compare_exchange_strong_8 {
extern const std::memory_order std_Memory_order_upper_bound_Upper[6][6];

static inline std::memory_order UpperBound(std::memory_order o1, std::memory_order o2)
{
    if ((o1 < 0) || (o1 >= 6) || (o2 < 0) || (o2 >= 6))
        return std::memory_order_seq_cst;
    return std_Memory_order_upper_bound_Upper[o1][o2];
}

int std_Atomic_compare_exchange_strong_8(volatile unsigned long long* _Tgt, unsigned long long* _Exp,
    unsigned long long _Value, std::memory_order _Order1, std::memory_order _Order2)
{
    switch (UpperBound(_Order1, _Order2))
    {
    case std::memory_order_relaxed:
        return std::_Compare_exchange_relaxed_8(_Tgt, _Exp, _Value);
    case std::memory_order_consume:
    case std::memory_order_acquire:
        return std::_Compare_exchange_acquire_8(_Tgt, _Exp, _Value);
    case std::memory_order_release:
        return std::_Compare_exchange_release_8(_Tgt, _Exp, _Value);
    case std::memory_order_acq_rel:
    case std::memory_order_seq_cst:
        return std::_Compare_exchange_seq_cst_8(_Tgt, _Exp, _Value);
    default:
        return 0;
    }
}
}   // namespace ns_std_Atomic_compare_exchange_strong_8

// @f4 0x142642ad0
namespace ns_std_atomic_compare_exchange_strong_explicit {
extern const wchar_t str_C_Program_Files_x86_Microsoft[];

extern const std::memory_order std_Memory_order_upper_bound_Upper[6][6];

bool std_atomic_compare_exchange_strong_explicit(std::atomic_llong* target, long long* expected, long long desired,
                   std::memory_order successOrder, std::memory_order failureOrder)
{
    if (failureOrder == std::memory_order_release)
        _wassert(L"_Order2 != memory_order_release", str_C_Program_Files_x86_Microsoft, 785);
    if (failureOrder == std::memory_order_acq_rel)
        _wassert(L"_Order2 != memory_order_acq_rel", str_C_Program_Files_x86_Microsoft, 786);
    if (failureOrder > successOrder)
        _wassert(L"_Order2 <= _Order1", str_C_Program_Files_x86_Microsoft, 787);

    unsigned long long observed = *expected;
    std::memory_order order;
    if (successOrder < 0 || successOrder > std::memory_order_seq_cst ||
        failureOrder < 0 || failureOrder > std::memory_order_seq_cst)
        order = std::memory_order_seq_cst;
    else
        order = std_Memory_order_upper_bound_Upper[successOrder][failureOrder];

    unsigned long long* storage = &target->_My_val;
    int exchanged;
    switch (order) {
    case std::memory_order_relaxed:
        exchanged = std::_Compare_exchange_relaxed_8(storage, &observed, desired);
        break;
    case std::memory_order_consume:
    case std::memory_order_acquire:
        exchanged = std::_Compare_exchange_acquire_8(storage, &observed, desired);
        break;
    case std::memory_order_release:
        exchanged = std::_Compare_exchange_release_8(storage, &observed, desired);
        break;
    case std::memory_order_acq_rel:
    case std::memory_order_seq_cst:
        exchanged = std::_Compare_exchange_seq_cst_8(storage, &observed, desired);
        break;
    default:
        exchanged = 0;
    }

    *expected = static_cast<long long>(observed);
    return exchanged ? true : false;
}
}   // namespace ns_std_atomic_compare_exchange_strong_explicit

// @f4 0x142642c30
void std_atomic_compare_exchange_strong_explicit(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

void std_atomic_ullong_compare_exchange_strong(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	std_atomic_compare_exchange_strong_explicit(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg3);
}

// @f4 0x1426438d0
// Returns its argument unchanged.
void* std_forward_detail_2048(void* object)
{
    return object;
}

// @f4 0x1426438e0
void* std_forward_wchar_t(void* value)
{
    return value;
}

// @f4 0x1426438f0
// Returns its argument unchanged.
void* std_move_bnet_ConnectionInfo_PlatformInfo(void* object)
{
    return object;
}

// @f4 0x142643900
// Returns its argument unchanged.
void* std_move_bnet_ConnectionInfo_Server(void* object)
{
    return object;
}

// @f4 0x142643910
// Returns its argument unchanged.
void* std_move_bnet_impl_FixedString_2048_1_1_bnet_impl_StdAllocator_char(void* object)
{
    return object;
}

// @f4 0x142643920
// Returns its argument unchanged.
void* std_move_bnet_impl_FixedWString_128_1_1_bnet_impl_StdAllocator_wchar_t(void* object)
{
    return object;
}

// @f4 0x142643930
// Returns its argument unchanged.
void* std_move_bnet_NetString_128_1_1(void* object)
{
    return object;
}

// @f4 0x142645e40
namespace ns_std_Destroy_range_bnet_NetworkLoop_Connection {
void bnet_HttpConnection_dtor(void*);
void bnet_ConnectionInfo_Server_dtor(void*);

struct ConnectionPart0 {
	char data[0xa68];
	~ConnectionPart0() { bnet_ConnectionInfo_Server_dtor(this); }
};

struct ConnectionPart1 {
	char data[0x18];
	~ConnectionPart1() { bnet_HttpConnection_dtor(this); }
};

struct Connection {
	ConnectionPart0 part0;
	ConnectionPart1 part1;
};

void std_Destroy_range_bnet_NetworkLoop_Connection(Connection* first, Connection* last)
{
	for (Connection* current = first; current != last; ++current) {
		if (current)
			current->~Connection();
	}
}
}   // namespace ns_std_Destroy_range_bnet_NetworkLoop_Connection

// @f4 0x142645ea0
namespace ns_std_Destroy_range_NetworkLoop_Connection_Nonscalar_ptr_iterator_tag {
void bnet_HttpConnection_dtor(void* part);
void bnet_ConnectionInfo_Server_dtor(void* base);

struct Base
{
    uint64_t unk00[0x14d];

    ~Base()
    {
        bnet_ConnectionInfo_Server_dtor(this);
    }
};

struct Part
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;

    ~Part()
    {
        bnet_HttpConnection_dtor(this);
    }
};

struct Element : Base
{
    Part part;
};

// src: reasoned name 0x142645ea0
void std_Destroy_range_NetworkLoop_Connection_Nonscalar_ptr_iterator_tag(Element* first, Element* last)
{
    for (; first != last; ++first)
    {
        if (first != 0)
        {
            first->~Element();
        }
    }
}
}   // namespace ns_std_Destroy_range_NetworkLoop_Connection_Nonscalar_ptr_iterator_tag

// @f4 0x142645f10
class Member_bnet_HttpConnection_dtor
{
public:
    ~Member_bnet_HttpConnection_dtor();
    char data[0x10];
};

class Base_bnet_ConnectionInfo_Server_dtor
{
public:
    ~Base_bnet_ConnectionInfo_Server_dtor();
    char data[0xa68];
};

class Derived : public Base_bnet_ConnectionInfo_Server_dtor
{
public:
    Member_bnet_HttpConnection_dtor member;
};

void std_Alloc_destroy_Fn_NetworkLoop(void* unused1, void* unused2, Derived* p)
{
    if (p)
        p->~Derived();
}

// @f4 0x142645f50
namespace ns_std_Alloc_construct_Fn_NetworkLoop {
void bnet_ConnectionInfo_Server_ctor(void*, void*);
void bnet_HttpConnection_ctor(void*, void*);
void FUN_cleanup_base(void*);
void FUN_cleanup_member(void*);

struct Base
{
    Base(void* source) { bnet_ConnectionInfo_Server_ctor(this, source); }
    ~Base() { FUN_cleanup_base(this); }
};

struct Member
{
    Member(void* target, void* source) { bnet_HttpConnection_ctor(target, source); }
    ~Member() { FUN_cleanup_member(this); }
};

struct Connection
{
    Base base; // +0x0
    uint8_t pad[0xa67]; // +0x8
    Member member; // +0xa68

    Connection(Connection* target, Connection* source) : base(source), member(&target->member, &source->member) {}
};

void std_Alloc_construct_Fn_NetworkLoop(int, void*, Connection* target, Connection* source)
{
    ::new (target) Connection(target, source);
}
}   // namespace ns_std_Alloc_construct_Fn_NetworkLoop

// @f4 0x142645fc0
namespace ns_std_vector_Umove_NetworkLoop {
struct Tag
{
};
void std_Uninit_move_NetworkLoop(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_NetworkLoop(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_NetworkLoop(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_NetworkLoop

// @f4 0x142646000
namespace ns_std_Uninit_move_NetworkLoop {
// std::_Uninit_move<bnet::NetworkLoop::Connection *, bnet::NetworkLoop::Connection *,
//     bnet::_impl::StdAllocator<bnet::NetworkLoop::Connection>,
//     bnet::NetworkLoop::Connection>(...)  // src: PDB 1.10.155
//
// Copies a range of Connection objects into raw storage. A Connection is a
// 0xa68-byte ConnectionInfo::Server followed by an 0x18-byte HttpConnection, and
// both members own resources, so an element is copy-constructed member by member
// and the members already standing are torn down if a later one cannot be built.
//
// Each member type is named after the constructor that builds it, so a copy of
// one member is a call to that address.

// bnet::ConnectionInfo::Server  // src: PDB 1.10.155
struct _bnet_ConnectionInfo_Server_ctor_Server
{
    unsigned char bytes[0xa68];

    _bnet_ConnectionInfo_Server_ctor_Server(const _bnet_ConnectionInfo_Server_ctor_Server &);
    ~_bnet_ConnectionInfo_Server_ctor_Server();
};

// bnet::HttpConnection  // src: PDB 1.10.155
struct _bnet_HttpConnection_ctor_HttpConnection
{
    unsigned char bytes[0x18];

    _bnet_HttpConnection_ctor_HttpConnection(const _bnet_HttpConnection_ctor_HttpConnection &);
    ~_bnet_HttpConnection_ctor_HttpConnection();
};

struct Connection
{
    _bnet_ConnectionInfo_Server_ctor_Server server;
    _bnet_HttpConnection_ctor_HttpConnection http;
};

// the allocator's destroy of one element that is already built
void std_Wrap_alloc_destroy_NetworkLoop(void *allocator, Connection *element);

Connection *std_Uninit_move_NetworkLoop(Connection *first, Connection *last, Connection *dest, void *allocator)
{
    Connection *next = dest;   // first element not yet built, for the cleanup below

    try
    {
        for (; first != last; ++dest, ++first)
            ::new (dest) Connection(*first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            std_Wrap_alloc_destroy_NetworkLoop(allocator, next);
        throw;
    }

    return dest;
}
}   // namespace ns_std_Uninit_move_NetworkLoop

// @f4 0x142646080
namespace ns_std_Uninitialized_move_NetworkLoop {
// std_Uninitialized_move_NetworkLoop: passes its four arguments on to std_Uninit_move_NetworkLoop with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_NetworkLoop(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_NetworkLoop(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_NetworkLoop(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_NetworkLoop

// @f4 0x1426460c0
struct _bnet_ConnectionInfo_Server_ctor {
    _bnet_ConnectionInfo_Server_ctor(const _bnet_ConnectionInfo_Server_ctor& other);
    ~_bnet_ConnectionInfo_Server_ctor();
    uint8_t data[0xa68];
};

struct _bnet_HttpConnection_ctor {
    _bnet_HttpConnection_ctor(const _bnet_HttpConnection_ctor& other);
    uint8_t data[8];
};

struct CompositeRecord {
    _bnet_ConnectionInfo_Server_ctor head;
    _bnet_HttpConnection_ctor tail;
};

// src: reasoned name 0x1426460c0
void ConstructCompositeRecord(void* /*allocator*/, CompositeRecord* dst, const CompositeRecord& src) {
    new (dst) CompositeRecord(src);
}

// @f4 0x142646120
namespace ns_std_allocator_traits_construct_NetworkLoop {
class Base_bnet_ConnectionInfo_Server_ctor
{
public:
    Base_bnet_ConnectionInfo_Server_ctor(const Base_bnet_ConnectionInfo_Server_ctor& other);
    ~Base_bnet_ConnectionInfo_Server_ctor();
    char data[0xa68];
};

class Member_bnet_HttpConnection_ctor
{
public:
    Member_bnet_HttpConnection_ctor(const Member_bnet_HttpConnection_ctor& other);
    char data[0x20];
};

class Object : public Base_bnet_ConnectionInfo_Server_ctor
{
public:
    Object(const Object& other) : Base_bnet_ConnectionInfo_Server_ctor(other), member(other.member) {}
    Member_bnet_HttpConnection_ctor member;    // 0xa68
};

void std_allocator_traits_construct_NetworkLoop(void* unused, Object* dest, const Object& source)
{
    ::new (dest) Object(source);
}
}   // namespace ns_std_allocator_traits_construct_NetworkLoop

// @f4 0x142646180
namespace ns_std_Wrap_alloc_destroy_NetworkLoop {
// Destroys a NetworkLoop::Connection; the server part is a member at offset 0.

void bnet_HttpConnection_dtor(void* self);
void bnet_ConnectionInfo_Server_dtor(void* self);

namespace bnet
{
namespace ConnectionInfo
{
class Server
{
public:
    ~Server()
    {
        bnet_ConnectionInfo_Server_dtor(this);
    }
};
}

class HttpConnection
{
public:
    ~HttpConnection()
    {
        bnet_HttpConnection_dtor(this);
    }
};

namespace NetworkLoop
{
struct Connection
{
    ConnectionInfo::Server server;
    uint8_t unk_0000[0xa67];
    HttpConnection httpConnection;
};
}
}

void std_Wrap_alloc_destroy_NetworkLoop(void* self, bnet::NetworkLoop::Connection* connection)
{
    if (connection)
        connection->~Connection();
}
}   // namespace ns_std_Wrap_alloc_destroy_NetworkLoop

// @f4 0x1426461c0
namespace ns_std_allocator_traits_destroy_NetworkLoop {
extern void bnet_HttpConnection_dtor(void*);
extern void bnet_ConnectionInfo_Server_dtor(void*);

struct SubObject
{
    ~SubObject() { bnet_HttpConnection_dtor(this); }
};

struct BaseObject
{
    ~BaseObject() { bnet_ConnectionInfo_Server_dtor(this); }
};

struct Object : BaseObject
{
    uint8_t pad0[0xa68];
    SubObject sub;
    ~Object() { }
};

void std_allocator_traits_destroy_NetworkLoop(void* apFirst, Object* apObject)
{
    if (apObject == 0)
        return;
    apObject->~Object();
}
}   // namespace ns_std_allocator_traits_destroy_NetworkLoop

// @f4 0x142646520
void std_vector_Tidy_NetworkLoop();

void std_vector_dtor_NetworkLoop(void)
{
    std_vector_Tidy_NetworkLoop();
    return;
}

// @f4 0x1426472e0
namespace ns_std_vector_Destroy_NetworkLoop {
void bnet_HttpConnection_dtor(void* handles);
void bnet_ConnectionInfo_Server_dtor(void* request);

struct RequestBase
{
    char m_requestData[0xa68];   // three buffers at 0x0, 0x120 and 0x248, freed by its dtor
    ~RequestBase() { bnet_ConnectionInfo_Server_dtor(this); }
};

// WinHTTP handles, closed by its dtor
struct HttpHandles
{
    void* m_connection;
    void* m_request;
    void* m_session;
    ~HttpHandles() { bnet_HttpConnection_dtor(this); }
};

struct Request : RequestBase
{
    HttpHandles m_handles;
};

// Destroys the elements in [first, last) of an allocator-owned array (std _Destroy_range shape).
void std_vector_Destroy_NetworkLoop(void* allocator, Request* first, Request* last)
{
    for (Request* p = first; p != last; ++p)
        if (p)
            p->~Request();
}
}   // namespace ns_std_vector_Destroy_NetworkLoop

// @f4 0x142647350
namespace ns_std_vector_Grow_to_NetworkLoop {
struct EntryVectorStorage
{
    const char* begin;
    const char* end;
    const char* storageEnd;
};

size_t std_vector_Grow_to_NetworkLoop(const EntryVectorStorage* storage, size_t requestedCapacity)
{
    const size_t entrySize = 2688;
    const size_t maxCapacity = static_cast<size_t>(-1) / entrySize;
    size_t capacity = (storage->storageEnd - storage->begin) / static_cast<ptrdiff_t>(entrySize);
    const size_t half = capacity / 2;
    capacity = maxCapacity - half < capacity ? 0 : capacity + half;
    if (capacity < requestedCapacity)
        capacity = requestedCapacity;
    return capacity;
}
}   // namespace ns_std_vector_Grow_to_NetworkLoop

// @f4 0x1426473b0
namespace ns_std_vector_Inside_NetworkLoop {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_NetworkLoop(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_NetworkLoop

// @f4 0x1426473d0
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_NetworkLoop()
{
}

// @f4 0x1426473e0
namespace ns_std_vector_Reallocate_NetworkLoop {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {
struct ConnectionSettings {
    unsigned long long storage[333];
    void bnet_ConnectionInfo_Server_dtor();
    ~ConnectionSettings() { bnet_ConnectionInfo_Server_dtor(); }
};
struct ConnectionHandle {
    void* object;
    void* owner;
    bool active;
    void bnet_HttpConnection_dtor();
    ~ConnectionHandle() { bnet_HttpConnection_dtor(); }
};
struct NetworkLoop {
    struct Connection {
        ConnectionSettings settings;
        ConnectionHandle handle;
    };
};
}
typedef bnet::NetworkLoop::Connection Element;
static_assert(sizeof(Element) == 0xa80, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move_NetworkLoop(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_NetworkLoop(begin, end, out, alloc, nullptr, tag);
}
struct Vector {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_NetworkLoop(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector::std_vector_Reallocate_NetworkLoop(size_t count) {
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
}   // namespace ns_std_vector_Reallocate_NetworkLoop

// @f4 0x1426474f0
namespace ns_std_vector_Reserve_NetworkLoop {
// std::vector<bnet::NetworkLoop::Connection,bnet::_impl::StdAllocator<bnet::NetworkLoop::Connection>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_NetworkLoop_Connection_bnet_impl_StdAllocator_bnet_NetworkLoop_Connection_Vector {
    // bnet::NetworkLoop::Connection,bnet::_impl::StdAllocator<bnet::NetworkLoop::Connection>: 2688 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[2688];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_NetworkLoop(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_NetworkLoop(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_NetworkLoop_Connection_bnet_impl_StdAllocator_bnet_NetworkLoop_Connection_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_NetworkLoop(std_vector_Grow_to_NetworkLoop(size() + count));
    }
}
}   // namespace ns_std_vector_Reserve_NetworkLoop

// @f4 0x142647590
namespace ns_std_vector_Tidy_NetworkLoop {
extern "C" extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

void bnet_ConnectionInfo_Server_dtor(void*);
void bnet_HttpConnection_dtor(void*);

struct HttpHandles {
    void* handles[3];
    ~HttpHandles() {
        bnet_HttpConnection_dtor(this);
    }
};

struct HttpRequestItemBase {
    uint8_t data[0xa68];
    ~HttpRequestItemBase() {
        bnet_ConnectionInfo_Server_dtor(this);
    }
};

struct HttpRequestItem : HttpRequestItemBase {
    HttpHandles httpHandles;
};

struct HttpRequestArray {
    HttpRequestItem* first;
    HttpRequestItem* last;
    HttpRequestItem* end;
};

// src: reasoned name 0x142647590
void ClearHttpRequestArray(HttpRequestArray* arr) {
    if (arr->first) {
        HttpRequestItem* end = arr->last;
        for (HttpRequestItem* it = arr->first; it != end; ++it) {
            if (it) {
                it->~HttpRequestItem();
            }
        }
        bnet_impl_detail_ToValue_ctor_helper(arr->first);
        arr->first = 0;
        arr->last = 0;
        arr->end = 0;
    }
}
}   // namespace ns_std_vector_Tidy_NetworkLoop

// @f4 0x142647650
// std_vector_Xlen_NetworkLoop: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_NetworkLoop()
{
    std::_Xlength_error("vector<T> too long");
}

// @f4 0x142647770
namespace ns_std_vector_clear_NetworkLoop {
struct EntryDetails {
    uint64_t detailState[3];
    void bnet_HttpConnection_dtor();
};

struct Entry {
    std::aligned_storage<0xa68, 8>::type entryState;
    EntryDetails details;

    void bnet_ConnectionInfo_Server_dtor();
};

struct EntryArray {
    Entry* begin;
    Entry* end;
    Entry* allocationEnd;

    void std_vector_clear_NetworkLoop();
};

void EntryArray::std_vector_clear_NetworkLoop()
{
    Entry* last = end;
    Entry* entry = begin;
    while (entry != last) {
        if (entry) {
            entry->details.bnet_HttpConnection_dtor();
            entry->bnet_ConnectionInfo_Server_dtor();
        }
        ++entry;
    }
    end = begin;
}
}   // namespace ns_std_vector_clear_NetworkLoop

// @f4 0x142647a00
namespace ns_std_vector_push_back_NetworkLoop {
// src: vector reserve symbol and element constructors in the target.

namespace bnet {
struct ConnectionSettings {
    unsigned char storage[0xa68];
    void bnet_ConnectionInfo_Server_ctor(const ConnectionSettings& source);
    ConnectionSettings(const ConnectionSettings& source) { bnet_ConnectionInfo_Server_ctor(source); }
    void bnet_ConnectionInfo_Server_dtor();
    ~ConnectionSettings() { bnet_ConnectionInfo_Server_dtor(); }
};
struct ConnectionHandle {
    void* object;
    void* owner;
    bool active;
    void bnet_HttpConnection_ctor(ConnectionHandle& source);

};
struct NetworkLoop {
    struct Connection {
        ConnectionSettings settings;
        ConnectionHandle handle;
        Connection(Connection&& source)
            : settings(source.settings) { handle.bnet_HttpConnection_ctor(source.handle); }
    };
};
}
static_assert(sizeof(bnet::NetworkLoop::Connection) == 0xa80, "connection stride");

class bnet_NetworkLoop_Connection_bnet_impl_StdAllocator_bnet_NetworkLoop_Connection_Vector {
public:
    bnet::NetworkLoop::Connection* first;
    bnet::NetworkLoop::Connection* last;
    bnet::NetworkLoop::Connection* limit;

    void _Reserve(size_t extra);
    void push_back(bnet::NetworkLoop::Connection&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void bnet_NetworkLoop_Connection_bnet_impl_StdAllocator_bnet_NetworkLoop_Connection_Vector::push_back(bnet::NetworkLoop::Connection&& entry)
{
    std::allocator<bnet::NetworkLoop::Connection> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<bnet::NetworkLoop::Connection> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<bnet::NetworkLoop::Connection> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace ns_std_vector_push_back_NetworkLoop

// @f4 0x142647b10
namespace ns_std_vector_reserve_NetworkLoop {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

// Element size 2688 (0xa80): the span is divided by sizeof(T).
struct T179 {
    char pad1[2688];        // Q4 debt (element)
};

// Holder: element pointers at +0x00 and +0x10.
struct H179 {
    T179* f00;              // +0x00
    char pad1[8];           // Q4 debt (0x08-0x0f)
    T179* f10;              // +0x10
};

extern void std_vector_Reallocate_NetworkLoop(void*, uint64_t);

void std_vector_reserve_NetworkLoop(H179* p1, uint64_t count)
{
    uint64_t n = (uint64_t)(p1->f10 - p1->f00);
    if (n >= count) {
        return;
    }
    if (count > 0x18618618618618ull) {
        std::_Xlength_error("vector<T> too long");
    }
    std_vector_Reallocate_NetworkLoop(p1, count);
}
}   // namespace ns_std_vector_reserve_NetworkLoop

// @f4 0x142649b70
namespace ns_std_chrono_operator_eq_system_clock {
class NiObject {
public:
    bool std_chrono_operator_eq(const NiObject* other);

    void* vtable;
};

bool NiObject::std_chrono_operator_eq(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace ns_std_chrono_operator_eq_system_clock

// @f4 0x142649b80
namespace ns_std_chrono_operator_eq {
class NiObject {
public:
    bool IsSameAs(const NiObject* other);

    void* vtable;
};

bool NiObject::IsSameAs(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace ns_std_chrono_operator_eq

// @f4 0x142649b90
// A signed 64-bit value at +0x0.
struct Int64Value
{
	__int64 m_value;  // 00

	bool std_chrono_operator_ge(const Int64Value& a_other) const;
};

// True when this value is not below the other one.
bool Int64Value::std_chrono_operator_ge(const Int64Value& a_other) const
{
	return m_value >= a_other.m_value;
}

// @f4 0x142649f10
namespace ns_std_Ptr_base_bnet_InternalUser_Resetw_bnet_InternalUser_Ref_count_base {
struct RefCounted {
    virtual void FUN_00000000();
    virtual void FUN_00000008();
    uint32_t unk08;
    volatile long refCount;
};

struct Holder {
    void* ptr;
    RefCounted* ref;
};

extern "C" void std_Ptr_base_bnet_InternalUser_Resetw_bnet_InternalUser(Holder* self, void* ptr, RefCounted* ref)
{
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    RefCounted* old = self->ref;
    if (old != nullptr) {
        if (_InterlockedDecrement(&old->refCount) == 0) {
            old->FUN_00000008();
        }
    }
    self->ref = ref;
    self->ptr = ptr;
}
}   // namespace ns_std_Ptr_base_bnet_InternalUser_Resetw_bnet_InternalUser_Ref_count_base

// @f4 0x14264ac10
namespace ns_std_Ptr_base_bnet_InternalUser_Resetw {
struct CountedObject
{
    virtual void unknown000();
    virtual void unknown008();
    uint8_t unknown010[2];
    long refCount;
};

struct RefHolder
{
    CountedObject* object;
    CountedObject* previous;
};

void std_Ptr_base_bnet_InternalUser_Resetw(RefHolder* holder)
{
    CountedObject* object = holder->previous;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
    holder->previous = NULL;
    holder->object = NULL;
}
}   // namespace ns_std_Ptr_base_bnet_InternalUser_Resetw

// @f4 0x14264ac80
namespace ns_std_weak_ptr_bnet_InternalUser_reset {
struct CountedObject
{
    virtual void unknown000();
    virtual void unknown008();
    uint8_t unknown010[2];
    long refCount;
};

struct RefHolder
{
    CountedObject* object;
    CountedObject* previous;
};

void std_weak_ptr_bnet_InternalUser_reset(RefHolder* holder)
{
    CountedObject* object = holder->previous;
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
    holder->previous = NULL;
    holder->object = NULL;
}
}   // namespace ns_std_weak_ptr_bnet_InternalUser_reset

// @f4 0x14264aec0
namespace ns_std_chrono_duration_int64_std_ratio_1_1000000_count {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t std_chrono_duration_int64_std_ratio_1_1000000_count(const Object* object)
{
    return object->value;
}
}   // namespace ns_std_chrono_duration_int64_std_ratio_1_1000000_count

// @f4 0x14264b840
namespace ns_register_hash {
struct HashDescriptor {
    const char* name;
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
};

extern HashDescriptor hash_descriptor_2[32];

void crypt_argchk(const char* expr, const char* file, int line);

// src: LibTomCrypt src/misc/crypt/crypt_register_hash.c
int crypt_register_hash(const HashDescriptor* hash) {
    if (hash == 0) {
        crypt_argchk("hash != NULL", "src\\misc\\crypt\\crypt_register_hash.c", 0x1b);
    }
    for (int x = 0; x < 32; x++) {
        if (memcmp(&hash_descriptor_2[x], hash, sizeof(HashDescriptor)) == 0) {
            return x;
        }
    }
    for (int x = 0; x < 32; x++) {
        if (hash_descriptor_2[x].name == 0) {
            hash_descriptor_2[x] = *hash;
            return x;
        }
    }
    return -1;
}
}   // namespace ns_register_hash

// @f4 0x14264b990
// Reasoned: a 64-bit counter incremented atomically; returns the previous value.
struct std_atomic_ullong_operator_inc_Counter
{
    int64_t std_atomic_ullong_operator_inc();

    volatile int64_t value; // 0x00
};

int64_t std_atomic_ullong_operator_inc_Counter::std_atomic_ullong_operator_inc()
{
    return _InterlockedExchangeAdd64(&value, 1);
}

// @f4 0x14264b9b0
extern int32_t lambda_1472f570_operator_call_helper[];

// src: reasoned name (64-bit atomic fetch-add dispatched on memory order)
__int64 std_Atomic_fetch_add_8(__int64* target, __int64 value, int order)
{
    __int64 result;
    switch (order)
    {
    case 0:
        result = _InterlockedExchangeAdd64(target, value);
        break;
    case 1:
    case 2:
        result = _InterlockedExchangeAdd64(target, value);
        break;
    case 3:
        result = _InterlockedExchangeAdd64(target, value);
        break;
    case 4:
    case 5:
        result = _InterlockedExchangeAdd64(target, value);
        break;
    default:
        return 0;
    }
    return result;
}

// @f4 0x14264ba00
// Atomically adds to the value and returns its previous value.
int64_t std_Fetch_add_acquire_8(volatile int64_t* value, int64_t amount)
{
    return _InterlockedExchangeAdd64(value, amount);
}

// @f4 0x14264ba10
// Atomically adds to the value and returns its previous value.
int64_t std_Fetch_add_relaxed_8(volatile int64_t* value, int64_t amount)
{
    return _InterlockedExchangeAdd64(value, amount);
}

// @f4 0x14264ba20
// Atomically adds to the value and returns its previous value.
int64_t std_Fetch_add_release_8(volatile int64_t* value, int64_t amount)
{
    return _InterlockedExchangeAdd64(value, amount);
}

// @f4 0x14264ba30
__int64 std_Fetch_add_seq_cst_8(volatile __int64 *object, __int64 value) {
  return _InterlockedExchangeAdd64(object, value);
}

// @f4 0x14264ba40
// Atomically adds to the value and returns its previous value.
int64_t std_atomic_fetch_add(volatile int64_t* value, int64_t amount)
{
    return _InterlockedExchangeAdd64(value, amount);
}

// @f4 0x14264ba50
namespace ns_std_atomic_fetch_add_explicit_atomic_ullong {
// src: Visual C++ 2012 runtime headers (<xatomic.h>, std::_Atomic_fetch_add_8): adds `value` to *target with the
// requested memory order and returns the previous value (an invalid order returns 0).

std::_Uint8_t std_atomic_fetch_add_explicit_atomic_ullong(volatile std::_Uint8_t* target, std::_Uint8_t value, std::memory_order order)
{
    return std::_Atomic_fetch_add_8(target, value, order);
}
}   // namespace ns_std_atomic_fetch_add_explicit_atomic_ullong

// @f4 0x14264be00
namespace ns_std_shared_ptr_bnet_InternalUser_ctor {
extern "C" {
    void std_Ptr_base_bnet_InternalUser_Reset_bnet_InternalUser(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
};

TargetObject* std_shared_ptr_bnet_InternalUser_ctor(TargetObject* self) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;

    std_Ptr_base_bnet_InternalUser_Reset_bnet_InternalUser(self);

    return self;
}
}   // namespace ns_std_shared_ptr_bnet_InternalUser_ctor

// @f4 0x14264be20
namespace ns_std_weak_ptr_bnet_InternalUser_ctor {
struct RefCounted {
    void* vtable;
    uint8_t unk08[4];
    volatile long refCount;
};

struct Pair {
    void* ptr;
    RefCounted* ref;
};

extern "C" Pair* std_weak_ptr_bnet_InternalUser_ctor(Pair* self, Pair* src)
{
    self->ptr = nullptr;
    self->ref = nullptr;
    RefCounted* ref = src->ref;
    void* ptr = src->ptr;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    RefCounted* old = self->ref;
    if (old != nullptr) {
        if (_InterlockedDecrement(&old->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(*)(RefCounted*)>(vt[1])(old);
        }
    }
    self->ptr = ptr;
    self->ref = ref;
    return self;
}
}   // namespace ns_std_weak_ptr_bnet_InternalUser_ctor

// @f4 0x14264be80
namespace ns_std_Ptr_base_bnet_InternalUser_Reset_bnet_InternalUser {
struct Obj;

struct RefBase
{
    void* vtable;
    volatile long uses;         // 0x08
};

struct PtrBase
{
    void std_Ptr_base_bnet_InternalUser_Reset_bnet_InternalUser(const PtrBase& other, bool doThrow);
    void std_Ptr_base_bnet_InternalUser_Reset0(Obj* ptr, RefBase* rep);

    Obj* ptr;
    RefBase* rep;
};

void PtrBase::std_Ptr_base_bnet_InternalUser_Reset_bnet_InternalUser(const PtrBase& other, bool doThrow)
{
    Obj* otherPtr = other.ptr;
    RefBase* otherRep = other.rep;
    if (otherRep)
    {
        long count = otherRep->uses;
        while (count != 0)
        {
            if (_InterlockedCompareExchange(&otherRep->uses, count + 1, count) == count)
            {
                std_Ptr_base_bnet_InternalUser_Reset0(otherPtr, otherRep);
                return;
            }
            count = otherRep->uses;
        }
    }
    if (doThrow)
        throw std::bad_weak_ptr();
}
}   // namespace ns_std_Ptr_base_bnet_InternalUser_Reset_bnet_InternalUser

// @f4 0x14264bf00
namespace ns_std_Ptr_base_bnet_InternalUser_Resetw_bnet_InternalUser_Ptr_base {
// A reference-counted object: vtable first, count at 0x0c, release in the second virtual slot.  src: reasoned name
class RefObject {
public:
    virtual void unknown00();  // 0x00
    virtual void Release();    // 0x08
    char pad08[4];
    volatile long refCount;  // 0x0c
};

// A holder of a plain pointer and a reference-counted pointer.  src: reasoned name
struct RefHolder {
    void* field00;       // 0x00
    RefObject* field08;  // 0x08
};

// Copies both fields, keeping the reference count balanced.  src: reasoned name
void RefHolder_Assign(RefHolder* self, const RefHolder* other)
{
    RefObject* object = other->field08;
    void* value = other->field00;

    if (object != NULL)
        _InterlockedIncrement(&object->refCount);

    RefObject* old = self->field08;
    if (old != NULL && _InterlockedDecrement(&old->refCount) == 0)
        old->Release();

    self->field00 = value;
    self->field08 = object;
}
}   // namespace ns_std_Ptr_base_bnet_InternalUser_Resetw_bnet_InternalUser_Ptr_base

// @f4 0x14264c0c0
namespace ns_std_Ptr_base_bnet_InternalUser_Reset0 {
struct RefCounted {
    void** vtable;
    volatile long refCount;
    volatile long refCount2;
};

struct Holder {
    void* ptr;
    RefCounted* ref;
};

extern "C" void std_Ptr_base_bnet_InternalUser_Reset0(Holder* self, void* a, RefCounted* b)
{
    RefCounted* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*VFunc)(void*);
            reinterpret_cast<VFunc>(ref->vtable[0])(ref);
            if (_InterlockedDecrement(&ref->refCount2) == 0) {
                reinterpret_cast<VFunc>(ref->vtable[1])(ref);
            }
        }
    }
    self->ref = b;
    self->ptr = a;
}
}   // namespace ns_std_Ptr_base_bnet_InternalUser_Reset0

// @f4 0x14264c140
namespace ns_std_Ptr_base_bnet_InternalUser_Reset {
struct RefCountBlock
{
    void* unk00;
    long useCount;
};

struct ExceptionStorage
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" {
    extern void (*imp_0exception_std_QEAA_XZ)(void*);
    extern void* std_bad_weak_ptr_vftable[];
    extern uint8_t TI2_AVbad_weak_ptr_std[];
}

__declspec(noreturn) void CxxThrowException(void* object, const void* throwInfo);
void std_Ptr_base_bnet_InternalUser_Reset0(void* sharedPtr, void* objectPtr, RefCountBlock* block);

void std_Ptr_base_bnet_InternalUser_Reset(void* sharedPtr, void* objectPtr, RefCountBlock* block, bool throwOnExpired)
{
    if (block != 0) {
        long count = block->useCount;
        while (count != 0) {
            if (_InterlockedCompareExchange(&block->useCount, count + 1, count) == count)
                return std_Ptr_base_bnet_InternalUser_Reset0(sharedPtr, objectPtr, block);
            count = block->useCount;
        }
    }
    if (throwOnExpired) {
        ExceptionStorage exceptionStorage;
        imp_0exception_std_QEAA_XZ(&exceptionStorage);
        void* vtable = std_bad_weak_ptr_vftable;
        const void* throwInfo = TI2_AVbad_weak_ptr_std;
        exceptionStorage.vtable = vtable;
        CxxThrowException(&exceptionStorage, throwInfo);
    }
}
}   // namespace ns_std_Ptr_base_bnet_InternalUser_Reset

// @f4 0x14264c1c0
namespace ns_std_weak_ptr_bnet_InternalUser_lock {
// The reference block a smart pointer points at.  src: reasoned name
struct RefBlock {
    uint8_t m_pad00[8];
    volatile long m_count;  // +0x08
};

// The intrusive smart pointer being copied into.  src: reasoned name
struct SmartPointer {
    void* m_object;    // +0x00
    RefBlock* m_ref;   // +0x08
};

// Releases the destination's previous reference and stores the new pair.
// src: reasoned name
extern "C" void std_Ptr_base_bnet_InternalUser_Reset0(SmartPointer* dest, void* object, RefBlock* ref);

// Copy-constructs a smart pointer into the caller's storage, keeping a
// reference only when the source still owns one.  src: reasoned name
SmartPointer* CopyPointer(const SmartPointer* source, SmartPointer* dest)
{
    dest->m_object = 0;
    dest->m_ref = 0;

    RefBlock* ref = source->m_ref;
    void* object = source->m_object;

    if (ref == 0)
        return dest;

    long count = ref->m_count;
    if (count == 0)
        return dest;

    do {
        if (_InterlockedCompareExchange(&ref->m_count, count + 1, count) == count) {
            std_Ptr_base_bnet_InternalUser_Reset0(dest, object, ref);
            return dest;
        }
        count = ref->m_count;
    } while (count != 0);

    return dest;
}
}   // namespace ns_std_weak_ptr_bnet_InternalUser_lock

// @f4 0x14264c220
namespace ns_std_enable_shared_from_this_bnet_InternalUser_shared_from_this {
struct ControlBlock
{
    uint64_t vtable;
    long uses;

    bool IncrefNz()
    {
        long count = uses;
        while (count != 0)
        {
            if (_InterlockedCompareExchange(&uses, count + 1, count) == count)
                return true;
            count = uses;
        }
        return false;
    }

    void DecRef();
};

struct PtrBase;

void std_Ptr_base_bnet_InternalUser_Reset0(PtrBase* self, void* ptr, ControlBlock* rep);

struct PtrBase
{
    void* ptr;
    ControlBlock* rep;

    PtrBase()
        : ptr(0)
        , rep(0)
    {
    }

    bool Reset(void* otherPtr, ControlBlock* otherRep, bool shouldThrow)
    {
        if (otherRep && otherRep->IncrefNz())
        {
            std_Ptr_base_bnet_InternalUser_Reset0(this, otherPtr, otherRep);
            return true;
        }
        if (shouldThrow)
            throw std::bad_weak_ptr();
        return false;
    }
};

struct WeakPtr : public PtrBase
{
};

struct SharedPtr : public PtrBase
{
    explicit SharedPtr(const WeakPtr& other, bool shouldThrow = true)
    {
        Reset(other.ptr, other.rep, shouldThrow);
    }

    ~SharedPtr()
    {
        if (rep)
            rep->DecRef();
    }
};

struct EnableSharedHolder
{
    WeakPtr wptr;

    SharedPtr std_enable_shared_from_this_bnet_InternalUser_shared_from_this();
};

SharedPtr EnableSharedHolder::std_enable_shared_from_this_bnet_InternalUser_shared_from_this()
{
    return SharedPtr(wptr);
}
}   // namespace ns_std_enable_shared_from_this_bnet_InternalUser_shared_from_this

// @f4 0x142651ca0
namespace ns_std_Destroy_range_bnet_LegalDocument {
typedef uint8_t SlotStorage128[0x128];
extern void bnet_LegalDocument_dtor(SlotStorage128*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride128(SlotStorage128* begin, SlotStorage128* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_LegalDocument_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_bnet_LegalDocument

// @f4 0x142651ce0
namespace ns_std_Destroy_range_LegalDocument_Nonscalar_ptr_iterator_tag {
typedef uint8_t SlotStorage128[0x128];
extern void bnet_LegalDocument_dtor(SlotStorage128*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride128(SlotStorage128* begin, SlotStorage128* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_LegalDocument_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_LegalDocument_Nonscalar_ptr_iterator_tag

// @f4 0x142652a90
namespace ns_std_vector_dtor_LegalDocument {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Elem {
    uint64_t raw[0x128 / 8];
};

struct Vec {
    Elem* first;
    Elem* last;
    Elem* end;

    void std_vector_dtor_LegalDocument();
};

void bnet_LegalDocument_dtor(Elem* p);

// src: reasoned name (destroy and free element range)
void Vec::std_vector_dtor_LegalDocument() {
    Elem* p = first;
    if (p) {
        for (Elem* q = last; p != q; ++p) {
            if (p) {
                bnet_LegalDocument_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_dtor_LegalDocument

// @f4 0x142653880
namespace ns_std_vector_Destroy_LegalDocument {
struct Element {
    char data[0x128];
};
void bnet_LegalDocument_dtor(Element* element);

// Destroys the element (when there is one).
inline void Destroy(Element* element)
{
    if (element) {
        bnet_LegalDocument_dtor(element);
    }
}

// Destroys the elements of [first, last).
void std_vector_Destroy_LegalDocument(void* allocator, Element* first, Element* last)
{
    for (; first != last; ++first) {
        Destroy(first);
    }
}
}   // namespace ns_std_vector_Destroy_LegalDocument

// @f4 0x1426538d0
namespace ns_std_vector_Tidy_LegalDocument {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Elem {
    uint64_t raw[0x128 / 8];
};

struct Vec {
    Elem* first;
    Elem* last;
    Elem* end;

    void std_vector_Tidy_LegalDocument();
};

void bnet_LegalDocument_dtor(Elem* p);

// src: reasoned name (destroy and free element range)
void Vec::std_vector_Tidy_LegalDocument() {
    Elem* p = first;
    if (p) {
        for (Elem* q = last; p != q; ++p) {
            if (p) {
                bnet_LegalDocument_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_Tidy_LegalDocument

// @f4 0x1426539c0
namespace ns_std_vector_clear_LegalDocument {
struct ElementArray {
    uint8_t* begin;
    uint8_t* end;
};

void bnet_LegalDocument_dtor(void* element);

void std_vector_clear_LegalDocument(ElementArray* array)
{
    uint8_t* end = array->end;
    uint8_t* element = array->begin;

    if (element != end) {
        do {
            if (element != 0)
                bnet_LegalDocument_dtor(element);
            element += 0x128;
        } while (element != end);
    }

    array->end = array->begin;
}
}   // namespace ns_std_vector_clear_LegalDocument

// @f4 0x142663310
namespace ns_std_Adjust_heap_ExternalIdAccountInfo {
// bnet heap free hook (StdAllocator::deallocate)
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* ptr);

namespace bnet
{
	template <class T>
	class StdAllocator : public std::allocator<T>
	{
	public:
		template <class U> struct rebind { typedef StdAllocator<U> other; };
		StdAllocator() {}
		template <class U> StdAllocator(const StdAllocator<U>&) {}
		void deallocate(T* ptr, size_t) { bnet_impl_detail_ToValue_ctor_helper(ptr); }
	};
}

// bnet::DynFixedString<40>: heap vector, length, inline buffer (0x48 bytes); Append is bnet_impl_detail_FixedString_Append_40_uint64.
class LocalDynFixedString
{
public:
	LocalDynFixedString(const LocalDynFixedString& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		bnet_impl_detail_FixedString_Append_40_uint64(rhs.c_str(), rhs.size());
	}

	LocalDynFixedString& operator=(const LocalDynFixedString& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		bnet_impl_detail_FixedString_Append_40_uint64(rhs.c_str(), rhs.size());
		return *this;
	}

	void bnet_impl_detail_FixedString_Append_40_uint64(const char* text, size_t length);   // Append

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[40];                                      // 20
};

// bnet::DynFixedString<64> (0x60 bytes).
class DynFixedStringCopy
{
public:
	DynFixedStringCopy(const DynFixedStringCopy& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
	}

	DynFixedStringCopy& operator=(const DynFixedStringCopy& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
		return *this;
	}

	void Append(const char* text, size_t length);

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[64];                                      // 20
};

int bnet_impl_StringUtil_Compare_char(const char* lhs, const char* rhs);   // string compare

// Element of the heap (0xa8 bytes): two strings, ordered by the second.
struct LocalStringPair
{
	bool operator<(const LocalStringPair& rhs) const
	{
		return bnet_impl_StringUtil_Compare_char(second.c_str(), rhs.second.c_str()) < 0;
	}

	LocalDynFixedString first;     // 00
	DynFixedStringCopy second;    // 48
};

// std::_Push_heap<StringPair*, ptrdiff_t, StringPair>
void std_Push_heap_ExternalIdAccountInfo(LocalStringPair* _First, ptrdiff_t _Hole, ptrdiff_t _Top, LocalStringPair&& _Val);

// std::_Adjust_heap<StringPair*, ptrdiff_t, StringPair>: percolate _Hole to _Bottom, then push _Val, using operator<
void std_Adjust_heap_ExternalIdAccountInfo(LocalStringPair* _First, ptrdiff_t _Hole, ptrdiff_t _Bottom, LocalStringPair&& _Val)
{
	ptrdiff_t _Top = _Hole;
	ptrdiff_t _Idx = 2 * _Hole + 2;

	for (; _Idx < _Bottom; _Idx = 2 * _Idx + 2)
	{	// move _Hole down to larger child
		if (*(_First + _Idx) < *(_First + (_Idx - 1)))
			--_Idx;
		*(_First + _Hole) = std::move(*(_First + _Idx)), _Hole = _Idx;
	}

	if (_Idx == _Bottom)
	{	// only child at bottom, move _Hole down to it
		*(_First + _Hole) = std::move(*(_First + (_Bottom - 1)));
		_Hole = _Bottom - 1;
	}
	std_Push_heap_ExternalIdAccountInfo(_First, _Hole, _Top, std::move(_Val));
}
}   // namespace ns_std_Adjust_heap_ExternalIdAccountInfo

// @f4 0x1426634c0
namespace ns_std_Destroy_range_ExternalIdAccountInfo {
// src: reasoned name -- walks a run of large nodes and releases the two
// three-pointer holders each node owns through the registered cleanup callback.
typedef void (*CleanupFn)(void*);
extern CleanupFn bnet_impl_detail_ToValue_ctor_helper;

struct HeldBlock {
    void* object;
    void* field08;
    void* field10;
};

struct Node {
    HeldBlock first;   // 0x00
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    HeldBlock second;  // 0x48
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
};

void std_Destroy_range_ExternalIdAccountInfo(Node* begin, Node* end)
{
    if (begin == end)
        return;

    Node* it = begin;
    do {
        if (it) {
            if (it->second.object) {
                bnet_impl_detail_ToValue_ctor_helper(it->second.object);
                it->second.object = nullptr;
                it->second.field08 = nullptr;
                it->second.field10 = nullptr;
            }
            if (it->first.object) {
                bnet_impl_detail_ToValue_ctor_helper(it->first.object);
                it->first.object = nullptr;
                it->first.field08 = nullptr;
                it->first.field10 = nullptr;
            }
        }
        it = reinterpret_cast<Node*>(reinterpret_cast<char*>(it) + 0xa8);
    } while (it != end);
}
}   // namespace ns_std_Destroy_range_ExternalIdAccountInfo

// @f4 0x1426635b0
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);  // installed free routine

// A begin/end/capacity buffer released through the installed free routine.
struct FreeRoutineBuffer
{
    void Release()
    {
        if (begin)
        {
            bnet_impl_detail_ToValue_ctor_helper(begin);
            begin = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* begin;     // 00
    void* end;       // 08
    void* capacity;  // 10
};

struct BufferPairOwner
{
    FreeRoutineBuffer first;   // 00
    char              pad18[0x30];
    FreeRoutineBuffer second;  // 48
};

void std_Alloc_destroy_Fn_ExternalIdAccountInfo(void* context, void* userData, BufferPairOwner* owner)
{
    if (owner)
    {
        owner->second.Release();
        owner->first.Release();
    }
}
