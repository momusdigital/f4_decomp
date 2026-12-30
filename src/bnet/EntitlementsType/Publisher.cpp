// Functions of bnet/EntitlementsType/Publisher in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdexcept>
#include <vector>
#include <new>
#include <string.h>
#include <stddef.h>
#include <algorithm>
#include <cstring>
#include <utility>
#include "shared/TextBuffer.h"

// @f4 0x142672c40
namespace ns_bnet_EntitlementsType_Publisher_ctor {
struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint8_t unknown028;
};

Object* bnet_EntitlementsType_Publisher_ctor(Object* object)
{
    memset(&object->unknown008, 0, 0x21);
    object->unknown010 = object->unknown008;
    return object;
}
}   // namespace ns_bnet_EntitlementsType_Publisher_ctor

// @f4 0x142673170
namespace ns_bnet_EntitlementsType_Publisher_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
    void* field4;
};

void bnet_EntitlementsType_Publisher_dtor(Object* apArg1)
{
    void* ptr = apArg1->field2;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
        apArg1->field4 = nullptr;
    }
}
}   // namespace ns_bnet_EntitlementsType_Publisher_dtor

// @f4 0x1426739b0
namespace ns_bnet_EntitlementsType_Publisher_operator_assign {
// Fixed-capacity string with a heap fallback (bnet).
struct DynFixedString
{
    char* first;        // 00
    char* last;         // 08
    char* end;          // 10
    uint64_t length;    // 18
    char buffer[50];    // 20

    void Append(const char* text, uint64_t count);

    uint64_t Capacity() const { return end - first; }
    const char* c_str() const { return Capacity() != 0 ? first : buffer; }
    uint64_t GetLength() const { return length; }
    void Assign(const DynFixedString& o)
    {
        length = 0;
        buffer[0] = 0;
        last = first;
        Append(o.c_str(), o.GetLength());
    }
};

struct EntitlementData
{
    int32_t status;                 // 00
    int32_t id;                     // 04
    DynFixedString name;  // 08

    EntitlementData* bnet_EntitlementsType_Publisher_operator_assign(const EntitlementData& other);
};

EntitlementData* EntitlementData::bnet_EntitlementsType_Publisher_operator_assign(const EntitlementData& other)
{
    status = other.status;
    id = other.id;
    name.Assign(other.name);
    return this;
}
}   // namespace ns_bnet_EntitlementsType_Publisher_operator_assign

// @f4 0x1426cf380
namespace ns_bnet_EntitlementsType_Publisher_ctor_2 {


struct DynFixedString
{
    __forceinline DynFixedString(const DynFixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    uint64_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[1];       // +0x20
};

// src: reasoned name for a copy constructor with two scalar fields and a string
struct StringRecord
{
    StringRecord(const StringRecord& source);

    uint32_t firstValue;
    uint32_t secondValue;
    DynFixedString text;
};

StringRecord::StringRecord(const StringRecord& source)
    : firstValue(source.firstValue), secondValue(source.secondValue), text(source.text)
{
}

}   // namespace ns_bnet_EntitlementsType_Publisher_ctor_2
