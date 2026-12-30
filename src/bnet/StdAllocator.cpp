// Functions of bnet/StdAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <assert.h>
#include <intrin.h>
#include <type_traits>
#include <utility>
#include <vector>
#include <memory>
#include <stdint.h>
#include <algorithm>
#include <xmemory>
#include <string.h>
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xutility>
#include <stdexcept>
#include <bitset>
#include <atomic>
#include <stdarg.h>
#include "shared/Details.h"
#include "shared/FixedString.h"

// @f4 0x1425b0e30
namespace ns_bnet_impl_StdAllocator_bnet_UniquePtr_bnet_Job_destroy {
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void bnet_impl_StdAllocator_bnet_UniquePtr_bnet_Job_destroy(void* context, CleanupObject* object)
{
    if (object == NULL)
        return;
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_UniquePtr_bnet_Job_destroy

// @f4 0x1425f7560
namespace ns_bnet_impl_StdAllocator_bnet_BNetErrorResult_construct {
namespace bnet {
namespace _impl {
// src: PDB 1.10.155
template <class T>
class StdAllocator {
public:
    void construct(T* dest, const T& source);
};

namespace _detail {
// src: reasoned from FixedString::Append and the string copy constructor
template <class CharT, unsigned int N, bool B1, bool B2, class Alloc>
class FixedString {
public:
    FixedString(const FixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        Append(other.m_buffer, other.m_length);
    }

private:
    void Append(const CharT* text, unsigned __int64 count);
    unsigned __int64 m_head;
    unsigned __int64 m_length;
    CharT m_buffer[N];
};
}
}

// src: PDB 1.10.155
class BNetErrorResult {
    // src: reasoned from the error value and bounded message copied together
    unsigned __int64 m_error;
    _impl::_detail::FixedString<char, 256, false, false, _impl::StdAllocator<char> > m_message;
};

namespace _impl {
// src: PDB 1.10.155
template <>
void StdAllocator<BNetErrorResult>::construct(BNetErrorResult* dest, const BNetErrorResult& source)
{
    ::new (dest) BNetErrorResult(source);
}
}
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_BNetErrorResult_construct

// @f4 0x1425f7720
namespace ns_bnet_impl_StdAllocator_bnet_UniquePtr_bnet_BaseCallback_destroy {
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void bnet_impl_StdAllocator_bnet_UniquePtr_bnet_BaseCallback_destroy(void* context, CleanupObject* object)
{
    if (object == NULL)
        return;
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_UniquePtr_bnet_BaseCallback_destroy

// @f4 0x142610040
namespace ns_bnet_impl_StdAllocator_construct_HttpHeader {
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
    void bnet_impl_StdAllocator_construct_HttpHeader(Value* p, const Value& value);
};

void Allocator::bnet_impl_StdAllocator_construct_HttpHeader(Value* p, const Value& value)
{
    ::new (p) Value(value);
}
}   // namespace ns_bnet_impl_StdAllocator_construct_HttpHeader

// @f4 0x1426101e0
namespace ns_bnet_impl_StdAllocator_destroy_HttpHeader {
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
}   // namespace ns_bnet_impl_StdAllocator_destroy_HttpHeader

// @f4 0x142624830
namespace ns_bnet_impl_StdAllocator_bnet_VCCS_AssociatedMedia_destroy {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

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

extern "C" void bnet_impl_StdAllocator_bnet_VCCS_AssociatedMedia_destroy(Cls* self, Cls* obj)
{
    if (obj == nullptr) {
        return;
    }
    void* p = obj->ptrf0;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(p);
        obj->ptrf0 = nullptr;
        obj->ptrf8 = nullptr;
        obj->ptr100 = nullptr;
    }
    void* q = obj->ptr08;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper)(q);
        obj->ptr08 = nullptr;
        obj->ptr10 = nullptr;
        obj->ptr18 = nullptr;
    }
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_VCCS_AssociatedMedia_destroy

// @f4 0x1426248b0
namespace ns_bnet_impl_StdAllocator_bnet_MediaImageFile_destroy {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_StdAllocator_bnet_MediaImageFile_destroy(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_MediaImageFile_destroy

// @f4 0x1426248e0
namespace ns_bnet_impl_StdAllocator_bnet_MediaLink_destroy {
// A buffer of three pointers: start, end and capacity.
struct Buffer {
    void* begin;
    void* end;
    void* limit;
};

// Something that owns two buffers.
struct Owner {
    Buffer first;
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
    Buffer second;
};

// Releases memory obtained from the engine's allocator.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

// Frees both buffers of the owner (the second one first) and clears their pointers.
void bnet_impl_StdAllocator_bnet_MediaLink_destroy(void* unused, Owner* owner)
{
    if (owner) {
        if (owner->second.begin) {
            bnet_impl_detail_ToValue_ctor_helper(owner->second.begin);
            owner->second.begin = 0;
            owner->second.end = 0;
            owner->second.limit = 0;
        }
        if (owner->first.begin) {
            bnet_impl_detail_ToValue_ctor_helper(owner->first.begin);
            owner->first.begin = 0;
            owner->first.end = 0;
            owner->first.limit = 0;
        }
    }
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_MediaLink_destroy

// @f4 0x1426271c0
namespace ns_bnet_impl_StdAllocator_construct_Count {
namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString&& other);
    void* buf[12];
};
}}}

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > Str;

struct Entry
{
    Entry(Entry&& other) : str((Str&&)other.str), value(other.value) {}
    Str str;
    uint32_t value;
};

void bnet_impl_StdAllocator_construct_Count(void* alloc, Entry* dest, Entry* src)
{
    new (dest) Entry((Entry&&)*src);
}
}   // namespace ns_bnet_impl_StdAllocator_construct_Count

// @f4 0x142627280
namespace ns_bnet_impl_StdAllocator_destroy_Count {
extern void* bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_impl_StdAllocator_destroy_Count(void* apArg1, void* apArg2)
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
}   // namespace ns_bnet_impl_StdAllocator_destroy_Count

// @f4 0x142632bf0
namespace ns_bnet_impl_StdAllocator_construct_FixedString_32 {
// src: placeholder name bnet_impl_StdAllocator_construct_FixedString_32 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_impl_detail_FixedString_ctor_char_32(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_impl_detail_FixedString_ctor_char_32(this, &other); }
};

void bnet_impl_StdAllocator_construct_FixedString_32(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_bnet_impl_StdAllocator_construct_FixedString_32

// @f4 0x142636940
namespace ns_bnet_impl_StdAllocator_construct_FixedString_128 {
// src: placeholder name bnet_impl_StdAllocator_construct_FixedString_128 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_impl_detail_FixedString_ctor_char_128(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_impl_detail_FixedString_ctor_char_128(this, &other); }
};

void bnet_impl_StdAllocator_construct_FixedString_128(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_bnet_impl_StdAllocator_construct_FixedString_128

// @f4 0x142638110
namespace ns_bnet_impl_StdAllocator_bnet_UgcAuthor_destroy {
extern void* bnet_impl_detail_ToValue_ctor_helper_address;

void bnet_impl_StdAllocator_bnet_UgcAuthor_destroy(void* apArg1, void* apArg2)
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
}   // namespace ns_bnet_impl_StdAllocator_bnet_UgcAuthor_destroy

// @f4 0x14263c3e0
namespace ns_bnet_impl_StdAllocator_construct_FixedString_10 {
// src: PC_PDB_2019 0x14263c3e0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_impl_detail_FixedString_ctor_char_10(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_impl_detail_FixedString_ctor_char_10(this, &other); }
};

void bnet_impl_StdAllocator_construct_FixedString_10(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_bnet_impl_StdAllocator_construct_FixedString_10

// @f4 0x1426477e0
namespace ns_bnet_impl_StdAllocator_bnet_NetworkLoop_Connection_construct {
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

void bnet_impl_StdAllocator_bnet_NetworkLoop_Connection_construct(void* unused, Object* dest, const Object& source)
{
    ::new (dest) Object(source);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_NetworkLoop_Connection_construct

// @f4 0x142647870

struct RequestBase
{
	~RequestBase();

	char data[0xa68];
};

struct RequestOptions
{
	~RequestOptions();
};

struct Request : RequestBase
{
	RequestOptions options; // +0xa68
};

void bnet_impl_StdAllocator_bnet_NetworkLoop_Connection_destroy(void* arg1, Request* arg2)
{
	if (arg2)
		arg2->~Request();
}


// @f4 0x142666d30
namespace ns_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_construct {
// src: placeholder name bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_construct (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_ExternalIdAccountInfo_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_ExternalIdAccountInfo_ctor(this, &other); }
};

void bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_construct

// @f4 0x142666dd0
namespace ns_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_destroy {
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct std_Wrap_alloc_destroy_ExternalIdAccountInfo_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

extern "C" void bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_destroy(std_Wrap_alloc_destroy_ExternalIdAccountInfo_Struct* self, std_Wrap_alloc_destroy_ExternalIdAccountInfo_Struct* obj)
{
    if (obj == nullptr)
        return;

    void* p48 = obj->unk48;
    if (p48 != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(p48);
        obj->unk48 = nullptr;
        obj->unk50 = nullptr;
        obj->unk58 = nullptr;
    }

    void* p00 = obj->unk00;
    if (p00 != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(p00);
        obj->unk00 = nullptr;
        obj->unk08 = nullptr;
        obj->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_destroy

// @f4 0x142672350
void bnet_Entitlements_Item_ctor(void* dest, void* src);

struct EntitlementItem {
    EntitlementItem(void* src) { bnet_Entitlements_Item_ctor(this, src); }
};

void bnet_impl_StdAllocator_bnet_Entitlements_Item_construct(void*, void* dest, void* src) {
    ::new (dest) EntitlementItem(src);
}

// @f4 0x14268a250
namespace ns_bnet_impl_StdAllocator_construct_32_0 {
// src: PC_PDB_2019 0x14268a250 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_impl_detail_FixedString_ctor_32_0(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_impl_detail_FixedString_ctor_32_0(this, &other); }
};

void bnet_impl_StdAllocator_construct_32_0(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_bnet_impl_StdAllocator_construct_32_0

// @f4 0x14268a300
namespace ns_bnet_impl_StdAllocator_destroy_32_0 {
extern void* bnet_impl_detail_ToValue_ctor_helper;

void bnet_impl_StdAllocator_destroy_32_0(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(bnet_impl_detail_ToValue_ctor_helper);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace ns_bnet_impl_StdAllocator_destroy_32_0

// @f4 0x14268d080
namespace ns_bnet_impl_StdAllocator_destroy_VCCS {
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct std_Wrap_alloc_destroy_ExternalIdAccountInfo_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

extern "C" void bnet_impl_StdAllocator_destroy_VCCS(std_Wrap_alloc_destroy_ExternalIdAccountInfo_Struct* self, std_Wrap_alloc_destroy_ExternalIdAccountInfo_Struct* obj)
{
    if (obj == nullptr)
        return;

    void* p48 = obj->unk48;
    if (p48 != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(p48);
        obj->unk48 = nullptr;
        obj->unk50 = nullptr;
        obj->unk58 = nullptr;
    }

    void* p00 = obj->unk00;
    if (p00 != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(p00);
        obj->unk00 = nullptr;
        obj->unk08 = nullptr;
        obj->unk10 = nullptr;
    }
}
}   // namespace ns_bnet_impl_StdAllocator_destroy_VCCS

// @f4 0x14268d0e0
namespace ns_bnet_impl_StdAllocator_bnet_VCCS_Fulfillment_Item_destroy {

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* handle);


struct HandleBuffer {
    ~HandleBuffer()
    {
        if (handle) {
            bnet_impl_detail_ToValue_ctor_helper(handle);
            handle = 0;
            end = 0;
            capacity = 0;
        }
    }

    void* handle;
    void* end;
    void* capacity;
};

struct Element {
    ~Element()
    {
        if (active)
            active = false;
    }

    uint64_t unk00;
    HandleBuffer buffer;    // +0x8
    char unk20[0x18];
    Details details;        // +0x38
    char unk288[8];
    bool active;            // +0x290
};

// src: PC_PDB_2019 0x14268d0e0
// Drops the owning flag of the block, releases the counted handle it carries and then hands the
// block's own allocation back to the allocator slot and clears the three bookkeeping pointers.
// If releasing the handle throws, the block's allocation is given back before the throw continues.
void bnet_impl_StdAllocator_bnet_VCCS_Fulfillment_Item_destroy(void* pContext, Element* pBlock)
{
    if (pBlock)
        pBlock->~Element();
}

}   // namespace ns_bnet_impl_StdAllocator_bnet_VCCS_Fulfillment_Item_destroy

// @f4 0x142692270
namespace ns_bnet_impl_StdAllocator_bnet_VCCS_AssociatedMedia_construct {
// addr: 0x1426d1710
// src: reasoned

struct S_bnet_VCCS_AssociatedMedia_ctor
{
    S_bnet_VCCS_AssociatedMedia_ctor(const S_bnet_VCCS_AssociatedMedia_ctor& other);
};

void bnet_impl_StdAllocator_bnet_VCCS_AssociatedMedia_construct(void* unused, S_bnet_VCCS_AssociatedMedia_ctor* ptr, const S_bnet_VCCS_AssociatedMedia_ctor& val)
{
    ::new (ptr) S_bnet_VCCS_AssociatedMedia_ctor(val);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_VCCS_AssociatedMedia_construct

// @f4 0x1426922a0
namespace ns_bnet_impl_StdAllocator_construct_VCCS_Catalog_LocalizationData {
// src: PC_PDB_2019 0x1426922a0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(this, &other); }
};

void bnet_impl_StdAllocator_construct_VCCS_Catalog_LocalizationData(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_bnet_impl_StdAllocator_construct_VCCS_Catalog_LocalizationData

// @f4 0x1426922d0
namespace ns_bnet_impl_StdAllocator_bnet_VCCS_Catalog_Item_construct {
// src: PC_PDB_2019 0x1426922d0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_VCCS_Catalog_Item_ctor_2(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_VCCS_Catalog_Item_ctor_2(this, &other); }
};

void bnet_impl_StdAllocator_bnet_VCCS_Catalog_Item_construct(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_VCCS_Catalog_Item_construct

// @f4 0x142692300
namespace ns_bnet_impl_StdAllocator_bnet_VCCS_Fulfillment_Item_construct {
// src: placeholder name bnet_impl_StdAllocator_bnet_VCCS_Fulfillment_Item_construct (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_VCCS_Fulfillment_Item_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_VCCS_Fulfillment_Item_ctor(this, &other); }
};

void bnet_impl_StdAllocator_bnet_VCCS_Fulfillment_Item_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_VCCS_Fulfillment_Item_construct

// @f4 0x142692330
namespace ns_bnet_impl_StdAllocator_bnet_VCCS_Price_construct {
// src: placeholder name bnet_impl_StdAllocator_bnet_VCCS_Price_construct (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_VCCS_Price_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_VCCS_Price_ctor(this, &other); }
};

void bnet_impl_StdAllocator_bnet_VCCS_Price_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_VCCS_Price_construct

// @f4 0x142694a20
namespace ns_bnet_impl_StdAllocator_bnet_CMS_Message_construct {
// src: placeholder name bnet_impl_StdAllocator_bnet_CMS_Message_construct (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_CMS_Message_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_CMS_Message_ctor(this, &other); }
};

void bnet_impl_StdAllocator_bnet_CMS_Message_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_CMS_Message_construct

// @f4 0x142696d20
namespace ns_bnet_impl_StdAllocator_construct_Status {
namespace bnet { namespace Status {
class ExtServerStatusResult {
public:
    class StatusEntry {
    public:
        StatusEntry(const StatusEntry& other);
            uint64_t unk00;
            uint64_t unk08;
    };
};
}
namespace _impl {
template <class T>
class StdAllocator {
public:
    void construct(T* p, const T& val);   // construct
};
}
}

typedef bnet::Status::ExtServerStatusResult::StatusEntry StatusEntry;

// bnet::_impl::StdAllocator<StatusEntry>::construct (placement copy)
template <>
void bnet::_impl::StdAllocator<StatusEntry>::construct(StatusEntry* p, const StatusEntry& val) {
    ::new (p) StatusEntry(val);
}
}   // namespace ns_bnet_impl_StdAllocator_construct_Status

// @f4 0x142696d90
namespace ns_bnet_impl_StdAllocator_destroy_Status {
extern "C" void (__fastcall *bnet_impl_detail_ToValue_ctor_helper)(void* ptr);

struct Vec {
    void* ptr;
    void* end;
    void* cap;
};

struct Pair {
    Vec a;
    uint8_t pad18[0x48];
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
}   // namespace ns_bnet_impl_StdAllocator_destroy_Status

// @f4 0x14269c3d0

void bnet_impl_detail_FixedString_ctor_char_64(void* dst, void* src);

class CdpChunk
{
public:
    void* m_first;
    void* m_second;
    FixedString m_text;
    CdpChunk(CdpChunk&& other, CdpChunk* target)
    {
        if (target)
        {
            m_first = other.m_first;
            m_second = other.m_second;
            void* d = &m_text;
            void* s = &other.m_text;
            bnet_impl_detail_FixedString_ctor_char_64(d, s);
        }
    }
};

// src: PC_PDB_2019 0x14269c3d0
void bnet_impl_StdAllocator_bnet_CdpChunk_construct(void* self, CdpChunk* dst, CdpChunk& src)
{
    new (dst) CdpChunk(static_cast<CdpChunk&&>(src), dst);
}

// @f4 0x14269c460
namespace ns_bnet_impl_StdAllocator_bnet_CdpChunk_destroy {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* block);
struct Object {
    char pad00[0x10];
    void* first;  // 10
    void* last;   // 18
    void* end;    // 20
};

// Frees the object's block at +0x10 through the function at 0x1465a34c0 and clears it.
void bnet_impl_StdAllocator_bnet_CdpChunk_destroy(void* self, Object* object)
{
    if (object) {
        if (object->first) {
            bnet_impl_detail_ToValue_ctor_helper(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
    }
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_CdpChunk_destroy

// @f4 0x1426b2c00
namespace ns_bnet_impl_StdAllocator_bnet_MediaImage_construct {
// bnet_impl_StdAllocator_bnet_MediaImage_construct: allocator construct of a (FixedString, vector) pair by move
struct LocalFixedString
{
    LocalFixedString(LocalFixedString&& arOther);
    ~LocalFixedString();
    char data[0x68];
};

struct VectorVal
{
    VectorVal() : pAlloc(0), pFirst(0), pLast(0) {}
    ~VectorVal();
    void* pAlloc;
    void* pFirst;
    void* pLast;
};

struct Vector : VectorVal
{
    Vector(Vector&& arOther) : pEnd(0)
    {
        bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(arOther);
    }
    void bnet_impl_FixedVector_operator_assign_MediaImageFile_3_1_2(Vector& arOther); // _Assign_rv

    void* pEnd;
};

struct Pair
{
    Pair(Pair&& arOther) : first(std::move(arOther.first)), second(std::move(arOther.second)) {}
    LocalFixedString first;   // +0x00
    Vector second;       // +0x68
};

struct Allocator
{
    void bnet_impl_StdAllocator_bnet_MediaImage_construct(Pair* apWhere, Pair&& arValue);
};

void Allocator::bnet_impl_StdAllocator_bnet_MediaImage_construct(Pair* apWhere, Pair&& arValue)
{
    ::new (apWhere) Pair(std::move(arValue));
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_MediaImage_construct

// @f4 0x1426b2c70
namespace ns_bnet_impl_StdAllocator_bnet_MediaImageFile_construct {
// src: PC_PDB_2019 0x1426b2c70 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_MediaImageFile_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_MediaImageFile_ctor(this, &other); }
};

void bnet_impl_StdAllocator_bnet_MediaImageFile_construct(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_MediaImageFile_construct

// @f4 0x1426b2ca0
namespace ns_bnet_impl_StdAllocator_bnet_MediaImageFile_construct_2 {
// src: placeholder name bnet_impl_StdAllocator_bnet_MediaImageFile_construct_2 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_MediaImageFile_ctor_2(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_MediaImageFile_ctor_2(this, &other); }
};

void bnet_impl_StdAllocator_bnet_MediaImageFile_construct_2(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_MediaImageFile_construct_2

// @f4 0x1426b2cd0
namespace ns_bnet_impl_StdAllocator_bnet_MediaLink_construct {
// std::allocator-style construct: copy-constructs a bnet value in place.
void bnet_impl_detail_FixedString_ctor_char_70(void* self, const void* other); // copy-constructs the base part
void bnet_impl_detail_FixedString_ctor_char_300(void* self, const void* other);  // copy-constructs the member

struct Base
{
    char data[0x68];
    Base(const Base& other) { bnet_impl_detail_FixedString_ctor_char_70(this, &other); }
    ~Base();
};

struct Member
{
    void* data[2];
    Member(const Member& other) { bnet_impl_detail_FixedString_ctor_char_300(this, &other); }
    ~Member();
};

struct Value : Base
{
    int value;
    Member member;
    Value(const Value& other) : Base(other), value(other.value), member(other.member)
    {
    }
};

struct Allocator
{
    void bnet_impl_StdAllocator_bnet_MediaLink_construct(Value* p, const Value& value);
};

void Allocator::bnet_impl_StdAllocator_bnet_MediaLink_construct(Value* p, const Value& value)
{
    ::new (p) Value(value);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_MediaLink_construct

// @f4 0x1426b2d30
namespace ns_bnet_impl_StdAllocator_bnet_VCCS_Price_construct_2 {
// src: placeholder name bnet_impl_StdAllocator_bnet_VCCS_Price_construct_2 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_VCCS_Price_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_VCCS_Price_ctor(this, &other); }
};

void bnet_impl_StdAllocator_bnet_VCCS_Price_construct_2(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_VCCS_Price_construct_2

// @f4 0x1426b2d60
namespace ns_bnet_impl_StdAllocator_bnet_UgcAuthor_construct {
// src: PC_PDB_2019 0x1426b2d60 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_impl_detail_FixedString_ctor_char_40(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_impl_detail_FixedString_ctor_char_40(this, &other); }
};

void bnet_impl_StdAllocator_bnet_UgcAuthor_construct(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_UgcAuthor_construct

// @f4 0x1426b2d90
namespace ns_bnet_impl_StdAllocator_bnet_UgcComment_construct {
// src: placeholder name bnet_impl_StdAllocator_bnet_UgcComment_construct (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_UgcComment_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_UgcComment_ctor(this, &other); }
};

void bnet_impl_StdAllocator_bnet_UgcComment_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_UgcComment_construct

// @f4 0x1426b2dc0
namespace ns_bnet_impl_StdAllocator_bnet_UgcContent_construct {
// src: PC_PDB_2019 0x1426b2dc0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_UgcContent_ctor_2(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_UgcContent_ctor_2(this, &other); }
};

void bnet_impl_StdAllocator_bnet_UgcContent_construct(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (where) Element(value);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_UgcContent_construct

// @f4 0x1426b2df0
namespace ns_bnet_impl_StdAllocator_bnet_UgcNotification_construct {
// src: placeholder name bnet_impl_StdAllocator_bnet_UgcNotification_construct (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_UgcNotification_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_UgcNotification_ctor(this, &other); }
};

void bnet_impl_StdAllocator_bnet_UgcNotification_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_UgcNotification_construct

// @f4 0x1426b2e20
namespace ns_bnet_impl_StdAllocator_bnet_UgcReleaseNote_construct {
void bnet_UgcReleaseNote_ctor(void* self, void* arg);

class T
{
public:
    T(void* arg, T* target)
    {
        if (target)
            bnet_UgcReleaseNote_ctor(this, arg);
    }
};

// src: PC_PDB_2019 0x1426b2e20
void bnet_impl_StdAllocator_bnet_UgcReleaseNote_construct(void* self, T* dst, void* arg)
{
    new (dst) T(arg, dst);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_UgcReleaseNote_construct

// @f4 0x1426d01e0
struct Base_bnet_EntitlementsType_BaseMapping_ctor_2
{
    Base_bnet_EntitlementsType_BaseMapping_ctor_2(const Base_bnet_EntitlementsType_BaseMapping_ctor_2& src);
    char data[0x728];
};

struct Item : Base_bnet_EntitlementsType_BaseMapping_ctor_2
{
    Item(const Item& src) : Base_bnet_EntitlementsType_BaseMapping_ctor_2(src), extra(src.extra) {}
    uint64_t extra;     // 0x728
};


void bnet_impl_StdAllocator_bnet_Entitlements_Mapping_construct(void* unused, Item* dst, const Item* src)
{
    new (dst) Item(*src);
}

// @f4 0x1426d2d70
namespace ns_bnet_impl_StdAllocator_bnet_VCCS_AssociatedMedia_construct_2 {
// addr: 0x1426d1710
// src: reasoned

struct S_bnet_VCCS_AssociatedMedia_ctor
{
    S_bnet_VCCS_AssociatedMedia_ctor(const S_bnet_VCCS_AssociatedMedia_ctor& other);
};

void bnet_impl_StdAllocator_bnet_VCCS_AssociatedMedia_construct_2(void* unused, S_bnet_VCCS_AssociatedMedia_ctor* ptr, const S_bnet_VCCS_AssociatedMedia_ctor& val)
{
    ::new (ptr) S_bnet_VCCS_AssociatedMedia_ctor(val);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_VCCS_AssociatedMedia_construct_2

// @f4 0x1426d2da0
namespace ns_bnet_impl_StdAllocator_construct_VCCS_Catalog_LocalizationData_2 {
// src: placeholder name bnet_impl_StdAllocator_construct_VCCS_Catalog_LocalizationData_2 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_VCCS_Catalog_LocalizationData_FieldData_ctor(this, &other); }
};

void bnet_impl_StdAllocator_construct_VCCS_Catalog_LocalizationData_2(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_bnet_impl_StdAllocator_construct_VCCS_Catalog_LocalizationData_2

// @f4 0x1426d2dd0
namespace ns_bnet_impl_StdAllocator_bnet_VCCS_Fulfillment_Item_construct_2 {
// src: placeholder name bnet_impl_StdAllocator_bnet_VCCS_Fulfillment_Item_construct_2 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_VCCS_Fulfillment_Item_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_VCCS_Fulfillment_Item_ctor(this, &other); }
};

void bnet_impl_StdAllocator_bnet_VCCS_Fulfillment_Item_construct_2(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (ptr) FixedString64(*value);
}
}   // namespace ns_bnet_impl_StdAllocator_bnet_VCCS_Fulfillment_Item_construct_2

// @f4 0x1426dba50
void bnet_LegalDocument_ctor(void* self, void* arg);

class T
{
public:
    T(void* arg, T* target)
    {
        if (target)
            bnet_LegalDocument_ctor(this, arg);
    }
};

// src: PC_PDB_2019 0x1426dba50
void bnet_impl_StdAllocator_bnet_LegalDocument_construct(void* self, T* dst, void* arg)
{
    new (dst) T(arg, dst);
}

// @f4 0x1426dd460
struct Record {
    char data[0x1648];
};
extern void (*bnet_impl_Memory_s_allocator)(size_t size);

// Calls the hook at 0x1465a34b8 with the size of count records.
void bnet_impl_StdAllocator_allocate(void* context, size_t count)
{
    bnet_impl_Memory_s_allocator(count * sizeof(Record));
}

// @f4 0x1426dd480
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* argument);  // a function pointer set at run time

// Calls the hook at 0x1465a34c0 with the second argument.
void bnet_impl_StdAllocator_deallocate(void* context, void* argument)
{
    bnet_impl_detail_ToValue_ctor_helper(argument);
}

// @f4 0x1426dd490
namespace ns_bnet_impl_StdAllocator_destroy_Ref_count_obj_alloc {
class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Release(void* argument);  // slot 2
};

// Calls slot 2 of the object (if any) with null.
void bnet_impl_StdAllocator_destroy_Ref_count_obj_alloc(void* context, Object* object)
{
    if (object) {
        object->Release(0);
    }
}
}   // namespace ns_bnet_impl_StdAllocator_destroy_Ref_count_obj_alloc
