// Functions of bnet/VCCS/Catalog/LocalizationData/FieldData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <vector>
#include <type_traits>
#include <memory>

// @f4 0x14268bf80
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct ScratchArray {
    void* data;
    size_t size;
    size_t capacity;

    void Release()
    {
        if (data) {
            bnet_impl_detail_ToValue_ctor_helper(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }
};

struct ScratchBuffers {
    ScratchArray primary;
    std::aligned_storage<0x30, 8>::type bufferState;
    ScratchArray secondary;
};

void bnet_VCCS_Catalog_LocalizationData_FieldData_dtor(ScratchBuffers* buffers)
{
    buffers->secondary.Release();
    buffers->primary.Release();
}

// @f4 0x14268ed30
namespace ns_bnet_VCCS_Catalog_LocalizationData_FieldData_ctor {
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
        bnet_impl_detail_FixedString_Append_300_uint64(arOther.c_str(), uiLength);
    }
    ~LocalDynFixedString();

    const char* c_str() const { return m_kHeap.capacity() != 0 ? &m_kHeap[0] : m_acBuffer; }

    void bnet_impl_detail_FixedString_Append_300_uint64(const char* apText, size_t auiLength);   // Append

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
}   // namespace ns_bnet_VCCS_Catalog_LocalizationData_FieldData_ctor

// @f4 0x142690830
namespace ns_bnet_VCCS_Catalog_LocalizationData_FieldData_operator_assign {
// src: reasoned from the inline character storage and copy operations.
struct InlineString {
    char* bufferStart;
    char* writeCursor;
    const char* inlineMarker;
    size_t length;
    char inlineBuffer[40];

    void bnet_impl_detail_FixedString_Append_300_uint64(const char* characters, size_t length);

    // src: reasoned from the cursor reset and character copy.
    void CopyCharactersFrom(const InlineString& source)
    {
        writeCursor = bufferStart;
        const char* characters = source.bufferStart;
        // Q14: Keep the copy call in each branch so the length is loaded before selecting storage.
        if (source.inlineMarker != characters)
            bnet_impl_detail_FixedString_Append_300_uint64(characters, source.length);
        else
            bnet_impl_detail_FixedString_Append_300_uint64(source.inlineBuffer, source.length);
    }
};

// src: reasoned from the two string members copied by the constructor.
struct StringPair {
    InlineString first;
    InlineString second;
};

void bnet_impl_detail_FixedString_Append_40_uint64(InlineString* destination, const char* characters, size_t length);

// src: reasoned copy initialization of the two strings.
StringPair* bnet_VCCS_Catalog_LocalizationData_FieldData_operator_assign(StringPair* destination, const StringPair* source)
{
    InlineString* first = &destination->first;
    first->length = 0;
    first->inlineBuffer[0] = '\0';
    first->writeCursor = first->bufferStart;
    const char* firstCharacters = source->first.bufferStart;
    if (source->first.inlineMarker == firstCharacters)
        firstCharacters = source->first.inlineBuffer;
    bnet_impl_detail_FixedString_Append_40_uint64(first, firstCharacters, source->first.length);

    destination->second.length = 0;
    destination->second.inlineBuffer[0] = '\0';
    destination->second.CopyCharactersFrom(source->second);
    return destination;
}
}   // namespace ns_bnet_VCCS_Catalog_LocalizationData_FieldData_operator_assign
