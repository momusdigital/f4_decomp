// Functions of Havok/common/base/math/matrix/hkRotationf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1416a38f0  Havok/common/base/math/matrix/hkRotationf.cpp:18
namespace ns_hkRotationf_setAxisAngle_float {
struct LocalBuffer {
    uint64_t unk00;
    uint64_t unk08;
};

void hkQuaternionf_setAxisAngle_float(LocalBuffer* buffer);
void hkRotationf_set(void* object, LocalBuffer* buffer);

void hkRotationf_setAxisAngle_float(void* object)
{
    LocalBuffer q;
    hkQuaternionf_setAxisAngle_float(&q);
    hkRotationf_set(object, &q);
}
}   // namespace ns_hkRotationf_setAxisAngle_float

// @f4 0x1416a3920  Havok/common/base/math/matrix/hkRotationf.cpp:25
namespace ns_hkRotationf_setAxisAngle_hkSimdFloat32 {
struct LocalBuffer;

struct LocalLocalBuffer {
    uint64_t unk00;
    uint64_t unk08;
};

void hkQuaternionf_setAxisAngle_hkSimdFloat32(LocalLocalBuffer* buffer);
void hkRotationf_set(void*,LocalBuffer*);

void hkRotationf_setAxisAngle_hkSimdFloat32(void* object)
{
    LocalLocalBuffer q;
    hkQuaternionf_setAxisAngle_hkSimdFloat32(&q);
    hkRotationf_set(object, (LocalBuffer*)&q);
}
}   // namespace ns_hkRotationf_setAxisAngle_hkSimdFloat32

// @f4 0x1416a3a50  Havok/common/base/math/matrix/hkRotationf.cpp:68
uint8_t hkMatrix3f_isOk(void*);
uint8_t hkRotationf_isOrthonormal(void*, float);

bool hkRotationf_isOk(void* object)
{
    if (hkRotationf_isOrthonormal(object, 0.000011f) != 0) {
        if (hkMatrix3f_isOk(object) != 0) {
            return true;
        }
    }
    return false;
}
