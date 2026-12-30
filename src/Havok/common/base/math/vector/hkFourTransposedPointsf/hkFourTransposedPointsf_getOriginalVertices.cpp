#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_intVectorConstants g_intVectorConstants_2
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"


class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3]; // The four X, Y and Z coordinates.
    static void getOriginalVertices(const hkFourTransposedPointsf* verts4in, int numVertices, hkcdVertex* verticesOut);
};

// src: PC_PDB_2019 0x1418027d0
void hkFourTransposedPointsf::getOriginalVertices(const hkFourTransposedPointsf* verts4in, int numVertices, hkcdVertex* verticesOut)
{
    const int groups = (unsigned(numVertices) + 3) >> 2;
    hkVector4f ids;
    hkIntVector::getConstant<HK_QUADINT_0123>().storeAsFloat32BitRepresentation(ids);
    hkLong remaining = groups;
    if (remaining > 0)
    {
        hkIntVector step;
        step.m_quad = _mm_load_si128(&hkIntVector::getConstant<HK_QUADINT_4>().m_quad);

        hkcdVertex* out = verticesOut;
        int i = 0;
        do
        {
            hkVector4f& v0 = out[0];
            hkVector4f& v1 = out[1];
            hkVector4f& v2 = out[2];
            hkVector4f& v3 = out[3];

            const hkVector4f x = verts4in[i].m_vertices[0];
            const hkVector4f y = verts4in[i].m_vertices[1];
            v0 = x;
            const hkVector4f z = verts4in[i].m_vertices[2];
            v1 = y;
            v2 = z;
            v3 = ids;
            hkVector4fUtil::transpose(v0, v1, v2, v3);

            hkIntVector nextIds;
            nextIds.loadAsFloat32BitRepresentation(ids);
            nextIds.setAddU32(nextIds, step);
            nextIds.storeAsFloat32BitRepresentation(ids);

            ++i;
            out += 4;
        } while (--remaining != 0);
    }

    for (int i = numVertices; i < groups * 4; ++i)
        verticesOut[i] = verticesOut[numVertices - 1];
}

