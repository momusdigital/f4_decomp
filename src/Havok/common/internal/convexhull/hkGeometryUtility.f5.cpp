// Functions of Havok/common/internal/convexhull/hkGeometryUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkStridedVertices.h"

// @f4 0x14169e780  Havok/common/internal/convexhull/hkGeometryUtility.cpp:975
#pragma push_macro("g_vectorfConstants")
#define g_vectorfConstants g_vectorfConstants_2
struct hkGeometry : hkReferencedObject {
    struct Triangle {
        int m_a, m_b, m_c, m_material;
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};
template <class T> class hkLocalArray : public hkArray<T> {
    T *m_localMemory;
    int m_initialCapacity;

  public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
    }
    __forceinline ~hkLocalArray() {
        if (m_localMemory == this->m_data)
            this->clear();
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
};

enum hkGeomObbMode { HK_GEOM_OBB_OPTIMIZE = 2 };
class hkGeometryUtility {
  public:
    static void createConvexGeometry(const hkStridedVertices &, hkGeometry &);
    static hkBool getAxesFromCovariance(hkMatrix3f &, hkVector4f &, hkVector4f &, hkVector4f &);
    static void calcObb(const hkStridedVertices &, hkVector4f &, hkTransformf &, hkGeomObbMode);
};
extern const float real_3c23d70a;
bool getIsBoxGeometry(const hkArray<hkVector4f> &, hkVector4f &, hkTransformf &, float);
static void makeOBBUsingAxes_hkGeometryUtility(const char *, int, int, hkVector4f *, const hkMatrix3f *, hkVector4f *);
void getMeanAndCovariance(const char *, int, int, hkMatrix3f &, hkVector4f &, bool);
hkSimdFloat32 doSteepestDescent(const void *, int, int, const hkMatrix3f &, hkMatrix3f &, int);

// src: PC_PDB_2019 0x14169e780
void hkGeometryUtility::calcObb(const hkStridedVertices &stridedVertsIn, hkVector4f &halfExtents,
                                hkTransformf &transform, hkGeomObbMode mode) {
    hkGeometry geom;
    createConvexGeometry(stridedVertsIn, geom);
    hkLocalArray<hkVector4f> triangleVerts(3 * geom.m_triangles.getSize());
    triangleVerts.setSize(3 * geom.m_triangles.getSize());
    for (int i = 0; i < geom.m_triangles.getSize(); ++i) {
        triangleVerts[3 * i] = geom.m_vertices[geom.m_triangles[i].m_a];
        triangleVerts[3 * i + 1] = geom.m_vertices[geom.m_triangles[i].m_b];
        triangleVerts[3 * i + 2] = geom.m_vertices[geom.m_triangles[i].m_c];
    }
    if (getIsBoxGeometry(geom.m_vertices, halfExtents, transform, real_3c23d70a))
        return;

    const char *vertices = reinterpret_cast<const char *>(triangleVerts.begin());
    const int count = triangleVerts.getSize();
    hkRotationf axesAabb, axesCov;
    hkVector4f halfExtentsAabb;
    hkVector4f halfExtentsCov;
    hkVector4f positionAabb;
    hkVector4f positionCov;
    axesAabb.setIdentity();
    makeOBBUsingAxes_hkGeometryUtility(vertices, count, sizeof(hkVector4f), &halfExtentsAabb, &axesAabb, &positionAabb);
    hkVector4f extentsAabb = halfExtentsAabb;
    hkSimdFloat32 volumeAabb = extentsAabb.horizontalMul<3>();
    {
        hkMatrix3f cov;
        hkVector4f mu;

        getMeanAndCovariance(vertices, count, sizeof(hkVector4f), cov, mu, false);
        getAxesFromCovariance(cov, axesCov.getColumn<0>(), axesCov.getColumn<1>(), axesCov.getColumn<2>());
    }
    makeOBBUsingAxes_hkGeometryUtility(vertices, count, sizeof(hkVector4f), &halfExtentsCov, &axesCov, &positionCov);
    hkVector4f extentsCov = halfExtentsCov;
    hkSimdFloat32 volumeCov = extentsCov.horizontalMul<3>();
    if (mode == HK_GEOM_OBB_OPTIMIZE) {
        volumeAabb = doSteepestDescent(vertices, count, sizeof(hkVector4f), axesAabb, axesAabb, 20);
        makeOBBUsingAxes_hkGeometryUtility(vertices, count, sizeof(hkVector4f), &halfExtentsAabb, &axesAabb, &positionAabb);
        volumeCov = doSteepestDescent(vertices, count, sizeof(hkVector4f), axesCov, axesCov, 20);
        makeOBBUsingAxes_hkGeometryUtility(vertices, count, sizeof(hkVector4f), &halfExtentsCov, &axesCov, &positionCov);
        extentsAabb = halfExtentsAabb;
        extentsCov = halfExtentsCov;
    }
    const hkRotationf *finalAxes;
    hkVector4f finalPosition;
    if (volumeAabb.isLess(volumeCov)) {
        finalAxes = &axesAabb;
        finalPosition = positionAabb;
        halfExtents = extentsAabb;
    } else {
        finalAxes = &axesCov;
        finalPosition = positionCov;
        halfExtents = extentsCov;
    }
    transform = hkTransformf(*finalAxes, finalPosition);
}

extern const hkVector4f xmm_7eccccbf7eccccbf7eccccbf7eccccbf;

// @f4-second-body 0x1416a05d0
static void makeOBBUsingAxes_hkGeometryUtility(const char *vertexArray, int numVertices, int striding, hkVector4f *extents,
                             const hkMatrix3f *axes, hkVector4f *position) {
    hkAabb projected;
    hkVector4f &low = projected.m_min;
    hkVector4f &high = projected.m_max;
    high.setNeg<4>(xmm_7eccccbf7eccccbf7eccccbf7eccccbf);
    low = xmm_7eccccbf7eccccbf7eccccbf7eccccbf;
    const char *cursor = vertexArray;
    for (int i = 0; i < numVertices; ++i, cursor += striding) {
        hkVector4f point, projection;
        point.load<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const float *>(cursor));
        hkVector4UtilImpl<float>::dot3_1vs3(point, axes->getColumn<0>(), axes->getColumn<1>(),
                                            axes->getColumn<2>(), projection);
        low.setMin(low, projection);
        high.setMax(high, projection);
    }
    hkVector4f center;
    projected.getCenter(center);
    extents->setSub(high, low);
    extents->mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    position->setMul(center.getComponent<0>(), axes->getColumn<0>());
    position->addMul(center.getComponent<1>(), axes->getColumn<1>());
    position->addMul(center.getComponent<2>(), axes->getColumn<2>());
}
#pragma pop_macro("g_vectorfConstants")
