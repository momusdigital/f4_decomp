#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkGeometryUtility
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"

extern hkSimdFloat32 getVolumeFromAxes(const float* vertexArray, int numVertices, int striding,
                                      const hkVector4f* axes);

// src: PC_PDB_2019 0x1416a0900
void getVolumeGradient(const float* vertexArray, int numVertices, int striding,
                       const hkVector4f* axes, const hkSimdFloat32& step, hkVector4f* gradOut)
{
    hkVector4f tempAxes[3];
    tempAxes[0] = axes[0];
    tempAxes[1] = axes[1];
    hkSimdFloat32 oldVol;
    {
        const hkSimdFloat32 initialVol = getVolumeFromAxes(vertexArray, numVertices, striding, axes);
        oldVol = initialVol;
    }
    hkSimdFloat32 inverseStep;
    inverseStep.setReciprocal(step);

    for (int i = 0; i < 2; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            tempAxes[i].setComponent(j, tempAxes[i].getComponent(j) + step);
            const hkSimdFloat32 newVol = getVolumeFromAxes(vertexArray, numVertices, striding, tempAxes);
            gradOut[i].setComponent(j, (newVol - oldVol) * inverseStep);
            tempAxes[i].setComponent(j, axes[i].getComponent(j));
        }
        gradOut[i].setMul(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), gradOut[i]);
    }

    const hkSimdFloat32 lengthSquared = gradOut[0].lengthSquared<3>() + gradOut[1].lengthSquared<3>();
    if (lengthSquared.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_1>()))
    {
        const hkSimdFloat32 scale = lengthSquared.sqrtInverse();
        gradOut[0].mul(scale);
        gradOut[1].mul(scale);
    }
}
