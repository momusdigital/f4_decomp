// Functions of Havok/common/geometryutilities/inertia/hkInertiaTensorComputer in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkInertiaTensorComputer
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141766260  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:184
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NDEBUG")
#define NDEBUG
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkInertiaTensorComputer
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

// src: PC_PDB_2019
struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;

    hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }
};

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a, m_b, m_c, m_material;
        void set(int a, int b, int c, int material = -1)
        {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = material;
        }
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
    virtual ~hkGeometry();
};

static_assert(sizeof(hkGeometry) == 48 && sizeof(hkGeometry::Triangle) == 16, "geometry");
static_assert(sizeof(hkMassProperties) == 80, "mass properties");

class hkInertiaTensorComputer
{
public:
    static void shiftInertiaToCom(const hkVector4f&, const hkSimdFloat32&, hkMatrix3f&);
    static void computeGeometryVolumeMassProperties(const hkGeometry*, float, hkMassProperties&);
    static hkResult computeTriangleSurfaceMassProperties(const hkVector4f&, const hkVector4f&,
        const hkVector4f&, float, float, hkMassProperties&);
};

namespace
{
    // Accumulate xy, xz and yz together for the off-diagonal elements.
    __forceinline hkVector4f mixedProducts(const hkVector4f& v)
    {
        hkVector4f lo, hi, products;
        lo.setPermutation<hkVectorPermutation::XXYY>(v);
        hi.setPermutation<hkVectorPermutation::YZZW>(v);
        products.setMul(lo, hi);
        return products;
    }

    __forceinline hkVector4f diagonalMoments(const hkVector4f& squares)
    {
        hkVector4f a, b, sum;
        a.setPermutation<hkVectorPermutation::ZZYY>(squares);
        b.setPermutation<hkVectorPermutation::YXXY>(squares);
        sum.setAdd(a, b);
        return sum;
    }

    __forceinline void assembleTensor(hkMatrix3f& tensor, hkVector4f diag, hkVector4f off)
    {
        hkVector4f xy, yz;
        diag.zeroComponent<3>();
        xy.setPermutation<hkVectorPermutation::XXYY>(off);
        yz.setPermutation<hkVectorPermutation::YZZW>(off);
        tensor.getColumn<0>().setSelect<hkVector4ComparisonMask::MASK_XW>(diag, xy);
        tensor.getColumn<1>().setSelect<hkVector4ComparisonMask::MASK_YW>(diag, off);
        tensor.getColumn<2>().setSelect<hkVector4ComparisonMask::MASK_ZW>(diag, yz);
    }
}

// src: PC_PDB_2019 0x141766260
hkResult hkInertiaTensorComputer::computeTriangleSurfaceMassProperties(
    const hkVector4f& v0, const hkVector4f& v1, const hkVector4f& v2,
    float mass, float surfaceThickness, hkMassProperties& result)
{
    hkSimdFloat32 m;
    m.m_real = _mm_set1_ps(mass);
    if (!m.isGreaterZero())
        return HK_FAILURE;
    hkSimdFloat32 thickness;
    thickness.setFromFloat(surfaceThickness);
    if (!thickness.isGreaterEqualZero())
        return HK_FAILURE;

    hkSimdFloat32 epsilon;
    epsilon.setFromFloat(1.0e-5f);
    hkVector4f toA, toC, normal;
    toC.setSub(v2, v1);
    toA.setSub(v0, v1);
    normal.setCross(toC, toA);
    const hkSimdFloat32 doubleArea = normal.length<3, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    hkVector4f com;
    hkMatrix3f it;
    if (thickness.isLess(epsilon))
    {
        hkMatrix3f inertia;
        hkVector4f centroid;
        // Integrate a flat triangle about the origin, then shift to the centroid.
        hkSimdFloat32 twelfth, nine;
        twelfth.setFromFloat(1.0f / 12.0f);
        nine.setFromFloat(9.0f);
        const hkSimdFloat32 factor = m * twelfth;
        centroid.setAdd(v0, v1);
        centroid.add(v2);
        centroid.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f squares;
        squares.setMul(centroid, centroid);
        squares.mul(nine);
        squares.addMul(v0, v0);
        squares.addMul(v1, v1);
        squares.addMul(v2, v2);
        squares.mul(factor);
        hkVector4f diag = diagonalMoments(squares);
        hkVector4f off = mixedProducts(centroid);
        off.mul(nine);
        off.add(mixedProducts(v0));
        off.add(mixedProducts(v1));
        off.add(mixedProducts(v2));
        off.mul(-factor);
        assembleTensor(inertia, diag, off);
        com = centroid;
        shiftInertiaToCom(centroid, m, inertia);
        it.setColumn<2>(inertia.getColumn<2>());
        it.setColumn<1>(inertia.getColumn<1>());
        it.setColumn<0>(inertia.getColumn<0>());
    }
    else if (doubleArea.isLess(epsilon))
    {
        // With no usable face normal, treat the triangle as a point mass.
        com.setAdd(v0, v1);
        com.add(v2);
        com.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
        hkVector4f squares;
        squares.setMul(com, com);
        hkVector4f diag = diagonalMoments(squares);
        diag.mul(m);
        hkVector4f off = mixedProducts(com);
        off.mul(-m);
        assembleTensor(it, diag, off);
    }
    else
    {
        hkMassProperties properties;
        {
            hkGeometry triGeom;
            normal.normalize<3>();
            const hkSimdFloat32 h = thickness * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            triGeom.m_vertices.setSize(6);
            triGeom.m_vertices[0].setAddMul(v0, normal, h);
            triGeom.m_vertices[1].setAddMul(v0, normal, -h);
            triGeom.m_vertices[2].setAddMul(v1, normal, h);
            triGeom.m_vertices[3].setAddMul(v1, normal, -h);
            triGeom.m_vertices[4].setAddMul(v2, normal, h);
            triGeom.m_vertices[5].setAddMul(v2, normal, -h);
            triGeom.m_triangles.setSize(8);
            triGeom.m_triangles[0].set(0, 2, 4);
            triGeom.m_triangles[1].set(1, 5, 3);
            triGeom.m_triangles[2].set(0, 3, 2);
            triGeom.m_triangles[3].set(0, 1, 3);
            triGeom.m_triangles[4].set(1, 0, 4);
            triGeom.m_triangles[5].set(1, 4, 5);
            triGeom.m_triangles[6].set(2, 5, 4);
            triGeom.m_triangles[7].set(2, 3, 5);
            computeGeometryVolumeMassProperties(&triGeom, mass, properties);
        }
        com = properties.m_centerOfMass;
        it = properties.m_inertiaTensor;
    }
    result.m_mass = mass;
    result.m_inertiaTensor = it;
    result.m_centerOfMass = com;
    result.m_volume = (doubleArea * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>() * thickness).getReal();
    return HK_SUCCESS;
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NDEBUG")
