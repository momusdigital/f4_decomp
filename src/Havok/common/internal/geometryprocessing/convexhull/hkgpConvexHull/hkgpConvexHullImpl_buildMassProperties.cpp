#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkgpConvexHull
#define HKMASKALIGN_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"

class hkgpConvexHull
{
public:
    struct BuildConfig
    {
        hkBool m_allowLowerDimensions;
        hkReal m_minCosAngle;
        hkBool m_setSourceIndices;
        hkBool m_buildIndices;
        hkBool m_buildMassProperties;
        hkBool m_sortInputs;
        hkBool m_internalInputs;
        hkBool m_ensurePlaneEnclosing;
    };
};

template <typename E, typename V, typename T, typename A>
struct hkgpAbstractMesh
{
    // Partial mesh layout, with vertex and triangle lists in traversal order.
    void* m_vertexStorage;
    void* m_triangleStorage;
    V* m_lastVertex;
    V* m_vertices;
    int m_numVertices;
    T* m_lastTriangle;
    T* m_triangles;
    int m_numTriangles;
};

class hkFourTransposedPointsf;
class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* m_next;
        Vertex* m_prev;
        hkVector4f m_source;
        int m_x, m_y, m_z;
    };
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
    };
    struct Edge;

    struct PositionAsTransform
    {
        static __forceinline hkVector4f get(const hkgpConvexHullImpl& hull, Vertex* const& v)
        {
            hkIntVector point;
            point.set(v->m_x, v->m_y, v->m_z, 0);
            hkVector4f world;
            point.convertS32ToF32(world);
            world.setXYZ_0(world);
            world.mul(hull.m_scaleInv);
            world.add(hull.m_origin);
            return world;
        }
    };

    template<class Position> const hkVector4f& getCentroid() const;
    template<class Position> hkResult buildMassProperties();

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> m_mesh;
    hkArray<Vertex> m_pendings;
    hkArray<hkVector4f> m_planes;
    hkArray<hkFourTransposedPointsf> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis;
    hkVector4f m_projectionPlane;
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume;
    hkSimdFloat32 m_surface;
    int m_dimensions;
    int m_pid;
    unsigned m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};

static_assert(sizeof(hkgpConvexHullImpl) == 496, "convex hull");
static_assert(offsetof(hkgpConvexHullImpl, m_localTransform) == 320, "local transform");

// hkMatrix3f::sub and hkError::messageAssert have no bindings in this unit.
void hkMatrix3f_sub(hkMatrix3f*, const hkMatrix3f&);
int hkError_messageWarning(int id, const char* text, const char* file, int line);
extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];

static __forceinline hkVector4f getPlane(hkVector4f c, hkVector4f b, hkVector4f a)
{
    hkVector4f plane;
    b.sub(a);
    c.sub(a);
    plane.setCross(b, c);
    plane.normalizeIfNotZero<3>();
    plane.setW(-plane.dot<3>(a));
    return plane;
}

static __forceinline void getDiagonal(const hkMatrix3f& inertiaM, hkVector4f& result)
{
    result = inertiaM.getColumn<0>();
    result.setSelect<hkVector4ComparisonMask::MASK_Y>(inertiaM.getColumn<1>(), result);

    // Keep the partial column while replacing Z, in the same order as the SIMD blend.
    hkVector4fComparison cmZ;
    cmZ.set<hkVector4ComparisonMask::MASK_Z>();
    result.m_quad = _mm_or_ps(_mm_andnot_ps(cmZ.m_mask, result.m_quad),
                              _mm_and_ps(cmZ.m_mask, inertiaM.getColumn<2>().m_quad));
}

template<int I>
static __forceinline void accumulateMoment(const hkVector4f& x, const hkVector4f& y, const hkVector4f& z,
    const hkSimdFloat32& det, hkVector4f& diagonal, hkVector4f& products)
{
    hkVector4f next;
    next.setPermutation<hkVectorPermutation::YZXW>(x);
    next.add(x);
    diagonal.setComponent<I>(diagonal.getComponent<I>() + det * x.dot<3>(next));
    products.setComponent<I>(products.getComponent<I>() + det * (y.dot<3>(z) + y.horizontalAdd<3>() * z.horizontalAdd<3>()));
}

static __forceinline void setTensor(hkMatrix3f& tensor, const hkVector4f& diagonal, const hkVector4f& products)
{
    hkVector4f d, alt;
    hkVector4f& col0 = tensor.getColumn<0>();
    hkVector4f& col1 = tensor.getColumn<1>();
    hkVector4f& col2 = tensor.getColumn<2>();
    d.setPermutation<hkVectorPermutation::ZZYY>(diagonal);
    alt.setPermutation<hkVectorPermutation::YXXY>(diagonal);
    d.add(alt);
    d.setXYZ_0(d);

    hkVector4f perm0, perm1, perm2;
    perm0.setPermutation<hkVectorPermutation::ZZYY>(products);
    perm1.setPermutation<hkVectorPermutation::ZWXY>(products);
    perm2.setPermutation<hkVectorPermutation::YXZW>(products);
    col0.setSelect<hkVector4ComparisonMask::MASK_XW>(d, perm0);
    col1.setSelect<hkVector4ComparisonMask::MASK_YW>(d, perm1);
    col2.setSelect<hkVector4ComparisonMask::MASK_ZW>(d, perm2);
}

static __forceinline void shiftTensor(hkMatrix3f& tensor, const hkVector4f& offset)
{
    const hkSimdFloat32 mass = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkMatrix3f offsetSkew, originSkew, offsetSquared, originSquared;
    offsetSkew.setCrossSkewSymmetric(offset);
    originSkew.setCrossSkewSymmetric(hkVector4f::getConstant<HK_QUADREAL_0>());
    offsetSquared.setMul(offsetSkew, offsetSkew);
    originSquared.setMul(originSkew, originSkew);
    originSquared.transpose();
    // Translate the unit-mass tensor from the origin to the center of mass.
    hkMatrix3f_sub(&offsetSquared, originSquared);
    tensor.addMul(mass, offsetSquared);
}

// src: PC_PDB_2019 0x14181ed40
template<>
hkResult hkgpConvexHullImpl::buildMassProperties<hkgpConvexHullImpl::PositionAsTransform>()
{
    if (!m_hasMassProperties)
    {
        m_degeneratedMassProperties = false;
        if (m_dimensions == 3)
        {
            hkVector4f center = getCentroid<PositionAsTransform>();
            hkSimdFloat32 volume, surface;
            hkVector4f com, diagonal, products;
            volume.setZero();
            surface.setZero();
            com.setZero();
            diagonal.setZero();
            products.setZero();

            for (const Triangle* t = m_mesh.m_triangles; t; t = t->m_next)
            {
                // Keep the three translated corners together for the in-place transpose.
                hkVector4f xyz[3];
                xyz[0] = PositionAsTransform::get(*this, t->m_vertices[0]);
                xyz[1] = PositionAsTransform::get(*this, t->m_vertices[1]);
                xyz[2] = PositionAsTransform::get(*this, t->m_vertices[2]);
                xyz[0].sub(center);
                xyz[1].sub(center);
                xyz[2].sub(center);
                hkVector4f normal;
                normal.setCross(xyz[1], xyz[2]);
                const hkSimdFloat32 det = xyz[0].dot<3>(normal);
                volume.add(det);
                hkVector4f sum;
                sum.setAdd(xyz[0], xyz[1]);
                sum.add(xyz[2]);
                com.addMul(det, sum);
                hkVector4f edge;
                edge.setSub(xyz[1], xyz[2]);
                hkVector4f cross;
                cross.setCross(xyz[0], edge);
                cross.add(normal);
                surface.add(cross.length<3>());

                // Each row now holds one coordinate across all three corners.
                const __m128 lo = _mm_shuffle_ps(xyz[0].m_quad, xyz[1].m_quad, 0x44);
                const __m128 hi = _mm_shuffle_ps(xyz[0].m_quad, xyz[1].m_quad, 0xee);
                const __m128 clo = _mm_shuffle_ps(xyz[2].m_quad, xyz[2].m_quad, 0x44);
                const __m128 chi = _mm_shuffle_ps(xyz[2].m_quad, xyz[2].m_quad, 0xee);
                xyz[0].m_quad = _mm_shuffle_ps(lo, clo, 0x88);
                xyz[1].m_quad = _mm_shuffle_ps(lo, clo, 0xdd);
                xyz[2].m_quad = _mm_shuffle_ps(hi, chi, 0x88);

                accumulateMoment<0>(xyz[0], xyz[1], xyz[2], det, diagonal, products);
                accumulateMoment<1>(xyz[1], xyz[2], xyz[0], det, diagonal, products);
                {
                    // Integrate the final row while the X and Y rows are still available
                    // for the XY product. Each lane of weighted is one corner's z_i (z_i + z_next).
                    hkVector4f next;
                    next.setPermutation<hkVectorPermutation::YZXW>(xyz[2]);
                    next.add(xyz[2]);
                    hkVector4f weighted;
                    weighted.setMul(xyz[2], next);

                    // Start at the middle corner and add the two endpoints in order.
                    // The broadcasts make the sum a valid replicated hkSimdFloat32.
                    hkVector4f endpoints[2];
                    endpoints[0].setBroadcast<0>(weighted);
                    hkVector4f middle;
                    middle.setBroadcast<1>(weighted);
                    endpoints[1].setBroadcast<2>(weighted);
                    hkVector4f sumZ = middle;
                    sumZ.add(endpoints[0]);
                    sumZ.add(endpoints[1]);
                    const hkSimdFloat32 total = hkSimdFloat32::convert(sumZ.m_quad);
                    diagonal.setComponent<2>(diagonal.getComponent<2>() + det * total);
                    products.setComponent<2>(products.getComponent<2>() + det *
                        (xyz[0].dot<3>(xyz[1]) + xyz[0].horizontalAdd<3>() * xyz[1].horizontalAdd<3>()));
                }
            }

            hkSimdFloat32 inverse;
            inverse.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(volume);
            com.mul(inverse * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>());
            center.add(com);
            m_localTransform.setTranslation(center);

            if (m_config.m_ensurePlaneEnclosing)
            {
                hkSimdFloat32 distance;
                distance.setZero();
                for (const Triangle* t = m_mesh.m_triangles; t; t = t->m_next)
                {
                    hkVector4f c = PositionAsTransform::get(*this, t->m_vertices[2]);
                    hkVector4f b = PositionAsTransform::get(*this, t->m_vertices[1]);
                    hkVector4f a = PositionAsTransform::get(*this, t->m_vertices[0]);
                    hkVector4f plane = getPlane(c, b, a);
                    distance.setMax(distance, plane.dot<3>(center) + plane.getComponent<3>());
                }
                if (distance.isGreaterZero())
                    m_degeneratedMassProperties = true;

                if (m_hasIndexing)
                {
                    distance.setZero();
                    for (int i = 0; i < m_planes.getSize(); ++i)
                    {
                        const hkVector4f plane = m_planes[i];
                        distance.setMax(distance, center.dot<3>(plane) + plane.getComponent<3>());
                    }
                }
                if (distance.isGreaterZero())
                    m_degeneratedMassProperties = true;
            }

            m_surface.setMul(surface, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            m_volume.setMul(volume, hkSimdFloat32::getConstant<HK_QUADREAL_INV_6>());
            hkVector4f absolute;
            absolute.setAbs(diagonal);
            if (m_volume.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
            {
                diagonal.mul(hkSimdFloat32::fromFloat(0.1f) * inverse);
                products.mul(hkSimdFloat32::fromFloat(-0.05f) * inverse);
                hkMatrix3f inertiaM;
                setTensor(inertiaM, diagonal, products);
                shiftTensor(inertiaM, com);

                hkRotationf eigenVectors;
                hkVector4f eigenValues;
                if (inertiaM.diagonalizeSymmetric(eigenVectors, eigenValues, 128) == HK_FAILURE)
                {
                    m_degeneratedMassProperties = true;
                    eigenVectors.setIdentity();
                    eigenValues.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << "Failed to diagonalize inertia matrix (" << m_uid << ")";
                    hkError_messageWarning(0x45465, assertBuf, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 1989);
                }
                eigenVectors.transpose();
                eigenVectors.renormalize();
                m_inertiaMatrix = inertiaM;
                inertiaM.changeBasis(eigenVectors);
                getDiagonal(inertiaM, m_inertia);
                eigenVectors.transpose();
                m_localTransform.setRotation(eigenVectors);
                if (!absolute.horizontalMin<3>().isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
                    m_degeneratedMassProperties = true;
            }
            else
            {
                m_localTransform.getRotation().setIdentity();
                m_volume.setZero();
                m_degeneratedMassProperties = true;
                m_inertiaMatrix.setZero();
                m_inertia.setZero();
            }
            m_hasMassProperties = true;
        }
        else if (m_dimensions == 2)
        {
            hkVector4f com;
            hkSimdFloat32 surface;
            com.setZero();
            surface.setZero();
            hkArray<hkVector4f> vertices;
            hkVector4f* out = vertices.expandBy(m_mesh.m_numVertices);
            for (Vertex* v = m_mesh.m_vertices; v; v = v->m_next)
                *out++ = PositionAsTransform::get(*this, v);

            for (int i = 1; i < vertices.getSize() - 1; ++i)
            {
                hkVector4f side[3];
                hkVector4f cross;
                hkSimdFloat32 area, scale;
                side[0].setSub(vertices[i], vertices[0]);
                side[1].setSub(vertices[i + 1], vertices[0]);
                cross.setCross(side[0], side[1]);
                area.setAbs(cross.dot<3>(m_projectionPlane));
                side[2].setAdd(side[1], side[0]);
                surface.add(area);
                scale.setMul(area, hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
                side[2].mul(scale);
                com.add(side[2]);
            }
            m_hasMassProperties = true;
            m_surface.setMul(surface, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            m_inertiaMatrix.getColumn<0>().setComponent<0>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            m_inertia = hkVector4f::getConstant<HK_QUADREAL_1000>();
            hkSimdFloat32 inverse;
            inverse.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(surface);
            m_localTransform.getTranslation().setAddMul(vertices[0], com, inverse);
        }
        else
        {
            m_hasMassProperties = true;
            m_surface.setZero();
            m_volume.setZero();
            m_inertiaMatrix.setIdentity();
            m_inertia.setZero();
            m_localTransform.setIdentity();
        }
    }
    return m_hasMassProperties ? HK_SUCCESS : HK_FAILURE;
}
