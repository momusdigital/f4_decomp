// Functions of bnet/AccountLinkingResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x142650580
namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString&& other);
    ~FixedString();
    void* buf[0x80];
};
}}}

typedef bnet::_impl::_detail::FixedString<char, 1024, 1, 1, bnet::_impl::StdAllocator<char> > Str;

struct Base_bnet_impl_detail_FixedString_ctor_char_1100
{
    Base_bnet_impl_detail_FixedString_ctor_char_1100(const Base_bnet_impl_detail_FixedString_ctor_char_1100& o);
    ~Base_bnet_impl_detail_FixedString_ctor_char_1100();
    char pad[0x470];
};

struct MsgHeader : Base_bnet_impl_detail_FixedString_ctor_char_1100
{
    uint32_t value;
};

struct Msg : MsgHeader
{
    Msg(const Msg& other, Str&& s);
    Str str;
};

Msg::Msg(const Msg& other, Str&& s)
    : MsgHeader(other), str((Str&&)s)
{
}

// @f4 0x1426506a0
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* allocation);

struct Buffer
{
    void* begin;
    void* end;
    void* capacityEnd;

    ~Buffer()
    {
        if (begin)
        {
            bnet_impl_detail_ToValue_ctor_helper(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct WorkBuffers
{
    Buffer primary;
    Buffer& SecondaryBuffer()
    {
        const size_t secondaryBufferOffset = 0x478;
        return *reinterpret_cast<Buffer*>(reinterpret_cast<char*>(this) + secondaryBufferOffset);
    }

    void bnet_AccountLinkingResult_dtor();
};

void WorkBuffers::bnet_AccountLinkingResult_dtor()
{
    SecondaryBuffer().Buffer::~Buffer();
    primary.Buffer::~Buffer();
}
