// Functions of bnet/detail/Optional in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include <string.h>
#include <atomic>
#include <vector>
#include <utility>
#include <memory>
#include <type_traits>
#include <cstdint>
#include <stdarg.h>
#include <cstdarg>
#include <stdlib.h>
#include <thr/xtimec.h>
#include <random>
#include <stdexcept>
#include <stdio.h>
#include <xutility>

// @f4 0x1425ad2a0
namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_ctor {
struct Object;
struct Arg1;

struct Object
{
	unsigned int u0;
	unsigned char u4;
};

struct Arg1
{
	unsigned int u0;
};

Object* bnet_detail_Optional_bnet_ServerInfo_Protocol_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u4 = 1;
	apThis->u0 = apArg1->u0;
	return apThis;
}
}   // namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_ctor

// @f4 0x1425ad300
namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_ctor_NullOptT {
struct Object
{
    Object* bnet_detail_Optional_bnet_ServerInfo_Protocol_ctor_NullOptT();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object* Object::bnet_detail_Optional_bnet_ServerInfo_Protocol_ctor_NullOptT()
{
    value = 0;
    return this;
}
}   // namespace ns_bnet_detail_Optional_bnet_ServerInfo_Protocol_ctor_NullOptT

// @f4 0x1425e2980
namespace ns_bnet_detail_Optional_char_dtor {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void bnet_detail_Optional_char_dtor();
};

// Clears the flag if it is set.
void Object::bnet_detail_Optional_char_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace ns_bnet_detail_Optional_char_dtor

// @f4 0x1425e29a0
namespace ns_bnet_detail_Optional_bnet_Platform_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_detail_Optional_bnet_Platform_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_detail_Optional_bnet_Platform_dtor

// @f4 0x1425f1fc0
namespace ns_bnet_detail_Optional_unsigned_long_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_detail_Optional_unsigned_long_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_detail_Optional_unsigned_long_dtor

// @f4 0x1425f45d0
void* bnet_detail_Optional_unsigned_long_GetRefData(void* value)
{
    return value;
}

// @f4 0x1425f45e0
void* bnet_detail_Optional_unsigned_long_GetRefData_2(void* value)
{
    return value;
}

// @f4 0x1425fee60
namespace ns_bnet_detail_Optional_bnet_SessionAuthType_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_detail_Optional_bnet_SessionAuthType_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_detail_Optional_bnet_SessionAuthType_dtor

// @f4 0x1426000d0
void* bnet_detail_Optional_bnet_SessionAuthType_GetRefData(void* value)
{
    return value;
}

// @f4 0x1426000e0
// Returns its argument unchanged.
void* bnet_detail_Optional_bnet_SessionAuthType_GetRefData_2(void* object)
{
    return object;
}

// @f4 0x142600100
namespace ns_bnet_detail_Optional_bnet_SessionAuthType_HasData {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

unsigned int bnet_detail_Optional_bnet_SessionAuthType_HasData(UnkObject* self) {
    return self->unk04;
}
}   // namespace ns_bnet_detail_Optional_bnet_SessionAuthType_HasData

// @f4 0x142606210
namespace ns_bnet_detail_Optional_bnet_EntitlementsType_Status_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_detail_Optional_bnet_EntitlementsType_Status_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_detail_Optional_bnet_EntitlementsType_Status_dtor

// @f4 0x14260be70
typedef void (*DataReleaser)(void* data);

extern DataReleaser bnet_impl_detail_ToValue_ctor_helper_address;

struct Buffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
    uint8_t unknown018[0x88];
    uint8_t active;
};

void bnet_detail_Optional_dtor(Buffer* buffer)
{
    if (buffer->active != 0)
    {
        if (buffer->data != NULL)
        {
            bnet_impl_detail_ToValue_ctor_helper_address(buffer->data);
            buffer->data = NULL;
            buffer->unknown008 = 0;
            buffer->unknown010 = 0;
        }
        buffer->active = 0;
    }
}

// @f4 0x14260bec0
namespace ns_bnet_detail_Optional_bnet_BNetServer_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_detail_Optional_bnet_BNetServer_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_detail_Optional_bnet_BNetServer_dtor

// @f4 0x14260e2e0
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper)(uint64_t);

void bnet_detail_Optional_DestroyData_FixedString(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper(value1);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint8_t*>(arg1 + 0xa0) = static_cast<uint8_t>(0);
        return;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0xa0) = 0;
    return;
}

// @f4 0x14260e8d0
// Returns the value it is given unchanged.
void* bnet_detail_Optional_GetRefData_FixedString_128_char(void* value)
{
    return value;
}

// @f4 0x14260e8e0
// Returns the value it is given unchanged.
void* bnet_detail_Optional_GetRefData_FixedString_128_char_2(void* value)
{
    return value;
}

// @f4 0x14260e8f0
void* bnet_detail_Optional_bnet_BNetServer_GetRefData(void* value)
{
    return value;
}

// @f4 0x14260e900
void* bnet_detail_Optional_bnet_BNetServer_GetRefData_2(void* value)
{
    return value;
}

// @f4 0x14260ea50
uint32_t bnet_detail_Optional_HasData(const void* self)
{
    return *(static_cast<const unsigned char*>(self) + 0xa0);
}

// @f4 0x14260ea60
namespace ns_bnet_detail_Optional_bnet_BNetServer_HasData {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

unsigned int bnet_detail_Optional_bnet_BNetServer_HasData(UnkObject* self) {
    return self->unk04;
}
}   // namespace ns_bnet_detail_Optional_bnet_BNetServer_HasData

// @f4 0x1426224a0
namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_dtor {
extern "C" {
    void bnet_VCCS_Currency_Info_dtor(void* self);
}

struct TargetObject {
    uint8_t unk000[0xd8];
    uint8_t flag_d8;
};

void bnet_detail_Optional_bnet_VCCS_Currency_Info_dtor(TargetObject* self) {
    if (self->flag_d8 != 0) {
        bnet_VCCS_Currency_Info_dtor(self);
        self->flag_d8 = 0;
    }
}
}   // namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_dtor

// @f4 0x142623990
namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_DestroyData {
// An object with a byte flag at +0xd8.  src: reasoned name
struct Object {
    char unknown000[0xd8];
    uint8_t flag;

    void bnet_detail_Optional_bnet_VCCS_Currency_Info_DestroyData();
};

void bnet_VCCS_Currency_Info_dtor(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::bnet_detail_Optional_bnet_VCCS_Currency_Info_DestroyData()
{
    bnet_VCCS_Currency_Info_dtor(this);
    flag = 0;
}
}   // namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_DestroyData

// @f4 0x142623a10
// Returns the value it is given unchanged.
void* bnet_detail_Optional_bnet_VCCS_Currency_Info_GetRefData(void* value)
{
    return value;
}

// @f4 0x14262b4f0
void bnet_Ugc_CreationClubAuthorData_ctor(void* dest, const void* src);

struct MetadataSlot {
    MetadataSlot(const void* src) { bnet_Ugc_CreationClubAuthorData_ctor(this, src); }
};

struct OptionalMetadata {
    unsigned char storage[0x128];
    bool initialized;

    OptionalMetadata* bnet_detail_Optional_bnet_Ugc_CreationClubAuthorData_ctor(const void* src, void* unused);
};

OptionalMetadata* OptionalMetadata::bnet_detail_Optional_bnet_Ugc_CreationClubAuthorData_ctor(const void* src, void*) {
    initialized = true;
    void* dest = storage;
    ::new (dest) MetadataSlot(src);
    return this;
}

// @f4 0x14262d000
namespace ns_bnet_detail_Optional_bnet_Ugc_CreationClubAuthorData_DestroyData {
// An object with a byte flag at +0x128.  src: reasoned name
struct Object {
    char unknown000[0x128];
    uint8_t flag;

    void bnet_detail_Optional_bnet_Ugc_CreationClubAuthorData_DestroyData();
};

void bnet_Ugc_CreationClubAuthorData_dtor(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::bnet_detail_Optional_bnet_Ugc_CreationClubAuthorData_DestroyData()
{
    bnet_Ugc_CreationClubAuthorData_dtor(this);
    flag = 0;
}
}   // namespace ns_bnet_detail_Optional_bnet_Ugc_CreationClubAuthorData_DestroyData

// @f4 0x14262d070
namespace ns_bnet_detail_Optional_bool_GetData {
struct Object
{
    uint8_t value; // 0x00
};

// Returns the 8-bit field at offset 0x0.
uint32_t bnet_detail_Optional_bool_GetData(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_detail_Optional_bool_GetData

// @f4 0x14262d0a0
void* bnet_detail_Optional_bnet_Ugc_CreationClubAuthorData_GetRefData(void* value)
{
    return value;
}

// @f4 0x14262d0b0
void* bnet_detail_Optional_bnet_Ugc_CreationClubAuthorData_GetRefData_2(void* value)
{
    return value;
}

// @f4 0x14262d0d0
uint32_t bnet_detail_Optional_bnet_Ugc_CreationClubAuthorData_HasData(const void* self)
{
    return *(static_cast<const unsigned char*>(self) + 0x128);
}

// @f4 0x1426597d0
struct DeferredState
{
    uint32_t status;
    bool pending;

    void bnet_detail_Optional_bnet_Language_dtor();
};

void DeferredState::bnet_detail_Optional_bnet_Language_dtor()
{
    if (pending)
        pending = false;
}

// @f4 0x14267d3f0
namespace ns_bnet_detail_Optional_ctor {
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
    void construct(pointer p, const T& v) { ::new (p) T(v); }
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

template <int N, int A, int B, class Alloc> class FixedString;

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
    friend class bnet::_impl::FixedString<N, A, B, Alloc>;

    FixedString() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }

    FixedString(const C* s) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
        Append(s);
    }

    void Append(const C* ptr, size_t len);
    void Append(const C* ptr);
    const C* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<C, Alloc> m_data;   // 0x00
    size_t m_length;                // 0x18
    C m_buffer[N];                  // 0x20
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString() {}
    FixedString(const char* s) : _detail::FixedString<char, N, A, B, Alloc>(s) {}
    FixedString(const FixedString& that)
    {
        this->Append(that.c_str(), that.length());
    }
};

}
}

typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > String128;
// bnet optional-style holder: raw storage for a FixedString<128> + engaged flag (neutral stand-in name;
// layout from the stores: string 0x00..0x9f, flag at 0xa0).
struct Optional
{
    Optional(const char* const& value, void* unused);

    char m_storage[sizeof(String128)];    // 0x00
    bool m_valid;                                   // 0xa0
};

Optional::Optional(const char* const& value, void* unused)
{
    m_valid = true;
    void* where = m_storage;
    new (where) String128(value);
}
}   // namespace ns_bnet_detail_Optional_ctor

// @f4 0x14267f490
// Returns its argument unchanged.
void* bnet_detail_Optional_GetData(void* object)
{
    return object;
}

// @f4 0x14267f4a0
// Returns its argument unchanged.
void* bnet_detail_Optional_GetData_2(void* object)
{
    return object;
}

// @f4 0x14267f4b0
// Returns its argument unchanged.
void* bnet_detail_Optional_bnet_BNetServer_GetData(void* object)
{
    return object;
}

// @f4 0x14267f4c0
// Returns its argument unchanged.
void* bnet_detail_Optional_bnet_BNetServer_GetData_2(void* object)
{
    return object;
}

// @f4 0x14268bed0
namespace ns_bnet_detail_Optional_bnet_VCCS_Catalog_IncludeFulfillmentsT_dtor {
// An object with a flag at +0x1.  src: reasoned name
struct Object {
    char unknown000[0x1];
    bool flag;

    void bnet_detail_Optional_bnet_VCCS_Catalog_IncludeFulfillmentsT_dtor();
};

// Clears the flag if it is set.
void Object::bnet_detail_Optional_bnet_VCCS_Catalog_IncludeFulfillmentsT_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace ns_bnet_detail_Optional_bnet_VCCS_Catalog_IncludeFulfillmentsT_dtor

// @f4 0x14268bef0
namespace ns_bnet_detail_Optional_unsigned_int64_dtor {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void bnet_detail_Optional_unsigned_int64_dtor();
};

// Clears the flag if it is set.
void Object::bnet_detail_Optional_unsigned_int64_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace ns_bnet_detail_Optional_unsigned_int64_dtor

// @f4 0x14268ca60
// Returns its argument unchanged.
void* bnet_detail_Optional_bnet_VCCS_Catalog_IncludeFulfillmentsT_GetData(void* object)
{
    return object;
}

// @f4 0x14268ca80
// Returns its argument unchanged.
void* bnet_detail_Optional_bnet_VCCS_Catalog_IncludeFulfillmentsT_GetRefData(void* object)
{
    return object;
}

// @f4 0x14268ca90
// Returns its argument unchanged.
void* bnet_detail_Optional_bnet_VCCS_Catalog_IncludeFulfillmentsT_GetRefData_2(void* object)
{
    return object;
}

// @f4 0x14268caa0
// Returns its argument unchanged.
void* bnet_detail_Optional_unsigned_int64_GetRefData(void* object)
{
    return object;
}

// @f4 0x14268cab0
// Returns its argument unchanged.
void* bnet_detail_Optional_unsigned_int64_GetRefData_2(void* object)
{
    return object;
}

// @f4 0x14268cb00
namespace ns_bnet_detail_Optional_bnet_VCCS_Catalog_IncludeFulfillmentsT_HasData {
struct UnkObject {
    uint8_t unk00;
    uint8_t unk01;
};

unsigned int bnet_detail_Optional_bnet_VCCS_Catalog_IncludeFulfillmentsT_HasData(UnkObject* self) {
    return self->unk01;
}
}   // namespace ns_bnet_detail_Optional_bnet_VCCS_Catalog_IncludeFulfillmentsT_HasData

// @f4 0x14268cb10
namespace ns_bnet_detail_Optional_unsigned_int64_HasData {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int bnet_detail_Optional_unsigned_int64_HasData(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_bnet_detail_Optional_unsigned_int64_HasData

// @f4 0x14268ea60
namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_ctor {
struct StringRecord {
    StringRecord(const StringRecord&);
};
struct RecordState;
// src: reasoned optional string record copy
RecordState* bnet_detail_Optional_bnet_VCCS_Currency_Info_ctor(RecordState* self, const RecordState* other)
{
    *(reinterpret_cast<char*>(self) + 0xd8) = *(reinterpret_cast<const char*>(other) + 0xd8);
    if (*(reinterpret_cast<const char*>(other) + 0xd8))
        { void* storage = self; new (storage) StringRecord(*reinterpret_cast<const StringRecord*>(other)); }
    return self;
}
}   // namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_ctor

// @f4 0x14268fef0
namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_operator_assign {
struct StringRecord {
    StringRecord(const StringRecord& other);
    uint64_t data[27];
};

extern void bnet_VCCS_Currency_Info_operator_assign(void* dst, const void* src);
extern void bnet_VCCS_Currency_Info_dtor(void* obj);

struct AlignedStorage {
    char data[0xd8];
    void* address() { return data; }
    const void* address() const { return data; }
};

struct OptionalBase {
    AlignedStorage m_storage;
    bool m_initialized;

    void assign_value(const StringRecord& val) {
        bnet_VCCS_Currency_Info_operator_assign(m_storage.address(), &val);
    }
    void destroy_impl() {
        bnet_VCCS_Currency_Info_dtor(m_storage.address());
        m_initialized = false;
    }
    void construct(const StringRecord& val) {
        ::new (m_storage.address()) StringRecord(val);
        m_initialized = true;
    }
    void assign(const OptionalBase& rhs) {
        if (m_initialized) {
            if (rhs.m_initialized)
                assign_value(*static_cast<const StringRecord*>(rhs.m_storage.address()));
            else
                destroy_impl();
        } else {
            if (rhs.m_initialized)
                construct(*static_cast<const StringRecord*>(rhs.m_storage.address()));
        }
    }
};

struct OptionalRecord : OptionalBase {
    OptionalRecord& bnet_detail_Optional_bnet_VCCS_Currency_Info_operator_assign(const OptionalRecord& rhs);
};

OptionalRecord& OptionalRecord::bnet_detail_Optional_bnet_VCCS_Currency_Info_operator_assign(const OptionalRecord& rhs) {
    this->assign(rhs);
    return *this;
}
}   // namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_operator_assign

// @f4 0x142698070
// Returns its argument unchanged.
void* bnet_detail_Optional_bnet_Platform_GetData(void* object)
{
    return object;
}

// @f4 0x1426b6650
namespace ns_bnet_detail_Optional_unsigned_long_operator_assign {
struct Optional {
    uint32_t value;  // 00
    bool set;        // 04
};

// Assigns the value and marks it set.
Optional* bnet_detail_Optional_unsigned_long_operator_assign(Optional* optional, const uint32_t* value)
{
    if (optional->set) {
        optional->value = *value;
    } else {
        optional->value = *value;
        optional->set = true;
    }
    return optional;
}
}   // namespace ns_bnet_detail_Optional_unsigned_long_operator_assign

// @f4 0x1426cc830
namespace ns_bnet_detail_Optional_int_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_detail_Optional_int_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_detail_Optional_int_dtor

// @f4 0x1426d7af0
namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_operator_assign_2 {
// An optional StringRecord: assign over the held value, or copy-construct one in place and mark it set.
// src: reasoned name (Optional::assign; the same code as 1426d7aa0); LocalStringRecord's copy constructor is from the shared map.

struct LocalStringRecord {
    char data[0xd8];
    LocalStringRecord(const LocalStringRecord& other);
    ~LocalStringRecord();
};

void bnet_VCCS_Currency_Info_operator_assign(LocalStringRecord* self, const LocalStringRecord& other);

inline void construct(LocalStringRecord* where, const LocalStringRecord& value)
{
    ::new (where) LocalStringRecord(value);
}

struct Optional {
    LocalStringRecord value;
    bool set;
    Optional& assign(const LocalStringRecord& other);
};

Optional& Optional::assign(const LocalStringRecord& other)
{
    if (set) {
        bnet_VCCS_Currency_Info_operator_assign(&value, other);
    } else {
        construct(&value, other);
        set = true;
    }
    return *this;
}
}   // namespace ns_bnet_detail_Optional_bnet_VCCS_Currency_Info_operator_assign_2

// @f4 0x1426e1a20
struct FlagValue
{
    uint32_t unknown000;
    uint8_t unknown004;
};

FlagValue* bnet_detail_Optional_bnet_VCCS_Fulfillment_DetailsType_ctor(FlagValue* object, FlagValue* source)
{
    object->unknown004 = source->unknown004;
    if (source->unknown004)
    {
        object->unknown000 = source->unknown000;
        source->unknown004 = 0;
    }
    return object;
}

// @f4 0x1426e1a40
namespace ns_bnet_detail_Optional_bnet_VCCS_Fulfillment_DetailsType_ctor_NullOptT {
struct Object
{
    Object* bnet_detail_Optional_bnet_VCCS_Fulfillment_DetailsType_ctor_NullOptT();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object* Object::bnet_detail_Optional_bnet_VCCS_Fulfillment_DetailsType_ctor_NullOptT()
{
    value = 0;
    return this;
}
}   // namespace ns_bnet_detail_Optional_bnet_VCCS_Fulfillment_DetailsType_ctor_NullOptT

// @f4 0x1426e1b00
namespace ns_bnet_detail_Optional_bnet_VCCS_Fulfillment_DetailsType_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_detail_Optional_bnet_VCCS_Fulfillment_DetailsType_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_detail_Optional_bnet_VCCS_Fulfillment_DetailsType_dtor

// @f4 0x14262c930
namespace ns_bnet_detail_Optional_bnet_Ugc_CreationClubAuthorData_dtor {
struct TargetObject {
    uint8_t unk00[0x128];
    uint8_t flag_128;
};

extern "C" {
    void bnet_Ugc_CreationClubAuthorData_dtor(TargetObject* self);
}

void bnet_detail_Optional_bnet_Ugc_CreationClubAuthorData_dtor(TargetObject* self) {
    if (self->flag_128 != 0) {
        bnet_Ugc_CreationClubAuthorData_dtor(self);
        self->flag_128 = 0;
    }
}
}   // namespace ns_bnet_detail_Optional_bnet_Ugc_CreationClubAuthorData_dtor
