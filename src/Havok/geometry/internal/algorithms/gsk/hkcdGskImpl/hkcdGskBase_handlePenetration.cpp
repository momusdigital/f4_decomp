// src: PC_PDB_2019 0x1417fb910
#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#include "hkPlanarPrelude.h"

static const float HK_WINGED_EDGE_VISIBILITY_TOLERANCE_WIDTH = 1e-7f;

class hkcdVertex : public hkVector4f
{
public:
    __forceinline hkcdVertex() {}
    __forceinline hkcdVertex(const hkcdVertex& v) { assign(v); }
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
            const void* __restrict shapeB, const hkTransformf& bToA,
            hkcdVertex* __restrict supportA, hkcdVertex* __restrict supportB, hkVector4f* supportBInA) const = 0;
    };

protected:
    hkcdGsk::GetClosestPointStatus handlePenetration(const ShapeInterface* shapeInterface,
        const void* shapeA, const void* shapeB, const hkTransformf& aTb, hkPadSpu<int>& dimA,
        hkPadSpu<int>& dimB, hkcdGsk::GetClosestPointOutput& output, hkVector4f* __restrict supportOut);

private:
    hkVector4f m_checkTriangleDots;
    hkPadSpu<int> m_lastDimB;
    hkcdVertex m_verticesA[4];
    hkcdVertex m_verticesBinA[4];
    hkVector4f m_support;
    hkVector4f m_closestPointOnEdgeA;
};
static_assert(sizeof(hkcdGskBase) == 192, "hkcdGskBase size");

class hkcdWingedEdge
{
public:
    __forceinline hkcdWingedEdge() {}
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
        __forceinline Vertex() {}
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
        __forceinline Vertex& v(int i) const { return *m_edge[i].m_vertex; }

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
            separation.setSub(pointOfView, v(0).m_position);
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
        for (int i = 0; i < m_numVertices.val(); ++i) {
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
        int used = 0;
        for (; numRequired && freeIndex >= 0; --freeIndex) {
            newTrianglesBuffer[used++] = m_freeTriangle[freeIndex];
            m_numFreeTriangle -= 1;
            --numRequired;
        }
        for (int k = 0; k < numRequired; ++k) {
            newTrianglesBuffer[used++] = &m_triangles[m_numTriangles.ref()++];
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
        m_vertex[0].m_pointAinA = pointsAinA[0];
        m_vertex[0].m_pointBinX = pointsBinA[0];
        m_vertex[0].m_position = simplex[0];
        m_vertex[0].m_referee = 0;
        m_vertex[1].m_pointAinA = pointsAinA[1];
        m_vertex[1].m_pointBinX = pointsBinA[1];
        m_vertex[1].m_position = simplex[1];
        m_vertex[1].m_referee = 0;
        m_vertex[2].m_pointAinA = pointsAinA[2];
        m_vertex[2].m_pointBinX = pointsBinA[2];
        m_vertex[2].m_position = simplex[2];
        m_vertex[2].m_referee = 0;
        m_vertex[3].m_pointAinA = pointsAinA[3];
        m_vertex[3].m_pointBinX = pointsBinA[3];
        m_vertex[3].m_position = simplex[3];
        m_vertex[3].m_referee = 0;
        addTetrahedron();
        m_numFreeTriangle = 0;
    }

    __forceinline int numFreeTriangles() const { return 100 + m_numFreeTriangle.val() - m_numTriangles.val(); }

    __forceinline Vertex* allocateVertex()
    {
        Vertex* v = &m_vertex[m_numVertices.val()];
        m_numVertices += 1;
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
        initialTriangle->m_state = state;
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
        result.setMul(d, inv);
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
    hkPadSpu<int> m_backupTries;
    hkPadSpu<hkcdVertex*> m_pointsAinA;
    hkPadSpu<hkcdVertex*> m_pointsBinA;
    hkPadSpu<hkVector4f*> m_simplex;
    hkPadSpu<int> m_simplexSize;

    typedef hkcdWingedEdge::Vertex WVertex;
    typedef hkcdWingedEdge::Triangle Face;
    typedef hkcdWingedEdge::Edge Edge;

    __forceinline hkcdConvexPenetrationUtil() {}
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

    __forceinline void init(const hkcdGskBase::ShapeInterface* si, const void* shapeA,
        const void* shapeB, const hkTransformf& aTb, float epsTolerance,
        hkcdVertex* pointsAinA, hkcdVertex* pointsBinA, hkVector4f* simplex, int simplexSize)
    {
        m_aTb = aTb;
        m_epsTol.setAll(epsTolerance);
        m_epsTolSqrd.setFromFloat(epsTolerance * epsTolerance);
        m_shapeInterface = si;
        m_shapeA = shapeA;
        m_shapeB = shapeB;
        m_pointsAinA = pointsAinA;
        m_pointsBinA = pointsBinA;
        m_backupTries = 0;
        m_simplex = simplex;
        m_simplexSize = simplexSize;
    }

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
            direction.normalize<3>();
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
        return (float)(int)((12345u - (unsigned)seed * 0x3e39b193u) & 0x7fffffffu) * (1.0f / 2147483648.0f);
    }

    static __forceinline void randomVector(int seed, float minVal, float maxVal, hkVector4f& vecOut)
    {
        float val = (rand01(seed) + minVal) * (maxVal - minVal);
        vecOut(3) = 0.0f;
        vecOut(0) = val;
        vecOut(1) = val;
        vecOut(2) = val;
    }

    __forceinline hkResult tryToExpandPolytope(hkcdWingedEdge& we, Face* nearest, WVertex* newVertex,
        hkcdGsk::GetClosestPointStatus& failureReason)
    {
        hkMatrix3f m;
        m.getColumn<0>().setSub(newVertex->m_position, nearest->v(0).m_position);
        m.getColumn<1>().setSub(newVertex->m_position, nearest->v(1).m_position);
        m.getColumn<2>().setSub(newVertex->m_position, nearest->v(2).m_position);
        hkVector4f distances;
        distances._setRotatedInverseDir(m, nearest->m_normal);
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
                we.m_numFreeTriangle = we.m_numFreeTriangle - 1;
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
        hkVector4f w;
        bool searched = false;
        for (;;) {
            hkcdTriangleUtil::calcBarycentricCoordinatesNonDegenerate(
                hkVector4f::getConstant<HK_QUADREAL_0>(),
                nearestTriangle->v(0).m_position,
                nearestTriangle->v(1).m_position,
                nearestTriangle->v(2).m_position, w);
            if (searched || !w.lessZero().anyIsSet<hkVector4ComparisonMask::MASK_XYZ>()) {
                break;
            }
            searched = true;
            hkSimdFloat32 best = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
            Face* scan = polytope.m_triangles;
            for (int i = polytope.m_numTriangles.val(); --i >= 0; ++scan) {
                hkSimdFloat32 dist = hkSimdFloat32::fromFloat(scan->m_distanceToOrigin);
                const hkVector4f& a = scan->v(0).m_position;
                const hkVector4f& b = scan->v(1).m_position;
                const hkVector4f& c = scan->v(2).m_position;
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
        output->m_normalInA.setNeg<4>(nearestTriangle->m_normal);
        hkSimdFloat32 dist;
        dist.load<1>(&nearestTriangle->m_distanceToOrigin);
        output->m_distance = -dist;
    }

    __forceinline hkcdGsk::GetClosestPointStatus calculatePenetrationDepth(hkcdGsk::GetClosestPointOutput& output);
};
static_assert(sizeof(hkcdConvexPenetrationUtil) == 176 && sizeof(hkcdGsk::GetClosestPointOutput) == 48, "Penetration records");

__forceinline hkcdGsk::GetClosestPointStatus hkcdConvexPenetrationUtil::calculatePenetrationDepth(hkcdGsk::GetClosestPointOutput& output)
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
        Face* nearest;
        hkcdGsk::GetClosestPointStatus failureReason;
        hkResult canExpand;
        do {
            nearest = we.findTriangleOnNearestPlane();
            WVertex& point = *we.allocateVertex();
            _getPointForSimplex(nearest->m_normal, &point);
            canExpand = tryToExpandPolytope(we, nearest, &point, failureReason);
        } while (canExpand == HK_SUCCESS && we.hasFreeVertex());
        if (canExpand == HK_SUCCESS) {
            failureReason = hkcdGsk::STATUS_PD_OUT_OF_MEMORY;
        }
        if (failureReason != hkcdGsk::STATUS_PD_UNSOLVABLE) {
            convertResultToFeature(we, nearest, &output);
            return failureReason;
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
        m_aTb.setTranslation(random);
    }
}

struct hkcdCvxCvxDistByHeuristicSamplingSample
{
    hkcdVertex m_vertexAinA;
    hkcdVertex m_vertexBinB;
    hkVector4f m_separatingNormalA;

    __forceinline void init()
    {
        m_vertexAinA.setZero();
        m_vertexBinB.setZero();
        m_separatingNormalA.setConstant<HK_QUADREAL_MINUS_MAX>();
    }

    __forceinline const hkSimdFloat32 getDistance() const
    {
        return m_separatingNormalA.getW();
    }

    __forceinline void performSample(const hkcdGskBase::ShapeInterface* shapeInterface,
        const void* shapeA, const void* shapeB, const hkTransformf& btoa,
        const hkVector4f& direction)
    {
        hkVector4f negDir;
        negDir.setNeg<4>(direction);
        hkcdVertex supportA, supportB;
        hkVector4f supportBInA;
        shapeInterface->getSupportingVertices(shapeA, negDir, shapeB, btoa,
            &supportA, &supportB, &supportBInA);
        hkVector4f separation;
        separation.setSub(supportA, supportBInA);
        const hkSimdFloat32 dist = separation.dot<3>(direction);
        if (dist.isGreater(getDistance())) {
            m_vertexAinA = supportA;
            m_vertexBinB = supportB;
            m_separatingNormalA.setXYZ_W(direction, dist);
        }
    }
};

static __forceinline void hkcdCvxCvxDistByHeuristicSampling(
    const hkcdGskBase::ShapeInterface* shapeInterface,
    const void* shapeA, const void* shapeB, const hkTransformf& btoa,
    hkcdVertex* pointAinAOut, hkcdVertex* pointBinBOut,
    hkcdGsk::GetClosestPointOutput& output)
{
    hkVector4f dir3; dir3.setConstant<HK_QUADREAL_MINUS1>();
    hkcdCvxCvxDistByHeuristicSamplingSample best;
    best.init();
    hkVector4f dir0; dir0.setConstant<HK_QUADREAL_1000>();
    hkVector4f dir1; dir1.setConstant<HK_QUADREAL_0100>();
    hkVector4f dir2; dir2.setConstant<HK_QUADREAL_0010>();
    dir3.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();

    hkSimdFloat32 stepSize = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    for (int iter = 0; ; ++iter) {
        for (int sample = 0; sample < 4; ++sample) {
            best.performSample(shapeInterface, shapeA, shapeB, btoa, dir0);
            dir0 = dir1;
            dir1 = dir2;
            dir2 = dir3;
        }
        if (iter >= 20) {
            break;
        }

        hkVector4f perp;
        hkVector4UtilImpl<hkFloat32>::calculatePerpendicularVector(best.m_separatingNormalA, perp);
        perp.normalize<3>();

        hkVector4f perp2;
        perp2.setCross(best.m_separatingNormalA, perp);

        perp.mul(stepSize);
        perp2.mul(stepSize);
        dir0.setAdd(best.m_separatingNormalA, perp);
        hkSimdFloat32 invLen = dir0.lengthInverse<3>();
        dir0.mul(invLen);
        dir1.setSub(best.m_separatingNormalA, perp);
        dir2.setAdd(perp2, best.m_separatingNormalA);
        dir3.setSub(best.m_separatingNormalA, perp2);
        dir1.mul(invLen);
        dir2.mul(invLen);
        dir3.mul(invLen);
        stepSize.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    }

    *pointAinAOut = best.m_vertexAinA;
    *pointBinBOut = best.m_vertexBinB;
    output.m_pointAinA = best.m_vertexAinA;
    output.m_normalInA = best.m_separatingNormalA;
    output.m_distance = best.m_separatingNormalA.getComponent<3>();
}

// src: PC_PDB_2019 0x1417fb910
hkcdGsk::GetClosestPointStatus hkcdGskBase::handlePenetration(const ShapeInterface* shapeInterface,
    const void* shapeA, const void* shapeB, const hkTransformf& aTb, hkPadSpu<int>& dimA,
    hkPadSpu<int>& dimB, hkcdGsk::GetClosestPointOutput& output, hkVector4f* __restrict supportOut)
{
    int simplexSize = 4;
    if (dimB.val() >= 3) {
        if (dimB.val() > 3) {
            m_verticesA[3] = m_verticesA[0];
        } else if (dimA.val() > 1) {
            m_verticesA[3] = m_verticesA[1];
            m_verticesBinA[3] = m_verticesBinA[0];
        } else {
            simplexSize = 3;
        }
        m_verticesA[1] = m_verticesA[0];
        m_verticesA[2] = m_verticesA[0];
    } else if (dimA.val() >= 3) {
        if (dimA.val() > 3) {
            m_verticesBinA[3] = m_verticesBinA[0];
        } else if (dimB.val() > 1) {
            m_verticesA[3] = m_verticesA[0];
            m_verticesBinA[3] = m_verticesBinA[1];
        } else {
            simplexSize = 3;
        }
        m_verticesBinA[1] = m_verticesBinA[0];
        m_verticesBinA[2] = m_verticesBinA[0];
    } else {
        const hkcdVertex vertexA = m_verticesA[0];
        const hkcdVertex vertexB = m_verticesBinA[0];
        m_verticesA[dimA.val()] = vertexA;
        m_verticesA[dimA.val() + 1] = vertexA;
        m_verticesBinA[dimB.val()] = vertexB;
        m_verticesBinA[dimB.val() + 1] = vertexB;
        simplexSize = 1;
    }

    hkVector4f simplex[4];
    hkcdVertex* vertBA = m_verticesBinA;
    hkcdVertex* vertA = m_verticesA;
    simplex[0].setSub(vertA[0], vertBA[0]);
    simplex[1].setSub(m_verticesA[1], m_verticesBinA[1]);
    simplex[2].setSub(m_verticesA[2], m_verticesBinA[2]);
    simplex[3].setSub(m_verticesA[3], m_verticesBinA[3]);

    hkcdConvexPenetrationUtil penDepth;
    penDepth.init(shapeInterface, shapeA, shapeB, aTb, 1e-4f, vertA, vertBA, simplex, simplexSize);

    hkcdGsk::GetClosestPointStatus status = penDepth.calculatePenetrationDepth(output);
    if (status == hkcdGsk::STATUS_PD_UNSOLVABLE) {
        hkcdCvxCvxDistByHeuristicSampling(shapeInterface, shapeA, shapeB, aTb,
            &m_verticesA[0], &m_verticesBinA[0], output);
        dimA = 1;
        dimB = 1;
        status = hkcdGsk::STATUS_PD_HEURISTIC_SAMPLING;
    } else {
        dimA = 3;
        dimB = 3;
        if (m_verticesA[1].getId() == m_verticesA[2].getId() ||
            m_verticesA[0].getId() == m_verticesA[2].getId()) {
            dimA = dimA.val() - 1;
        }
        if (dimA.val() >= 2 && m_verticesA[0].getId() == m_verticesA[1].getId()) {
            dimA = dimA.val() - 1;
            m_verticesA[0] = m_verticesA[dimA.val()];
        }
        if (m_verticesBinA[1].getId() == m_verticesBinA[2].getId() ||
            m_verticesBinA[0].getId() == m_verticesBinA[2].getId()) {
            dimB = dimB.val() - 1;
        }
        if (dimB.val() >= 2 && m_verticesBinA[0].getId() == m_verticesBinA[1].getId()) {
            dimB = dimB.val() - 1;
            m_verticesBinA[0] = m_verticesBinA[dimB.val()];
        }
        if (dimA.val() + dimB.val() > 4) {
            if (dimA.val() > dimB.val()) {
                dimA = 3;
                dimB = 1;
            } else {
                dimB = 3;
                dimA = 1;
            }
        }
    }
    *supportOut = output.m_normalInA;
    return status;
}
