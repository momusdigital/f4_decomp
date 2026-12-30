#include "f4_common.h"

class hkVersionPatchManager;
namespace hkString { int strCmp(char const *, char const *); }
class hkVersionPatchManager {
public:
    class UidFromClassVersion;
    class UidFromClassVersion {
    public:
        unsigned __int64 get(char const *, int) const;
    };
public:
    int findLastPatchIndexForUid(unsigned __int64 uid, unsigned int allowRenames) const;
};

uint64_t hkMapBase_getWithDefault_uint64(uint8_t *, uint64_t, uint64_t);

// src: PC_PDB_2019 0x1417f5fc0
int hkVersionPatchManager::findLastPatchIndexForUid(unsigned __int64 uid, unsigned int allowRenames) const
{
    uint8_t *self = (uint8_t *)this;
    uint64_t *v1;
    int v2;
    int v3;
    uint64_t _Var4;

    _Var4 = hkMapBase_getWithDefault_uint64((uint8_t *)(self + 0x28),uid,0xffffffffffffffff);
    v2 = (int)_Var4;
    while(true) {
        if (v2 == -1) {
            return -1;
        }
        v2 = (int)_Var4;
        v1 = *(uint64_t **)(*(int64_t *)(self + 0x18) + (int64_t)v2 * 8);
        if (*(int *)((int64_t)v1 + 0x14) == -1) break;
        if (((allowRenames == 0) && ((char *)v1[1] != (char *)0x0)) && (v3 = ::hkString::strCmp((char const *)((char *)*v1), (char const *)(v1[1])), v3 != 0)) {
            return v2;
        }
        _Var4 = ((::hkVersionPatchManager::UidFromClassVersion *)(*(uint8_t **)(self + 0x10)))->get((char const *)(v1[1]), *(int *)((int64_t)v1 + 0x14));
        _Var4 = hkMapBase_getWithDefault_uint64((uint8_t *)(self + 0x28),_Var4,0xffffffffffffffff);
        v2 = (int)_Var4;
        _Var4 = _Var4 & 0xffffffff;
    }
    return v2;
}
