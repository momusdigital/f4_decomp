// Functions of Havok/physics/physics/collide/shape/convex/hknpConvexShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x14164ed40  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:1051
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConvexShape_getSupportingFace {
// src: PC_PDB_2019 0x14164ed40 (hknpConvexShape::getSupportingFace)
// src: Havok 2014.1.0 hkcdGskData.h (hkcdGsk::Cache), hkRelArray.h, hkcdVertex.h
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkRefCountedProperties;


// src: havokstuff\2014SDK\hk2014_1_0_r1\Source\Geometry\Internal\Algorithms\Gsk\hkcdGskData.h (hkcdGsk::Cache)
namespace hkcdGsk
{
	struct Cache
	{
		typedef hkUint8 VertexId;

		__forceinline int getDimA() const { return m_dimAb>>6; }
		__forceinline int getDimB() const { return m_dimAb&0x3; }

		const VertexId* getVertexIdsA() const { return m_vertexIds; }
		const VertexId* getVertexIdsB() const { return &m_vertexIds[getDimA()]; }

	protected:

		VertexId m_vertexIds[4];
		hkUint8 m_dimAb;
	};
}

// src: Havok 2014.1.0 hkRelArray.h
template <typename T>
class hkRelArray
{
public:
    __forceinline hkUint16 getSize() const { return m_size; }
    __forceinline const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

protected:
    hkUint16 m_size;
    hkUint16 m_offset;
};


class __declspec(align(16)) hknpConvexShape : public hknpShape
{
public:
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& surfacePoint, const hkcdGsk::Cache* gskCache, bool useB, unsigned int prevFaceId, hkVector4f& planeOut, int& minAngleOut) const;

    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};

namespace {
// @f4-second-body 0x1416515b0
// src: PC_PDB_2019 0x1416515b0 (verified body, work\1416515b0\lead_review\final.cpp; HK_FORCE_INLINE: inlined at line 1068 of 0x14164ed40, also emitted out of line at its own address)
__forceinline hkUint32 getSupportingFaceId(const hkUint8* vertexIds, hkVector4fParameter normal, const hkcdVertex* vertices, int numVertices, int dim)
{
    hkUint8 vertexId0 = vertexIds[0];
    hkUint8 vertexId1 = vertexIds[1];
    hkUint8 vertexId2 = vertexIds[2];
    hkReal epsilonValue = 0.01f;
    hkSimdFloat32 epsilon;
    epsilon.setFromFloat(epsilonValue);
    hkUint32 result = 0;
    switch (dim)
    {
    case 1:
    {
        vertexId1 = 0xff;
        hkSimdFloat32 bestSignedDotSq = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        hkSimdFloat32 bestLengthSq = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        for (hkUint8 i = 0; i < numVertices; ++i)
        {
            hkVector4f diff;
            diff.setSub(vertices[i], vertices[vertexId0]);
            diff.addMul(normal, epsilon);
            hkSimdFloat32 normalDot = normal.dot<3>(diff);
            hkSimdFloat32 normalDotSq = normalDot * normalDot;
            hkSimdFloat32 lengthSq = diff.lengthSquared<3>();
            hkSimdFloat32 signedDotSq;
            signedDotSq.setFlipSign(normalDotSq, normalDot);
            if (signedDotSq * bestLengthSq < lengthSq * bestSignedDotSq)
            {
                bestSignedDotSq = signedDotSq;
                bestLengthSq = lengthSq;
                vertexId1 = i;
            }
        }
    }
    case 2:
    {
        hkVector4f firstVertex = vertices[vertexId0];
        hkVector4f edge;
        edge.setSub(vertices[vertexId1], firstVertex);
        edge.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
        hkVector4f firstPlane;
        firstPlane.setSubMul(normal, edge, normal.dot<3>(edge));
        firstPlane.setW(-firstVertex.dot<3>(firstPlane) + epsilon);
        hkVector4f secondPlane;
        secondPlane.setCross(firstPlane, edge);
        secondPlane.setW(-firstVertex.dot<3>(secondPlane));
        hkSimdFloat32 bestFirstSq = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        hkSimdFloat32 bestSecondSq = -hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        vertexId2 = 0xff;
        for (hkUint8 i = 0; i < numVertices; ++i)
        {
            hkVector4f vertex = vertices[i];
            hkSimdFloat32 firstDist = firstPlane.dot4xyz1(vertex);
            hkSimdFloat32 secondDist = secondPlane.dot4xyz1(vertex);
            hkSimdFloat32 secondDistSq = secondDist * secondDist;
            hkSimdFloat32 firstDistSq = firstDist * firstDist;
            if (secondDistSq * bestFirstSq > firstDistSq * bestSecondSq)
            {
                bestSecondSq = secondDistSq;
                bestFirstSq = firstDistSq;
                vertexId2 = i;
            }
        }
    }
    case 3:
    {
        int insertPos = 0;
        hkVector4f edge01;
        edge01.setSub(vertices[vertexId1], vertices[vertexId0]);
        hkVector4f edge12;
        edge12.setSub(vertices[vertexId2], vertices[vertexId1]);
        hkVector4f edge20;
        edge20.setSub(vertices[vertexId0], vertices[vertexId2]);
        hkVector4f faceNormal;
        faceNormal.setCross(edge12, edge01);
        faceNormal.normalizeIfNotZero<3>();
        const hkSimdFloat32 normalDot = normal.dot<3>(faceNormal);
        if (normalDot.isGreaterEqualZero())
        {
            hkUint8 tempId = vertexId2;
            vertexId2 = vertexId1;
            vertexId1 = tempId;
            edge01.setSub(vertices[vertexId1], vertices[vertexId0]);
            edge12.setSub(vertices[vertexId2], vertices[vertexId1]);
            edge20.setSub(vertices[vertexId0], vertices[vertexId2]);
            faceNormal.setNeg<3>(faceNormal);
        }
        edge01.normalizeIfNotZero<3>();
        edge12.normalizeIfNotZero<3>();
        edge20.normalizeIfNotZero<3>();
        hkUint8 bestId = 0xff;
        hkSimdFloat32 bestMetric = -hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        for (hkUint8 i = 0; i < numVertices; ++i)
        {
            hkVector4f diff;
            diff.setSub(vertices[i], vertices[vertexId0]);
            diff.addMul(normal, epsilon);
            hkVector4f cross;
            cross.setCross(edge01, diff);
            cross.normalizeIfNotZero<3>();
            hkSimdFloat32 metric = cross.dot<3>(faceNormal);
            if (metric > bestMetric)
            {
                bestMetric = metric;
                bestId = i;
                insertPos = 1;
            }
            diff.setSub(vertices[i], vertices[vertexId1]);
            diff.addMul(normal, epsilon);
            cross.setCross(edge12, diff);
            cross.normalizeIfNotZero<3>();
            metric = cross.dot<3>(faceNormal);
            if (metric > bestMetric)
            {
                bestMetric = metric;
                bestId = i;
                insertPos = 2;
            }
            diff.setSub(vertices[i], vertices[vertexId2]);
            diff.addMul(normal, epsilon);
            cross.setCross(edge20, diff);
            cross.normalizeIfNotZero<3>();
            metric = cross.dot<3>(faceNormal);
            if (metric > bestMetric)
            {
                bestMetric = metric;
                bestId = i;
                insertPos = 3;
            }
        }
        hkUint8 vertexIndicesOut[4] = { vertexId0, vertexId1, vertexId2, vertexId2 };
        if (bestMetric.getReal() > 0.9f)
        {
            for (int k = 3; k > insertPos; --k)
            {
                vertexIndicesOut[k] = vertexIndicesOut[k - 1];
            }
            vertexIndicesOut[insertPos] = bestId;
        }
        int minPos = -1;
        int minId = 1000;
        for (int k = 0; k < 4; ++k)
        {
            if (vertexIndicesOut[k] < minId)
            {
                minId = vertexIndicesOut[k];
                minPos = k;
            }
        }
        hkUint8 tmp[4];
        tmp[3] = vertexIndicesOut[minPos & 3];
        tmp[2] = vertexIndicesOut[(minPos + 1) & 3];
        tmp[1] = vertexIndicesOut[(minPos + 2) & 3];
        tmp[0] = vertexIndicesOut[(minPos + 3) & 3];
        vertexIndicesOut[0] = tmp[0];
        vertexIndicesOut[1] = tmp[1];
        vertexIndicesOut[2] = tmp[2];
        vertexIndicesOut[3] = tmp[3];
        for (int i = 0; i < 4; ++i)
        {
            if (vertexIndicesOut[i] == 0xff)
            {
                for (int k = 1; k < 4; ++k)
                {
                    hkUint8 candidate = vertexIndicesOut[(k + i) & 3];
                    if (candidate != 0xff)
                    {
                        vertexIndicesOut[i] = candidate;
                        break;
                    }
                }
            }
        }
        result = ((hkUint32)vertexIndicesOut[0] << 24) | ((hkUint32)vertexIndicesOut[1] << 16) | ((hkUint32)vertexIndicesOut[2] << 8) | (hkUint32)vertexIndicesOut[3];
        break;
    }
    }
    return result;
}
}

// The PDB line map puts the whole previous-face test (+0x3d..+0x24d) on one source line (1054): one inlined helper call.
// These helpers have no PDB address of their own. hkMatrix3f::multiplyVector: SDK accessor (hkMatrix3f.inl), via the kit prelude.
namespace {
__forceinline bool isPointInTriangle(const hkcdVertex* vertices, int base, const hkVector4f& point)
{
    hkVector4f edges[4];
    for (int i = 0; i < 4; ++i)
    {
        edges[i].setSub(vertices[i], vertices[base]);
    }
    hkVector4f p;
    p.setSub(point, vertices[base]);
    hkMatrix3f m;
    hkVector4f normal;
    normal.setCross(edges[1], edges[3]);
    m.setCols(edges[1], edges[3], normal);
    m.invert(1e-6f);
    hkVector4f uv;
    m.multiplyVector(p, uv);
    const hkReal u = uv.getComponent<0>().getReal();
    if (u < -0.001f)
    {
        return false;
    }
    const hkReal v = uv.getComponent<1>().getReal();
    return v >= -0.001f && u + v <= 1.001f;
}

__forceinline bool isPointInFace(const hkcdVertex* vertices, hkVector4f point)
{
    return isPointInTriangle(vertices, 0, point) || isPointInTriangle(vertices, 2, point);
}

__forceinline bool isPrevFaceValid(const hknpConvexShape* shape, const hkVector4f& direction, const hkVector4f& surfacePoint, hkUint32 faceId)
{
    hkVector4f negDir;
    negDir.setNeg<4>(direction);
    hkVector4f plane;
    int minAngle;
    shape->getFaceInfo(faceId, plane, minAngle);
    if (plane.dot<3>(negDir).getReal() > 0.99f)
    {
        hkVector4f facePlane;
        hkcdVertex vertices[4];
        shape->getFaceVertices(faceId, facePlane, vertices);
        if (isPointInFace(vertices, surfacePoint))
        {
            return true;
        }
    }
    return false;
}
}

// src: PC_PDB_2019 0x14164ed40
int hknpConvexShape::getSupportingFace(const hkVector4f& direction, const hkVector4f& surfacePoint, const hkcdGsk::Cache* gskCache, bool useB, unsigned int prevFaceId, hkVector4f& planeOut, int& minAngleOut) const
{
    hkUint32 faceId = prevFaceId;
    if (faceId == hkUint32(-1) || !isPrevFaceValid(this, direction, surfacePoint, faceId))
    {
        const hkUint8* vertexIds;
        int dim;
        if (!useB)
        {
            vertexIds = gskCache->getVertexIdsA();
            dim = gskCache->getDimA();
        }
        else
        {
            vertexIds = gskCache->getVertexIdsB();
            dim = gskCache->getDimB();
        }
        faceId = getSupportingFaceId(vertexIds, direction, m_vertices.begin(), m_vertices.getSize(), dim);
    }
    getFaceInfo(faceId, planeOut, minAngleOut);
    return faceId;
}
}   // namespace ns_hknpConvexShape_getSupportingFace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
