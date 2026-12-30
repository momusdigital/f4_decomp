// Functions of Havok/behavior/behavior/generator/parametricmotion/hkbParametricMotionTriangulator in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <new>
#include "types/hkbParametricMotionTriangulator.h"

// @f4 0x141a68510  Havok/behavior/behavior/generator/parametricmotion/hkbParametricMotionTriangulator.cpp:62
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkbParametricMotionTriangulator_findTriangleIndex {
// The game's Havok was built with HK_DISABLE_MATH_CONSTRUCTORS; the kept copy of calcBlendWeights (0x141a68a90)
// compiles byte-exact only with it.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometry : hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkbParametricMotionTriangulator
{
    static void calcBlendWeights(const hkVector4f**, const hkSimdFloat32*, const hkVector4f&, hkVector4f&);
    static float projectVertexToLine(const hkVector4f&, const hkVector4f&, const hkVector4f&);

public:
    static int findTriangleIndex(const hkVector4f&, const hkSimdFloat32*, const hkGeometry&, hkVector4f&);
};

// src: PC_PDB_2019 0x141a68a90 (same-unit callee, matched on the site; its exact body is carried so the caller sees it)
// @f4-second-body 0x141a68a90
void hkbParametricMotionTriangulator::calcBlendWeights(const hkVector4f** velocity, const hkSimdFloat32* duration, const hkVector4f& vP, hkVector4f& outWeights)
{
    hkMatrix3f T;
    for (int i = 0; i < 3; ++i) {
        T.getColumn(i).setMul(duration[i], *velocity[i]);
    }
    hkVector4f distance = T.getColumn(2);
    // Q14: statement order of the column set-up follows the kept copy's schedule (0x141a68a90)
    hkVector4f c1; c1.setMul(duration[1], vP);
    hkVector4f d2v; d2v.setMul(duration[2], vP);
    hkVector4f d0; d0.setSub(T.getColumn(0), distance);
    hkVector4f c0; c0.setMul(duration[0], vP);
    hkVector4f d1; d1.setSub(T.getColumn(1), distance);
    c1.sub(d2v);
    c1.sub(d1);
    c0.sub(d2v);
    c0.sub(d0);
    T.setColumn<1>(c1);
    T.setColumn<0>(c0);
    T.setColumn<2>(hkVector4f::getConstant<HK_QUADREAL_0010>());
    T.invert(0.001f);
    distance.subMul(duration[2], vP);
    outWeights._setMul3(T, distance);
    hkFloat32 w[3];
    outWeights.store<3>(w);
    w[2] = 1.0f - w[0] - w[1];
    outWeights.load<3>(w);
}

// src: PC_PDB_2019 0x141a68510
int hkbParametricMotionTriangulator::findTriangleIndex(const hkVector4f& params, const hkSimdFloat32* duration,
    const hkGeometry& geometry, hkVector4f& coordinatesOut)
{
    hkVector4f vP;
    vP.set(params(0), params(1), 0.0f, 0.0f);
    hkVector4f tolerance;
    tolerance.setAll(-0.001f);

    for (int i = 0; i < geometry.m_triangles.getSize(); ++i) {
        const hkVector4f* v[3];
        const hkGeometry::Triangle& tri = geometry.m_triangles[i];
        const hkVector4f& va = geometry.m_vertices[tri.m_a];
        const hkVector4f& vb = geometry.m_vertices[tri.m_b];
        const hkVector4f& vc = geometry.m_vertices[tri.m_c];
        v[0] = &va;
        v[1] = &vb;
        v[2] = &vc;

        hkVector4f ab, ac, normal, ap, bp, cp, an, bn, cn, areas;
        ab.setSub(vb, va);
        ac.setSub(vc, va);
        normal.setCross(ab, ac);
        ap.setSub(va, vP);
        bp.setSub(vb, vP);
        cp.setSub(vc, vP);
        hkVector4fUtil::cross_3vs1(ap, bp, cp, normal, an, bn, cn);
        hkVector4fUtil::dot3_3vs3(cn, bp, an, cp, bn, ap, areas);
        hkSimdFloat32 inv;
        inv.setReciprocal(areas.horizontalAdd<3>());
        coordinatesOut.setMul(areas, inv);
        if (!tolerance.lessEqual(coordinatesOut).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            continue;
        }

        const int noMotion = 0xffffff;
        const int a = geometry.m_vertices[tri.m_a].getInt24W();
        const int b = geometry.m_vertices[tri.m_b].getInt24W();
        const int c = geometry.m_vertices[tri.m_c].getInt24W();
        hkSimdFloat32 clipDurations[3];
        clipDurations[0] = a < noMotion ? duration[a] : hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        clipDurations[1] = b < noMotion ? duration[b] : hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        clipDurations[2] = c < noMotion ? duration[c] : hkSimdFloat32::getConstant<HK_QUADREAL_0>();
        calcBlendWeights(v, clipDurations, vP, coordinatesOut);

        int vertexMask[3];
        vertexMask[0] = -1;
        vertexMask[1] = -1;
        int vertexCount = 0;
        for (int corner = 0; corner < 3; ++corner) {
            if (v[corner]->getInt24W() < noMotion) {
                vertexMask[vertexCount++] = corner;
            }
        }

        if (vertexCount == 2) {
            coordinatesOut.setZero();
            const float t = hkMath::clamp(
                projectVertexToLine(*v[vertexMask[0]], *v[vertexMask[1]], vP), 0.0f, 1.0f);
            coordinatesOut(vertexMask[0]) = 1.0f - t;
            coordinatesOut(vertexMask[1]) = t;
        } else if (vertexCount == 1) {
            coordinatesOut.setZero();
            coordinatesOut(vertexMask[0]) = 1.0f;
        }
        coordinatesOut.setInt24W(i);
        return i;
    }
    return -1;
}
}   // namespace ns_hkbParametricMotionTriangulator_findTriangleIndex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a68a90  Havok/behavior/behavior/generator/parametricmotion/hkbParametricMotionTriangulator.cpp:21
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PC_PDB_2019 0x141a68a90
#define HK_DISABLE_MATH_CONSTRUCTORS


void hkbParametricMotionTriangulator::calcBlendWeights(
    const hkVector4f** velocity,
    const hkSimdFloat32* duration,
    const hkVector4f& vP,
    hkVector4f& outWeights)
{
    hkMatrix3f T;
    for (int i = 0; i < 3; ++i) {
        T.getColumn(i).setMul(duration[i], *velocity[i]);
    }
    hkVector4f distance = T.getColumn(2);

    hkVector4f firstColumn; firstColumn.setMul(vP, duration[0]);
    hkVector4f scaledP; scaledP.setMul(duration[2], vP);
    firstColumn.sub(scaledP);
    hkVector4f columnDiff; columnDiff.setSub(T.getColumn(0), distance);
    firstColumn.sub(columnDiff);
    hkVector4f secondColumn; secondColumn.setMul(vP, duration[1]);
    secondColumn.sub(scaledP);
    columnDiff.setSub(T.getColumn(1), distance);
    secondColumn.sub(columnDiff);
    T.setCols(firstColumn, secondColumn, hkVector4f::getConstant<HK_QUADREAL_0010>());

    T.invert(0.001f);
    distance.subMul(duration[2], vP);
    outWeights._setMul3(T, distance);
    hkFloat32 w[3];
    outWeights.store<3>(w);
    w[2] = 1.0f - w[0] - w[1];
    outWeights.load<3>(w);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a68bf0  Havok/behavior/behavior/generator/parametricmotion/hkbParametricMotionTriangulator.cpp:231
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkbParametricMotionTriangulator_projectVertexToLine {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatTwo hkMath_hkSse_floatTwo
extern const __declspec(align(16)) int hkMath_hkSse_floatThree[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatHalf[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatTwo[4];

typedef struct
{
private:
    // src: PC_PDB_2019 0x141a68bf0
    static float projectVertexToLine(
        hkVector4f const& lineStart,
        hkVector4f const& lineEnd,
        hkVector4f const& point);
} hkbParametricMotionTriangulator;

float hkbParametricMotionTriangulator::projectVertexToLine(
    hkVector4f const& lineStart,
    hkVector4f const& lineEnd,
    hkVector4f const& point)
{
    hkVector4f d; d.setSub(lineEnd, lineStart);
    hkSimdFloat32 lineLength = d.length<3>();
    hkVector4f unitDir; unitDir.setMul(d, d.lengthInverse<3>());
    hkVector4f pvec; pvec.setSub(point, lineStart);
    hkSimdFloat32 proj = unitDir.dot<3>(pvec);
    return proj * lineLength.reciprocal();
}
}   // namespace ns_hkbParametricMotionTriangulator_projectVertexToLine
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
