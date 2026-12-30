// Functions of Havok/common/geometryutilities/inertia/hkInertiaTensorComputer in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkInertiaTensorComputer
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141768910  Havok/common/geometryutilities/inertia/hkInertiaTensorComputer.cpp:1304
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkInertiaTensorComputer
#define HKMASKALIGN_SPECIAL_MEMBERS

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int uiUnknown00;  // meaning unknown
        int uiUnknown04;  // meaning unknown
        int uiUnknown08;  // meaning unknown
        int uiUnknown0C;  // meaning unknown
    };

    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices; // 10
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;  // 20
};

struct InternalInertiaTensorComputer
{
    void compFaceIntegrals(const hkVector4f* verts, const hkVector4f& normal);
    void compVolumeIntegrals(const hkGeometry* geom, const hkVector4f& shift);

    int m_C;                                                  // 000
    hkSimdFloat32 m_P1;                                       // 010
    hkSimdFloat32 m_Pab;                                      // 020
    hkSimdFloat32 m_Paab;                                     // 030
    hkSimdFloat32 m_Pabb;                                     // 040
    hkVector4f m_P_a;                                         // 050
    hkVector4f m_P_b;                                         // 060
    hkSimdFloat32 m_Faab;                                     // 070
    hkSimdFloat32 m_Fbbc;                                     // 080
    hkSimdFloat32 m_Fcca;                                     // 090
    hkVector4f m_F_a;                                         // 0A0
    hkVector4f m_F_b;                                         // 0B0
    hkVector4f m_F_c;                                         // 0C0
    hkSimdFloat32 m_T0;                                       // 0D0
    hkVector4f m_T1;                                          // 0E0
    hkVector4f m_T2;                                          // 0F0
    hkVector4f m_TP;                                          // 100
};

// src: PC_PDB_2019 0x141768910
void InternalInertiaTensorComputer::compVolumeIntegrals(const hkGeometry* geom, const hkVector4f& shift)
{
    const int numTriangles = geom->m_triangles.getSize();

    m_T0.setZero();
    m_T1.setZero();
    m_T2.setZero();
    m_TP.setZero();

    for (int i = 0; i < numTriangles; i++)
    {
        const hkGeometry::Triangle& triangle = geom->m_triangles[i];

        hkVector4f verts[3];
        hkVector4f edge1;
        hkVector4f edge2;
        {
            const hkVector4f* const __restrict sourceVertices = geom->m_vertices.begin();
            hkVector4f v0(_mm_add_ps(sourceVertices[triangle.uiUnknown00].m_quad, shift.m_quad));
            hkVector4f v1(_mm_add_ps(sourceVertices[triangle.uiUnknown04].m_quad, shift.m_quad));
            hkVector4f v2(_mm_add_ps(sourceVertices[triangle.uiUnknown08].m_quad, shift.m_quad));
            verts[0].m_quad = v0.m_quad;
            verts[1].m_quad = v1.m_quad;
            verts[2].m_quad = v2.m_quad;
            edge1.setSub(verts[1], v0);
            edge2.setSub(verts[2], v0);
        }

        hkVector4f unitNormal;
        unitNormal.setCross(edge1, edge2);

        const hkSimdFloat32 lengthSquared = unitNormal.lengthSquared<3>();
        if (!lengthSquared.isGreaterZero())
        {
            continue;
        }
        unitNormal.mul(lengthSquared.sqrtInverse<HK_ACC_FULL, HK_SQRT_IGNORE>());

        m_C = unitNormal.getIndexOfMaxAbsComponent<3>();
        hkVector4f normal = unitNormal;
        compFaceIntegrals(verts, normal);
        {
            const hkQuadFloat32 firstTwoColumns = _mm_unpacklo_ps(m_F_a.m_quad, m_F_b.m_quad);
            const hkQuadFloat32 thirdRow = _mm_shuffle_ps(_mm_unpackhi_ps(m_F_a.m_quad, m_F_b.m_quad), m_F_c.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
            m_F_a.m_quad = _mm_movelh_ps(firstTwoColumns, m_F_c.m_quad);
            m_F_b.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m_F_a.m_quad, firstTwoColumns), m_F_c.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
            m_F_c.m_quad = thirdRow;
        }

        m_T0.addMul(m_F_a.getComponent(2 - m_C), unitNormal.getComponent<0>());

        hkVector4f permuted;
        if (m_C == 0)
        {
            permuted.setPermutation<hkVectorPermutation::ZXYW>(m_F_b);
        }
        else if (m_C == 1)
        {
            permuted.setPermutation<hkVectorPermutation::YZXW>(m_F_b);
        }
        else
        {
            permuted = m_F_b;
        }
        m_T1.addMul(permuted, unitNormal);

        hkVector4f permutedC;
        if (m_C == 0)
        {
            permutedC.setPermutation<hkVectorPermutation::ZXYW>(m_F_c);
        }
        else if (m_C == 1)
        {
            permutedC.setPermutation<hkVectorPermutation::YZXW>(m_F_c);
        }
        else
        {
            permutedC = m_F_c;
        }
        m_T2.addMul(permutedC, unitNormal);

        if (m_C == 0)
        {
            permuted.set(m_Fcca, m_Faab, m_Fbbc, m_Fbbc);
        }
        else if (m_C == 1)
        {
            permuted.set(m_Fbbc, m_Fcca, m_Faab, m_Faab);
        }
        else
        {
            permuted.set(m_Faab, m_Fbbc, m_Fcca, m_Fcca);
        }
        m_TP.addMul(permuted, unitNormal);
    }

    m_T1.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    m_T2.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
    m_TP.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
