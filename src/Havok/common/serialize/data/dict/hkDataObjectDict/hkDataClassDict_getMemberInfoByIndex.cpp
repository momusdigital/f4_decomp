#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class hkDataClassDict;
class hkDataClassDict {
public:
    struct MemberInfo;
public:
    ::hkDataClassDict::MemberInfo const & getMemberInfoByIndex(int memberIndex) const;
};

// src: PC_PDB_2019 0x1417d4500
::hkDataClassDict::MemberInfo const & hkDataClassDict::getMemberInfoByIndex(int memberIndex) const
{
    uint8_t *self = (uint8_t *)this;
    int v1;
    uint8_t *v2;

    v1 = (int)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x48)))(self));
    v1 = memberIndex - v1;
    v2 = self;
    do {
        v1 = v1 + *(int *)(v2 + 0x48);
        if (v1 >= 0) {
            return *(::hkDataClassDict::MemberInfo const *)((uint8_t *)((int64_t)v1 * 0x20 + *(int64_t *)(v2 + 0x40)));
        }
        v2 = *(uint8_t **)(v2 + 0x28);
    } while (v2 != (uint8_t *)0x0);
    return *(::hkDataClassDict::MemberInfo const *)((uint8_t *)(*(int64_t *)(self + 0x40) + -0x20));
}
