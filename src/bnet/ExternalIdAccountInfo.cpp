// Functions of bnet/ExternalIdAccountInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <stddef.h>
#include <algorithm>
#include <cstring>
#include <stdint.h>
#include <xutility>
#include <cstdint>
#include <stdexcept>
#include <new>

// @f4 0x142665030
namespace ns_bnet_ExternalIdAccountInfo_ctor {
// Bethesda.net client: copy constructor of a record holding two fixed-capacity strings (bnet::_impl::FixedString:
// heap overflow vector, length, local buffer). Each string starts empty and appends the other's text.
// The record type is unknown.

// src: reasoned (bnet fixed string whose Append is bnet_impl_detail_FixedString_Append_40_uint64)
class DynFixedString
{
public:
    DynFixedString(const DynFixedString& arOther) : m_uiLength(0)
    {
        m_acBuffer[0] = 0;
        m_kHeap.clear();
        bnet_impl_detail_FixedString_Append_40_uint64(arOther.c_str(), arOther.m_uiLength);
    }
    ~DynFixedString();

    const char* c_str() const { return m_kHeap.capacity() != 0 ? &m_kHeap[0] : m_acBuffer; }

    void bnet_impl_detail_FixedString_Append_40_uint64(const char* apText, size_t auiLength);   // Append

    std::vector<char> m_kHeap;      // 00
    uint64_t m_uiLength;            // 18
    char m_acBuffer[0x28];          // 20
};

// src: reasoned (bnet fixed string whose Append is bnet_impl_detail_FixedString_Append_300_uint64)
class LocalDynFixedString
{
public:
    LocalDynFixedString(const LocalDynFixedString& arOther) : m_uiLength(0)
    {
        m_acBuffer[0] = 0;
        m_kHeap.clear();
        size_t uiLength = arOther.m_uiLength;
        Append(arOther.c_str(), uiLength);
    }
    ~LocalDynFixedString();

    const char* c_str() const { return m_kHeap.capacity() != 0 ? &m_kHeap[0] : m_acBuffer; }

    void Append(const char* apText, size_t auiLength);

    std::vector<char> m_kHeap;      // 00
    uint64_t m_uiLength;            // 18
    char m_acBuffer[0x28];          // 20
};

// src: reasoned (the record; its copy constructor is the target, 0x14268ed30)
struct StringPair
{
    StringPair(const StringPair& arOther);

    DynFixedString kFirst;     // 00
    LocalDynFixedString kSecond;    // 48
};

StringPair::StringPair(const StringPair& arOther) :
    kFirst(arOther.kFirst),
    kSecond(arOther.kSecond)
{
}
}   // namespace ns_bnet_ExternalIdAccountInfo_ctor

// @f4 0x1426655c0
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct Object
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
    uint8_t unknown018[0x30];
    void* unknown048;
    void* unknown050;
    void* unknown058;
};

void bnet_ExternalIdAccountInfo_dtor(Object* object)
{
    void* first = object->unknown048;
    if (first)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(first);
        object->unknown048 = nullptr;
        object->unknown050 = nullptr;
        object->unknown058 = nullptr;
    }
    void* second = object->unknown000;
    if (second)
    {
        bnet_impl_detail_ToValue_ctor_helper_address(second);
        object->unknown000 = nullptr;
        object->unknown008 = nullptr;
        object->unknown010 = nullptr;
    }
}

// @f4 0x142665780
namespace ns_bnet_ExternalIdAccountInfo_operator_assign {
// String with a fixed inline buffer that may spill to the heap.
struct InlineString {
    char* pBegin;
    char* pEnd;
    char* pInline;
    size_t uLength;
    char acBuffer[0x28];
};

void bnet_impl_detail_FixedString_Append_40_uint64(InlineString*, const char*, size_t);

struct LocalDynFixedString {
    char* pBegin;
    char* pEnd;
    char* pInline;
    size_t uLength;
    char acBuffer[0x40];

    void Append(const char* apText, size_t auLength);

    void Assign(const LocalDynFixedString& arOther)
    {
        pEnd = pBegin;
        // Two calls, one per buffer: this keeps the length load ahead of the inline-buffer test.
        if (arOther.pInline == arOther.pBegin)
            Append(arOther.acBuffer, arOther.uLength);
        else
            Append(arOther.pBegin, arOther.uLength);
    }
};

// Pair of strings copied together.
struct StringPair {
    InlineString First;
    LocalDynFixedString Second;
};

StringPair* bnet_ExternalIdAccountInfo_operator_assign(StringPair* apThis, const StringPair* apOther)
{
    apThis->First.uLength = 0;
    apThis->First.acBuffer[0] = 0;
    apThis->First.pEnd = apThis->First.pBegin;
    bnet_impl_detail_FixedString_Append_40_uint64(&apThis->First,
                  apOther->First.pInline == apOther->First.pBegin ? apOther->First.acBuffer : apOther->First.pBegin,
                  apOther->First.uLength);
    apThis->Second.uLength = 0;
    apThis->Second.acBuffer[0] = 0;
    apThis->Second.Assign(apOther->Second);
    return apThis;
}
}   // namespace ns_bnet_ExternalIdAccountInfo_operator_assign

// @f4 0x142666470
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x48];
    Item* first;
    char unknown050[0x8];
    Item* other;
    char unknown060[0x8];
    Item storage;

    Item* bnet_ExternalIdAccountInfo_GetExternalId();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_ExternalIdAccountInfo_GetExternalId()
{
    return other != first ? first : &storage;
}
