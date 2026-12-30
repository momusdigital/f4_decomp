// Functions of Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141656ce0  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.cpp:114
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace
{
// src: PC_PDB_2019 0x141656ce0
int reduceEdgesInFace(int numVerticesPerFace, const hkVector4f* vPtr, hkArray<hkUint8>& reducedIndices)
{
    const int maxVerticesPerFace = 16;
    while (numVerticesPerFace > maxVerticesPerFace)
    {
        hkSimdFloat32 smallestAreaSquared = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        int indexToRemove = 0;
        for (int index = 0; index < numVerticesPerFace; ++index)
        {
            const int previous = index == 0 ? numVerticesPerFace - 1 : index - 1;
            const int next = (index + 1) % numVerticesPerFace;

            const hkVector4f triangle[] = {
                vPtr[reducedIndices[previous]],
                vPtr[reducedIndices[index]],
                vPtr[reducedIndices[next]],
            };
            hkVector4f normal;
            hkVector4fUtil::setNormalOfTriangle(normal, triangle[1], triangle[0], triangle[2]);
            const hkSimdFloat32 areaSquared = normal.lengthSquared<3>();
            if (areaSquared.isLess(smallestAreaSquared))
            {
                smallestAreaSquared = areaSquared;
                indexToRemove = index;
            }
        }
        // Q14: Update the face count before compacting the index array.
        --numVerticesPerFace;
        reducedIndices.removeAtAndCopy(indexToRemove);
    }
    return numVerticesPerFace;
}
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
