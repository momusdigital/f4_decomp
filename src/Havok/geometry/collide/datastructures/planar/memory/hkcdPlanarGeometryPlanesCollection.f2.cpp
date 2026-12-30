// Functions of Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkCriticalSection.h"

// @f4 0x141f23020  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.cpp:314
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
// src: PC_PDB_2019 0x141f23020 (name, params, unit, layouts)
// src: Havok 2013.2 hkcdPlanarGeometryPlanesCollection.cpp:229-357 (discretizeRot, computeRotationMatrix, applyTransform)
// src: Havok 2014.1.0 hkcdPlanarGeometryPlanesCollection.h/.inl (class layout, Bounds, convertWorldPosition, convertWorldDirection)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif


// src: Havok 2014.1.0 hkcdPlanarGeometryPlanesCollection.h:21, .inl:94-118
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
    public:
        typedef hkcdPlanarGeometryPrimitives::Plane         Plane;
        typedef hkcdPlanarGeometryPrimitives::PlaneId       PlaneId;
        typedef hkcdPlanarGeometryPredicates::Orientation   Orientation;

        enum Bounds
        {
            BOUND_POS_X = 0,
            BOUND_NEG_X = 1,
            BOUND_POS_Y = 2,
            BOUND_NEG_Y = 3,
            BOUND_POS_Z = 4,
            BOUND_NEG_Z = 5,

            NUM_BOUNDS  = 6,
        };

        typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12> OrientationCache;

        void applyTransform(const hkQTransform& transform, int numBitsTransform, bool simplifyEquations = true, int startPlaneIdx = NUM_BOUNDS, int endPlaneIdx = -1);

        __forceinline void convertWorldPosition(hkVector4Parameter vSrc, hkIntVector& vDst) const;
        __forceinline void convertWorldDirection(hkVector4Parameter vSrc, hkIntVector& vDst) const;

    protected:
        hkVector4 m_offsetAndScale;
        hkArray<Plane> m_planes;
        mutable OrientationCache* m_cache;
        mutable hkCriticalSection* m_criticalAccess;
};

__forceinline void hkcdPlanarGeometryPlanesCollection::convertWorldPosition(hkVector4Parameter vSrc, hkIntVector& vDst) const
{
    hkVector4 v;
    v.setSub(vSrc, m_offsetAndScale);
    v.mul(m_offsetAndScale.getComponent<3>());
    v.setMax(v, hkVector4::getZero());
    vDst.setConvertF32toS32(v);
}

__forceinline void hkcdPlanarGeometryPlanesCollection::convertWorldDirection(hkVector4Parameter vSrc, hkIntVector& vDst) const
{
    hkVector4 v;
    v.setMul(m_offsetAndScale.getComponent<3>(), vSrc);
    vDst.setConvertF32toS32(v);
}

// src: Havok 2013.2 hkcdPlanarGeometryPlanesCollection.cpp:229-294
namespace hkcdPlanarGeometryImpl
{
    static __forceinline void __cdecl discretizeRot(hkQuaternionParameter qIn, int numBitsRot, hkIntVector& qOut)
    {
        const int N     = 1 << numBitsRot;
        hkVector4 x;    x.setAll((hkReal)N / 1.1f);
                        x.mul(qIn.m_vec);
                        x.add(hkVector4::getConstant<HK_QUADREAL_INV_2>());

        qOut.setConvertF32toS32(x);
    }

    static __forceinline int __cdecl computeRotationMatrix(hkIntVectorParameter qIn, hkIntVector& row0Out, hkIntVector& row1Out, hkIntVector& row2Out)
    {
        const int x = qIn.getComponent<0>();
        const int y = qIn.getComponent<1>();
        const int z = qIn.getComponent<2>();
        const int w = qIn.getComponent<3>();

        const int xx = x * x,   yy = y * y,     zz = z * z,     ww = w * w;
        const int xy = x * y,   xz = x * z,     xw = x * w;
        const int yz = y * z,   yw = y * w;
        const int zw = z * w;

        row0Out.set((xx + ww) - (yy + zz),  (xy - zw) << 1,         (xz + yw) << 1,         0);
        row1Out.set((xy + zw) << 1,         (yy + ww) - (xx + zz),  (yz - xw) << 1,         0);
        row2Out.set((xz - yw) << 1,         (yz + xw) << 1,         (zz + ww) - (xx + yy),  0);

        const int det = (xx + yy + zz + ww);
        return det;
    }
}

// src: Havok 2013.2 hkcdPlanarGeometryPlanesCollection.cpp:299-357
void hkcdPlanarGeometryPlanesCollection::applyTransform(const hkQTransform& transform, int numBitsTransform, bool simplifyEquations, int startPlaneIdx, int endPlaneIdx)
{
    // Discretize rotation quaternion
    hkIntVector iRot;
    hkcdPlanarGeometryImpl::discretizeRot(transform.m_rotation, numBitsTransform, iRot);

    // Compute rotation matrix
    hkIntVector rX, rY, rZ;
    const int rDet = hkcdPlanarGeometryImpl::computeRotationMatrix(iRot, rX, rY, rZ);

    // Compute translation delta. Rotation takes place around the real world's origin, so we need to rotate around that as well
    hkIntVector t;  convertWorldDirection(transform.m_translation, t);
    hkIntVector c;  convertWorldPosition(hkVector4::getConstant<HK_QUADREAL_0>(), c);

    // Transform planes
    startPlaneIdx = hkMath::max2(startPlaneIdx, (int)NUM_BOUNDS);
    const int numPlanes = ( endPlaneIdx < NUM_BOUNDS ) ? m_planes.getSize() : hkMath::min2(m_planes.getSize(), endPlaneIdx + 1);
    for (int pi = startPlaneIdx; pi < numPlanes; pi++)
    {
        Plane& p            = m_planes[pi];
        hkInt64Vector4 iN;  p.getExactNormal(iN);
        hkSimdInt<128> iO;  p.getExactOffset(iO);
                            iO.setAdd(iO, iN.dot<3>(c));

        // Rotate normal & offset
        iN.set(iN.dot_64<3>(rX), iN.dot_64<3>(rY), iN.dot_64<3>(rZ), 0);

        // Add translation
        hkIntVector ct;     ct.setAddS32(c, t);
        hkSimdInt<128> dO   = iN.dot<3>(ct);
        iO.setMul(iO, rDet);
        iO.setSub(iO, dO);

        // Set new plane equation
        p.setExactEquation(iN, iO, simplifyEquations);
    }
}
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
