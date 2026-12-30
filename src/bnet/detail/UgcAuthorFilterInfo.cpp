// Functions of bnet/detail/UgcAuthorFilterInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stdio.h>
#include <algorithm>

// @f4 0x1426b5370
// bnet_detail_UgcAuthorFilterInfo_IsAuthorNameSet: whether the 64-bit count at +0x18 is above zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t count;  // 18

    bool bnet_detail_UgcAuthorFilterInfo_IsAuthorNameSet();
};

bool Object::bnet_detail_UgcAuthorFilterInfo_IsAuthorNameSet()
{
    return count > 0;
}
