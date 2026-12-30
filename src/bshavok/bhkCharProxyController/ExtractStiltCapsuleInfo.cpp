#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"



class hknpCapsuleShape
{
public:
    char pad00[0x14];
    float m_convexRadius;                   // 0x14
    char pad18[0x32 - 0x18];
    unsigned short m_vertexOffset;          // 0x32

    const hkVector4f& getVertex() const { return *(const hkVector4f*)((const char*)this + 0x30 + m_vertexOffset); }
};

namespace {

// src: PC_PDB_2019 0x141dc6340
void ExtractStiltCapsuleInfo(const hknpCapsuleShape& arCapShape, const hkTransformf& arTransf, hkVector4f& arCapsuleTopOut)
{
    hkVector4f temppt = arCapShape.getVertex();
    temppt.m_quad.m128_f32[2] = temppt.m_quad.m128_f32[2] + arCapShape.m_convexRadius;
    arCapsuleTopOut.setTransformedPos(arTransf, temppt);
}

}
