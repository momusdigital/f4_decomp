// Functions of bnet/Optional in the original source (src: PDB 1.10.155).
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
#include <type_traits>
#include <stdarg.h>
#include <cstdarg>
#include <memory>
#include <stdlib.h>
#include <stdexcept>
#include <utility>

// @f4 0x1425ad290
namespace ns_bnet_Optional_bnet_ServerInfo_Protocol_1_ctor {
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

Object* bnet_Optional_bnet_ServerInfo_Protocol_1_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u4 = 1;
	apThis->u0 = apArg1->u0;
	return apThis;
}
}   // namespace ns_bnet_Optional_bnet_ServerInfo_Protocol_1_ctor

// @f4 0x1425ad2f0
namespace ns_bnet_Optional_bnet_ServerInfo_Protocol_1_ctor_NullOptT {
struct Object
{
    Object* bnet_Optional_bnet_ServerInfo_Protocol_1_ctor_NullOptT();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object* Object::bnet_Optional_bnet_ServerInfo_Protocol_1_ctor_NullOptT()
{
    value = 0;
    return this;
}
}   // namespace ns_bnet_Optional_bnet_ServerInfo_Protocol_1_ctor_NullOptT

// @f4 0x1425e2970
namespace ns_bnet_Optional_char_1_dtor {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void bnet_Optional_char_1_dtor();
};

// Clears the flag if it is set.
void Object::bnet_Optional_char_1_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace ns_bnet_Optional_char_1_dtor

// @f4 0x1425e2990
namespace ns_bnet_Optional_bnet_Platform_1_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_bnet_Platform_1_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_Optional_bnet_Platform_1_dtor

// @f4 0x1425f1fb0
namespace ns_bnet_Optional_unsigned_long_1_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_unsigned_long_1_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_Optional_unsigned_long_1_dtor

// @f4 0x1425fee50
namespace ns_bnet_Optional_bnet_SessionAuthType_1_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_bnet_SessionAuthType_1_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_Optional_bnet_SessionAuthType_1_dtor

// @f4 0x142606200
namespace ns_bnet_Optional_bnet_EntitlementsType_Status_1_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_bnet_EntitlementsType_Status_1_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_Optional_bnet_EntitlementsType_Status_1_dtor

// @f4 0x14260be30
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

void bnet_Optional_dtor(Buffer* buffer)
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

// @f4 0x14260beb0
namespace ns_bnet_Optional_bnet_BNetServer_1_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_bnet_BNetServer_1_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_Optional_bnet_BNetServer_1_dtor

// @f4 0x142622470
namespace ns_bnet_Optional_bnet_VCCS_Currency_Info_1_dtor {
extern "C" {
    void bnet_VCCS_Currency_Info_dtor(void* self);
}

struct TargetObject {
    uint8_t unk000[0xd8];
    uint8_t flag_d8;
};

void bnet_Optional_bnet_VCCS_Currency_Info_1_dtor(TargetObject* self) {
    if (self->flag_d8 != 0) {
        bnet_VCCS_Currency_Info_dtor(self);
        self->flag_d8 = 0;
    }
}
}   // namespace ns_bnet_Optional_bnet_VCCS_Currency_Info_1_dtor

// @f4 0x14262b4b0
void bnet_Ugc_CreationClubAuthorData_ctor(void* dest, const void* src);

struct MetadataSlot {
    MetadataSlot(const void* src) { bnet_Ugc_CreationClubAuthorData_ctor(this, src); }
};

struct OptionalMetadata {
    unsigned char storage[0x128];
    bool initialized;

    OptionalMetadata* bnet_Optional_bnet_Ugc_CreationClubAuthorData_1_ctor(const void* src, void* unused);
};

OptionalMetadata* OptionalMetadata::bnet_Optional_bnet_Ugc_CreationClubAuthorData_1_ctor(const void* src, void*) {
    initialized = true;
    void* dest = storage;
    ::new (dest) MetadataSlot(src);
    return this;
}

// @f4 0x1426597c0
namespace ns_bnet_Optional_bnet_Language_1_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_bnet_Language_1_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_Optional_bnet_Language_1_dtor

// @f4 0x14267d3a0
void bnet_impl_detail_FixedString_Append_char_128(void* self, const char* text);

struct Vec {
    char* first;
    char* last;
    char* end;
    Vec() : first(0), last(0), end(0) {}
    ~Vec();
    void clear() { last = first; }
};

struct FixedString128 {
    Vec m_vec;
    size_t m_len;
    char m_buf[0x80];

    void Clear() {
        m_len = 0;
        m_buf[0] = 0;
        m_vec.clear();
    }

    FixedString128(const char* text) : m_vec() {
        Clear();
        bnet_impl_detail_FixedString_Append_char_128(this, text);
    }
};

struct OptionalString {
    unsigned char storage[0xa0];
    bool initialized;
    OptionalString* bnet_Optional_ctor(const char* const& text, void*);
};

OptionalString* OptionalString::bnet_Optional_ctor(const char* const& text, void*) {
    initialized = true;
    void* dest = storage;
    ::new (dest) FixedString128(text);
    return this;
}

// @f4 0x14268bec0
namespace ns_bnet_Optional_bnet_VCCS_Catalog_IncludeFulfillmentsT_1_dtor {
// An object with a flag at +0x1.  src: reasoned name
struct Object {
    char unknown000[0x1];
    bool flag;

    void bnet_Optional_bnet_VCCS_Catalog_IncludeFulfillmentsT_1_dtor();
};

// Clears the flag if it is set.
void Object::bnet_Optional_bnet_VCCS_Catalog_IncludeFulfillmentsT_1_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace ns_bnet_Optional_bnet_VCCS_Catalog_IncludeFulfillmentsT_1_dtor

// @f4 0x14268bee0
namespace ns_bnet_Optional_unsigned_int64_1_dtor {
// An object with a flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    bool flag;

    void bnet_Optional_unsigned_int64_1_dtor();
};

// Clears the flag if it is set.
void Object::bnet_Optional_unsigned_int64_1_dtor()
{
    if (flag)
        flag = false;
}
}   // namespace ns_bnet_Optional_unsigned_int64_1_dtor

// @f4 0x14268ea10
namespace ns_bnet_Optional_bnet_VCCS_Currency_Info_1_ctor {
struct StringRecord {
    StringRecord(const StringRecord&);
};
struct RecordState;
// src: reasoned optional string record copy
RecordState* bnet_Optional_bnet_VCCS_Currency_Info_1_ctor(RecordState* self, const RecordState* other)
{
    *(reinterpret_cast<char*>(self) + 0xd8) = *(reinterpret_cast<const char*>(other) + 0xd8);
    if (*(reinterpret_cast<const char*>(other) + 0xd8))
        { void* storage = self; new (storage) StringRecord(*reinterpret_cast<const StringRecord*>(other)); }
    return self;
}
}   // namespace ns_bnet_Optional_bnet_VCCS_Currency_Info_1_ctor

// @f4 0x14268fe80
namespace ns_bnet_Optional_bnet_VCCS_Currency_Info_1_operator_assign {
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
    OptionalRecord& bnet_Optional_bnet_VCCS_Currency_Info_1_operator_assign(const OptionalRecord& rhs);
};

OptionalRecord& OptionalRecord::bnet_Optional_bnet_VCCS_Currency_Info_1_operator_assign(const OptionalRecord& rhs) {
    this->assign(rhs);
    return *this;
}
}   // namespace ns_bnet_Optional_bnet_VCCS_Currency_Info_1_operator_assign

// @f4 0x1426b6630
namespace ns_bnet_Optional_unsigned_long_1_operator_assign {
struct Optional {
    uint32_t value;  // 00
    bool set;        // 04
};

// Assigns the value and marks it set.
Optional* bnet_Optional_unsigned_long_1_operator_assign(Optional* optional, const uint32_t* value)
{
    if (optional->set) {
        optional->value = *value;
    } else {
        optional->value = *value;
        optional->set = true;
    }
    return optional;
}
}   // namespace ns_bnet_Optional_unsigned_long_1_operator_assign

// @f4 0x1426cc820
namespace ns_bnet_Optional_int_1_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_int_1_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_Optional_int_1_dtor

// @f4 0x1426d7aa0
namespace ns_bnet_Optional_bnet_VCCS_Currency_Info_1_operator_assign_2 {
// An optional StringRecord: assign over the held value, or copy-construct one in place and mark it set.
// src: reasoned name (Optional::assign); LocalStringRecord's copy constructor is from the shared map.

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
}   // namespace ns_bnet_Optional_bnet_VCCS_Currency_Info_1_operator_assign_2

// @f4 0x1426e19f0
struct bnet_Optional_bnet_VCCS_Fulfillment_DetailsType_1_ctor_Optional {
    uint32_t value;
    uint8_t hasValue;
};

// Move-constructs an optional value: copies the flag, takes the value and clears the source.
bnet_Optional_bnet_VCCS_Fulfillment_DetailsType_1_ctor_Optional* bnet_Optional_bnet_VCCS_Fulfillment_DetailsType_1_ctor(bnet_Optional_bnet_VCCS_Fulfillment_DetailsType_1_ctor_Optional* self, bnet_Optional_bnet_VCCS_Fulfillment_DetailsType_1_ctor_Optional* other)
{
    self->hasValue = other->hasValue;
    if (other->hasValue) {
        self->value = other->value;
        other->hasValue = 0;
    }
    return self;
}

// @f4 0x1426e1a10
namespace ns_bnet_Optional_bnet_VCCS_Fulfillment_DetailsType_1_ctor_NullOptT {
struct Object
{
    Object* bnet_Optional_bnet_VCCS_Fulfillment_DetailsType_1_ctor_NullOptT();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object* Object::bnet_Optional_bnet_VCCS_Fulfillment_DetailsType_1_ctor_NullOptT()
{
    value = 0;
    return this;
}
}   // namespace ns_bnet_Optional_bnet_VCCS_Fulfillment_DetailsType_1_ctor_NullOptT

// @f4 0x1426e1af0
namespace ns_bnet_Optional_bnet_VCCS_Fulfillment_DetailsType_1_dtor {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void bnet_Optional_bnet_VCCS_Fulfillment_DetailsType_1_dtor(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace ns_bnet_Optional_bnet_VCCS_Fulfillment_DetailsType_1_dtor

// @f4 0x14262c900
namespace ns_bnet_Optional_bnet_Ugc_CreationClubAuthorData_1_dtor {
struct TargetObject {
    uint8_t unk00[0x128];
    uint8_t flag_128;
};

extern "C" {
    void bnet_Ugc_CreationClubAuthorData_dtor(TargetObject* self);
}

void bnet_Optional_bnet_Ugc_CreationClubAuthorData_1_dtor(TargetObject* self) {
    if (self->flag_128 != 0) {
        bnet_Ugc_CreationClubAuthorData_dtor(self);
        self->flag_128 = 0;
    }
}
}   // namespace ns_bnet_Optional_bnet_Ugc_CreationClubAuthorData_1_dtor
