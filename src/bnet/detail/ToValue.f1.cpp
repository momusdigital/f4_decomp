// Functions of bnet/detail/ToValue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <utility>

// @f4 0x1426068e0
namespace ns_bnet_impl_detail_ToValue_ctor_Product {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct FixedFormatBuffer
{
    char* allocated;
    char* writeHead;
    char* allocationEnd;
    size_t length;
    char inlineBuffer[0x710];

    ~FixedFormatBuffer()
    {
        if (allocated)
            bnet_impl_detail_ToValue_ctor_helper(allocated);
    }

    const char* GetText() const
    {
        if (allocationEnd != allocated)
            return allocated;
        return inlineBuffer;
    }
};

FixedFormatBuffer bnet_impl_detail_ToValue_ctor_int(int value);

// The growing half of the text, emptied as it is made.
struct TextBytes
{
    TextBytes() : length(0), failed(false) { bytes.clear(); }

    std::vector<char> bytes;
    size_t length;
    bool failed;
};

class DynamicTextBuffer : private TextBytes
{
public:
    DynamicTextBuffer(int value);
    void bnet_impl_detail_FixedString_Append_1800_0_uint64(const char* text, size_t length);

private:
    void Clear()
    {
        length = 0;
        failed = false;
        bytes.clear();
    }

    void Assign(const FixedFormatBuffer& text)
    {
        Clear();
        const size_t textLength = text.length;
        const char* contents = text.GetText();
        bnet_impl_detail_FixedString_Append_1800_0_uint64(contents, textLength);
    }
};

// src: reasoned from the decimal formatter and buffer initialization
DynamicTextBuffer::DynamicTextBuffer(int value)
{
    Assign(bnet_impl_detail_ToValue_ctor_int(value));
}
}   // namespace ns_bnet_impl_detail_ToValue_ctor_Product

// @f4 0x142674f30
namespace ns_bnet_impl_detail_ToValue_ctor_char {
extern const char str_empty_42[];
extern void (__cdecl* bnet_impl_detail_ToValue_ctor_helper)(void* pBlock);   // allocator's deallocate entry

unsigned __int64 bnet_impl_StringUtil_CodePointLength_char(const char*);
void bnet_impl_detail_FixedString_Append_1800_0_uint64(void*, const char*, unsigned __int64);
void bnet_impl_detail_FixedString_Append_4000_uint64(void*, const char*, unsigned __int64);
void bnet_impl_detail_ToValue_GetJsonChar(const char*, char**, unsigned __int64*);

namespace bnet {
namespace _impl {

// src: PDB 1.10.155
class StdAllocator
{
};

// src: PDB 1.10.155
template <class Character, int Size, int Flag1, int Flag2, class Allocator>
struct FixedString
{
    struct DynamicBuffer
    {
        Character* _Myfirst;
        Character* _Mylast;
        Character* _Myend;

        DynamicBuffer() : _Myfirst(0), _Mylast(0), _Myend(0)
        {
        }
    } m_dynamicBuffer;

    unsigned __int64 m_length;
    Character m_buffer[Size];

    FixedString() : m_dynamicBuffer(), m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
    }

    ~FixedString()
    {
        if (m_dynamicBuffer._Myfirst)
            bnet_impl_detail_ToValue_ctor_helper(m_dynamicBuffer._Myfirst);
    }
};

namespace _detail {

// src: PDB 1.10.155
struct ToValue : FixedString<char, 1800, 1, 0, StdAllocator>
{
    ToValue(char* text);
};

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet

bnet::_impl::_detail::ToValue::ToValue(char* text)
{
    FixedString<char, 4000, 1, 1, StdAllocator> tmp;

    while (*text)
    {
        char* token = text;
        unsigned __int64 tokenLength = 1;
        bnet_impl_detail_ToValue_GetJsonChar(text, &token, &tokenLength);
        bnet_impl_detail_FixedString_Append_4000_uint64(&tmp, token, tokenLength);
        ++text;
    }

    char* data = tmp.m_dynamicBuffer._Myfirst;
    char* end = tmp.m_dynamicBuffer._Myend;
    unsigned __int64 length = tmp.m_length;

    bnet_impl_detail_FixedString_Append_1800_0_uint64(this, str_empty_42, bnet_impl_StringUtil_CodePointLength_char(str_empty_42));
    bnet_impl_detail_FixedString_Append_1800_0_uint64(this, end - data ? data : tmp.m_buffer, length);
    bnet_impl_detail_FixedString_Append_1800_0_uint64(this, str_empty_42, bnet_impl_StringUtil_CodePointLength_char(str_empty_42));
}
}   // namespace ns_bnet_impl_detail_ToValue_ctor_char

// @f4 0x142685a00
namespace ns_bnet_impl_detail_ToValue_ctor_VCCS {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Obj
{
    Obj(int value);

    ~Obj()
    {
        if (allocated)
            bnet_impl_detail_ToValue_ctor_helper(allocated);
    }

    const char* GetText() const
    {
        if (allocationEnd != allocated)
            return allocated;
        return inlineBuffer;
    }

    char* allocated;
    char* writeHead;
    char* allocationEnd;
    size_t length;
    char inlineBuffer[0x710];
};

// The growing half of the text, emptied as it is made.
struct TextBytes
{
    TextBytes() : length(0), failed(false) { bytes.clear(); }

    std::vector<char> bytes;
    size_t length;
    bool failed;
};

class DynamicTextBuffer : private TextBytes
{
public:
    DynamicTextBuffer(int value);
    void bnet_impl_detail_FixedString_Append_1800_0_uint64(const char* text, size_t length);

private:
    void Clear()
    {
        length = 0;
        failed = false;
        bytes.clear();
    }

    void Assign(const Obj& text)
    {
        Clear();
        const size_t textLength = text.length;
        const char* contents = text.GetText();
        bnet_impl_detail_FixedString_Append_1800_0_uint64(contents, textLength);
    }
};

// src: reasoned from the formatted-number buffer twin at 0x1426068e0
DynamicTextBuffer::DynamicTextBuffer(int value)
{
    Assign(Obj(value));
}
}   // namespace ns_bnet_impl_detail_ToValue_ctor_VCCS

// @f4 0x1426c3a90
namespace ns_bnet_impl_detail_ToValue_ctor_SecretQuestion {
extern void (__cdecl* bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet
{
    namespace _impl
    {
        template <class T> class StdAllocator {};

        // Heap block of a FixedString (laid out like std::vector<char>).
        struct HeapText
        {
            char* pFirst;
            char* pLast;
            char* pEnd;

            HeapText() : pFirst(0), pLast(0), pEnd(0) {}
            void clear() { pLast = pFirst; }
        };

        // Text with inline storage for N chars; a heap block is used once one is allocated.
        // The storage empties itself as it is made, before the string owns it.
        template <unsigned N>
        struct TextStorage
        {
            HeapText kHeap;
            uint64_t uiSize;
            char aStorage[N];

            TextStorage() : uiSize(0)
            {
                aStorage[0] = 0;
                kHeap.clear();
            }
        };

        template <unsigned N, bool B1, bool B2, class A>
        class FixedString : public TextStorage<N>
        {
        public:

            FixedString() {}
            ~FixedString()
            {
                if (this->kHeap.pFirst)
                    bnet_impl_detail_ToValue_ctor_helper(this->kHeap.pFirst);
            }

            const char* c_str() const { return this->kHeap.pEnd != this->kHeap.pFirst ? this->kHeap.pFirst : this->aStorage; }
            uint64_t size() const { return this->uiSize; }
            void clear()
            {
                this->uiSize = 0;
                this->aStorage[0] = 0;
                this->kHeap.clear();
            }
            FixedString& operator=(const FixedString& arOther);
        };
    }
}

// N = 0x708: the append callee caps inline text at 0x707 chars. The two bool arguments are a guess.
typedef bnet::_impl::FixedString<0x708, true, true, bnet::_impl::StdAllocator<char> > String;

void bnet_impl_detail_FixedString_Append_1800_0_uint64(bnet::_impl::TextStorage<0x708>* apString, const char* apText, uint64_t auiLength);   // append
String bnet_impl_detail_ToValue_ctor_int(unsigned int auiValue);                                   // format the value

template <unsigned N, bool B1, bool B2, class A>
inline bnet::_impl::FixedString<N, B1, B2, A>& bnet::_impl::FixedString<N, B1, B2, A>::operator=(const FixedString& arOther)
{
    clear();
    bnet_impl_detail_FixedString_Append_1800_0_uint64(this, arOther.c_str(), arOther.size());
    return *this;
}

// src: reasoned name, 0x1426c3a90. Object whose first member is the text of a formatted value.
struct ResultText : bnet::_impl::TextStorage<0x708>
{
    ~ResultText()
    {
        if (kHeap.pFirst)
            bnet_impl_detail_ToValue_ctor_helper(kHeap.pFirst);
    }
    ResultText& operator=(const String& arOther)
    {
        uiSize = 0;
        aStorage[0] = 0;
        kHeap.clear();
        bnet_impl_detail_FixedString_Append_1800_0_uint64(this, arOther.c_str(), arOther.size());
        return *this;
    }
};

struct Result
{
    ResultText kText;

    Result(unsigned int auiValue);
};

Result::Result(unsigned int auiValue)
{
    kText = bnet_impl_detail_ToValue_ctor_int(auiValue);
}
}   // namespace ns_bnet_impl_detail_ToValue_ctor_SecretQuestion
