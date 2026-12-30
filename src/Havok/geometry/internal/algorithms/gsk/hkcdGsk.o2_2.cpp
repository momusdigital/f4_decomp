// Functions of Havok/geometry/internal/algorithms/gsk/hkcdGsk in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141515e70  Havok/geometry/internal/algorithms/gsk/hkcdGskImpl.inl:335
namespace ns_hkcdGskBase_process_point_edge_1 {
class hkcdGskBase
{
protected:
    template <int Sign>
    static int process_point_edge(hkVector4f* __restrict point, hkVector4f* __restrict vertices, int vertexCount,
                                  hkVector4f* __restrict direction);
};

// src: PC_PDB_2019 0x141515e70
template <>
int hkcdGskBase::process_point_edge<1>(hkVector4f* __restrict point, hkVector4f* __restrict vertices, int,
                                       hkVector4f* __restrict direction)
{
    const hkVector4f end = vertices[1];
    const hkVector4f origin = *point;
    const hkVector4f start = vertices[0];
    hkVector4f edge;
    edge.setSub(end, start);
    hkVector4f fromPointToEnd;
    fromPointToEnd.setSub(end, origin);
    hkVector4f fromPointToStart;
    fromPointToStart.setSub(start, origin);
    const hkSimdFloat32 endProjection = fromPointToEnd.dot<3>(edge);
    const hkSimdFloat32 startProjection = fromPointToStart.dot<3>(edge);
    int count;

    if ((startProjection * endProjection).isLessZero()) {
        const hkSimdFloat32 lengthSquared = edge.lengthSquared<3>();
        hkVector4f fromStart;
        fromStart.setMul(fromPointToStart, endProjection);
        hkVector4f fromEnd;
        fromEnd.setMul(fromPointToEnd, startProjection);
        hkVector4f difference;
        difference.setSub(fromStart, fromEnd);
        hkVector4f tangent;
        tangent.setCross(edge, difference);
        hkSimdFloat32 invLengthSquared;
        invLengthSquared.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(lengthSquared);
        hkVector4f normal;
        normal.setCross(edge, tangent);
        direction->setMul(normal, invLengthSquared);
        count = 2;
    } else {
        hkVector4f closest;
        closest.setSelect(endProjection.lessEqualZero(), end, start);
        vertices[0] = closest;
        direction->setSub(origin, closest);
        count = 1;
    }
    return count;
}
}   // namespace ns_hkcdGskBase_process_point_edge_1

// @f4 0x141515fa0  Havok/geometry/internal/algorithms/gsk/hkcdGskImpl.inl:335
namespace ns_hkcdGskBase_process_point_edge_1_2 {
class hkcdGskBase {
protected:
    template <int Direction>
    static int process_point_edge(hkVector4f* __restrict point,
                                  hkVector4f* __restrict edge, int numVertices,
                                  hkVector4f* __restrict closest);
};

// src: PC_PDB_2019 0x141515fa0
template <>
int hkcdGskBase::process_point_edge<-1>(hkVector4f* __restrict point,
                                      hkVector4f* __restrict edge, int,
                                      hkVector4f* __restrict closest)
{
    const hkVector4f end = edge[1];
    const hkVector4f start = edge[0];
    hkVector4f direction;
    direction.setSub(end, start);
    hkVector4f toEnd;
    toEnd.setSub(end, point[0]);
    hkVector4f toStart;
    toStart.setSub(start, point[0]);
    const hkSimdFloat32 endProjection = toEnd.dot<3>(direction);
    const hkSimdFloat32 startProjection = toStart.dot<3>(direction);

    int result;
    if ((endProjection * startProjection).isLessZero()) {
        const hkSimdFloat32 lengthSquared = direction.lengthSquared<3>();
        toEnd.mul(startProjection);
        toStart.mul(endProjection);
        toStart.sub(toEnd);
        hkVector4f normal;
        normal.setCross(direction, toStart);
        hkSimdFloat32 inverseLengthSquared;
        inverseLengthSquared.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(lengthSquared);
        closest->setCross(normal, direction);
        closest->mul(inverseLengthSquared);
        result = 2;
    } else {
        hkVector4f selected;
        selected.setSelect(endProjection.lessEqualZero(), end, start);
        hkVector4f distance;
        distance.setSub(selected, point[0]);
        *closest = distance;
        edge[0] = selected;
        result = 1;
    }
    return result;
}
}   // namespace ns_hkcdGskBase_process_point_edge_1_2
