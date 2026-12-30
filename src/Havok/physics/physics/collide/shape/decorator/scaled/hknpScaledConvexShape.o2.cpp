// Functions of Havok/physics/physics/collide/shape/decorator/scaled/hknpScaledConvexShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/hknpDecoratorShape.h"
#include "types/hknpShapeSignals.h"

// @f4 0x1416df650  Havok/physics/physics/collide/shape/decorator/scaled/hknpScaledConvexShape.cpp:254
namespace ns_hknpScaledConvexShapeBase_getSupportVertices {

template <typename T>
class hkRelArray
{
public:
    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

    int getSize() const
    {
        return m_size;
    }

    hkUint16 m_size;
    hkUint16 m_offset;
};


class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
};


class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
    hkVector4f m_scale;
    hkVector4f m_translation;

    virtual hkcdVertex const* getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const;
};

// src: PC_PDB_2019 0x1416df650
hkcdVertex const* hknpScaledConvexShapeBase::getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const
{
    const hknpConvexShape* child = static_cast<const hknpConvexShape*>(m_coreShape);
    const hkcdVertex* src = child->m_vertices.begin();
    int numVertices = child->m_vertices.getSize();
    hkcdVertex* __restrict dst = vertexBuffer;

    for (int i = 0; i < numVertices; ++i)
    {
        hkVector4f t = src[i];
        hkVector4f v = m_scale;
        v.mul(t);
        v.add(m_translation);
        dst[i].setXYZ_W(v, t);
    }
    return vertexBuffer;
}
}   // namespace ns_hknpScaledConvexShapeBase_getSupportVertices

// @f4 0x1416dfaf0  Havok/physics/physics/collide/shape/decorator/scaled/hknpScaledConvexShape.cpp:190
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpScaledConvexShapeBase_getFaceVertices {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf



class hknpDecoratorShape : public hknpShape
{
protected:
    const hknpShape* m_childShape;
};

class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
    virtual int getFaceVertices(int index, hkVector4f& plane, hkcdVertex* const vertices) const;

private:
    hkVector4f m_scale;
    hkVector4f m_translation;
};

// src: PC_PDB_2019 0x1416dfaf0
int hknpScaledConvexShapeBase::getFaceVertices(int faceIndex, hkVector4f& planeOut, hkcdVertex* const vertexBuffer) const
{
    const int numVertices = m_childShape->getFaceVertices(faceIndex, planeOut, vertexBuffer);
    hkVector4f plane = planeOut;
    for (int i = 0; i < numVertices; ++i) {
        hkcdVertex& vertex = vertexBuffer[i];
        hkVector4f scaled;
        scaled.setAddMul(m_translation, m_scale, vertex);
        vertex.setXYZ_W(scaled, vertex);
    }

    if (m_scale.getInt24W()) {
        hkVector4f scaledPlane;
        scaledPlane.setMul(m_scale.getComponent<0>(), plane);
        plane.setXYZ_W(plane, scaledPlane);
    } else {
        hkVector4f inverseScale;
        inverseScale.setReciprocal(m_scale);
        const hkSimdFloat32 distance = plane.getComponent<3>();
        plane.mul(inverseScale);
        const hkSimdFloat32 inverseLength = plane.lengthInverse<3, HK_ACC_MID, HK_SQRT_IGNORE>();
        plane.setXYZ_W(plane, distance);
        plane.mul(inverseLength);
    }
    const hkSimdFloat32 translatedDistance = plane.getComponent<3>() - m_translation.dot<3>(plane);
    plane.setXYZ_W(plane, translatedDistance);
    planeOut = plane;
    return numVertices;
}
}   // namespace ns_hknpScaledConvexShapeBase_getFaceVertices
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
