// Functions of bnet/SessionExternalAccountInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "Setting.h"
#include <chrono>

// @f4 0x1426c5310
extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void*);          // src: import table (buffer release)

// src: RTTI (bnet fixed-string types built from the game's constructors)
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, unsigned N, bool A, bool B, class Alloc>
class FixedString {
public:
    FixedString();
    FixedString(FixedString&& other);
    ~FixedString() {
        if (m_begin) {
            bnet_impl_detail_ToValue_ctor_helper(m_begin);
            m_begin = 0;
            m_end = 0;
            m_capacity = 0;
        }
    }
    void* m_begin;
    void* m_end;
    void* m_capacity;
    void* m_allocator;
    C m_inline[N];
};
}}}
typedef bnet::_impl::_detail::FixedString<char, 64, true, true, bnet::_impl::StdAllocator<char> > LongString;
typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > ShortString;
typedef bnet::_impl::_detail::FixedString<char, 40, true, true, bnet::_impl::StdAllocator<char> > MediumString;


struct SecondMember {
    SecondMember(ShortString&& text);
    ~SecondMember();

    char m_data[0x40];
};
struct ThirdMember {
    ThirdMember(MediumString&& text);
    ~ThirdMember();

    char m_data[0x48];
};

// src: reasoned name from the constructor's four string parameters
namespace bnet_SessionExternalAccountInfo_ctor_FixedString {
class Record : public LongString {
public:
    SecondMember m_second;
    ThirdMember m_third;
    ThirdMember m_fourth;
    Record(LongString a, ShortString b, MediumString c, MediumString d);
};

Record::Record(LongString a, ShortString b, MediumString c, MediumString d)
    : LongString(static_cast<LongString&&>(a))
    , m_second(static_cast<ShortString&&>(b))
    , m_third(static_cast<MediumString&&>(c))
    , m_fourth(static_cast<MediumString&&>(d))
{
}
}
