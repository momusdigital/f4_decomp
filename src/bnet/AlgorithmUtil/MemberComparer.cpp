// Functions of bnet/AlgorithmUtil/MemberComparer in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <algorithm>
#include <stdarg.h>
#include <string.h>

// @f4 0x1425a7f90
namespace ns_bnet_impl_AlgorithmUtil_MemberComparer_operator_call {
struct bnet_impl_AlgorithmUtil_MemberComparer_operator_call_Key;
int32_t bnet_impl_StringUtil_Compare_char(bnet_impl_AlgorithmUtil_MemberComparer_operator_call_Key* a, bnet_impl_AlgorithmUtil_MemberComparer_operator_call_Key* b);

// Reasoned: compares a key with the key field (at the stored offset) of an item.
struct bnet_impl_AlgorithmUtil_MemberComparer_operator_call_Compare
{
    bool bnet_impl_AlgorithmUtil_MemberComparer_operator_call(bnet_impl_AlgorithmUtil_MemberComparer_operator_call_Key* const* key, const uint8_t* item) const;

    int32_t offset; // 0x00
};

bool bnet_impl_AlgorithmUtil_MemberComparer_operator_call_Compare::bnet_impl_AlgorithmUtil_MemberComparer_operator_call(bnet_impl_AlgorithmUtil_MemberComparer_operator_call_Key* const* key, const uint8_t* item) const
{
    return bnet_impl_StringUtil_Compare_char(*key, *(bnet_impl_AlgorithmUtil_MemberComparer_operator_call_Key* const*)(item + offset)) < 0;
}
}   // namespace ns_bnet_impl_AlgorithmUtil_MemberComparer_operator_call

// @f4 0x1425a7fb0
namespace ns_bnet_impl_AlgorithmUtil_MemberComparer_operator_call_2 {
struct bnet_impl_AlgorithmUtil_MemberComparer_operator_call_2_Key;
int32_t bnet_impl_StringUtil_Compare_char(bnet_impl_AlgorithmUtil_MemberComparer_operator_call_2_Key* a, bnet_impl_AlgorithmUtil_MemberComparer_operator_call_2_Key* b);

// Reasoned: compares the key field (at the stored offset) of an item with a key.
struct bnet_impl_AlgorithmUtil_MemberComparer_operator_call_2_Compare
{
    bool bnet_impl_AlgorithmUtil_MemberComparer_operator_call_2(const uint8_t* item, bnet_impl_AlgorithmUtil_MemberComparer_operator_call_2_Key* const* key) const;

    int32_t offset; // 0x00
};

bool bnet_impl_AlgorithmUtil_MemberComparer_operator_call_2_Compare::bnet_impl_AlgorithmUtil_MemberComparer_operator_call_2(const uint8_t* item, bnet_impl_AlgorithmUtil_MemberComparer_operator_call_2_Key* const* key) const
{
    return bnet_impl_StringUtil_Compare_char(*(bnet_impl_AlgorithmUtil_MemberComparer_operator_call_2_Key* const*)(item + offset), *key) < 0;
}
}   // namespace ns_bnet_impl_AlgorithmUtil_MemberComparer_operator_call_2
