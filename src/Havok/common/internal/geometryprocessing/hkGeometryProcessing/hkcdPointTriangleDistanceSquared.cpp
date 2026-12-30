#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x14180f120
hkSimdFloat32 hkcdPointTriangleDistanceSquared(const hkVector4f &point, const hkVector4f &vA,
                                               const hkVector4f &vB, const hkVector4f &vC,
                                               hkVector4f *__restrict normalOut, hkVector4f *__restrict baryOut) {
    hkVector4f p;
    p.setXYZ_W(point, hkVector4f::getConstant<HK_QUADREAL_1>());
    hkVector4f ab, ac, plane;
    ab.setSub(vB, vA);
    ac.setSub(vC, vA);
    hkVector4f normal;
    normal.setCross(ab, ac);
    normal.normalize<3>();
    plane = normal;
    plane.setPlaneConstant(vA);
    const hkSimdFloat32 distance = plane.dot<4>(p);
    hkVector4f projected;
    projected.setSubMul(p, plane, distance);
    hkVector4f planeDirection;
    planeDirection.setFlipSign(plane, distance);
    const hkVector4f epsilon = hkVector4f::getConstant<HK_QUADREAL_EPS>();
    hkVector4f pa, pb, pc, an, bn, cn, areas;
    pa.setSub(vA, projected);
    pb.setSub(vB, projected);
    pc.setSub(vC, projected);
    hkVector4fUtil::cross_3vs1(pa, pb, pc, plane, an, bn, cn);
    hkVector4fUtil::dot3_3vs3(cn, pb, an, pc, bn, pa, areas);
    if (baryOut) {
        hkSimdFloat32 scale;
        scale.setReciprocal(areas.horizontalAdd<3>());
        baryOut->setMul(areas, scale);
    }
    if (areas.greater(epsilon).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        *normalOut = planeDirection;
        return distance * distance;
    }

    hkVector4f bc, ca, ap, bp, cp;
    bc.setSub(vC, vB);
    ca.setSub(vA, vC);
    ap.setSub(p, vA);
    bp.setSub(p, vB);
    cp.setSub(p, vC);
    hkVector4f projections, lengths, fractions;
    hkVector4fUtil::dot3_3vs3(ap, ab, bp, bc, cp, ca, projections);
    hkVector4fUtil::dot3_3vs3(ab, ab, bc, bc, ca, ca, lengths);
    lengths.setMax(lengths, epsilon);
    fractions.setDiv(projections, lengths);
    fractions.setClampedZeroOne(fractions);
    hkVector4f normals[3];
    normals[0].setSubMul(ap, ab, fractions.getComponent<0>());
    normals[1].setSubMul(bp, bc, fractions.getComponent<1>());
    normals[2].setSubMul(cp, ca, fractions.getComponent<2>());
    hkVector4f squared;
    hkVector4fUtil::dot3_3vs3(normals[0], normals[0], normals[1], normals[1], normals[2], normals[2], squared);
    const hkSimdFloat32 minimum = squared.horizontalMin<3>();
    hkVector4f minVector;
    minVector.setAll(minimum);
    const hkVector4fComparison closest = squared.equal(minVector);
    const int edge =
        closest.anyIsSet<hkVector4ComparisonMask::MASK_XYZ>() ? closest.getIndexOfFirstComponentSet() : -1;
    const hkVector4f separation = normals[edge];
    if (baryOut) {
        hkVector4f complement, zero;
        complement.setSub(hkVector4f::getConstant<HK_QUADREAL_1>(), fractions);
        zero.setZero();
        hkMatrix3f coordinates;
        coordinates.setRows(complement, fractions, zero);
        coordinates.getColumn<1>().setPermutation<hkVectorPermutation::ZXYZ>(coordinates.getColumn<1>());
        coordinates.getColumn<2>().setPermutation<hkVectorPermutation::YZXZ>(coordinates.getColumn<2>());
        const hkVector4f bary[3] = {coordinates.getColumn<0>(), coordinates.getColumn<1>(),
                                    coordinates.getColumn<2>()};
        *baryOut = bary[edge];
    }
    *normalOut = separation;
    return minimum;
}
