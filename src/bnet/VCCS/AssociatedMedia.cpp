// Functions of bnet/VCCS/AssociatedMedia in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <memory>
#include <new>
#include <vector>

// @f4 0x1426226e0
extern "C" void* bnet_impl_detail_ToValue_ctor_helper_address;

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    void* ptr18;
    uint8_t unk20[0xd0];
    void* ptrF0;
    void* ptrF8;
    void* ptr100;
};

extern "C" void bnet_VCCS_AssociatedMedia_dtor(Cls* self)
{
    void* p = self->ptrF0;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(p);
        self->ptrF0 = nullptr;
        self->ptrF8 = nullptr;
        self->ptr100 = nullptr;
    }
    void* q = self->ptr08;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(bnet_impl_detail_ToValue_ctor_helper_address)(q);
        self->ptr08 = nullptr;
        self->ptr10 = nullptr;
        self->ptr18 = nullptr;
    }
}

// @f4 0x14268ec60
namespace ns_bnet_VCCS_AssociatedMedia_ctor {
// src: reasoned name for the heap storage of a fixed string.
struct FixedStringBuffer
{
    char* begin;
    char* end;
    char* capacityEnd;

    FixedStringBuffer() : begin(0), end(0), capacityEnd(0)
    {
    }

    ~FixedStringBuffer();

    void Clear()
    {
        end = begin;
    }
};

// src: reasoned name for the common inline and heap storage.
struct DynFixedString;
void bnet_impl_detail_FixedString_Append_200_uint64(DynFixedString* string, const char* text, size_t length);

struct DynFixedString
{
    FixedStringBuffer dynamicBuffer;
    size_t length;
    char buffer[200];

    DynFixedString(const DynFixedString& other) : length(0)
    {
        buffer[0] = '\0';
        dynamicBuffer.Clear();
        bnet_impl_detail_FixedString_Append_200_uint64(this, other.Data(), other.length);
    }
    ~DynFixedString();

    const char* Data() const
    {
        const char* text = dynamicBuffer.begin;
        if (dynamicBuffer.capacityEnd == text)
            text = buffer;
        return text;
    }
};

struct LocalDynFixedString
{
    FixedStringBuffer dynamicBuffer;
    size_t length;
    char buffer[1000];

    LocalDynFixedString(const LocalDynFixedString& other) : length(0)
    {
        buffer[0] = '\0';
        dynamicBuffer.Clear();
        const size_t count = other.length;
        const char* text = other.dynamicBuffer.begin;
        if (other.dynamicBuffer.capacityEnd != text)
            Append(text, count);
        else
            Append(other.buffer, count);
    }
    ~LocalDynFixedString();
    // src: reasoned name for appending a range of characters.
    void Append(const char* text, size_t count);
};

namespace bnet
{
namespace VCCS
{
// src: PDB 1.10.155
struct AssociatedMedia
{
    int id;
    DynFixedString tag;
    LocalDynFixedString url;

    AssociatedMedia(AssociatedMedia& other);
};

AssociatedMedia::AssociatedMedia(AssociatedMedia& other)
    : id(other.id), tag(other.tag), url(other.url)
{
}
}
}
}   // namespace ns_bnet_VCCS_AssociatedMedia_ctor

// @f4 0x1426907a0
namespace ns_bnet_VCCS_AssociatedMedia_operator_assign {
// bnet::VCCS::AssociatedMedia::operator=  // src: PDB 1.10.155

struct CharVector
{
    char* m_begin;
    char* m_end;
    char* m_capacity;
};

template <int N>
struct FixedString
{
    CharVector m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[N];
};

struct AssociatedMedia
{
    int m_id;
    FixedString<200> m_tag;
    FixedString<1000> m_url;
};

extern "C" void bnet_impl_detail_FixedString_Append_200_uint64(FixedString<200>* aString, const char* aData, unsigned __int64 aLength);
extern "C" void bnet_impl_detail_FixedString_Append_1000_0(FixedString<1000>* aString, const char* aData, unsigned __int64 aLength);

template <int N, void (*Append)(FixedString<N>*, const char*, unsigned __int64)>
__forceinline void AssignString(FixedString<N>& aDst, const FixedString<N>& aSrc)
{
    aDst.m_length = 0;
    aDst.m_buffer[0] = 0;
    aDst.m_dynamicBuffer.m_end = aDst.m_dynamicBuffer.m_begin;
    const char* text = aSrc.m_dynamicBuffer.m_begin;
    if (aSrc.m_dynamicBuffer.m_capacity == text)
        text = aSrc.m_buffer;
    Append(&aDst, text, aSrc.m_length);
}

template <int N, void (*Append)(FixedString<N>*, const char*, unsigned __int64)>
__forceinline void AssignStringWithLength(FixedString<N>& aDst, const FixedString<N>& aSrc)
{
    aDst.m_length = 0;
    aDst.m_buffer[0] = 0;
    aDst.m_dynamicBuffer.m_end = aDst.m_dynamicBuffer.m_begin;
    if (aSrc.m_dynamicBuffer.m_capacity == aSrc.m_dynamicBuffer.m_begin)
        Append(&aDst, aSrc.m_buffer, aSrc.m_length);
    else
        Append(&aDst, aSrc.m_dynamicBuffer.m_begin, aSrc.m_length);
}

AssociatedMedia* bnet_VCCS_AssociatedMedia_operator_assign(AssociatedMedia* aThis, const AssociatedMedia* aOther)
{
    aThis->m_id = aOther->m_id;
    AssignString<200, bnet_impl_detail_FixedString_Append_200_uint64>(aThis->m_tag, aOther->m_tag);
    AssignStringWithLength<1000, bnet_impl_detail_FixedString_Append_1000_0>(aThis->m_url, aOther->m_url);
    return aThis;
}
}   // namespace ns_bnet_VCCS_AssociatedMedia_operator_assign
