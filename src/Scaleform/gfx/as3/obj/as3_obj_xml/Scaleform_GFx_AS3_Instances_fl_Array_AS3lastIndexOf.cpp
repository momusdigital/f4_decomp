#include "f4_common.h"

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value;
namespace Instances {
namespace fl {
class Array;
}
}
}
}
}
namespace Scaleform { namespace GFx { namespace AS3 { bool StrictEqual(::Scaleform::GFx::AS3::Value const &, ::Scaleform::GFx::AS3::Value const &); }}}
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Array {
public:
    void AS3lastIndexOf(long & result, ::Scaleform::GFx::AS3::Value const & searchElement, long fromIndex);
};
}
}
}
}
}

int64_t Scaleform_HashSetBase_findIndexAlt_uint64(uint8_t *, uint64_t *);

// src: PC_PDB_2019 0x142176500
void Scaleform::GFx::AS3::Instances::fl::Array::AS3lastIndexOf(long & result, ::Scaleform::GFx::AS3::Value const & searchElement, long fromIndex)
{
    uint8_t *self = (uint8_t *)this;
    long * a1 = (long *)&result;
    uint8_t * a2 = (uint8_t *)&searchElement;
    bool v1;
    int64_t _Var2;
    uint8_t *v3;
    int64_t v4;
    uint64_t v5;
    int64_t v6;
    uint64_t home_8;

    if (fromIndex < 0) {
        fromIndex = fromIndex + *(int *)(self + 0x40);
    }
    v5 = *(int64_t *)(self + 0x40) - 1U;
    if ((int64_t)fromIndex < (int64_t)(*(int64_t *)(self + 0x40) - 1U)) {
        v5 = (int64_t)fromIndex;
    }
    if ((int64_t)v5 >= 0) {
        v6 = v5 << 5;
        do {
            home_8 = v5;
            if (v5 < *(uint64_t *)(self + 0x80)) {
                v3 = (uint8_t *)(*(int64_t *)(self + 0x78) + v6);
            }
            else if ((((v5 < *(uint64_t *)(self + 0x48)) || (v5 > *(uint64_t *)(self + 0x50))) || (_Var2 = Scaleform_HashSetBase_findIndexAlt_uint64 ((uint8_t *)(self + 0x98),&home_8), _Var2 < 0)) || ((v4 = *(int64_t *)(self + 0x98) + 0x20 + _Var2 * 0x38, v4 == 0 || (v3 = (uint8_t *)(v4 + 8), v3 == (uint8_t *)0x0)))) {
                v3 = self + 0x58;
            }
            v1 = ::Scaleform::GFx::AS3::StrictEqual(*(::Scaleform::GFx::AS3::Value const *)(v3), *(::Scaleform::GFx::AS3::Value const *)(a2));
            if (v1) {
                *a1 = (long)v5;
                return;
            }
            v6 = v6 + -0x20;
            v5 = v5 - 1;
        } while ((int64_t)v5 >= 0);
    }
    *a1 = -1;
    return;
}
