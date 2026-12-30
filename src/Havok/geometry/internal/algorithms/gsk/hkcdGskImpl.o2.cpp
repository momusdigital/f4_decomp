// Functions of Havok/geometry/internal/algorithms/gsk/hkcdGskImpl in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkInertiaTensorComputer
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x1417fe320  Havok/geometry/internal/algorithms/gsk/hkcdConvexPenetrationUtil.h:468
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NDEBUG")
namespace ns_hkcdConvexPenetrationUtil_builtTetrahedron {
#define NDEBUG
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkInertiaTensorComputer
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

namespace hkcdGsk {
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    enum GetClosestPointStatus { CONTACT = 1, DEGENERATE = 7 };
}
class hkcdGskBase {
public:
    class ShapeInterface;
};
namespace hkcdWingedEdge {
    struct Edge;
    struct Vertex {
        hkVector4f m_position;
        hkcdVertex m_pointAinA;
        hkcdVertex m_pointBinX;
        hkPadSpu<Edge*> m_referee;
    };
}

class hkcdConvexPenetrationUtil {
    typedef hkcdWingedEdge::Vertex Vertex;
    hkTransformf m_aTb;
    hkVector4f m_epsTol;
    hkPadSpu<const hkcdGskBase::ShapeInterface*> m_shapeInterface;
    hkSimdFloat32 m_epsTolSqrd;
    hkPadSpu<const void*> m_shapeA;
    hkPadSpu<const void*> m_shapeB;
    hkPadSpu<int> m_backupTries;
    hkPadSpu<hkcdVertex*> m_pointsAinA;
    hkPadSpu<hkcdVertex*> m_pointsBinA;
    hkPadSpu<hkVector4f*> m_simplex;
    hkPadSpu<int> m_simplexSize;

    __forceinline void addPointToSimplex(int i, const Vertex& v) {
        m_simplex[i] = v.m_position;
        m_pointsAinA[i] = v.m_pointAinA;
        m_pointsBinA[i] = v.m_pointBinX;
    }
public:
    void getPointForSimplex(const hkVector4f& direction, Vertex* __restrict result);
    hkSimdFloat32 findBestProjection(const hkVector4f& direction, const hkVector4f& from, Vertex& result);
    hkResult builtTetrahedron(hkcdGsk::GetClosestPointOutput& output, hkcdGsk::GetClosestPointStatus& gjkStatus);
};
static_assert(sizeof(hkcdConvexPenetrationUtil) == 176, "PDB utility size");
static_assert(sizeof(hkcdWingedEdge::Vertex) == 64, "PDB vertex size");

static __forceinline void triangleCross(const hkVector4f* p, hkVector4f& normal)
{
    hkVector4f a, b;
    a.setSub(p[0], p[1]);
    b.setSub(p[1], p[2]);
    normal.setCross(a, b);
}

static __forceinline void calcBarycentricCoordinatesNonDegenerate(const hkVector4f* p, hkVector4f& lambda)
{
    hkVector4f ab, ac, n;
    ab.setSub(p[1], p[0]);
    ac.setSub(p[2], p[0]);
    n.setCross(ab, ac);
    const hkVector4f& origin = hkVector4f::getConstant<HK_QUADREAL_0>();
    hkVector4f a, b, c;
    a.setSub(p[0], origin);
    b.setSub(p[1], origin);
    c.setSub(p[2], origin);
    hkVector4f an, bn, cn;
    hkVector4fUtil::cross_3vs1(a, b, c, n, an, bn, cn);
    hkVector4f products;
    hkVector4fUtil::dot3_3vs3(b, cn, c, an, a, bn, products);
    const hkSimdFloat32 sum = products.horizontalAdd<3>();
    hkSimdFloat32 inv;
    inv.setReciprocal<HK_ACC_MID, HK_DIV_SET_ZERO>(sum);
    lambda.setMul(inv, products);
}

hkResult hkcdConvexPenetrationUtil::builtTetrahedron(hkcdGsk::GetClosestPointOutput& output,
                                                      hkcdGsk::GetClosestPointStatus& gjkStatus)
{
    int highestCaseExecutedIndex = -1;
    hkVector4f triangleNormal;
    switch (m_simplexSize.val()) {
    default:
        gjkStatus = hkcdGsk::DEGENERATE;
        return HK_FAILURE;
    case 0:
    point:
        {
            hkVector4f direction;
            hkSimdFloat32 distance = m_aTb.getTranslation().lengthSquared<3>();
            direction.setNeg<4>(m_aTb.getTranslation());
            if (distance.isLessEqual(m_epsTolSqrd))
                direction = hkVector4f::getConstant<HK_QUADREAL_0100>();
            Vertex p;
            getPointForSimplex(direction, &p);
            addPointToSimplex(0, p);
            m_simplexSize = 1;
            if (m_simplex[0].lengthSquared<3>().isLessEqual(m_epsTolSqrd)) {
                const hkSimdFloat32 length = m_simplex[0].length<3>();
                output.m_pointAinA = p.m_pointAinA;
                direction.normalize<3>();
                output.m_distance = length;
                output.m_normalInA = direction;
                gjkStatus = hkcdGsk::CONTACT;
                goto noTetrahedron;
            }
            highestCaseExecutedIndex = 0;
        }
    case 1:
    segment:
        {
            const hkVector4f& direction = m_simplex[0];
            if (direction.lengthSquared<3>().isLessEqual(m_epsTolSqrd)) {
                if (highestCaseExecutedIndex >= 0) goto failed;
                m_simplexSize = 0;
                goto point;
            }
            highestCaseExecutedIndex = 1;
            Vertex a, b;
            getPointForSimplex(direction, &a);
            hkVector4f delta;
            delta.setSub(a.m_position, m_simplex[0]);
            hkSimdFloat32 la = delta.lengthSquared<3>();
            hkVector4f neg;
            neg.setNeg<4>(direction);
            getPointForSimplex(neg, &b);
            delta.setSub(b.m_position, m_simplex[0]);
            if (la.isGreaterEqual(delta.lengthSquared<3>()))
                addPointToSimplex(1, a);
            else
                addPointToSimplex(1, b);
            m_simplexSize = 2;
        }
    case 2:
    triangle:
        {
            hkVector4f edge;
            edge.setSub(m_simplex[0], m_simplex[1]);
            if (edge.lengthSquared<3>().isLessEqual(m_epsTolSqrd)) {
                if (highestCaseExecutedIndex >= 1) goto failed;
                m_simplexSize = 1;
                goto segment;
            }
            highestCaseExecutedIndex = 2;
            edge.setSub(m_simplex[0], m_simplex[1]);
            hkVector4f a, b;
            hkVector4fUtil::calculatePerpendicularVector(edge, a);
            b.setCross(edge, a);
            a.normalize<3>();
            b.normalize<3>();
            Vertex va, vb;
            hkSimdFloat32 da = findBestProjection(a, m_simplex[0], va);
            hkSimdFloat32 db = findBestProjection(b, m_simplex[0], vb);
            if (db.isLess(da))
                addPointToSimplex(2, va);
            else
                addPointToSimplex(2, vb);
            m_simplexSize = 3;
        }
    case 3:
    tetrahedron:
        {
            triangleCross(m_simplex, triangleNormal);
            if (triangleNormal.lengthSquared<3>().isEqualZero()) {
                if (highestCaseExecutedIndex < 2) {
                    m_simplexSize = 2;
                    goto triangle;
                }
                hkVector4f edge, normal;
                edge.setSub(m_simplex[0], m_simplex[1]);
                hkVector4fUtil::calculatePerpendicularVector(edge, normal);
                normal.normalize<3>();
                output.m_normalInA = normal;
                output.m_distance.setZero();
                hkVector4f a;
                a.setAbs(m_simplex[0]);
                hkSimdFloat32 la = a.horizontalAdd<3>();
                hkSimdFloat32 f = la / (la + la + hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
                output.m_pointAinA.setInterpolate(m_pointsAinA[0], m_pointsAinA[1], f);
                gjkStatus = hkcdGsk::CONTACT;
                return HK_FAILURE;
            }
            highestCaseExecutedIndex = 3;
            triangleNormal.normalize<3>();
            Vertex p;
            hkSimdFloat32 distance = findBestProjection(triangleNormal, m_simplex[0], p);
            if (distance.isLess(m_epsTol.getComponent<0>())) {
                output.m_normalInA = triangleNormal;
                output.m_distance.setZero();
                hkVector4f lambda;
                calcBarycentricCoordinatesNonDegenerate(m_simplex, lambda);
                hkVector4f sA;
                sA.setMul(lambda.getComponent<0>(), m_pointsAinA[0]);
                sA.addMul(lambda.getComponent<1>(), m_pointsAinA[1]);
                sA.addMul(lambda.getComponent<2>(), m_pointsAinA[2]);
                output.m_pointAinA = sA;
                gjkStatus = hkcdGsk::CONTACT;
                return HK_FAILURE;
            }
            addPointToSimplex(3, p);
            m_simplexSize = 4;
        }
    case 4:
        {
            triangleCross(m_simplex, triangleNormal);
            hkVector4f t0;
            t0.setSub(m_simplex[3], m_simplex[0]);
            const hkSimdFloat32 area = triangleNormal.lengthSquared<3>();
            hkSimdFloat32 distanceToTriangle = t0.dot<3>(triangleNormal);
            if (distanceToTriangle * distanceToTriangle <= area * m_epsTolSqrd) {
                if (highestCaseExecutedIndex < 3) {
                    m_simplexSize = 3;
                    goto tetrahedron;
                }
                goto failed;
            }
            gjkStatus = hkcdGsk::CONTACT;
            return HK_SUCCESS;
        }
    }
noTetrahedron:
    return HK_FAILURE;
failed:
    gjkStatus = hkcdGsk::DEGENERATE;
    goto noTetrahedron;
}
}   // namespace ns_hkcdConvexPenetrationUtil_builtTetrahedron
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NDEBUG")
