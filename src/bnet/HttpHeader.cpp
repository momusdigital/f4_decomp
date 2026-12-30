// Functions of bnet/HttpHeader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include <algorithm>
#include <cstring>
#include <type_traits>

// @f4 0x14260ae20
// The base part and the member's copy constructors are not bound to names yet: called by placeholder.
struct CopyBase;
struct CopyMember;
void bnet_impl_detail_FixedString_ctor_wchar_t_48(CopyBase* apThis, const CopyBase* apOther);
void bnet_impl_detail_FixedString_ctor_wchar_t_4048(CopyMember* apThis, const CopyMember* apOther);

// The first 0x80 bytes of the object (copied by its own copy constructor).
struct CopyBase {
    CopyBase(const CopyBase& arOther) { bnet_impl_detail_FixedString_ctor_wchar_t_48(this, &arOther); }
    ~CopyBase();

    uint64_t uiData[16];
};

// The member at +0x80 (copied by its own copy constructor).
struct CopyMember {
    CopyMember(const CopyMember& arOther) { bnet_impl_detail_FixedString_ctor_wchar_t_4048(this, &arOther); }
    ~CopyMember();

    uint64_t uiData;
};

namespace bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_ctor {

class CopyPair : public CopyBase {
public:
    CopyPair(const CopyPair& arOther);

    CopyMember kMember;   // 80
};

// Copy constructor: the base part, then the member.
CopyPair::CopyPair(const CopyPair& arOther) : CopyBase(arOther), kMember(arOther.kMember)
{
}

}

// @f4 0x14260bce0
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper_address)(uint64_t);

void bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x80);
    if (!(value131 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x80) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x88) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x90) = static_cast<uint64_t>(0);
    }
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value541 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value541);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
}

// @f4 0x142682290
int32_t bnet_BasicSubString_char_Compare(void* a, void* b, void* c, void* d);

// True when bnet_BasicSubString_char_Compare returns a negative value.
bool bnet_HttpHeader_operator_lt(void* a, void* b, void* c, void* d)
{
    return bnet_BasicSubString_char_Compare(a, b, c, d) < 0;
}
