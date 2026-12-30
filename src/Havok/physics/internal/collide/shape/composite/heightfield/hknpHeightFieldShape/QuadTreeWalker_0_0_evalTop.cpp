#include "hkPlanarPrelude.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "types/hkRefCountedProperties.h"
#include "types/hkGeometry.h"

namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

template <class T>
struct hknpSparseCompactMap
{
    hkUint32 m_secondaryKeyMask;
    hkUint32 m_sencondaryKeyBits;
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag,
                               hkUint32* triangleFlip) const = 0;
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
};

namespace hknpHeightFieldShapeUtils
{
struct NoCacheT;

// Member names inferred; offsets confirmed by the game's out-of-line gatherHeightsAndInfo.
template <class Shape, class Cache>
struct TriangleEvaluator
{
    const Shape* m_shape;
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkUint32 m_triangleFlip;

    void gatherHeightsAndInfo(int x, int z)
    {
        m_shape->getQuadInfoAt(x, z, &m_heights, &m_shapeTag, &m_triangleFlip);
    }
};
}

namespace
{
// Walker member names and enumerators are inferred from traversal.
enum ENodeEval { Skip, Descend, Leaf };

struct Node
{
    hkAabb m_aabb;
    int m_level;
    int m_x;
    int m_z;
};

template <int, int>
struct QuadTreeWalker
{
    Node m_stack[48]; // Fixed-capacity traversal stack.
    int m_stackSize;
    const hknpHeightFieldShape* m_shape;
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkUint32 m_triangleFlip;
    hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape,
        hknpHeightFieldShapeUtils::NoCacheT> m_evaluator;

    ENodeEval evalTop();
};

// src: PC_PDB_2019 0x1414fa960
template <>
ENodeEval QuadTreeWalker<0, 0>::evalTop()
{
    const Node& top = (m_stack + m_stackSize)[-1];
    if (top.m_level == 0)
    {
        if (top.m_x < m_shape->m_intSizeX && top.m_z < m_shape->m_intSizeZ)
        {
            m_evaluator.gatherHeightsAndInfo(top.m_x, top.m_z);
            m_heights = m_evaluator.m_heights;
            m_shapeTag = m_evaluator.m_shapeTag;
            m_triangleFlip = m_evaluator.m_triangleFlip;
            return Leaf;
        }
        return Skip;
    }
    return Descend;
}
}
