// Functions of bsplatform/BSAsyncRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <memory>
#include <windows.h>
#include <intrin.h>
#include <vector>
#include <atomic>
#include <type_traits>
#include <utility>
#include <stdexcept>
#include "shared/NonscalarPtrIteratorTag.h"

// @f4 0x1425ef0a0
namespace ns_std_Alloc_destroy_Fn_BaseCallback {
// A pointer together with the function that releases it.
struct OwnedPointer
{
    void* pointer;
    void (*release)(void* pointer);
};

// Releases the held pointer, if a release function is set, and clears it.
void std_Alloc_destroy_Fn_BaseCallback(void* unused1, void* unused2, OwnedPointer* owned)
{
    if (owned)
    {
        if (owned->release)
            owned->release(owned->pointer);
        owned->pointer = NULL;
    }
}
}   // namespace ns_std_Alloc_destroy_Fn_BaseCallback

// @f4 0x1425ef110
namespace ns_std_Alloc_construct_Fn_bnet_BNetErrorResult_int {
namespace bnet { namespace _impl {

template <class T> class StdAllocator {};

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other)
    {
        length = 0;
        buffer[0] = 0;
        Append(other.buffer, other.length);
    }
private:
    void Append(const C* data, size_t count);
public:
    uint64_t field00;
    size_t length;          // 0x08
    C buffer[N];            // 0x10
};

} } }

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > Str;

struct Elem
{
    Elem(const Elem& other) : key(other.key), str(other.str) {}
    uint64_t key;           // 0x00
    Str str;      // 0x08
};

void std_Alloc_construct_Fn_bnet_BNetErrorResult_int(void* unused0, void* unused1, Elem* dest, const Elem* src)
{
    new (dest) Elem(*src);
}
}   // namespace ns_std_Alloc_construct_Fn_bnet_BNetErrorResult_int

// @f4 0x1425ef160
namespace ns_std_Alloc_construct_Fn_bnet_BNetErrorResult_int_2 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, int A, int B, class Al>
class FixedString
{
public:
    FixedString(const FixedString& other) : len(0)
    {
        buf[0] = 0;
        Append(other.buf, other.len);
    }
private:
    void Append(const char* p, unsigned long long n);
    unsigned long long unk00;
    unsigned long long len;
    char buf[N];
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > FS;

struct W
{
    unsigned long long first;
    FS fs;
    W(const W& o) : first(o.first), fs(o.fs) {}
};

void std_Alloc_construct_Fn_bnet_BNetErrorResult_int_2(void* a, void* b, W* dest, const W* src)
{
    new (dest) W(*src);
}
}   // namespace ns_std_Alloc_construct_Fn_bnet_BNetErrorResult_int_2

// @f4 0x1425ef250
struct Element {
    void* ptr;
    void (*deleter)(void*);
};

extern "C" Element* std_Move_UniquePtr(Element* first, Element* last, Element* dest)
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

// @f4 0x1425ef2e0
namespace ns_std_Move_bnet_BNetErrorResult_bnet_BNetErrorResult {
struct BnetFixedString
{
    uint64_t reserved;
    uint64_t length;
    char data[256];
};

struct BNetErrorResult
{
    uint64_t identifier;
    BnetFixedString text;
};

extern void bnet_impl_detail_FixedString_Append_char_256_0_uint64(BnetFixedString* destination, const char* text, uint64_t length);

// std::_Move over BNetErrorResult objects // src: PDB 1.10.155
BNetErrorResult* std_Move_bnet_BNetErrorResult_bnet_BNetErrorResult(BNetErrorResult* first, BNetErrorResult* last, BNetErrorResult* result)
{
    for (; first != last; ++result, ++first)
    {
        BnetFixedString* source = &first->text;
        BnetFixedString* destination = &result->text;
        result->identifier = first->identifier;
        destination->length = 0;
        destination->data[0] = 0;
        bnet_impl_detail_FixedString_Append_char_256_0_uint64(destination, source->data, source->length);
        source->length = 0;
        source->data[0] = 0;
    }
    return result;
}
}   // namespace ns_std_Move_bnet_BNetErrorResult_bnet_BNetErrorResult

// @f4 0x1425ef420
namespace ns_std_Ptr_base_HINSTANCE_Reset_HINSTANCE {
struct Obj;

struct RefBase
{
    void* vtable;
    volatile long uses;         // 0x08
};

struct PtrBase
{
    void std_Ptr_base_HINSTANCE_Reset_HINSTANCE(const PtrBase& other, bool doThrow);
    void std_Ptr_base_HINSTANCE_Reset0(Obj* ptr, RefBase* rep);

    Obj* ptr;
    RefBase* rep;
};

void PtrBase::std_Ptr_base_HINSTANCE_Reset_HINSTANCE(const PtrBase& other, bool doThrow)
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
                std_Ptr_base_HINSTANCE_Reset0(otherPtr, otherRep);
                return;
            }
            count = otherRep->uses;
        }
    }
    if (doThrow)
        throw std::bad_weak_ptr();
}
}   // namespace ns_std_Ptr_base_HINSTANCE_Reset_HINSTANCE

// @f4 0x1425ef4c0
namespace ns_std_shared_ptr_Resetp_SECURITY_FUNCTION_TABLE_A {
extern "C" {
    extern void* (*bnet_impl_Memory_s_allocator)(size_t);
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
}

struct _SECURITY_FUNCTION_TABLE_A { unsigned char reserved[0x10]; };

namespace bnet { namespace _impl {
template <class T> struct MemoryDeleter {
    void operator()(T* p) const {
        if (p)
            bnet_impl_detail_ToValue_ctor_helper(const_cast<void*>(static_cast<const void*>(p)));
    }
};
template <class T> class StdAllocator {
public:
    typedef T value_type;
    StdAllocator() {}
    StdAllocator(const StdAllocator&) {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}
    template <class U> struct rebind { typedef StdAllocator<U> other; };
    T* allocate(size_t n) { return static_cast<T*>(bnet_impl_Memory_s_allocator(n * sizeof(T))); }
    void deallocate(T* p, size_t) { bnet_impl_detail_ToValue_ctor_helper(p); }
    void destroy(T* p) { p->~T(); }
};
} }

typedef std::shared_ptr<const _SECURITY_FUNCTION_TABLE_A> SPT;
typedef bnet::_impl::MemoryDeleter<const _SECURITY_FUNCTION_TABLE_A> DEL;
typedef bnet::_impl::StdAllocator<void> ALL;
extern "C" void std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Reset0(void* out, const void* ptr, void* ctrl);

void std_shared_ptr_Resetp_SECURITY_FUNCTION_TABLE_A(SPT* out, const _SECURITY_FUNCTION_TABLE_A* ptr)
{
    typedef std::_Ref_count_del_alloc<const _SECURITY_FUNCTION_TABLE_A, DEL, ALL> CB;
    try {
        ALL ax;
        bnet::_impl::StdAllocator<CB> al(ax);
        CB* cb = al.allocate(1);
        ::new (cb) CB(ptr, DEL(), al);
        std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Reset0(out, ptr, cb);
    } catch (...) {
        DEL()(ptr);
        throw;
    }
}
}   // namespace ns_std_shared_ptr_Resetp_SECURITY_FUNCTION_TABLE_A

// @f4 0x1425ef530
namespace ns_std_shared_ptr_HINSTANCE_Resetp_HINSTANCE {
extern const unsigned char std_Ref_count_HINSTANCE_vftable[];

void* AllocateDefaultAlignedBytes(size_t size);
void std_Ptr_base_HINSTANCE_Reset0(void* obj, void* ptr, void* refCount);
void operator_delete_BGSAIWorldLocation(void* ptr);

// Reference-count block installed by _Resetp. // src: PDB 1.10.155
struct RefCount {
    const void* vtable;
    int32_t refs;
    int32_t weak;
    void* ptr;
};

// std::shared_ptr<HINSTANCE__*>::_Resetp<HINSTANCE__*>  // src: PDB 1.10.155
void std_shared_ptr_HINSTANCE_Resetp_HINSTANCE(void* obj, void* ptr)
{
    try {
        RefCount* refCount = (RefCount*)AllocateDefaultAlignedBytes(0x18);
        if (refCount) {
            refCount->refs = 1;
            refCount->weak = 1;
            refCount->vtable = std_Ref_count_HINSTANCE_vftable;
            refCount->ptr = ptr;
        }
        std_Ptr_base_HINSTANCE_Reset0(obj, ptr, refCount);
    } catch (...) {
        operator_delete_BGSAIWorldLocation(ptr);
        throw;
    }
}
}   // namespace ns_std_shared_ptr_HINSTANCE_Resetp_HINSTANCE

// @f4 0x1425ef5a0
namespace ns_std_shared_ptr_Resetp_HINSTANCE_MemoryDeleter {
extern "C" {
    extern void* (*bnet_impl_Memory_s_allocator)(size_t);
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
}

typedef HINSTANCE__* PINST;

namespace bnet { namespace _impl {
template <class T> struct MemoryDeleter {
    void operator()(T* p) const {
        if (p)
            bnet_impl_detail_ToValue_ctor_helper(const_cast<void*>(static_cast<const void*>(p)));
    }
};
template <class T> class StdAllocator {
public:
    typedef T value_type;
    StdAllocator() {}
    StdAllocator(const StdAllocator&) {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}
    template <class U> struct rebind { typedef StdAllocator<U> other; };
    T* allocate(size_t n) { return static_cast<T*>(bnet_impl_Memory_s_allocator(n * sizeof(T))); }
    void deallocate(T* p, size_t) { bnet_impl_detail_ToValue_ctor_helper(p); }
    void destroy(T* p) { p->~T(); }
};
} }

typedef bnet::_impl::MemoryDeleter<PINST> DEL;
typedef bnet::_impl::StdAllocator<void> ALL;
extern "C" void std_Ptr_base_HINSTANCE_Reset0(void* out, PINST* ptr, void* ctrl);

void std_shared_ptr_Resetp_HINSTANCE_MemoryDeleter(void* out, PINST* ptr)
{
    typedef std::_Ref_count_del_alloc<PINST, DEL, ALL> CB;
    try {
        ALL ax;
        bnet::_impl::StdAllocator<CB> al(ax);
        CB* cb = al.allocate(1);
        ::new (cb) CB(ptr, DEL(), al);
        std_Ptr_base_HINSTANCE_Reset0(out, ptr, cb);
    } catch (...) {
        DEL()(ptr);
        throw;
    }
}
}   // namespace ns_std_shared_ptr_Resetp_HINSTANCE_MemoryDeleter

// @f4 0x1425ef610
extern "C" {
    extern void* (*bnet_impl_Memory_s_allocator)(size_t);
    extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
    void std_Ptr_base_HINSTANCE_Reset0(void* out, HMODULE* ptr, void* ctrl);
}

namespace std_Ref_count_del_alloc_vftable { extern char vft[]; }

struct ControlBlock {
    void* vftable;
    long uses;
    long weaks;
    HMODULE* ptr;
    char storage[8];
};

struct ModuleDeleter {
    void operator()(HMODULE* p) const {
        if (p) {
            FreeLibrary(*p);
            bnet_impl_detail_ToValue_ctor_helper(p);
        }
    }
};

void std_shared_ptr_Resetp_ModuleDeleter(void* out, HMODULE* ptr)
{
    void* ctrl = 0;
    try
    {
        ctrl = (*bnet_impl_Memory_s_allocator)(0x20);
        if (ctrl)
        {
            ControlBlock* block = (ControlBlock*)ctrl;
            block->uses = 1;
            block->weaks = 1;
            block->vftable = std_Ref_count_del_alloc_vftable::vft;
            block->ptr = ptr;
        }
        std_Ptr_base_HINSTANCE_Reset0(out, ptr, ctrl);
    }
    catch (...)
    {
        ModuleDeleter()(ptr);
        throw;
    }
}

// @f4 0x1425ef680
class Control
{
public:
    virtual void v00();
    virtual void Dispose();                 // 0x08

    uint32_t pad08;
    volatile long refCount;                 // 0x0c
};

struct SharedPtr
{
    void* object;                           // 0x00
    Control* control;             // 0x08

    void std_Ptr_base_HINSTANCE_Resetw_HINSTANCE_Ptr_base(const SharedPtr& other);
};

void SharedPtr::std_Ptr_base_HINSTANCE_Resetw_HINSTANCE_Ptr_base(const SharedPtr& other)
{
    void* newObject = other.object;
    Control* newControl = other.control;
    if (newControl)
        _InterlockedIncrement(&newControl->refCount);
    Control* old = control;
    if (old && _InterlockedDecrement(&old->refCount) == 0)
        old->Dispose();
    object = newObject;
    control = newControl;
}

// @f4 0x1425ef6d0
namespace ns_std_Ptr_base_HINSTANCE_Resetw_HINSTANCE_Ref_count_base {
typedef void (*FUN_VTABLE_DTOR)(void*);

struct RefCounted {
    void** vtable;
    uint32_t unk08;
    volatile long refCount;
};

struct Holder {
    void* ptr;
    RefCounted* ref;
};

extern "C" void std_Ptr_base_HINSTANCE_Resetw_HINSTANCE_Ref_count_base(Holder* self, void* ptr, RefCounted* ref)
{
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    RefCounted* old = self->ref;
    if (old != nullptr) {
        if (_InterlockedDecrement(&old->refCount) == 0) {
            FUN_VTABLE_DTOR dtor =
                reinterpret_cast<FUN_VTABLE_DTOR>(old->vtable[1]);
            dtor(old);
        }
    }
    self->ref = ref;
    self->ptr = ptr;
}
}   // namespace ns_std_Ptr_base_HINSTANCE_Resetw_HINSTANCE_Ref_count_base

// @f4 0x1425ef7c0
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Ucopy_int {
// The result block the callee fills in; this caller does not read it.
struct Resultef7c0
{
	void* m_first;   // 00
	void* m_second;  // 08
};

// An empty tag passed by value.
struct Tagef7c0
{
};

int std_Uninit_copy_int_int_bnet_impl_StdAllocator_int_Nonscalar_ptr_iterator_tag(void* a_first, void* a_second, void* a_third, Resultef7c0* a_result, Tagef7c0 a_tag);

// Drops its first argument and calls std_Uninit_copy_int_int_bnet_impl_StdAllocator_int_Nonscalar_ptr_iterator_tag with the other three, a local result block and a tag.
int std_vector_int_bnet_impl_StdAllocator_int_Ucopy_int(void* a_context, void* a_first, void* a_second, void* a_third)
{
	Resultef7c0 result;
	return std_Uninit_copy_int_int_bnet_impl_StdAllocator_int_Nonscalar_ptr_iterator_tag(a_first, a_second, a_third, &result, Tagef7c0());
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Ucopy_int

// @f4 0x1425ef7f0
namespace ns_std_vector_Ucopy_uint64 {
// The result block the callee fills in; this caller does not read it.
struct Resultef7f0
{
	void* m_first;   // 00
	void* m_second;  // 08
};

// An empty tag passed by value.
struct Tagef7f0
{
};

int std_Uninit_copy_uint64_Nonscalar_ptr_iterator_tag(void* a_first, void* a_second, void* a_third, Resultef7f0* a_result, Tagef7f0 a_tag);

// Drops its first argument and calls std_Uninit_copy_uint64_Nonscalar_ptr_iterator_tag with the other three, a local result block and a tag.
int std_vector_Ucopy_uint64(void* a_context, void* a_first, void* a_second, void* a_third)
{
	Resultef7f0 result;
	return std_Uninit_copy_uint64_Nonscalar_ptr_iterator_tag(a_first, a_second, a_third, &result, Tagef7f0());
}
}   // namespace ns_std_vector_Ucopy_uint64

// @f4 0x1425ef820
namespace ns_std_vector_Umove_OneToManyObserver {
struct WrappedAllocator {};

void* std_Uninit_move_OneToManyObserver(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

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
    return std_Uninit_move_OneToManyObserver(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_vector_Umove_OneToManyObserver

// @f4 0x1425ef850
namespace ns_std_vector_Umove_BaseCallback {
struct Tag
{
};
void std_Uninit_move_BaseCallback(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_BaseCallback(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_BaseCallback(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_BaseCallback

// @f4 0x1425ef890
namespace ns_std_vector_Umove_BNetErrorResult {
struct Tag
{
};
void std_Uninit_move_BNetErrorResult(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_BNetErrorResult(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_BNetErrorResult(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_BNetErrorResult

// @f4 0x1425ef8d0
namespace ns_std_vector_Umove_uint64 {
struct WrappedAllocator {};

void* std_Uninit_move_uint64_bnet(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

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
    return std_Uninit_move_uint64_bnet(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_vector_Umove_uint64

// @f4 0x1425ef930
namespace ns_std_Uninit_copy_int_int_bnet_impl_StdAllocator_int_Nonscalar_ptr_iterator_tag {
unsigned int* std_Uninit_copy_int_int_bnet_impl_StdAllocator_int_Nonscalar_ptr_iterator_tag(const unsigned int* first, const unsigned int* last, unsigned int* dest)
{
    unsigned int* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            ::new (dest) unsigned int(*first);
    }
    catch (...)
    {
        throw;
    }
    return dest;
}
}   // namespace ns_std_Uninit_copy_int_int_bnet_impl_StdAllocator_int_Nonscalar_ptr_iterator_tag

// @f4 0x1425ef970
namespace ns_std_Uninit_copy_int_int_bnet_impl_StdAllocator_int_Scalar_ptr_iterator_tag {
struct Tag
{
};
void std_Uninit_copy_int_int_bnet_impl_StdAllocator_int_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninit_copy_int_int_bnet_impl_StdAllocator_int_Scalar_ptr_iterator_tag(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy_int_int_bnet_impl_StdAllocator_int_Nonscalar_ptr_iterator_tag(apA, apB, apC, apD, Tag());
}
}   // namespace ns_std_Uninit_copy_int_int_bnet_impl_StdAllocator_int_Scalar_ptr_iterator_tag

// @f4 0x1425ef990
namespace ns_std_Uninit_copy_uint64_Nonscalar_ptr_iterator_tag {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_copy_uint64_Nonscalar_ptr_iterator_tag(const uint64_t* begin, const uint64_t* end, uint64_t* output)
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
}   // namespace ns_std_Uninit_copy_uint64_Nonscalar_ptr_iterator_tag

// @f4 0x1425ef9d0
namespace ns_std_Uninit_copy_uint64_Scalar_ptr_iterator_tag {
struct Tag
{
};
void std_Uninit_copy_uint64_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninit_copy_uint64_Scalar_ptr_iterator_tag(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy_uint64_Nonscalar_ptr_iterator_tag(apA, apB, apC, apD, Tag());
}
}   // namespace ns_std_Uninit_copy_uint64_Scalar_ptr_iterator_tag

// @f4 0x1425ef9f0
namespace ns_std_Uninit_move_OneToManyObserver_ConfigurationEntry_Nonscalar_ptr_iterator_tag {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_move_OneToManyObserver(const uint64_t* begin, const uint64_t* end, uint64_t* output)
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
}   // namespace ns_std_Uninit_move_OneToManyObserver_ConfigurationEntry_Nonscalar_ptr_iterator_tag

// @f4 0x1425efa30
namespace ns_std_Uninit_move_OneToManyObserver_ConfigurationEntry_Scalar_ptr_iterator_tag {
void* std_Uninit_move_OneToManyObserver(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_OneToManyObserver(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_Uninit_move_OneToManyObserver_ConfigurationEntry_Scalar_ptr_iterator_tag

// @f4 0x1425efa50
namespace ns_std_Uninit_move_BaseCallback {
struct MoveElement {
    void* value;
    void (*release)(void*);
};

MoveElement* std_Uninit_move_BaseCallback(MoveElement* first, MoveElement* last, MoveElement* dest)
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
}   // namespace ns_std_Uninit_move_BaseCallback

// @f4 0x1425efab0
namespace ns_std_Uninit_move_BNetErrorResult {
namespace bnet {
namespace _impl {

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

    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

namespace _detail {

// FixedString<char,256,0,0>: inline-buffer-only variant (layout as in work/0x1425ef2e0 / 0x142579b60).
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString&& that) : m_length(0)
    {
        m_buffer[0] = 0;
        Append(that.m_buffer, that.m_length);
        that.m_length = 0;
        that.m_buffer[0] = 0;
    }

private:
    void Append(const C* ptr, size_t len);

    uint64_t m_unknown00;   // 0x00 (not touched here)
    size_t m_length;        // 0x08
    C m_buffer[N];          // 0x10
};

}
}
}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > Str;

struct LocalElem
{
    LocalElem(LocalElem&& that) : key(that.key), str(std::move(that.str)) {}

    uint64_t key;           // 0x00
    Str str;      // 0x08
};

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<LocalElem> > LocalAlloc;

// std::_Uninit_move<Elem*, Elem*, StdAllocator<Elem>, Elem>(..., _Nonscalar_ptr_iterator_tag):
// verbatim VS2012 <xmemory> body.
LocalElem* std_Uninit_move_BNetErrorResult(LocalElem* _First, LocalElem* _Last, LocalElem* _Dest, LocalAlloc& _Al)
{
    LocalElem* _Next = _Dest;

    try
    {
        for (; _First != _Last; ++_Dest, ++_First)
            _Al.construct(_Dest, (LocalElem&&)*_First);
    }
    catch (...)
    {
        for (; _Next != _Dest; ++_Next)
            _Al.destroy(_Next);
        throw;
    }
    return _Dest;
}
}   // namespace ns_std_Uninit_move_BNetErrorResult

// @f4 0x1425efb50
namespace ns_std_Uninit_move_uint64_Nonscalar_ptr_iterator_tag {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_move_uint64_bnet(const uint64_t* begin, const uint64_t* end, uint64_t* output)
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
}   // namespace ns_std_Uninit_move_uint64_Nonscalar_ptr_iterator_tag

// @f4 0x1425efb90
namespace ns_std_Uninit_move_uint64_Scalar_ptr_iterator_tag {
struct Entry;
struct EntryAllocator;
struct ElementwiseCopy {};

Entry** std_Uninit_move_uint64_bnet(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator, Entry** iteratorTag, ElementwiseCopy category);

Entry** std_Uninit_move_Scalar_ptr_iterator_tag(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator)
{
    return std_Uninit_move_uint64_bnet(first, last, destination, allocator, 0, ElementwiseCopy());
}
}   // namespace ns_std_Uninit_move_uint64_Scalar_ptr_iterator_tag

// @f4 0x1425efbb0
namespace ns_std_Uninitialized_copy_int_int_std_Wrap_alloc_bnet_impl_StdAllocator_int {
struct Tag
{
};
void std_Uninit_copy_int_int_bnet_impl_StdAllocator_int_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_int_int_std_Wrap_alloc_bnet_impl_StdAllocator_int(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy_int_int_bnet_impl_StdAllocator_int_Nonscalar_ptr_iterator_tag(apA, apB, apC, apD, Tag());
}
}   // namespace ns_std_Uninitialized_copy_int_int_std_Wrap_alloc_bnet_impl_StdAllocator_int

// @f4 0x1425efbd0
namespace ns_std_Uninitialized_copy_uint64 {
struct Tag
{
};
void std_Uninit_copy_uint64_Nonscalar_ptr_iterator_tag(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void std_Uninitialized_copy_uint64(void* apA, void* apB, void* apC, void* apD)
{
	std_Uninit_copy_uint64_Nonscalar_ptr_iterator_tag(apA, apB, apC, apD, Tag());
}
}   // namespace ns_std_Uninitialized_copy_uint64

// @f4 0x1425efbf0
namespace ns_std_Uninitialized_move_OneToManyObserver {
void* std_Uninit_move_OneToManyObserver(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_OneToManyObserver(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_Uninitialized_move_OneToManyObserver

// @f4 0x1425efc10
namespace ns_std_Uninitialized_move_BaseCallback {
// std_Uninitialized_move_BaseCallback: passes its four arguments on to std_Uninit_move_BaseCallback with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_BaseCallback(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_BaseCallback(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_BaseCallback(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_BaseCallback

// @f4 0x1425efc30
namespace ns_std_Uninitialized_move_BNetErrorResult {
// std_Uninitialized_move_BNetErrorResult: passes its four arguments on to std_Uninit_move_BNetErrorResult with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_BNetErrorResult(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_BNetErrorResult(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_BNetErrorResult(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_BNetErrorResult

// @f4 0x1425efc50
namespace ns_std_Uninitialized_move_uint64 {
void* std_Uninit_move_uint64_bnet(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move_uint64_bnet(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace ns_std_Uninitialized_move_uint64

// @f4 0x1425efdc0
namespace ns_std_Wrap_alloc_construct_bnet_BNetErrorResult {
void bnet_impl_detail_FixedString_Append_char_256_0_uint64(void* self, const char* text, size_t count);

struct FixedString256 {
    unsigned __int64 m_head;
    unsigned __int64 m_length;
    char m_buffer[256];

    FixedString256(const FixedString256& other) : m_length(0) {
        m_buffer[0] = 0;
        bnet_impl_detail_FixedString_Append_char_256_0_uint64(this, other.m_buffer, other.m_length);
    }
};

struct NamedValue {
    unsigned __int64 m_id;
    FixedString256 m_name;
};

void std_Wrap_alloc_construct_bnet_BNetErrorResult(void*, NamedValue* dest, const NamedValue* src) {
    ::new (dest) NamedValue(*src);
}
}   // namespace ns_std_Wrap_alloc_construct_bnet_BNetErrorResult

// @f4 0x1425efe10
namespace ns_std_allocator_traits_construct_bnet_BNetErrorResult {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, int A, int B, class Al>
class FixedString
{
public:
    FixedString(const FixedString& other) : len(0)
    {
        buf[0] = 0;
        Append(other.buf, other.len);
    }
private:
    void Append(const char* p, unsigned long long n);
    unsigned long long unk00;
    unsigned long long len;
    char buf[N];
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > FS;

struct W
{
    unsigned long long first;
    FS fs;
    W(const W& o) : first(o.first), fs(o.fs) {}
};

void std_allocator_traits_construct_bnet_BNetErrorResult(void* a, W* dest, const W* src)
{
    new (dest) W(*src);
}
}   // namespace ns_std_allocator_traits_construct_bnet_BNetErrorResult

// @f4 0x1425efe60
namespace ns_std_Wrap_alloc_construct_bnet_BNetErrorResult_2 {
struct Str {
    Str(const Str& other);
    void* unknown00;
    size_t length;      // 0x08
    char buffer[1];     // 0x10
};

void bnet_impl_detail_FixedString_Append_char_256_0_uint64(Str* dest, const char* source, size_t length);

Str::Str(const Str& other)
{
    length = 0;
    buffer[0] = 0;
    bnet_impl_detail_FixedString_Append_char_256_0_uint64(this, other.buffer, other.length);
}

struct Pair {
    Pair(const Pair& other) : key(other.key), str(other.str) {}
    uint64_t key;
    Str str;
};

struct Alloc {
    void std_Wrap_alloc_construct_bnet_BNetErrorResult_2(Pair* p, const Pair& v);
};

void Alloc::std_Wrap_alloc_construct_bnet_BNetErrorResult_2(Pair* p, const Pair& v)
{
    ::new(p) Pair(v);
}
}   // namespace ns_std_Wrap_alloc_construct_bnet_BNetErrorResult_2

// @f4 0x1425efeb0
namespace ns_std_allocator_traits_construct_bnet_BNetErrorResult_2 {
namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other);

private:
    void Append(const C* text, size_t count);

public:
    void* pad0;
    size_t length;
    C buffer[N];
};

}
}
}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > String;

struct Entry
{
    Entry(const Entry& other) : key(other.key), text(other.text) {}
    uint64_t key;
    String text;
};

template <class C, int N, int A, int B, class Alloc>
bnet::_impl::_detail::FixedString<C, N, A, B, Alloc>::FixedString(const FixedString& other)
{
    length = 0;
    buffer[0] = 0;
    Append(other.buffer, other.length);
}

void std_allocator_traits_construct_bnet_BNetErrorResult_2(void* allocator, Entry* where, const Entry& src)
{
    ::new (where) Entry(src);
}
}   // namespace ns_std_allocator_traits_construct_bnet_BNetErrorResult_2

// @f4 0x1425effb0
// A held resource and the routine that releases it.
struct ReleasableResource
{
	void* m_data;
	void (*m_release)(void* a_data);
};

struct ResourceOwner
{
	void std_Wrap_alloc_destroy_BaseCallback(ReleasableResource* a_resource);
};

// Releases the resource through its own routine, when it has one, and clears it.
void ResourceOwner::std_Wrap_alloc_destroy_BaseCallback(ReleasableResource* a_resource)
{
	if (a_resource)
	{
		if (a_resource->m_release)
			a_resource->m_release(a_resource->m_data);
		a_resource->m_data = 0;
	}
}

// @f4 0x1425effe0
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void std_allocator_traits_destroy_BaseCallback(void* context, CleanupObject* object)
{
    if (object == NULL)
        return;
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}

// @f4 0x1425f02f0
namespace ns_stdext_make_checked_array_iterator_bnet_BNetErrorResult {
struct Triplet {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

Triplet* stdext_make_checked_array_iterator_bnet_BNetErrorResult(Triplet* result, uint64_t first, uint64_t second, uint64_t third)
{
    result->first = first;
    result->second = second;
    result->third = third;

    if (third > second)
        _invalid_parameter_noinfo_noreturn();

    return result;
}
}   // namespace ns_stdext_make_checked_array_iterator_bnet_BNetErrorResult

// @f4 0x1425f03e0
namespace ns_std_move_bnet {
struct Elem
{
    uint8_t pad[0x118];
};

struct _Range_checked_iterator_tag
{
};

struct CIter
{
    Elem* _Myarray;
    uint64_t _Mysize;
    uint64_t _Myindex;
};

extern "C" Elem* std_Move_bnet_BNetErrorResult_bnet_BNetErrorResult(Elem* first, Elem* last, Elem* dest, _Range_checked_iterator_tag tag);

static inline Elem* _Unchecked(CIter it)
{
    return it._Myarray + it._Myindex;
}

static inline CIter& _Rechecked(CIter& it, Elem* ptr)
{
    it._Myindex = (uint64_t)(ptr - it._Myarray);
    return it;
}

CIter std_move_bnet(Elem* first, Elem* last, CIter dest)
{
    _Range_checked_iterator_tag tag;
    return _Rechecked(dest, std_Move_bnet_BNetErrorResult_bnet_BNetErrorResult(first, last, _Unchecked(dest), tag));
}
}   // namespace ns_std_move_bnet

// @f4 0x1425f1100
namespace ns_stdext_checked_array_iterator_bnet_BNetErrorResult_ctor {
struct Triplet {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

Triplet* stdext_checked_array_iterator_bnet_BNetErrorResult_ctor(Triplet* result, uint64_t first, uint64_t second, uint64_t third)
{
    result->first = first;
    result->second = second;
    result->third = third;

    if (third > second)
        _invalid_parameter_noinfo_noreturn();

    return result;
}
}   // namespace ns_stdext_checked_array_iterator_bnet_BNetErrorResult_ctor

// @f4 0x1425f1160
extern "C" {
    void std_shared_ptr_HINSTANCE_Resetp_HINSTANCE(void* self, uint32_t param);
}

struct TargetObject {
    uint64_t field_0;
    uint64_t field_8;
};

void* std_shared_ptr_HINSTANCE_ctor_nullptr_t(void* self) {
    TargetObject* obj = (TargetObject*)self;
    obj->field_0 = 0;
    obj->field_8 = 0;
    std_shared_ptr_HINSTANCE_Resetp_HINSTANCE(self, 0);
    return self;
}

// @f4 0x1425f1b50
namespace ns_std_bad_weak_ptr_ctor_bad_weak_ptr {
extern "C" __declspec(dllimport) void imp_0exception_std_QEAA_AEBV01_Z(void* self, const void* other);
extern "C" uint8_t std_bad_weak_ptr_vftable[];

struct Cls {
    void* vftable;
};

extern "C" Cls* std_bad_weak_ptr_ctor_bad_weak_ptr(Cls* self, const void* other)
{
    imp_0exception_std_QEAA_AEBV01_Z(self, other);
    self->vftable = std_bad_weak_ptr_vftable;
    return self;
}
}   // namespace ns_std_bad_weak_ptr_ctor_bad_weak_ptr

// @f4 0x1425f1b80
extern "C" {
    extern void* imp_0exception_std_QEAA_XZ;
    extern void* std_bad_weak_ptr_vftable;
}

struct BadWeakPtr {
    void* vtable;
};

extern "C" BadWeakPtr* std_bad_weak_ptr_ctor_char(BadWeakPtr* self)
{
    typedef void (__stdcall *ExceptionCtor)();
    ExceptionCtor ctor = (ExceptionCtor)imp_0exception_std_QEAA_XZ;
    ctor();
    self->vtable = &std_bad_weak_ptr_vftable;
    return self;
}

// @f4 0x1425f5fb0
// Reasoned: swaps two (first, second) pairs.
struct std_Ptr_base_HINSTANCE_Assign_rv_Pair
{
    void std_Ptr_base_HINSTANCE_Assign_rv(std_Ptr_base_HINSTANCE_Assign_rv_Pair* other);
    void* first;
    void* second;
};

void std_Ptr_base_HINSTANCE_Assign_rv_Pair::std_Ptr_base_HINSTANCE_Assign_rv(std_Ptr_base_HINSTANCE_Assign_rv_Pair* other)
{
    if (this != other)
    {
        std::swap(second, other->second);
        std::swap(first, other->first);
    }
}

// @f4 0x1425f5fe0
namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Buy {
// A vector of 32-bit values whose storage comes from an allocation hook held in a global function pointer.
typedef void* (*AllocateHook)(unsigned long long a_size);
extern AllocateHook bnet_impl_Memory_s_allocator;

struct DwordVector
{
	unsigned int* m_first;
	unsigned int* m_last;
	unsigned int* m_end;

	bool std_vector_int_bnet_impl_StdAllocator_int_Buy(unsigned long long a_capacity);
};

// Buys fresh storage for a_capacity values (the vector starts empty); false when the capacity is zero.
bool DwordVector::std_vector_int_bnet_impl_StdAllocator_int_Buy(unsigned long long a_capacity)
{
	m_first = 0;
	m_last = 0;
	m_end = 0;
	if (a_capacity == 0)
		return false;
	if (a_capacity > 0x3fffffffffffffffULL)
		std::_Xlength_error("vector<T> too long");
	m_first = static_cast<unsigned int*>(bnet_impl_Memory_s_allocator(a_capacity * sizeof(unsigned int)));
	m_last = m_first;
	m_end = m_first + a_capacity;
	return true;
}
}   // namespace ns_std_vector_int_bnet_impl_StdAllocator_int_Buy

// @f4 0x1425f6050
namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Buy {
// A vector of pointers whose storage comes from an allocation hook held in a global function pointer.
typedef void* (*AllocateHook)(unsigned long long a_size);
extern AllocateHook bnet_impl_Memory_s_allocator;

struct PointerVector
{
	void** m_first;
	void** m_last;
	void** m_end;

	bool std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Buy(unsigned long long a_capacity);
};

// Buys fresh storage for a_capacity pointers (the vector starts empty); false when the capacity is zero.
bool PointerVector::std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Buy(unsigned long long a_capacity)
{
	m_first = 0;
	m_last = 0;
	m_end = 0;
	if (a_capacity == 0)
		return false;
	if (a_capacity > 0x1fffffffffffffffULL)
		std::_Xlength_error("vector<T> too long");
	m_first = static_cast<void**>(bnet_impl_Memory_s_allocator(a_capacity * sizeof(void*)));
	m_last = m_first;
	m_end = m_first + a_capacity;
	return true;
}
}   // namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Buy

// @f4 0x1425f60f0
namespace ns_std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Decref {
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

void std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Decref(RefHolder* holder)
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
}   // namespace ns_std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Decref

// @f4 0x1425f6130
namespace ns_std_Ptr_base_HINSTANCE_Decref {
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

void std_Ptr_base_HINSTANCE_Decref(RefHolder* holder)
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
}   // namespace ns_std_Ptr_base_HINSTANCE_Decref

// @f4 0x1425f6190
// An object destroyed through virtual 0x10.
class std_Ref_count_HINSTANCE_Delete_this_Object
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Destroy(int32_t flags); // 0x10
};

// Reasoned: destroys the object (flag 1), if there is one.
void std_Ref_count_HINSTANCE_Delete_this(std_Ref_count_HINSTANCE_Delete_this_Object* object)
{
    if (object)
        object->Destroy(1);
}

// @f4 0x1425f61b0
namespace ns_std_Ref_count_del_alloc_Delete_this_SECURITY_FUNCTION_TABLE_A {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(bool flag);
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(Object* object);

void std_Ref_count_del_alloc_Delete_this_SECURITY_FUNCTION_TABLE_A(Object* object)
{
    if (object)
        object->unknown010(false);
    bnet_impl_detail_ToValue_ctor_helper_address(object);
}
}   // namespace ns_std_Ref_count_del_alloc_Delete_this_SECURITY_FUNCTION_TABLE_A

// @f4 0x1425f61e0
// std_Ref_count_del_alloc_Delete_this_HINSTANCE_MemoryDeleter: virtual function slot 1 of
// ?$_Ref_count_del_alloc@PEAUHINSTANCE__@@U?$MemoryDeleter@PEAUHINSTANCE__@@@_impl@bnet@@V?$StdAllocator@X@34@@std
// src: RTTI (owner symbol).  Destroys the held object when the control block is non-null,
// then frees the control block through the global deallocator.

struct RefCountDelVTable {
    void* reserved0;
    void* reserved1;
    void (*destroy)(void* object, int flags);
};

struct RefCountDelBlock {
    RefCountDelVTable* vtable;
};

extern "C" void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* block);

void std_Ref_count_del_alloc_Delete_this_HINSTANCE_MemoryDeleter(RefCountDelBlock* self) {
    if (self) {
        self->vtable->destroy(self, 0);
    }
    bnet_impl_detail_ToValue_ctor_helper_address(self);
}

// @f4 0x1425f6210
namespace ns_std_Ref_count_del_alloc_Delete_this_ModuleDeleter {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(bool flag);
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(Object* object);

void std_Ref_count_del_alloc_Delete_this_ModuleDeleter(Object* object)
{
    if (object)
        object->unknown010(false);
    bnet_impl_detail_ToValue_ctor_helper_address(object);
}
}   // namespace ns_std_Ref_count_del_alloc_Delete_this_ModuleDeleter

// @f4 0x1425f6240
void FreeDefaultAlignedAllocation(void* a_memory);

// An object owning an aligned allocation at +0x10.
struct AlignedOwner
{
	void* unk00;
	void* unk08;
	void* m_memory;  // 10

	void std_Ref_count_HINSTANCE_Destroy();
};

// Frees the allocation.
void AlignedOwner::std_Ref_count_HINSTANCE_Destroy()
{
	FreeDefaultAlignedAllocation(m_memory);
}

// @f4 0x1425f6250
namespace ns_std_Ref_count_del_alloc_Destroy_SECURITY_FUNCTION_TABLE_A {
struct std_Ref_count_del_alloc_Destroy_SECURITY_FUNCTION_TABLE_A_Base
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;

extern "C" void std_Ref_count_del_alloc_Destroy_SECURITY_FUNCTION_TABLE_A(std_Ref_count_del_alloc_Destroy_SECURITY_FUNCTION_TABLE_A_Base* rcx)
{
    void* unk10_val = rcx->unk10;

    if (unk10_val != nullptr)
    {
        void* target_func_ptr = bnet_impl_detail_ToValue_ctor_helper_address;
        ((void (*)(void*))target_func_ptr)(unk10_val);
    }
}
}   // namespace ns_std_Ref_count_del_alloc_Destroy_SECURITY_FUNCTION_TABLE_A

// @f4 0x1425f6270
namespace ns_std_Ref_count_del_alloc_Destroy_HINSTANCE_MemoryDeleter {
struct std_Ref_count_del_alloc_Destroy_SECURITY_FUNCTION_TABLE_A_Base
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;

extern "C" void std_Ref_count_del_alloc_Destroy_HINSTANCE_MemoryDeleter(std_Ref_count_del_alloc_Destroy_SECURITY_FUNCTION_TABLE_A_Base* rcx)
{
    void* unk10_val = rcx->unk10;

    if (unk10_val != nullptr)
    {
        void* target_func_ptr = bnet_impl_detail_ToValue_ctor_helper_address;
        ((void (*)(void*))target_func_ptr)(unk10_val);
    }
}
}   // namespace ns_std_Ref_count_del_alloc_Destroy_HINSTANCE_MemoryDeleter

// @f4 0x1425f6290
namespace ns_std_Ref_count_del_alloc_Destroy_ModuleDeleter {
struct ModuleData
{
    HMODULE module;
};

struct Object
{
    uint8_t unknown000[0x10];
    ModuleData* library;
};

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(ModuleData*);

void std_Ref_count_del_alloc_Destroy_ModuleDeleter(Object* object)
{
    ModuleData* library = object->library;
    if (library != NULL)
    {
        FreeLibrary(library->module);
        bnet_impl_detail_ToValue_ctor_helper_address(library);
    }
}
}   // namespace ns_std_Ref_count_del_alloc_Destroy_ModuleDeleter

// @f4 0x1425f62c0
struct CallbackEntry
{
    void *context;
    void (*handler)(void *);
};

// src: reasoned name - invokes and then clears each stored callback in a range of entries
void std_vector_Destroy_BaseCallback(void *owner, CallbackEntry *first, CallbackEntry *last)
{
    if (first == last)
        return;

    for (CallbackEntry *entry = first; entry != last; ++entry) {
        if (entry != 0) {
            if (entry->handler != 0) {
                void *context = entry->context;
                entry->handler(context);
            }
            entry->context = 0;
        }
    }
}

// @f4 0x1425f6390
extern "C" void* bnet_impl_MemoryDeleter_SECURITY_FUNCTION_TABLE_A_RTTI_Type_Descriptor;
extern "C" bool (__fastcall* imp_8type_info_QEBA_NAEBV0_Z)(const void*, const void*);

extern "C" void* std_Ref_count_del_alloc_Get_deleter_SECURITY_FUNCTION_TABLE_A(void* self, const void* typeInfo)
{
    if (imp_8type_info_QEBA_NAEBV0_Z(typeInfo, &bnet_impl_MemoryDeleter_SECURITY_FUNCTION_TABLE_A_RTTI_Type_Descriptor)) {
        return reinterpret_cast<uint8_t*>(self) + 0x18;
    }
    return nullptr;
}

// @f4 0x1425f63d0
namespace ns_std_Ref_count_del_alloc_Get_deleter_HINSTANCE_MemoryDeleter {
extern "C" void* bnet_impl_MemoryDeleter_HINSTANCE_RTTI_Type_Descriptor;
extern "C" bool (__fastcall* imp_8type_info_QEBA_NAEBV0_Z)(void* self, const void* other);

extern "C" void* std_Ref_count_del_alloc_Get_deleter_HINSTANCE_MemoryDeleter(void* self, void* typeInfo)
{
    if ((*imp_8type_info_QEBA_NAEBV0_Z)(typeInfo, &bnet_impl_MemoryDeleter_HINSTANCE_RTTI_Type_Descriptor)) {
        return reinterpret_cast<uint8_t*>(self) + 0x18;
    }
    return nullptr;
}
}   // namespace ns_std_Ref_count_del_alloc_Get_deleter_HINSTANCE_MemoryDeleter

// @f4 0x1425f6410
namespace ns_std_Ref_count_del_alloc_Get_deleter_ModuleDeleter {
struct Object
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

extern unsigned char bnet_ModuleDeleter_RTTI_Type_Descriptor[];
extern bool (*imp_8type_info_QEBA_NAEBV0_Z)(const void*, const void*);

void* std_Ref_count_del_alloc_Get_deleter_ModuleDeleter(Object* object, const void* type)
{
    if (imp_8type_info_QEBA_NAEBV0_Z(type, bnet_ModuleDeleter_RTTI_Type_Descriptor))
        return &object->unknown018;
    return nullptr;
}
}   // namespace ns_std_Ref_count_del_alloc_Get_deleter_ModuleDeleter

// @f4 0x1425f6450
// Returns zero.
int std_Ref_count_base_Get_deleter() { return 0; }

// @f4 0x1425f6460
struct Record
{
    int unk00;
    int unk04;
    int unk08;
};
int std_Ref_count_base_Get_uses(const Record* record)
{
    return record->unk08;
}

// @f4 0x1425f6470
void* std_Vector_alloc_Getal_UniquePtr(const void* context, void* value)
{
    return value;
}

// @f4 0x1425f6480
// Returns its second argument unchanged.
void* std_Vector_alloc_Getal_BNetErrorResult(void* object, void* value)
{
    return value;
}

// @f4 0x1425f6490
void* std_Vector_alloc_Getal_uint64(const void* context, void* value)
{
    return value;
}

// @f4 0x1425f64a0
namespace ns_std_vector_Grow_to_OneToManyObserver {
struct PointerVector {
    __forceinline size_t capacity() const {
        return end - first;
    }
    __forceinline size_t max_size() const {
        return 0x1fffffffffffffffULL;
    }
    size_t std_vector_Grow_to_OneToManyObserver(size_t count) const;

    void** first;
    void** last;
    void** end;
};

// std::vector::_Grow_to.
size_t PointerVector::std_vector_Grow_to_OneToManyObserver(size_t count) const {
    size_t newCapacity = capacity();
    newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
    if (newCapacity < count) {
        newCapacity = count;
    }
    return newCapacity;
}
}   // namespace ns_std_vector_Grow_to_OneToManyObserver

// @f4 0x1425f64e0
namespace ns_std_vector_Grow_to_UniquePtr {
struct Cls {
    uint8_t unk00[0x10];
    uint8_t* end;
};

extern "C" uint64_t std_vector_Grow_to_UniquePtr(Cls* self, uint64_t requested)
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
}   // namespace ns_std_vector_Grow_to_UniquePtr

// @f4 0x1425f6520
size_t std_vector_Grow_to_BNetErrorResult(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 280);
    const size_t maxSize = 0xea0ea0ea0ea0eaULL;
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

// @f4 0x1425f6580
namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Grow_to {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct PointerVector {
    __forceinline size_t capacity() const {
        return end - first;
    }
    __forceinline size_t max_size() const {
        return 0x1fffffffffffffffULL;
    }
    size_t std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Grow_to(size_t count) const;

    void** first;
    void** last;
    void** end;
};

// std::vector::_Grow_to.
size_t PointerVector::std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Grow_to(size_t count) const {
    size_t newCapacity = capacity();
    newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
    if (newCapacity < count) {
        newCapacity = count;
    }
    return newCapacity;
}
}   // namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Grow_to

// @f4 0x1425f65c0
// Object with an intrusive reference count at 0x08.
struct CountedObject
{
    void* vtable;
    long refCount;  // 0x08

    void std_Ref_count_base_Incref();
};

// Takes a reference.
void CountedObject::std_Ref_count_base_Incref()
{
    _InterlockedIncrement(&refCount);
}

// @f4 0x1425f65d0
namespace ns_std_Ref_count_base_Incref_nz {
// The reference-counted object.  src: reasoned name
struct Self
{
    char pad000[0x08];
    volatile long m_i8;  // 0x08
};

// Atomically exchanges when equal.  src: reasoned name
extern "C" long _InterlockedCompareExchange(volatile long* aValue, long aExchange, long aComparand);

// Increments the count if it is non-zero.
// src: reasoned name
bool std_Ref_count_base_Incref_nz(Self* self)
{
    for (;;)
    {
        unsigned int old = (unsigned int)self->m_i8;
        if (old == 0)
            return false;

        unsigned int next = old + 1;
        if ((unsigned int)_InterlockedCompareExchange(&self->m_i8, (long)next, (long)old) == old)
            return true;
    }
}
}   // namespace ns_std_Ref_count_base_Incref_nz

// @f4 0x1425f6600
namespace ns_std_Ref_count_base_Incwref {
// std_Ref_count_base_Incwref: interlocked increment of the counter at offset 0xc.
// src: reasoned â€” lock inc [rcx+0xc] is an atomic counter bump.
struct Self {
    void* f00;
    int   f08;
    volatile long counter;
};

void std_Ref_count_base_Incwref(Self* self) {
    _InterlockedIncrement(&self->counter);
}
}   // namespace ns_std_Ref_count_base_Incwref

// @f4 0x1425f6610
namespace ns_std_uniform_real_param_type_Init {
struct Range
{
    double first;                   // 0x00
    double second;                  // 0x08

    void std_uniform_real_param_type_Init(double a, double b);
};

void Range::std_uniform_real_param_type_Init(double a, double b)
{
    first = a;
    second = b;
}
}   // namespace ns_std_uniform_real_param_type_Init

// @f4 0x1425f6620
// Stand-in for the owner class until include/ defines it.
struct Owner {
    int value;
};

// Stores the incoming value into the object's field.
void std_Init_atomic_counter(Owner* self, int value) { self->value = value; }

// @f4 0x1425f6630
namespace ns_std_vector_Inside_OneToManyObserver {
struct Range {
    uintptr_t begin;
    uintptr_t end;
};

bool std_vector_Inside_OneToManyObserver(Range* range, uintptr_t address) {
    if (address < range->end && range->begin <= address)
        return true;
    return false;
}
}   // namespace ns_std_vector_Inside_OneToManyObserver

// @f4 0x1425f6650
namespace ns_std_vector_Inside_UniquePtr {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_UniquePtr(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_UniquePtr

// @f4 0x1425f6670
namespace ns_std_vector_Inside_BNetErrorResult {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_BNetErrorResult(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_BNetErrorResult

// @f4 0x1425f6690
namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Inside {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Inside(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_unsigned_int64_bnet_impl_StdAllocator_unsigned_int64_Inside

// @f4 0x1425f66b0
namespace ns_std_vector_Make_iter_UniquePtr {
struct Holder
{
    void* value;
};

Holder* std_vector_Make_iter_UniquePtr(void* unused, Holder* out, void* value)
{
    out->value = value;
    return out;
}
}   // namespace ns_std_vector_Make_iter_UniquePtr

// @f4 0x1425f66c0
namespace ns_std_vector_Make_iter_BNetErrorResult {
// std_vector_Make_iter_BNetErrorResult: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result {
    Result(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object {
    uint64_t unk00;  // 00

    Result std_vector_Make_iter_BNetErrorResult(void* a_value);
};

Result Object::std_vector_Make_iter_BNetErrorResult(void* a_value)
{
    return Result(a_value);
}
}   // namespace ns_std_vector_Make_iter_BNetErrorResult

// @f4 0x1425f66d0
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_OneToManyObserver()
{
}

// @f4 0x1425f66e0
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_UniquePtr()
{
}

// @f4 0x1425f66f0
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_BNetErrorResult()
{
}

// @f4 0x1425f6700
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_uint64()
{
}

// @f4 0x1425f6710
namespace ns_std_vector_Reallocate_OneToManyObserver {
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
void** std_Uninit_move_OneToManyObserver(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void std_vector_Reallocate_OneToManyObserver(size_t newCapacity);
};

void PointerVector::std_vector_Reallocate_OneToManyObserver(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        std_Uninit_move_OneToManyObserver(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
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
}   // namespace ns_std_vector_Reallocate_OneToManyObserver

// @f4 0x1425f67a0
namespace ns_std_vector_Reallocate_BaseCallback {
// src: reasoned (VS2012 std::vector<T>::_Reallocate, inlined into a bnet translation unit)
// Grows the storage of a vector of owning {pointer, deleter} pairs: moves the elements into a new block from the
// unit's allocation hook, destroys the old ones and frees the old block.

extern void* (*bnet_impl_Memory_s_allocator)(size_t aSize);   // the unit's allocation hook
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* apBlock);    // the unit's free hook

// An owning pointer with its deleter (bnet).
struct OwnedPointer
{
    ~OwnedPointer()
    {
        if (deleter)
            deleter(ptr);
        ptr = 0;
    }

    void* ptr;
    void (*deleter)(void*);
};

struct _Nonscalar_ptr_iterator_tag
{
};

// The allocator of the vector, forwarding to the hooks.
struct OwnedPointerAllocator
{
    OwnedPointer* allocate(size_t aCount) { return (OwnedPointer*)bnet_impl_Memory_s_allocator(aCount * sizeof(OwnedPointer)); }
    void deallocate(OwnedPointer* apBlock, size_t) { bnet_impl_detail_ToValue_ctor_helper_address(apBlock); }
    void destroy(OwnedPointer* apItem)
    {
        if (apItem)
            apItem->~OwnedPointer();
    }
};

inline _Nonscalar_ptr_iterator_tag _Ptr_cat(OwnedPointer*&, OwnedPointer*&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// std::_Uninit_move<OwnedPointer*, OwnedPointer*, OwnedPointerAllocator, OwnedPointer>
OwnedPointer* std_Uninit_move_BaseCallback(OwnedPointer* _First, OwnedPointer* _Last, OwnedPointer* _Dest,
                            OwnedPointerAllocator& _Al, OwnedPointer* _Valty, _Nonscalar_ptr_iterator_tag _Tag);

class OwnedPointerVector
{
public:
    void _Reallocate(size_t _Count);

    void _Destroy(OwnedPointer* _First, OwnedPointer* _Last)
    {
        OwnedPointerAllocator _Al;
        for (; _First != _Last; ++_First)
            _Al.destroy(_First);
    }

    OwnedPointer* _Myfirst;   // 00
    OwnedPointer* _Mylast;    // 08
    OwnedPointer* _Myend;     // 10
};

void OwnedPointerVector::_Reallocate(size_t _Count)
{
    OwnedPointerAllocator _Al;
    OwnedPointer* _Ptr = _Al.allocate(_Count);

    try {
        std_Uninit_move_BaseCallback(_Myfirst, _Mylast, _Ptr, _Al, (OwnedPointer*)0, _Ptr_cat(_Myfirst, _Ptr));
    } catch (...) {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace ns_std_vector_Reallocate_BaseCallback
