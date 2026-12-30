// Functions of bnet/CdpFileLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include <vector>
#include <utility>
#include <atomic>
#include <intrin.h>
#include <type_traits>
#include <memory>

// @f4 0x1425e28a0
namespace ns_bnet_CdpFileLocation_ctor_char {
extern const char str_d;

namespace bnet
{
namespace _impl
{
    template <class T>
    class StdAllocator
    {
    };

namespace _detail
{
    template <class CharT, class Alloc>
    struct DynBuffer
    {
        CharT* pFirst;
        CharT* pLast;
        CharT* pEnd;

        DynBuffer()
            : pFirst(0)
            , pLast(0)
            , pEnd(0)
        {
        }

        void Clear()
        {
            pLast = pFirst;
        }

        ~DynBuffer();
    };

    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    private:
        DynBuffer<CharT, Alloc> kDynBuf;
        size_t ulLength;
        CharT cBuf[N];

        void Clear()
        {
            ulLength = 0;
            cBuf[0] = 0;
            kDynBuf.Clear();
        }

        void Append(const char* apText);

    public:
        FixedString()
            : ulLength(0)
        {
            Clear();
        }

        explicit FixedString(const char* apText)
            : ulLength(0)
        {
            Clear();
            Append(apText);
        }

        ~FixedString();
    };
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> > BnetFixedString10;
typedef bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> > BnetFixedString32;

BnetFixedString32* bnet_impl_detail_FixedString_format_32_1(BnetFixedString32* apStr, const char* apFmt, ...);

class BnetRecordEntry
{
public:
    BnetRecordEntry(const char* apText, uint32_t auiFirstValue, uint32_t auiSecondValue);

    BnetFixedString10 kFirst;
    BnetFixedString32 kSecond;
    BnetFixedString32 kThird;
};

// src: reasoned (bnet FixedString record constructor)
BnetRecordEntry::BnetRecordEntry(const char* apText, uint32_t auiFirstValue, uint32_t auiSecondValue)
    : kFirst(apText)
{
    bnet_impl_detail_FixedString_format_32_1(&kSecond, &str_d, auiFirstValue);
    bnet_impl_detail_FixedString_format_32_1(&kThird, &str_d, auiSecondValue);
}
}   // namespace ns_bnet_CdpFileLocation_ctor_char

// @f4 0x1425e29f0
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper)(uint64_t);

void bnet_CdpFileLocation_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    if (!(value131 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x78) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
    }
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value451 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper(value451);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x40) = static_cast<uint64_t>(0);
    }
    const uint64_t value721 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value721 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper(value721);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
}

// @f4 0x14261b0e0
namespace ns_bnet_CdpFileLocation_ctor {
// The heap half of the string.
struct CharBlock
{
    CharBlock() : first(0), last(0), limit(0) {}
    ~CharBlock();

    void clear() { last = first; }
    size_t capacity() const { return limit - first; }

    char* first;
    char* last;
    char* limit;
};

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
    FixedString(const FixedString& that) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
        Append(that.c_str(), that.length());
    }

    void Append(const C* ptr, size_t len);
    const C* c_str() const { return m_data.capacity() ? m_data.first : m_buffer; }
    size_t length() const { return m_length; }

    CharBlock m_data;   // 0x00
    size_t m_length;                // 0x18
    C m_buffer[N];                  // 0x20
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString() {}
    ~FixedString();
    FixedString(const FixedString& that) : _detail::FixedString<char, N, A, B, Alloc>(that)
    {
    }
};

}

}


// Stand-in for bnet::_impl::_detail::FixedString<char,32,1,1,StdAllocator<char> > (0x40 bytes):
// bnet_impl_detail_FixedString_ctor_char_32 is its out-of-line move ctor (swaps the heap vector or appends the inline buffer,
// then empties the source); the symbol map has the same move ctor for N = 64/1024, not for 32.
class FixedStringBase32_bnet_impl_detail_FixedString_ctor_char_32
{
public:
    FixedStringBase32_bnet_impl_detail_FixedString_ctor_char_32(FixedStringBase32_bnet_impl_detail_FixedString_ctor_char_32&& that);
    ~FixedStringBase32_bnet_impl_detail_FixedString_ctor_char_32();
    char data[0x40];
};

// bnet::_impl::FixedString<32,...>: derives from the _detail base (as in PC_PDB_2019 0x1425dc310)
// and forwards its move ctor inline.
class FixedString32 : public FixedStringBase32_bnet_impl_detail_FixedString_ctor_char_32
{
public:
    FixedString32(FixedString32&& that)
        : FixedStringBase32_bnet_impl_detail_FixedString_ctor_char_32(std::move(that))
    {
    }
};

struct Record
{
    Record(Record&& other);

    bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> > name;  // 0x00
    FixedString32 a;                                                  // 0x30
    FixedString32 b;                                                  // 0x70
};

Record::Record(Record&& other)
    : name(other.name), a(std::move(other.a)), b(std::move(other.b))
{
}
}   // namespace ns_bnet_CdpFileLocation_ctor

// @f4 0x14261d550
namespace ns_bnet_CdpFileLocation_GetProjectId {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* bnet_CdpFileLocation_GetProjectId(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_bnet_CdpFileLocation_GetProjectId

// @f4 0x14269ba80
namespace ns_bnet_CdpFileLocation_GetBranchId {
struct UnkObject {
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
    uint8_t unk70;
};

void* bnet_CdpFileLocation_GetBranchId(UnkObject* self) {
    return &self->unk70;
}
}   // namespace ns_bnet_CdpFileLocation_GetBranchId
