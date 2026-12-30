// src: PC_PDB_2019 0x1417feed0
#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#include "hkPlanarPrelude.h"

static const float HK_WINGED_EDGE_VISIBILITY_TOLERANCE_WIDTH = 1e-7f;

class hkcdVertex : public hkVector4f
{
public:
    __forceinline const hkcdVertex& operator=(const hkcdVertex& v) { assign(v); return *this; }
    __forceinline void assign(const hkVector4f& v) { m_quad = v.m_quad; }
    __forceinline int getId() const { return (hkUint16)getInt16W(); }
};

namespace hkcdGsk
{
    enum GetClosestPointStatus
    {
        STATUS_OK_NOT_PENTRATING = 0,
        STATUS_OK_PENETRATING = 1,
        STATUS_PD_HEURISTIC_SAMPLING = 2,
        STATUS_PD_OUT_OF_MEMORY = 3,
        STATUS_OK_FLAG = 4,
        STATUS_PD_DISTANCE_TOO_BIG = 5,
        STATUS_PENETRATING = 6,
        STATUS_PD_UNSOLVABLE = 7,
    };

    struct GetClosestPointOutput
    {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
}

class hkcdGskBase
{
public:
    class ShapeInterface
    {
    public:
        virtual ~ShapeInterface();
        virtual void getSupportingVertices(const void* __restrict shapeA, const hkVector4f& directionA,
            const void* shapeB, const hkTransformf& bToA,
            hkcdVertex* __restrict supportA, hkcdVertex* __restrict supportB, hkVector4f* supportBInA) const = 0;
    };
};

class hkcdWingedEdge
{
public:
    enum WingedEdgeStatus
    {
        HKCD_WINGED_EDGE_OK = 0,
        HKCD_WINGED_EDGE_OUT_OF_MEMORY = 1,
        HKCD_WINGED_EDGE_FAIL = 2,
    };

    struct Triangle;
    struct Edge;

    struct Vertex
    {
        hkVector4f m_position;
        hkcdVertex m_pointAinA;
        hkcdVertex m_pointBinX;
        hkPadSpu<Edge*> m_referee;
    };

    struct Edge
    {
        __declspec(align(16)) Vertex* m_vertex;
        Edge* m_next;
        Edge* m_neighbour;
        Triangle* m_triangle;
    };

    struct Triangle
    {
        enum TriangleState
        {
            HKCD_NOT_VISITED = 0,
            HKCD_VISIBLE = 1,
            HKCD_INVISIBLE = 2,
            HKCD_FIND_NEAREST_TRIANGLE_VISITED = 3,
            HKCD_UNKNOWN = 4,
        };

        hkVector4f m_normal;
        Edge m_edge[3];
        float m_distanceToOrigin;
        TriangleState m_state;

        void calculateTriangleData();

        __forceinline hkResult calculateTriangleDataWithCheck(
            const hkVector4f& v1, const hkVector4f& v2, const hkVector4f& v3)
        {
            hkVector4f e1, e2, n;
            e1.setSub(v1, v2);
            e2.setSub(v2, v3);
            n.setCross(e1, e2);
            if (n.lengthSquared<3>().isLessEqualZero()) {
                return HK_FAILURE;
            }
            n.normalize<3>();
            v1.dot<3>(n).store<1>(&m_distanceToOrigin);
            m_normal = n;
            return HK_SUCCESS;
        }

        __forceinline float calculateDistanceToTriangle(const hkVector4f& pointOfView) const
        {
            hkVector4f separation;
            separation.setSub(pointOfView, m_edge[0].m_vertex->m_position);
            return separation.dot<3>(m_normal).getReal();
        }

        __forceinline TriangleState calcStateAndUpdateTolerance(
            const hkVector4f& pointOfView, hkPadSpu<float>& toleranceBorder, hkPadSpu<float>& previousMinDist) const
        {
            float offset = calculateDistanceToTriangle(pointOfView);
            TriangleState state = HKCD_VISIBLE;
            if (offset > toleranceBorder.val()) {
                if (offset < previousMinDist.val()) {
                    previousMinDist = offset;
                }
            } else {
                float lower = offset + HK_WINGED_EDGE_VISIBILITY_TOLERANCE_WIDTH;
                if (lower > toleranceBorder.val()) {
                    toleranceBorder = lower;
                }
                state = HKCD_INVISIBLE;
            }
            if (toleranceBorder.val() >= previousMinDist.val()) {
                state = HKCD_UNKNOWN;
            }
            return state;
        }
    };

    hkPadSpu<float> m_toleranceBorder;
    hkPadSpu<float> m_previousMinimumDistance;
    hkPadSpu<int> m_numVertices;
    hkPadSpu<int> m_numFreeTriangle;
    hkPadSpu<int> m_numTriangles;
    Vertex m_vertex[55];
    Triangle* m_freeTriangle[100];
    Triangle m_triangles[100];

protected:
    void addTetrahedron();
    WingedEdgeStatus findVisibleTriangles(Triangle*, const hkVector4f&, hkPadSpu<int>&, hkPadSpu<Edge*>&);

    __forceinline void resetTriangleAndVertexStates()
    {
        for (int i = 0; i < m_numTriangles.val(); ++i) {
            m_triangles[i].m_state = Triangle::HKCD_NOT_VISITED;
        }
        for (int i = 0; i < m_numVertices.val(); i++) {
            m_vertex[i].m_referee = 0;
        }
    }

    __forceinline WingedEdgeStatus initializePolytopeExpansion(
        Triangle** newTriangles, int numTriangles, Edge* edgeChain, Vertex*& v)
    {
        Edge* edge = edgeChain;
        for (int j = 0; j < numTriangles; ++j) {
            if (!edge) {
                return HKCD_WINGED_EDGE_FAIL;
            }
            Triangle* face = newTriangles[j];
            Triangle* next = (j + 1 < numTriangles) ? newTriangles[j + 1] : newTriangles[0];
            face->m_edge[0].m_triangle = face;
            face->m_edge[1].m_triangle = face;
            face->m_edge[2].m_triangle = face;
            face->m_edge[0].m_next = &face->m_edge[1];
            face->m_edge[1].m_next = &face->m_edge[2];
            face->m_edge[2].m_next = &face->m_edge[0];
            Vertex* a = edge->m_next->m_vertex;
            Vertex* b = edge->m_vertex;
            face->m_edge[0].m_vertex = a;
            face->m_edge[1].m_vertex = b;
            face->m_edge[2].m_vertex = v;
            edge->m_neighbour = &face->m_edge[0];
            face->m_edge[0].m_neighbour = edge;
            next->m_edge[1].m_neighbour = &face->m_edge[2];
            face->m_edge[2].m_neighbour = &next->m_edge[1];
            if (face->calculateTriangleDataWithCheck(a->m_position, b->m_position, v->m_position) != HK_SUCCESS) {
                return HKCD_WINGED_EDGE_FAIL;
            }
            Vertex* end = edge->m_next->m_vertex;
            edge = end->m_referee.val();
            end->m_referee = 0;
        }
        resetTriangleAndVertexStates();
        if (edgeChain != edge) {
            return HKCD_WINGED_EDGE_FAIL;
        }
        return HKCD_WINGED_EDGE_OK;
    }

    __forceinline void allocateTriangles(int numRequired, Triangle** newTrianglesBuffer)
    {
        int freeIndex = m_numFreeTriangle.val() - 1;
        struct S1_used { int v; } used_s; used_s.v = 0;
        for (; numRequired && freeIndex >= 0; --freeIndex) {
            newTrianglesBuffer[used_s.v++] = m_freeTriangle[freeIndex];
            m_numFreeTriangle = m_numFreeTriangle - 1;
            --numRequired;
        }
        for (int k = 0; k < numRequired; ++k) {
            int idx = m_numTriangles;
            newTrianglesBuffer[used_s.v++] = &m_triangles[idx];
            m_numTriangles = idx + 1;
        }
    }

    __forceinline WingedEdgeStatus patchInBoundaryToPointOfViewExpansion(
        int chainLength, hkPadSpu<Edge*>& edgeChain, Vertex* pointOfView)
    {
        Triangle* newTriangles[100];
        allocateTriangles(chainLength, newTriangles);
        return initializePolytopeExpansion(newTriangles, chainLength, edgeChain.val(), pointOfView);
    }

    __forceinline void init(const hkcdVertex* pointsAinA, const hkcdVertex* pointsBinA, const hkVector4f* simplex)
    {
        m_numVertices = 4;
        for (int i = 0; i < 4; ++i) {
            Vertex& v = m_vertex[i];
            v.m_pointAinA = pointsAinA[i];
            v.m_pointBinX = pointsBinA[i];
            v.m_position = simplex[i];
            v.m_referee = 0;
        }
    }

    __forceinline int numFreeTriangles() const { return 100 + m_numFreeTriangle.val() - m_numTriangles.val(); }

    __forceinline Vertex* allocateVertex()
    {
        Vertex* v = &m_vertex[m_numVertices.val()];
        m_numVertices = m_numVertices.val() + 1;
        v->m_referee = 0;
        return v;
    }

    __forceinline void initialiseVibisilityTolerance()
    {
        m_toleranceBorder = HK_WINGED_EDGE_VISIBILITY_TOLERANCE_WIDTH;
        m_previousMinimumDistance = 3.40282e+38f;
    }

    __forceinline WingedEdgeStatus findVisibilityBoundaryEdges(
        Triangle* initialTriangle, const hkVector4f& pointOfView,
        hkPadSpu<int>& chainLength, hkPadSpu<Edge*>& edgeChain)
    {
        edgeChain = 0;
        chainLength = 0;
        initialiseVibisilityTolerance();
        Triangle::TriangleState state = initialTriangle->calcStateAndUpdateTolerance(
            pointOfView, m_toleranceBorder, m_previousMinimumDistance);
        (&initialTriangle->m_state)[0] = state;
        if (state != Triangle::HKCD_VISIBLE) {
            return HKCD_WINGED_EDGE_FAIL;
        }
        return findVisibleTriangles(initialTriangle, pointOfView, chainLength, edgeChain);
    }

    __forceinline Triangle* findTriangleOnNearestPlane()
    {
        Triangle* scan = &m_triangles[0];
        Triangle* nearest = scan;
        float minimum = nearest->m_distanceToOrigin;
        for (int i = m_numTriangles.val() - 2; i >= 0; --i) {
            ++scan;
            float cur = scan->m_distanceToOrigin;
            if (cur < minimum) {
                minimum = cur;
                nearest = scan;
            }
        }
        return nearest;
    }

    __forceinline hkBool hasFreeVertex() const
    {
        return m_numVertices.val() < 55;
    }

public:
    friend class hkcdConvexPenetrationUtil;
};
static_assert(sizeof(hkcdWingedEdge) == 17152 && sizeof(hkcdWingedEdge::Triangle) == 128, "hkcdWingedEdge size");

namespace hkcdTriangleUtil
{
    __forceinline void calcNonUnitNormal(const hkVector4f& a, const hkVector4f& b,
        const hkVector4f& c, hkVector4f& normal)
    {
        hkVector4f ab, ac;
        ab.setSub(b, a);
        ac.setSub(c, a);
        normal.setCross(ab, ac);
    }

    __forceinline void calcBarycentricCoordinatesNonDegenerate(const hkVector4f& pos,
        const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& result)
    {
        hkVector4f normal;
        calcNonUnitNormal(a, b, c, normal);
        hkVector4f pa, pb, pc;
        pa.setSub(a, pos);
        pb.setSub(b, pos);
        pc.setSub(c, pos);
        hkVector4f x, y, z, d;
        hkVector4UtilImpl<hkFloat32>::cross_3vs1(pc, pa, pb, normal, x, y, z);
        hkVector4UtilImpl<hkFloat32>::dot3_3vs3(x, pb, y, pc, z, pa, d);
        hkSimdFloat32 sum = d.horizontalAdd<3>();
        hkSimdFloat32 inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(sum);
        result.setMul(inv, d);
    }
}

class hkcdConvexPenetrationUtil
{
public:
    hkTransformf m_aTb;
    hkVector4f m_epsTol;
    hkPadSpu<const hkcdGskBase::ShapeInterface*> m_shapeInterface;
    hkSimdFloat32 m_epsTolSqrd;
    hkPadSpu<const void*> m_shapeA;
    hkPadSpu<const void*> m_shapeB;
    hkPadSpu<unsigned int> m_backupTries;
    hkPadSpu<hkcdVertex*> m_pointsAinA;
    hkPadSpu<hkcdVertex*> m_pointsBinA;
    hkPadSpu<hkVector4f*> m_simplex;
    hkPadSpu<int> m_simplexSize;

    typedef hkcdWingedEdge::Vertex WVertex;
    typedef hkcdWingedEdge::Triangle Face;
    typedef hkcdWingedEdge::Edge Edge;

    void getPointForSimplex(const hkVector4f&, WVertex* __restrict);
    __forceinline void _getPointForSimplex(const hkVector4f& direction, WVertex* result)
    {
        hkcdVertex localB;
        hkVector4f transformed;
        m_shapeInterface->getSupportingVertices(m_shapeA, direction, m_shapeB, m_aTb,
            &result->m_pointAinA, &localB, &transformed);
        result->m_position.setSub(result->m_pointAinA, transformed);
        result->m_pointBinX.setXYZ_W(transformed, localB);
    }
    hkSimdFloat32 findBestProjection(const hkVector4f&, const hkVector4f&, WVertex&);

    template <int INDEX>
    __forceinline void addPointToSimplex(const WVertex& v)
    {
        m_simplex.val()[INDEX] = v.m_position;
        m_pointsAinA.val()[INDEX] = v.m_pointAinA;
        m_pointsBinA.val()[INDEX] = v.m_pointBinX;
        m_simplexSize = INDEX + 1;
    }

    __forceinline hkBool case0To1(hkcdGsk::GetClosestPointOutput& output)
    {
        hkVector4f direction;
        hkSimdFloat32 tLenSq = m_aTb.getTranslation().lengthSquared<3>();
        direction.setNeg<4>(m_aTb.getTranslation());
        if (tLenSq <= m_epsTolSqrd) {
            direction.setConstant<HK_QUADREAL_0100>();
        }
        WVertex point;
        getPointForSimplex(direction, &point);
        addPointToSimplex<0>(point);
        if (m_simplex.val()[0].lengthSquared<3>().isLessEqual(m_epsTolSqrd)) {
            hkSimdFloat32 separation = m_simplex.val()[0].length<3>();
            output.m_pointAinA = point.m_pointAinA;
            direction.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
            output.m_distance = separation;
            output.m_normalInA = direction;
            return false;
        }
        return true;
    }

    __forceinline void case1To2()
    {
        const hkVector4f& v = m_simplex.val()[0];
        WVertex positive;
        getPointForSimplex(v, &positive);
        hkVector4f d0;
        d0.setSub(positive.m_position, m_simplex.val()[0]);
        hkSimdFloat32 len0 = d0.lengthSquared<3>();

        hkVector4f reverse;
        reverse.setNeg<4>(v);
        WVertex negative;
        getPointForSimplex(reverse, &negative);
        hkVector4f d1;
        d1.setSub(negative.m_position, m_simplex.val()[0]);

        if (len0.isGreaterEqual(d1.lengthSquared<3>())) {
            addPointToSimplex<1>(positive);
        } else {
            addPointToSimplex<1>(negative);
        }
    }

    __forceinline void case2To3()
    {
        hkVector4f axis;
        axis.setSub(m_simplex.val()[0], m_simplex.val()[1]);
        hkVector4f u, v;
        hkVector4UtilImpl<hkFloat32>::calculatePerpendicularVector(axis, u);
        v.setCross(axis, u);
        u.normalize<3>();
        v.normalize<3>();
        WVertex first, second;
        hkSimdFloat32 du = findBestProjection(u, m_simplex.val()[0], first);
        hkSimdFloat32 dv = findBestProjection(v, m_simplex.val()[0], second);
        if (dv.isLess(du)) {
            addPointToSimplex<2>(first);
        } else {
            addPointToSimplex<2>(second);
        }
    }

    __forceinline hkResult case3To4(const hkVector4f& normal)
    {
        WVertex fourth;
        hkSimdFloat32 distance = findBestProjection(normal, m_simplex.val()[0], fourth);
        if (distance < m_epsTol.getComponent<0>()) {
            return HK_FAILURE;
        }
        addPointToSimplex<3>(fourth);
        return HK_SUCCESS;
    }

    static __forceinline float rand01(int seed)
    {
        return (float)(int)((12345u - (int)seed * 0x3e39b193u) & 0x7fffffffu) * (1.0f / 2147483648.0f);
    }

    static __forceinline void randomVector(int seed, float minVal, float maxVal, hkVector4f& vecOut)
    {
        float val = (rand01(seed) + minVal) * (maxVal - minVal);
        vecOut(3) = 0.0f;
        vecOut(0) = val;
        vecOut(1) = val;
        vecOut(2) = val;
    int __ks0 = 0; (void)__ks0;
    int __ks1 = 0; (void)__ks1;
    int __ks2 = 0; (void)__ks2;
    int __ks3 = 0; (void)__ks3;
    int __ks4 = 0; (void)__ks4;
    int __ks5 = 0; (void)__ks5;
    int __ks6 = 0; (void)__ks6;
    int __ks7 = 0; (void)__ks7;
    int __ks8 = 0; (void)__ks8;
    int __ks9 = 0; (void)__ks9;
    int __ks10 = 0; (void)__ks10;
    int __ks11 = 0; (void)__ks11;
    int __ks12 = 0; (void)__ks12;
    int __ks13 = 0; (void)__ks13;
    int __ks14 = 0; (void)__ks14;
    int __ks15 = 0; (void)__ks15;
    int __ks16 = 0; (void)__ks16;
    int __ks17 = 0; (void)__ks17;
    int __ks18 = 0; (void)__ks18;
    int __ks19 = 0; (void)__ks19;
    int __ks20 = 0; (void)__ks20;
    int __ks21 = 0; (void)__ks21;
    int __ks22 = 0; (void)__ks22;
    int __ks23 = 0; (void)__ks23;
    int __ks24 = 0; (void)__ks24;
    int __ks25 = 0; (void)__ks25;
    int __ks26 = 0; (void)__ks26;
    int __ks27 = 0; (void)__ks27;
    int __ks28 = 0; (void)__ks28;
    int __ks29 = 0; (void)__ks29;
    int __ks30 = 0; (void)__ks30;
    int __ks31 = 0; (void)__ks31;
    int __ks32 = 0; (void)__ks32;
    int __ks33 = 0; (void)__ks33;
    int __ks34 = 0; (void)__ks34;
    int __ks35 = 0; (void)__ks35;
    int __ks36 = 0; (void)__ks36;
    int __ks37 = 0; (void)__ks37;
    int __ks38 = 0; (void)__ks38;
    int __ks39 = 0; (void)__ks39;
    int __ks40 = 0; (void)__ks40;
    int __ks41 = 0; (void)__ks41;
    int __ks42 = 0; (void)__ks42;
    int __ks43 = 0; (void)__ks43;
    int __ks44 = 0; (void)__ks44;
    int __ks45 = 0; (void)__ks45;
    int __ks46 = 0; (void)__ks46;
    int __ks47 = 0; (void)__ks47;
    int __ks48 = 0; (void)__ks48;
    int __ks49 = 0; (void)__ks49;
    int __ks50 = 0; (void)__ks50;
    int __ks51 = 0; (void)__ks51;
    int __ks52 = 0; (void)__ks52;
    int __ks53 = 0; (void)__ks53;
    int __ks54 = 0; (void)__ks54;
    int __ks55 = 0; (void)__ks55;
    int __ks56 = 0; (void)__ks56;
    int __ks57 = 0; (void)__ks57;
    }

    __forceinline hkResult tryToExpandPolytope(hkcdWingedEdge& we, Face* nearest, WVertex* newVertex,
        hkcdGsk::GetClosestPointStatus& failureReason)
    {
        hkVector4f d0, d1, d2, distances;
        d0.setSub(newVertex->m_position, nearest->m_edge[0].m_vertex->m_position);
        d1.setSub(newVertex->m_position, nearest->m_edge[1].m_vertex->m_position);
        d2.setSub(newVertex->m_position, nearest->m_edge[2].m_vertex->m_position);
        hkVector4UtilImpl<hkFloat32>::transpose(d0, d1, d2);
        distances.setMul(d0, nearest->m_normal.getComponent<0>());
        distances.addMul(d1, nearest->m_normal.getComponent<1>());
        distances.addMul(d2, nearest->m_normal.getComponent<2>());
        if (distances.less(m_epsTol).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            failureReason = hkcdGsk::STATUS_OK_PENETRATING;
            return HK_FAILURE;
        }

        Face origNearestTriangle = *nearest;
        hkPadSpu<Edge*> edgeChain;
        hkPadSpu<int> chainLength;
        const int available = we.numFreeTriangles();
        if (we.findVisibilityBoundaryEdges(nearest, newVertex->m_position, chainLength, edgeChain) != hkcdWingedEdge::HKCD_WINGED_EDGE_OK) {
            failureReason = hkcdGsk::STATUS_PD_UNSOLVABLE;
            return HK_FAILURE;
        }
        const int count = chainLength.val();
        if (we.numFreeTriangles() < count) {
            while (we.m_numFreeTriangle.val() > available) {
                we.m_freeTriangle[we.m_numFreeTriangle.val() - 1]->calculateTriangleData();
                we.m_numFreeTriangle = (&we.m_numFreeTriangle)[0] - 1;
            }
            *nearest = origNearestTriangle;
            failureReason = hkcdGsk::STATUS_PD_OUT_OF_MEMORY;
            return HK_FAILURE;
        }
        if (we.patchInBoundaryToPointOfViewExpansion(count, edgeChain, newVertex) != hkcdWingedEdge::HKCD_WINGED_EDGE_OK) {
            failureReason = hkcdGsk::STATUS_PD_UNSOLVABLE;
            return HK_FAILURE;
        }
        return HK_SUCCESS;
    }

    __forceinline void convertResultToFeature(hkcdWingedEdge& polytope, Face* nearestTriangle,
        hkcdGsk::GetClosestPointOutput* output)
    {
        __m128 wq;
        hkVector4f& w = *reinterpret_cast<hkVector4f*>(&wq);
        bool searched = false;
        for (;;) {
            hkcdTriangleUtil::calcBarycentricCoordinatesNonDegenerate(
                hkVector4f::getConstant<HK_QUADREAL_0>(),
                nearestTriangle->m_edge[0].m_vertex->m_position,
                nearestTriangle->m_edge[1].m_vertex->m_position,
                nearestTriangle->m_edge[2].m_vertex->m_position, w);
            if (searched || !w.lessZero().anyIsSet<hkVector4ComparisonMask::MASK_XYZ>()) {
                break;
            }
            searched = true;
            hkSimdFloat32 best = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
            Face* scan = polytope.m_triangles;
            for (int i = polytope.m_numTriangles.val(); --i >= 0; ++scan) {
                hkSimdFloat32 dist;
                dist.setFromFloat(scan->m_distanceToOrigin);
                const hkVector4f& a = scan->m_edge[0].m_vertex->m_position;
                const hkVector4f& b = scan->m_edge[1].m_vertex->m_position;
                const hkVector4f& c = scan->m_edge[2].m_vertex->m_position;
                hkVector4f ab, bc, ca, n, x, y, z;
                ab.setSub(b, a);
                bc.setSub(c, b);
                ca.setSub(a, c);
                n.setCross(ab, bc);
                hkVector4UtilImpl<hkFloat32>::cross_3vs1(ab, bc, ca, n, x, y, z);
                x.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
                y.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
                z.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
                hkSimdFloat32 d0 = x.dot<3>(a);
                hkSimdFloat32 d1 = y.dot<3>(b);
                hkSimdFloat32 d2 = z.dot<3>(c);
                hkSimdFloat32 s, tz, score;
                s.setMin(d0, d1);
                tz.setMin(d2, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
                score.setMin(s, tz);
                score = score - dist;
                if (score > best) {
                    nearestTriangle = scan;
                    best = score;
                }
            }
        }
        const WVertex* v0 = nearestTriangle->m_edge[0].m_vertex;
        const WVertex* v1 = nearestTriangle->m_edge[1].m_vertex;
        const WVertex* v2 = nearestTriangle->m_edge[2].m_vertex;
        hkVector4f point;
        point.setMul(w.getComponent<0>(), v0->m_pointAinA);
        point.addMul(w.getComponent<1>(), v1->m_pointAinA);
        point.addMul(w.getComponent<2>(), v2->m_pointAinA);
        output->m_pointAinA = point;
        m_pointsAinA.val()[0] = v0->m_pointAinA;
        m_pointsBinA.val()[0] = v0->m_pointBinX;
        m_pointsAinA.val()[1] = v1->m_pointAinA;
        m_pointsBinA.val()[1] = v1->m_pointBinX;
        m_pointsAinA.val()[2] = v2->m_pointAinA;
        m_pointsBinA.val()[2] = v2->m_pointBinX;
        m_simplexSize = 3;
        output->m_normalInA.setNeg<4>(nearestTriangle->m_normal);
        hkSimdFloat32 dist;
        dist.load<1>(&nearestTriangle->m_distanceToOrigin);
        output->m_distance = -dist;
    }

    hkcdGsk::GetClosestPointStatus calculatePenetrationDepth(hkcdGsk::GetClosestPointOutput& output);
};
static_assert(sizeof(hkcdConvexPenetrationUtil) == 176 && sizeof(hkcdGsk::GetClosestPointOutput) == 48, "Penetration records");

// src: PC_PDB_2019 0x1417feed0
hkcdGsk::GetClosestPointStatus hkcdConvexPenetrationUtil::calculatePenetrationDepth(hkcdGsk::GetClosestPointOutput& output)
{
    for (;;) {
        hkVector4f triangleNormal;
        int previous = -1;

        for (;;) {
            switch (m_simplexSize.val()) {
            case 0:
            grow0:
                if (!case0To1(output)) {
                    return hkcdGsk::STATUS_OK_PENETRATING;
                }
                previous = 0;
            case 1:
            grow1:
                if (m_simplex.val()[0].lengthSquared<3>().isLessEqual(m_epsTolSqrd)) {
                    if (previous >= 0) break;
                    m_simplexSize = 0;
                    goto grow0;
                }
                previous = 1;
                case1To2();
            case 2:
            grow2: {
                hkVector4f axis;
                axis.setSub(m_simplex.val()[0], m_simplex.val()[1]);
                if (axis.lengthSquared<3>().isLessEqual(m_epsTolSqrd)) {
                    if (previous >= 1) break;
                    m_simplexSize = 1;
                    goto grow1;
                }
                previous = 2;
                case2To3();
            }
            case 3:
            grow3: {
                hkVector4f a, b;
                a.setSub(m_simplex.val()[0], m_simplex.val()[1]);
                b.setSub(m_simplex.val()[1], m_simplex.val()[2]);
                triangleNormal.setCross(a, b);
                if (triangleNormal.lengthSquared<3>().isEqualZero()) {
                    if (previous < 2) {
                        m_simplexSize = 2;
                        goto grow2;
                    }
                    hkVector4f axis, normal;
                    axis.setSub(m_simplex.val()[0], m_simplex.val()[1]);
                    hkVector4UtilImpl<hkFloat32>::calculatePerpendicularVector(axis, normal);
                    normal.normalize<3>();
                    output.m_normalInA = normal;
                    output.m_distance.setZero();
                    hkVector4f abs;
                    abs.setAbs(m_simplex.val()[0]);
                    hkSimdFloat32 length = abs.horizontalAdd<3>();
                    hkSimdFloat32 alpha = length / (length + length + hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
                    output.m_pointAinA.setInterpolate(m_pointsAinA.val()[0], m_pointsAinA.val()[1], alpha);
                    return hkcdGsk::STATUS_OK_PENETRATING;
                }
                previous = 3;
                triangleNormal.normalize<3>();
                if (case3To4(triangleNormal) != HK_SUCCESS) {
                    output.m_normalInA = triangleNormal;
                    output.m_distance.setZero();
                    hkVector4f w;
                    hkcdTriangleUtil::calcBarycentricCoordinatesNonDegenerate(
                        hkVector4f::getConstant<HK_QUADREAL_0>(),
                        m_simplex.val()[0], m_simplex.val()[1], m_simplex.val()[2], w);
                    hkVector4f point;
                    point.setMul(w.getComponent<0>(), m_pointsAinA.val()[0]);
                    point.addMul(w.getComponent<1>(), m_pointsAinA.val()[1]);
                    point.addMul(w.getComponent<2>(), m_pointsAinA.val()[2]);
                    output.m_pointAinA = point;
                    return hkcdGsk::STATUS_OK_PENETRATING;
                }
            }
            case 4: {
                hkVector4f a, b, c;
                a.setSub(m_simplex.val()[0], m_simplex.val()[1]);
                b.setSub(m_simplex.val()[1], m_simplex.val()[2]);
                triangleNormal.setCross(a, b);
                hkSimdFloat32 nLenSq = triangleNormal.lengthSquared<3>();
                c.setSub(m_simplex.val()[3], m_simplex.val()[0]);
                hkSimdFloat32 h = c.dot<3>(triangleNormal);
                if (h * h > nLenSq * m_epsTolSqrd) goto expand;
                else if (previous < 3) {
                    m_simplexSize = 3;
                    goto grow3;
                }
                break;
            }
            }
            break;
        }

        goto retry;
    expand: {
        hkcdWingedEdge we;
        we.init(m_pointsAinA.val(), m_pointsBinA.val(), m_simplex.val());
        we.addTetrahedron();
        we.m_numFreeTriangle = 0;
        Face* nearest;
        hkcdGsk::GetClosestPointStatus gjkStatus;
        do {
            nearest = we.findTriangleOnNearestPlane();
            WVertex& point = *we.allocateVertex();
            _getPointForSimplex(nearest->m_normal, &point);

            if (tryToExpandPolytope(we, nearest, &point, gjkStatus) != HK_SUCCESS) {
                goto done_expand;
            }
        } while (we.hasFreeVertex());
        gjkStatus = hkcdGsk::STATUS_PD_OUT_OF_MEMORY;
    done_expand:
        if ((gjkStatus & gjkStatus) != hkcdGsk::STATUS_PD_UNSOLVABLE) {
            convertResultToFeature(we, nearest, &output);
            return gjkStatus;
        }
    }
    retry:
        m_backupTries = m_backupTries + 1;
        const int attempt = m_backupTries;
        if (attempt == 1) {
            m_simplexSize = 1;
            continue;
        }
        if (attempt >= 20) {
            return hkcdGsk::STATUS_PD_UNSOLVABLE;
        }
        m_simplexSize = 0;
        hkVector4f random;
        randomVector(attempt, -1e-4f, 1e-4f, random);
        random.add(m_aTb.getTranslation());
        int __kp0 = 0; (void)__kp0;
        int __kp1 = 0; (void)__kp1;
        int __kp2 = 0; (void)__kp2;
        int __kp3 = 0; (void)__kp3;
        int __kp4 = 0; (void)__kp4;
        int __kp5 = 0; (void)__kp5;
        int __kp6 = 0; (void)__kp6;
        int __kp7 = 0; (void)__kp7;
        int __kp8 = 0; (void)__kp8;
        int __kp9 = 0; (void)__kp9;
        int __kp10 = 0; (void)__kp10;
        int __kp11 = 0; (void)__kp11;
        int __kp12 = 0; (void)__kp12;
        int __kp13 = 0; (void)__kp13;
        int __kp14 = 0; (void)__kp14;
        int __kp15 = 0; (void)__kp15;
        int __kp16 = 0; (void)__kp16;
        int __kp17 = 0; (void)__kp17;
        int __kp18 = 0; (void)__kp18;
        int __kp19 = 0; (void)__kp19;
        int __kp20 = 0; (void)__kp20;
        int __kp21 = 0; (void)__kp21;
        int __kp22 = 0; (void)__kp22;
        int __kp23 = 0; (void)__kp23;
        int __kp24 = 0; (void)__kp24;
        int __kp25 = 0; (void)__kp25;
        int __kp26 = 0; (void)__kp26;
        int __kp27 = 0; (void)__kp27;
        int __kp28 = 0; (void)__kp28;
        int __kp29 = 0; (void)__kp29;
        int __kp30 = 0; (void)__kp30;
        int __kp31 = 0; (void)__kp31;
        int __kp32 = 0; (void)__kp32;
        int __kp33 = 0; (void)__kp33;
        int __kp34 = 0; (void)__kp34;
        int __kp35 = 0; (void)__kp35;
        int __kp36 = 0; (void)__kp36;
        int __kp37 = 0; (void)__kp37;
        int __kp38 = 0; (void)__kp38;
        int __kp39 = 0; (void)__kp39;
        int __kp40 = 0; (void)__kp40;
        int __kp41 = 0; (void)__kp41;
        int __kp42 = 0; (void)__kp42;
        int __kp43 = 0; (void)__kp43;
        int __kp44 = 0; (void)__kp44;
        int __kp45 = 0; (void)__kp45;
        int __kp46 = 0; (void)__kp46;
        int __kp47 = 0; (void)__kp47;
        int __kp48 = 0; (void)__kp48;
        int __kp49 = 0; (void)__kp49;
        int __kp50 = 0; (void)__kp50;
        int __kp51 = 0; (void)__kp51;
        int __kp52 = 0; (void)__kp52;
        int __kp53 = 0; (void)__kp53;
        int __kp54 = 0; (void)__kp54;
        int __kp55 = 0; (void)__kp55;
        int __kp56 = 0; (void)__kp56;
        int __kp57 = 0; (void)__kp57;
        int __kp58 = 0; (void)__kp58;
        int __kp59 = 0; (void)__kp59;
        int __kp60 = 0; (void)__kp60;
        int __kp61 = 0; (void)__kp61;
        int __kp62 = 0; (void)__kp62;
        int __kp63 = 0; (void)__kp63;
        int __kp64 = 0; (void)__kp64;
        int __kp65 = 0; (void)__kp65;
        int __kp66 = 0; (void)__kp66;
        int __kp67 = 0; (void)__kp67;
        int __kp68 = 0; (void)__kp68;
        int __kp69 = 0; (void)__kp69;
        int __kp70 = 0; (void)__kp70;
        int __kp71 = 0; (void)__kp71;
        int __kp72 = 0; (void)__kp72;
        int __kp73 = 0; (void)__kp73;
        int __kp74 = 0; (void)__kp74;
        int __kp75 = 0; (void)__kp75;
        int __kp76 = 0; (void)__kp76;
        int __kp77 = 0; (void)__kp77;
        int __kp78 = 0; (void)__kp78;
        int __kp79 = 0; (void)__kp79;
        int __kp80 = 0; (void)__kp80;
        int __kp81 = 0; (void)__kp81;
        int __kp82 = 0; (void)__kp82;
        int __kp83 = 0; (void)__kp83;
        int __kp84 = 0; (void)__kp84;
        int __kp85 = 0; (void)__kp85;
        int __kp86 = 0; (void)__kp86;
        int __kp87 = 0; (void)__kp87;
        int __kp88 = 0; (void)__kp88;
        int __kp89 = 0; (void)__kp89;
        int __kp90 = 0; (void)__kp90;
        int __kp91 = 0; (void)__kp91;
        int __kp92 = 0; (void)__kp92;
        int __kp93 = 0; (void)__kp93;
        int __kp94 = 0; (void)__kp94;
        int __kp95 = 0; (void)__kp95;
        int __kp96 = 0; (void)__kp96;
        int __kp97 = 0; (void)__kp97;
        int __kp98 = 0; (void)__kp98;
        int __kp99 = 0; (void)__kp99;
        int __kp100 = 0; (void)__kp100;
        int __kp101 = 0; (void)__kp101;
        int __kp102 = 0; (void)__kp102;
        int __kp103 = 0; (void)__kp103;
        int __kp104 = 0; (void)__kp104;
        int __kp105 = 0; (void)__kp105;
        int __kp106 = 0; (void)__kp106;
        int __kp107 = 0; (void)__kp107;
        int __kp108 = 0; (void)__kp108;
        int __kp109 = 0; (void)__kp109;
        int __kp110 = 0; (void)__kp110;
        int __kp111 = 0; (void)__kp111;
        int __kp112 = 0; (void)__kp112;
        int __kp113 = 0; (void)__kp113;
        int __kp114 = 0; (void)__kp114;
        int __kp115 = 0; (void)__kp115;
        int __kp116 = 0; (void)__kp116;
        int __kp117 = 0; (void)__kp117;
        int __kp118 = 0; (void)__kp118;
        int __kp119 = 0; (void)__kp119;
        int __kp120 = 0; (void)__kp120;
        int __kp121 = 0; (void)__kp121;
        int __kp122 = 0; (void)__kp122;
        int __kp123 = 0; (void)__kp123;
        int __kp124 = 0; (void)__kp124;
        int __kp125 = 0; (void)__kp125;
        int __kp126 = 0; (void)__kp126;
        int __kp127 = 0; (void)__kp127;
        int __kp128 = 0; (void)__kp128;
        int __kp129 = 0; (void)__kp129;
        int __kp130 = 0; (void)__kp130;
        int __kp131 = 0; (void)__kp131;
        int __kp132 = 0; (void)__kp132;
        int __kp133 = 0; (void)__kp133;
        int __kp134 = 0; (void)__kp134;
        int __kp135 = 0; (void)__kp135;
        int __kp136 = 0; (void)__kp136;
        int __kp137 = 0; (void)__kp137;
        int __kp138 = 0; (void)__kp138;
        int __kp139 = 0; (void)__kp139;
        int __kp140 = 0; (void)__kp140;
        int __kp141 = 0; (void)__kp141;
        int __kp142 = 0; (void)__kp142;
        int __kp143 = 0; (void)__kp143;
        int __kp144 = 0; (void)__kp144;
        int __kp145 = 0; (void)__kp145;
        int __kp146 = 0; (void)__kp146;
        int __kp147 = 0; (void)__kp147;
        int __kp148 = 0; (void)__kp148;
        int __kp149 = 0; (void)__kp149;
        int __kp150 = 0; (void)__kp150;
        int __kp151 = 0; (void)__kp151;
        int __kp152 = 0; (void)__kp152;
        int __kp153 = 0; (void)__kp153;
        int __kp154 = 0; (void)__kp154;
        int __kp155 = 0; (void)__kp155;
        int __kp156 = 0; (void)__kp156;
        int __kp157 = 0; (void)__kp157;
        int __kp158 = 0; (void)__kp158;
        int __kp159 = 0; (void)__kp159;
        int __kp160 = 0; (void)__kp160;
        int __kp161 = 0; (void)__kp161;
        int __kp162 = 0; (void)__kp162;
        int __kp163 = 0; (void)__kp163;
        int __kp164 = 0; (void)__kp164;
        int __kp165 = 0; (void)__kp165;
        int __kp166 = 0; (void)__kp166;
        int __kp167 = 0; (void)__kp167;
        int __kp168 = 0; (void)__kp168;
        int __kp169 = 0; (void)__kp169;
        int __kp170 = 0; (void)__kp170;
        int __kp171 = 0; (void)__kp171;
        int __kp172 = 0; (void)__kp172;
        int __kp173 = 0; (void)__kp173;
        int __kp174 = 0; (void)__kp174;
        int __kp175 = 0; (void)__kp175;
        int __kp176 = 0; (void)__kp176;
        int __kp177 = 0; (void)__kp177;
        int __kp178 = 0; (void)__kp178;
        int __kp179 = 0; (void)__kp179;
        int __kp180 = 0; (void)__kp180;
        int __kp181 = 0; (void)__kp181;
        int __kp182 = 0; (void)__kp182;
        int __kp183 = 0; (void)__kp183;
        int __kp184 = 0; (void)__kp184;
        int __kp185 = 0; (void)__kp185;
        int __kp186 = 0; (void)__kp186;
        int __kp187 = 0; (void)__kp187;
        int __kp188 = 0; (void)__kp188;
        int __kp189 = 0; (void)__kp189;
        int __kp190 = 0; (void)__kp190;
        int __kp191 = 0; (void)__kp191;
        int __kp192 = 0; (void)__kp192;
        int __kp193 = 0; (void)__kp193;
        int __kp194 = 0; (void)__kp194;
        int __kp195 = 0; (void)__kp195;
        int __kp196 = 0; (void)__kp196;
        int __kp197 = 0; (void)__kp197;
        int __kp198 = 0; (void)__kp198;
        int __kp199 = 0; (void)__kp199;
        int __kp200 = 0; (void)__kp200;
        int __kp201 = 0; (void)__kp201;
        int __kp202 = 0; (void)__kp202;
        int __kp203 = 0; (void)__kp203;
        int __kp204 = 0; (void)__kp204;
        int __kp205 = 0; (void)__kp205;
        int __kp206 = 0; (void)__kp206;
        int __kp207 = 0; (void)__kp207;
        int __kp208 = 0; (void)__kp208;
        int __kp209 = 0; (void)__kp209;
        int __kp210 = 0; (void)__kp210;
        int __kp211 = 0; (void)__kp211;
        int __kp212 = 0; (void)__kp212;
        int __kp213 = 0; (void)__kp213;
        int __kp214 = 0; (void)__kp214;
        int __kp215 = 0; (void)__kp215;
        int __kp216 = 0; (void)__kp216;
        int __kp217 = 0; (void)__kp217;
        m_aTb.setTranslation(random);
    }
}
