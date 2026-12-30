#include "f4_common.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace GFx {
class DisplayObjectBase;
}
}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase {
public:
    struct GeomDataType;
public:
    ::Scaleform::GFx::DisplayObjectBase::GeomDataType & GetGeomData(::Scaleform::GFx::DisplayObjectBase::GeomDataType & geomData) const;
};
}
}

// src: PC_PDB_2019 0x1421e5af0
::Scaleform::GFx::DisplayObjectBase::GeomDataType & Scaleform::GFx::DisplayObjectBase::GetGeomData(::Scaleform::GFx::DisplayObjectBase::GeomDataType & geomData) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&geomData;
    float *v1;
    uint32_t *v2;
    double v3;

    v2 = *(uint32_t **)(self + 0x50);
    if (v2 == (uint32_t *)0x0) {
        v1 = (float *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x10)))(self);
        *(int *)a1 = (int)v1[3];
        *(int *)(a1 + 4) = (int)v1[7];
        v3 = (double)sqrt((double)*v1 * (double)*v1 + (double)v1[4] * (double)v1[4]);
        *(double *)(a1 + 8) = v3 * 100.0;
        v3 = (double)sqrt((double)v1[1] * (double)v1[1] + (double)v1[5] * (double)v1[5]);
        *(double *)(a1 + 0x10) = v3 * 100.0;
        v3 = (double)atan2((double)v1[4],(double)*v1);
        *(double *)(a1 + 0x18) = (v3 * 180.0) / 3.141592653589793;
        v2 = (uint32_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x10)))(self);
        *(uint32_t *)(a1 + 0x20) = *v2;
        *(uint32_t *)(a1 + 0x24) = v2[1];
        *(uint32_t *)(a1 + 0x28) = v2[2];
        *(uint32_t *)(a1 + 0x2c) = v2[3];
        *(uint32_t *)(a1 + 0x30) = v2[4];
        *(uint32_t *)(a1 + 0x34) = v2[5];
        *(uint32_t *)(a1 + 0x38) = v2[6];
        *(uint32_t *)(a1 + 0x3c) = v2[7];
        return *(::Scaleform::GFx::DisplayObjectBase::GeomDataType *)(a1);
    }
    *(uint32_t *)a1 = *v2;
    *(uint32_t *)(a1 + 4) = v2[1];
    *(uint64_t *)(a1 + 8) = *(uint64_t *)(v2 + 2);
    *(uint64_t *)(a1 + 0x10) = *(uint64_t *)(v2 + 4);
    *(uint64_t *)(a1 + 0x18) = *(uint64_t *)(v2 + 6);
    *(uint32_t *)(a1 + 0x20) = v2[8];
    *(uint32_t *)(a1 + 0x24) = v2[9];
    *(uint32_t *)(a1 + 0x28) = v2[10];
    *(uint32_t *)(a1 + 0x2c) = v2[0xb];
    *(uint32_t *)(a1 + 0x30) = v2[0xc];
    *(uint32_t *)(a1 + 0x34) = v2[0xd];
    *(uint32_t *)(a1 + 0x38) = v2[0xe];
    *(uint32_t *)(a1 + 0x3c) = v2[0xf];
    *(uint64_t *)(a1 + 0x40) = *(uint64_t *)(v2 + 0x10);
    *(uint64_t *)(a1 + 0x48) = *(uint64_t *)(v2 + 0x12);
    *(uint64_t *)(a1 + 0x50) = *(uint64_t *)(v2 + 0x14);
    *(uint64_t *)(a1 + 0x58) = *(uint64_t *)(v2 + 0x16);
    return *(::Scaleform::GFx::DisplayObjectBase::GeomDataType *)(a1);
}
