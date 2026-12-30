// Functions of Umbra/MatrixFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1428fd4b0
void UmbraMatrix4x4SetIdentity(float* matrix);
void Umbra_operator_mul_Matrix4x4(float* out, const float* a, const float* b);

float* Umbra_MatrixFactory_subFrustum(float* out, const float* inMatrix, float offsetX, float offsetY, float scaleX, float scaleY) {
    float subMatrix[16];
    UmbraMatrix4x4SetIdentity(subMatrix);
    subMatrix[0] = scaleX;
    subMatrix[5] = scaleY;
    subMatrix[3] = (scaleX - 1.0f) - (offsetX * 2.0f) * scaleX;
    subMatrix[7] = (scaleY - 1.0f) - (offsetY * 2.0f) * scaleY;
    Umbra_operator_mul_Matrix4x4(out, inMatrix, subMatrix);
    return out;
}
