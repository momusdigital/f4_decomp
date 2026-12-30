#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x1416542e0
void setTransformedPosWithScale(hkVector4f& output, const hkQsTransformf& a, hkVector4fParameter b)
{
    hkVector4f scaled;
    scaled.load<4, HK_IO_SIMD_ALIGNED>(&b(0));
    scaled.mul(a.getScale());
    hkVector4f rotated;
    rotated._setRotatedDir(a.getRotation(), scaled);
    output.setAdd(a.getTranslation(), rotated);
}
