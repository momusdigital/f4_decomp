// Functions of Havok/common/geometryutilities/inertia/hkInertiaTensorComputer in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkInertiaTensorComputer
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417678c0  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:1549
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_ASSERT2")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("HK_ON_DEBUG")
// src: Havok 2013.2 Source/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp:1564-1658
// src: PC_PDB_2019 0x1417678c0
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkInertiaTensorComputer

struct hkGeometry;
struct hkMassProperties;
class hkInertiaTensorComputer;

// src: Havok 2013.2 Source/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.h:26-54 (size 0x50)
struct hkMassProperties
{
    hkMassProperties() : m_volume(0), m_mass(0) { m_centerOfMass.setZero(); m_inertiaTensor.setZero(); }
    float m_volume;   // 0x0
    float m_mass;   // 0x4
    hkVector4f m_centerOfMass;   // 0x10
    hkMatrix3f m_inertiaTensor;   // 0x20
};

// src: Havok 2013.2 Source/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.h:80 (size 0x1)
class hkInertiaTensorComputer
{
public:
    static hkResult computeGeometryVolumeMassPropertiesChecked(const hkGeometry* geom, float mass, hkMassProperties& result);   // the target
    static hkResult computeBoxVolumeMassProperties(hkVector4fParameter halfExtents, float mass, hkMassProperties& result);
    static hkResult computeBoxVolumeMassPropertiesDiagonalized(hkVector4fParameter halfExtents, float mass, hkVector4f& inertiaDiagonal, float& volume);
};

// src: Havok 2013.2 Source/Common/GeometryUtilities/Misc/hkGeometry.h (PDB layout)
struct hkGeometry : public hkReferencedObject
{
    struct Triangle;
    struct Triangle
    {
        int m_a;   // 0x0
        int m_b;   // 0x4
        int m_c;   // 0x8
        int m_material;   // 0xc
    };
    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle, hkContainerHeapAllocator> m_triangles;   // 0x20
};

// src: Havok 2013.2 Source/Common/GeometryUtilities/Inertia/hkInertiaTensorComputer.cpp:1078-1102
class InternalInertiaTensorComputer
{
public:
    void computeInertialTensorInternal(hkSimdFloat32Parameter mass, hkSimdFloat32Parameter density, hkVector4f& r, hkMatrix3f& J);
    void compProjectionIntegrals(const hkVector4f* v);
    void compFaceIntegrals(const hkVector4f* v, hkVector4fParameter n);
    void compVolumeIntegrals(const hkGeometry* geom, hkVector4fParameter shift);
    static void compGeometryAabb(const float* vertices, int numVerts, int striding, hkVector4f& centerOut, hkVector4f& aabbExtentsOut);


    static inline const hkVector4f forwardSubstitute(int C, hkVector4fParameter n)
    {
        hkVector4f r;
        if (C == 0)
        {
            r.setPermutation<hkVectorPermutation::YZXW>(n);
        }
        else if (C == 1)
        {
            r.setPermutation<hkVectorPermutation::ZXYW>(n);
        }
        else
        {
            r = n;
        }
        return r;
    }

    static inline const hkVector4f backSubstitute(int CC, hkVector4fParameter v)
    {
        hkVector4f p;
        if (CC == 0)
        {
            p.setPermutation<hkVectorPermutation::ZXYW>(v);
        }
        else if (CC == 1)
        {
            p.setPermutation<hkVectorPermutation::YZXW>(v);
        }
        else
        {
            p = v;
        }
        return p;
    }

    static inline const hkVector4f backSubstitute(int CC, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter c)
    {
        hkVector4f p;
        if (CC == 0)
        {
            p.set(c, a, b, b);
        }
        else if (CC == 1)
        {
            p.set(b, c, a, a);
        }
        else
        {
            p.set(a, b, c, c);
        }
        return p;
    }

    int m_C;   /* gamma */
    int m_A;
    int m_B;

    /* projection integrals */
    hkSimdFloat32 m_P1, m_Pab, m_Paab, m_Pabb;
    hkVector4f m_P_a, m_P_b;

    /* face integrals */
    hkSimdFloat32 m_Faab, m_Fbbc, m_Fcca;
    hkVector4f m_F_a, m_F_b, m_F_c;

    /* volume integrals */
    hkSimdFloat32 m_T0;
    hkVector4f m_T1, m_T2, m_TP;
};

// HK_ON_DEBUG is empty in this build; HK_ASSERT2 compiles away in release (hkError.h)
#define HK_ON_DEBUG(x)
#define HK_ASSERT2(a, b, c)

// src: Havok 2013.2 Source/Common/Base/Math/Matrix/hkMatrix3Util.h:16-95 (the SDK's template, float instantiation)
template <typename FT>
class hkMatrix3UtilImpl
{
public:
    typedef hkMatrix3UtilImpl<FT> ThisType;
    static void _getDiagonal(const hkMatrix3f& matrixIn, hkVector4f& diagonalOut)
    {
        // src: Havok 2013.2 Source/Common/Base/Math/Matrix/hkMatrix3Util.inl:153-163
        diagonalOut = matrixIn.getColumn<0>();
        diagonalOut.setSelect<hkVector4ComparisonMask::MASK_Y>(matrixIn.getColumn<1>(), diagonalOut);
        diagonalOut.setSelect<hkVector4ComparisonMask::MASK_Z>(matrixIn.getColumn<2>(), diagonalOut);
    }
    static void _setDiagonal(hkVector4fParameter vDiagonal, hkMatrix3f& mtxOut)
    {
        hkVector4f c0; c0.setMul(hkVector4f::getConstant<HK_QUADREAL_1000>(), vDiagonal);
        hkVector4f c1; c1.setMul(hkVector4f::getConstant<HK_QUADREAL_0100>(), vDiagonal);
        hkVector4f c2; c2.setMul(hkVector4f::getConstant<HK_QUADREAL_0010>(), vDiagonal);
        mtxOut.setCols(c0, c1, c2);
    }
    static void _setDiagonalOnly(hkVector4fParameter vDiagonal, hkMatrix3f& mtxOut)
    {
        // src: Havok 2013.2 Source/Common/Base/Math/Matrix/hkMatrix3Util.inl:379-388
        hkVector4f c0; c0.setSelect<hkVector4ComparisonMask::MASK_X>(vDiagonal, mtxOut.getColumn<0>());
        hkVector4f c1; c1.setSelect<hkVector4ComparisonMask::MASK_Y>(vDiagonal, mtxOut.getColumn<1>());
        hkVector4f c2; c2.setSelect<hkVector4ComparisonMask::MASK_Z>(vDiagonal, mtxOut.getColumn<2>());
        mtxOut.setCols(c0, c1, c2);
    }
};
typedef hkMatrix3UtilImpl<hkFloat32> hkMatrix3fUtil;
typedef hkMatrix3fUtil hkMatrix3Util;

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkMassProperties hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 80 ? 1 : -1];
typedef char hkl_off0_m_volume[offsetof(hkl_t0, m_volume) == 0 ? 1 : -1];
typedef char hkl_off0_m_mass[offsetof(hkl_t0, m_mass) == 4 ? 1 : -1];
typedef char hkl_off0_m_centerOfMass[offsetof(hkl_t0, m_centerOfMass) == 16 ? 1 : -1];
typedef char hkl_off0_m_inertiaTensor[offsetof(hkl_t0, m_inertiaTensor) == 32 ? 1 : -1];

extern "C" const int InternalInertiaTensorComputer_mod3table[3];
extern "C" const hkVector4f InternalInertiaTensorComputer_scaleConst;

// @f4-second-body 0x141768230
void InternalInertiaTensorComputer::compProjectionIntegrals(const hkVector4f* v)
{
    m_P1.setZero();
    m_Pab.setZero();
    m_Paab.setZero();
    m_Pabb.setZero();

    m_P_a.setZero();
    m_P_b.setZero();

    const hkSimdFloat32 two = hkSimdFloat32::getConstant<HK_QUADREAL_2>();
    const hkSimdFloat32 three = hkSimdFloat32::getConstant<HK_QUADREAL_3>();
    const hkSimdFloat32 four = hkSimdFloat32::getConstant<HK_QUADREAL_4>();

    // We are only dealing with triangle meshes so
    // number of vertices is always 3!
    for (int i = 0; i < 3; i++)
    {
        const hkVector4f v_perm = forwardSubstitute(m_C, v[i]);
        const hkSimdFloat32 a0 = v_perm.getComponent<0>();
        const hkSimdFloat32 b0 = v_perm.getComponent<1>();

        const int next = InternalInertiaTensorComputer_mod3table[i];
        const hkVector4f v1_perm = forwardSubstitute(m_C, v[next]);
        const hkSimdFloat32 a1 = v1_perm.getComponent<0>();
        const hkSimdFloat32 b1 = v1_perm.getComponent<1>();

        const hkSimdFloat32 da = a1 - a0;
        const hkSimdFloat32 db = b1 - b0;
        const hkSimdFloat32 a0_2 = a0 * a0;
        const hkSimdFloat32 a0_3 = a0_2 * a0;
        const hkSimdFloat32 a0_4 = a0_2 * a0_2;
        const hkSimdFloat32 b0_2 = b0 * b0;
        const hkSimdFloat32 b0_3 = b0_2 * b0;
        const hkSimdFloat32 b0_4 = b0_2 * b0_2;
        const hkSimdFloat32 a1_2 = a1 * a1;
        const hkSimdFloat32 a1_3 = a1_2 * a1;
        const hkSimdFloat32 b1_2 = b1 * b1;
        const hkSimdFloat32 b1_3 = b1_2 * b1;

        const hkSimdFloat32 C1 = a1 + a0;
        const hkSimdFloat32 Cab = three*a1_2 + two*a1*a0 + a0_2;
        const hkSimdFloat32 Kab = a1_2 + two*a1*a0 + three*a0_2;
        const hkSimdFloat32 Caab = a0*Cab + four*a1_3;
        const hkSimdFloat32 Kaab = a1*Kab + four*a0_3;
        const hkSimdFloat32 Cabb = four*b1_3 + three*b1_2*b0 + two*b1*b0_2 + b0_3;
        const hkSimdFloat32 Kabb = b1_3 + two*b1_2*b0 + three*b1*b0_2 + four*b0_3;

        m_P1.add(db*C1);

        {
            const hkSimdFloat32 Ca = a1*C1 + a0_2;
            const hkSimdFloat32 Caa = a1*Ca + a0_3;
            const hkSimdFloat32 Caaa = a1*Caa + a0_4;
            hkVector4f P_a; P_a.set(Ca, Caa, Caaa, two);
            m_P_a.addMul(db, P_a);
        }
        {
            const hkSimdFloat32 Cb = b1*(b1 + b0) + b0_2;
            const hkSimdFloat32 Cbb = b1*Cb + b0_3;
            const hkSimdFloat32 Cbbb = b1*Cbb + b0_4;
            hkVector4f P_b; P_b.set(Cb, Cbb, Cbbb, two);
            m_P_b.addMul(da, P_b);
        }

        m_Pab.add(db*(b1*Cab + b0*Kab));
        m_Paab.add(db*(b1*Caab + b0*Kaab));
        m_Pabb.add(da*(a1*Cabb + a0*Kabb));
    }

    const hkSimdFloat32 invTwentyFour = hkSimdFloat32::fromFloat(1.0f / 24.0f);
    const hkSimdFloat32 invSixty = hkSimdFloat32::fromFloat(1.0f / 60.0f);

    hkVector4f scaleA = InternalInertiaTensorComputer_scaleConst;
    hkVector4f scaleB; scaleB.setNeg<4>(scaleA);

    m_P1.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

    m_P_a.mul(scaleA);
    m_P_b.mul(scaleB);

    m_Pab.mul(invTwentyFour);
    m_Paab.mul(invSixty);
    m_Pabb.mul(-invSixty);
}

// @f4-second-body 0x1417685c0
void InternalInertiaTensorComputer::compFaceIntegrals(const hkVector4f* v, hkVector4fParameter n)
{
    compProjectionIntegrals(v);

    const hkSimdFloat32 w = -n.dot<3>(v[0]);

    const hkVector4f n_perm = forwardSubstitute(m_C, n);
    hkSimdFloat32 k1; k1.setReciprocal<HK_ACC_FULL,HK_DIV_IGNORE>(n_perm.getComponent<2>());
    const hkSimdFloat32 k2 = k1 * k1;
    const hkSimdFloat32 k3 = k2 * k1;
    const hkSimdFloat32 k4 = k2 * k2;

    hkVector4f n_perm2; n_perm2.setMul(n_perm, n_perm);
    const hkSimdFloat32 nA = n_perm.getComponent<0>();
    const hkSimdFloat32 nB = n_perm.getComponent<1>();
    const hkSimdFloat32 nA_2 = n_perm2.getComponent<0>();
    const hkSimdFloat32 nB_2 = n_perm2.getComponent<1>();

    const hkSimdFloat32 two = hkSimdFloat32::getConstant<HK_QUADREAL_2>();
    const hkSimdFloat32 three = hkSimdFloat32::getConstant<HK_QUADREAL_3>();

    m_F_a.setMul(k1, m_P_a);
    m_F_b.setMul(k1, m_P_b);

    hkVector4f nAPa; nAPa.setMul(nA, m_P_a);
    hkVector4f nBPb; nBPb.setMul(nB, m_P_b);

    m_F_c.set( -k2 * (nAPa.getComponent<0>() + nBPb.getComponent<0>() + w*m_P1),
                k3 * (nA*nAPa.getComponent<1>() + two*nA*nB*m_Pab + nB*nBPb.getComponent<1>() + w*(two*(nAPa.getComponent<0>() + nBPb.getComponent<0>()) + w*m_P1)),
               -k4 * (nA_2*nAPa.getComponent<2>() + three*nA_2*nB*m_Paab
                    + three*nA*nB_2*m_Pabb + nB_2*nBPb.getComponent<2>()
                    + three*w*(nA*nAPa.getComponent<1>() + two*nA*nB*m_Pab + nB*nBPb.getComponent<1>())
                + w*w*(three*(nAPa.getComponent<0>() + nBPb.getComponent<0>()) + w*m_P1)),
                two);

    m_Faab = k1 * m_Paab;
    m_Fbbc = -k2 * (nA*m_Pabb + nBPb.getComponent<2>() + w*m_P_b.getComponent<1>());
    m_Fcca = k3 * (nA*nAPa.getComponent<2>() + two*nA*nB*m_Paab + nB_2*m_Pabb
            + w*(two*(nAPa.getComponent<1>() + nB*m_Pab) + w*m_P_a.getComponent<0>()));
}

// @f4-second-body 0x141768910
void InternalInertiaTensorComputer::compVolumeIntegrals(const hkGeometry* geom, hkVector4fParameter shift)
{
    hkVector4f verts[3];
    const int numFaces = geom->m_triangles.getSize();

    m_T0.setZero();
    m_T1.setZero();
    m_T2.setZero();
    m_TP.setZero();

    for (int i = 0; i < numFaces; i++)
    {
        const hkGeometry::Triangle& tindices = geom->m_triangles[i];
        verts[0].setAdd(geom->m_vertices[tindices.m_a], shift);
        verts[1].setAdd(geom->m_vertices[tindices.m_b], shift);
        verts[2].setAdd(geom->m_vertices[tindices.m_c], shift);
        hkVector4f normal;
        {
            hkVector4f sub1;
            hkVector4f sub2;
            sub1.setSub(verts[1], verts[0]);
            sub2.setSub(verts[2], verts[0]);
            normal.setCross(sub1, sub2);
        }

        const hkSimdFloat32 area2 = normal.lengthSquared<3>();

        if (area2.isGreaterZero())  // ignore zero area faces
        {
            // okay this is twice the area...but we don't care
            const hkSimdFloat32 invlength = area2.sqrtInverse<HK_ACC_FULL, HK_SQRT_IGNORE>();
            normal.mul(invlength);

            m_C = normal.getIndexOfMaxAbsComponent<3>();

            compFaceIntegrals(verts, normal);

            {
        const hkQuadFloat32 _tmp = _mm_unpacklo_ps(m_F_a.m_quad,m_F_b.m_quad);
        const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(m_F_a.m_quad,m_F_b.m_quad),m_F_c.m_quad,_MM_SHUFFLE(3,2,1,0));
        m_F_a.m_quad = _mm_movelh_ps(_tmp,m_F_c.m_quad);
        m_F_b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_F_a.m_quad,_tmp),m_F_c.m_quad,_MM_SHUFFLE(3,1,1,0));
        m_F_c.m_quad = _ctmp;
    }

            m_T0.add(normal.getComponent<0>() * m_F_a.getComponent(2 - m_C));
            {
                const hkVector4f p = backSubstitute(m_C, m_F_b);
                m_T1.addMul(normal, p);
            }
            {
                const hkVector4f p = backSubstitute(m_C, m_F_c);
                m_T2.addMul(normal, p);
            }
            {
                const hkVector4f p = backSubstitute(m_C, m_Faab, m_Fbbc, m_Fcca);
                m_TP.addMul(normal, p);
            }
        }
    }

    m_T1.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    m_T2.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
    m_TP.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
}


// @f4-second-body 0x141768140
void InternalInertiaTensorComputer::computeInertialTensorInternal(hkSimdFloat32Parameter mass, hkSimdFloat32Parameter density, hkVector4f& r, hkMatrix3f& J)
{
    /* compute center of mass */
    hkSimdFloat32 invT0; invT0.setReciprocal<HK_ACC_FULL,HK_DIV_IGNORE>(m_T0);
    r.setMul(m_T1, invT0);

    /* translate inertia tensor to center of mass */
    hkVector4f diag;
    {
        hkVector4f t2YZX; t2YZX.setPermutation<hkVectorPermutation::YZXW>(m_T2);
        hkVector4f t2ZXY; t2ZXY.setPermutation<hkVectorPermutation::ZXYW>(m_T2);
        diag.setAdd(t2YZX, t2ZXY);
        diag.mul(density);

        hkVector4f r2; r2.setMul(r,r);
        hkVector4f r2YXX; r2YXX.setPermutation<hkVectorPermutation::YXXY>(r2);
        hkVector4f r2ZZY; r2ZZY.setPermutation<hkVectorPermutation::ZZYY>(r2);
        r2.setAdd(r2YXX,r2ZZY);
        r2.mul(mass);
        diag.sub(r2);

        diag.zeroComponent<3>();
    }
    hkVector4f offDiag;
    {
        hkVector4f tp; tp.setMul(-density, m_TP);
        hkVector4f rYZX; rYZX.setPermutation<hkVectorPermutation::YZXW>(r);
        hkVector4f mr; mr.setMul(r, rYZX);
        mr.mul(mass);
        offDiag.setAdd(tp,mr);
    }

    {
        hkVector4f perm; perm.setPermutation<hkVectorPermutation::XXZZ>(offDiag);
        J.getColumn<0>().setSelect<hkVector4ComparisonMask::MASK_XW>(diag, perm);
    }
    {
        hkVector4f perm; perm.setPermutation<hkVectorPermutation::XXYY>(offDiag);
        J.getColumn<1>().setSelect<hkVector4ComparisonMask::MASK_YW>(diag, perm);
    }
    {
        hkVector4f perm; perm.setPermutation<hkVectorPermutation::ZYZW>(offDiag);
        J.getColumn<2>().setSelect<hkVector4ComparisonMask::MASK_ZW>(diag, perm);
    }
}


// @f4-second-body 0x141768c50
void InternalInertiaTensorComputer::compGeometryAabb(const float* vertices, int numVerts, int striding, hkVector4f& centerOut, hkVector4f& aabbExtentsOut)
{
    centerOut.setZero();
    aabbExtentsOut.setZero();

    hkVector4f minP = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f maxP; maxP.setNeg<4>(minP);
    hkVector4f v;

    for(int i = 0; i< numVerts; i++)
    {
        v.load<4,HK_IO_NOT_CACHED>(hkAddByteOffsetConst(vertices,i*striding));
        minP.setMin(v, minP);
        maxP.setMax(v, maxP);
    }

    if(numVerts != 0)
    {
        centerOut.setInterpolate( minP, maxP, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>() );
        aabbExtentsOut.setSub( maxP, minP );
    }
}


// @f4-second-body 0x141765380
hkResult hkInertiaTensorComputer::computeBoxVolumeMassProperties(hkVector4fParameter halfExtents, float mass, hkMassProperties& result)
{
    result.m_centerOfMass.setZero();
    result.m_mass = mass;

    hkVector4f diag; diag.setZero();
    hkResult res = computeBoxVolumeMassPropertiesDiagonalized(halfExtents, mass, diag, result.m_volume);
    hkMatrix3fUtil::_setDiagonal(diag, result.m_inertiaTensor);

    return res;
}

// @f4-second-body 0x141765400
hkResult hkInertiaTensorComputer::computeBoxVolumeMassPropertiesDiagonalized(hkVector4fParameter halfExtents, float mass, hkVector4f& inertiaDiagonal, float& volume)
{
    hkSimdFloat32 k; k.load<1>(&mass);
    if (k.isLessEqualZero())
    {
        return HK_FAILURE;
    }
    k.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());

    hkVector4f he2; he2.setMul(halfExtents,halfExtents);
    hkVector4f he2YXX; he2YXX.setPermutation<hkVectorPermutation::YXXY>(he2);
    hkVector4f he2ZZY; he2ZZY.setPermutation<hkVectorPermutation::ZZYY>(he2);
    inertiaDiagonal.setAdd(he2YXX, he2ZZY);
    inertiaDiagonal.mul(k);
    inertiaDiagonal.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());

    (halfExtents.horizontalMul<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>()).store<1>(&volume);

    return HK_SUCCESS;
}

// WARNING: This function assumes the geometry is properly closed.
hkResult hkInertiaTensorComputer::computeGeometryVolumeMassPropertiesChecked(const hkGeometry* geom, hkReal mass, hkMassProperties& result)
{
	// safety check for mass
	hkSimdReal m; m.load<1>(&mass);
	if (m.isLessEqualZero())
	{
		return HK_FAILURE;
	}

	hkVector4 aabbCenter;
	hkVector4 aabbExtents;
	InternalInertiaTensorComputer::compGeometryAabb((const hkReal*)geom->m_vertices.begin(), geom->m_vertices.getSize(), (int)sizeof(hkVector4), aabbCenter, aabbExtents);

	//
	// Calculate an AABB inertia as a safety check
	//
	hkMassProperties aabbInertia;
	{
		HK_ON_DEBUG(hkResult res_box = ) computeBoxVolumeMassProperties(aabbExtents, mass, aabbInertia);
		HK_ASSERT2(0x28377b, res_box == HK_SUCCESS, "failed to compute aabb inertia");
		aabbInertia.m_centerOfMass = aabbCenter;
	}

	//
	//	Calculate the volume integrals
	//
	InternalInertiaTensorComputer computer;
	{
		hkVector4 shift; shift.setNeg<4>(aabbCenter);
		computer.compVolumeIntegrals(geom, shift);
	}

	const hkSimdReal vol = computer.m_T0;

	if (vol.isLessEqualZero())
	{
		return HK_FAILURE;
	}

	hkSimdReal density; density.setDiv<HK_ACC_FULL, HK_DIV_IGNORE>(m, vol);

	result.m_volume = vol.getReal();
	result.m_mass = mass;

	hkMatrix3& J = result.m_inertiaTensor;
	{
		computer.computeInertialTensorInternal(m, density, result.m_centerOfMass, J);
		result.m_centerOfMass.add(aabbCenter);
	}

	hkVector4Comparison jLessA;
	{
		// check for degenerated inertias
		hkVector4 diagJ; hkMatrix3Util::_getDiagonal(J, diagJ);
		hkVector4 diagA; hkMatrix3Util::_getDiagonal(aabbInertia.m_inertiaTensor, diagA);

		diagA.mul(hkSimdReal::fromFloat(0.1f));
		jLessA = diagJ.less(diagA);

		diagJ.setSelect(jLessA, diagA, diagJ);
		result.m_centerOfMass.setSelect(jLessA, aabbCenter, result.m_centerOfMass);

		hkMatrix3Util::_setDiagonalOnly(diagJ, J);
	}
	{
		// clear r/c of components set to aabb inertia
		hkVector4 zero; zero.setZero();
		hkVector4 c0; c0.setMax(zero, J.getColumn<0>());
		hkVector4 c1; c1.setMax(zero, J.getColumn<1>());
		hkVector4 c2; c2.setMax(zero, J.getColumn<2>());

		const hkVector4Comparison::Mask mask = jLessA.getMask();
		if (mask & hkVector4ComparisonMask::MASK_X)
		{
			J(1, 0) = J(0, 1) = c0(1);
			J(2, 0) = J(0, 2) = c0(2);
		}
		if (mask & hkVector4ComparisonMask::MASK_Y)
		{
			J(0, 1) = J(1, 0) = c1(0);
			J(2, 1) = J(1, 2) = c1(2);
		}
		if (mask & hkVector4ComparisonMask::MASK_Z)
		{
			J(0, 2) = J(2, 0) = c2(0);
			J(1, 2) = J(2, 1) = c2(1);
		}
	}

	return HK_SUCCESS;
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_ASSERT2")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("HK_ON_DEBUG")
