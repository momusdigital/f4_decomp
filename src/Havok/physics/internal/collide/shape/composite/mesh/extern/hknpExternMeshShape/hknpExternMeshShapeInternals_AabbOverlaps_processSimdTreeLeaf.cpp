// src: PC_PDB_2019 0x141692640
// hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocator> >::processSimdTreeLeaf

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"
#include "shared/hkPtrAndInt.h"
#include "hkAabb16.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "shared/hkSignal.h"
#include "shared/hkSlot.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkClass.h"
#include "types/hkGeometry.h"
#include "types/hkRefCountedProperties.h"

extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

template<class T0> class hknpSparseCompactMap;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
    template<class T0> class Tree;
}
template<class T0> struct hkSignal1;
template<class T0> class hkRelArray;
template<class T0> class hkBlockStream;
namespace hkBlockStreamBase {
    struct Block;
}
namespace hkBlockStreamBase {
    class Stream;
}
struct hkSignal0;
struct hkcdFourAabb;
namespace hkcdGsk {
    struct Cache;
}
struct hkcdSimdTree;
namespace hkcdStaticTree {
    struct Codec3Axis;
}
namespace hkcdStaticTree {
    struct Codec3Axis6;
}
namespace hkcdStaticTree {
    class DefaultTreeStorage6;
}
namespace hkcdStaticTree {
    class DynamicStorage6;
}
class hkcdVertex;
struct hknpAabbQuery;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpCdBody;
struct hknpClosestPointsQuery;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionFlags;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryType;
class hknpCompositeShape;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpExternMeshShape;
struct hknpExternMeshShapeBuildContext;
struct hknpExternMeshShapeData;
class hknpExternMeshShapeGeometry;
struct hknpExternMeshShapeInternals;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
struct hknpSolverInfo;
class hknpTriangleShape;
namespace hkBlockStreamBase {
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;   // 0x0
        int m_numTotalElements;   // 0x8
        hkBlockStreamBase::Stream* m_blockStreamPpu;   // 0x10
        hkBool m_partiallyFreed;   // 0x18
        hkBool m_zeroNewBlocks;   // 0x19
        hkBool m_isLocked;   // 0x1a
        hkBool m_spuWronglySentConsumedBlockStreamBack;   // 0x1b
        hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;   // 0x20
    };
}
template<class T0> class hkBlockStream : public hkBlockStreamBase::Stream
{
public:
    class Writer;
};
struct hknpCollisionDispatchType
{
    enum Enum {};
};
struct hknpShapeType
{
    enum Enum {};
};
struct hknpCollisionQueryType
{
    enum Enum
    {
        AABB_QUERY = 5
    };
};
class hknpShape : public hkReferencedObject
{
public:
    struct BuildSurfaceGeometryConfig;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct SdfContactPoint;
    struct SdfQuery;
    enum FlagsEnum {};
    virtual ~hknpShape();   // slot 0 (+0x0)
    virtual hknpShapeType::Enum getType() const;   // slot 4 (+0x20)
    virtual int calcSize() const;   // slot 5 (+0x28)
    virtual void calcAabb(hkTransformf const & transform, hkAabb & aabbOut) const;   // slot 6 (+0x30)
    virtual hknpShapeSignals * getMutationSignals();   // slot 7 (+0x38)
    virtual int getNumberOfSupportVertices() const;   // slot 8 (+0x40)
    virtual hkcdVertex const * getSupportVertices(hkcdVertex * vertexBuffer, int bufferSize) const;   // slot 9 (+0x48)
    virtual void getSupportingVertex(hkVector4f const & direction, hkcdVertex * vertexBufferOut) const;   // slot 10 (+0x50)
    virtual void convertVertexIdsToVertices(unsigned char const * ids, int numIds, hkcdVertex * verticesOut) const;   // slot 11 (+0x58)
    virtual int getNumberOfFaces() const;   // slot 12 (+0x60)
    virtual void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const;   // slot 13 (+0x68)
    virtual int getFaceVertices(int faceId, hkVector4f & planeOut, hkcdVertex * const vertexBufferOut) const;   // slot 14 (+0x70)
    virtual int getSupportingFace(hkVector4f const & direction, hkVector4f const & surfacePoint, hkcdGsk::Cache const * gskCache, bool useB, unsigned int prevFaceId, hkVector4f & planeOut, int & minAngleOut) const;   // slot 15 (+0x78)
    virtual float calcMinAngleBetweenFaces() const;   // slot 16 (+0x80)
    virtual void getSignedDistances(hknpShape::SdfQuery const & query, hknpShape::SdfContactPoint * contactsOut) const;   // slot 17 (+0x88)
    virtual int getSignedDistanceContacts(hknpCdBody const & queryBody, float maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer & contactPointsOut) const;   // slot 18 (+0x90)
    virtual hknpShapeKeyMask * createShapeKeyMask() const;   // slot 19 (+0x98)
    virtual int getShapeKeys(unsigned int * shapeKeysOut, int capacity, unsigned int previousKey, hknpShape::GetShapeKeysConfig const & config) const;   // slot 20 (+0xa0)
    virtual int getLeafShapes(unsigned int const * keys, int numKeys, hknpShapeCollector * collector) const;   // slot 21 (+0xa8)
    virtual void castRayImpl(hknpCollisionQueryContext * queryContext, hknpRayCastQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;   // slot 22 (+0xb0)
    virtual void queryPointImpl(hknpCollisionQueryContext * queryContext, hknpPointQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;   // slot 23 (+0xb8)
    virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector, hkAabb * nmpInOut) const;   // slot 24 (+0xc0)
    virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hkArray<unsigned int,hkContainerHeapAllocator> * hits, hkAabb * nmpInOut) const;   // slot 25 (+0xc8)
    virtual int selectLevelOfDetail(hknpSolverInfo const & si, hknpCdBody const & partner, int previousLevelOfDetail) const;   // slot 26 (+0xd0)
    virtual void buildMassProperties(hknpShape::MassConfig const & massConfig, hkDiagonalizedMassProperties & massPropertiesOut) const;   // slot 27 (+0xd8)
    virtual hkResult buildSurfaceGeometry(hknpShape::BuildSurfaceGeometryConfig const & config, hkGeometry * geometryOut) const;   // slot 28 (+0xe0)
    virtual void checkConsistency() const;   // slot 29 (+0xe8)
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;   // 0x10
    unsigned char m_numShapeKeyBits;   // 0x12
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;   // 0x13
    float m_convexRadius;   // 0x14
    unsigned __int64 m_userData;   // 0x18
    hkRefCountedProperties* m_properties;   // 0x20
    unsigned char pad_0028[0x8];
};
template<class T0> class hknpSparseCompactMap
{
public:
    unsigned int m_secondaryKeyMask;   // 0x0
    unsigned int m_sencondaryKeyBits;   // 0x4
    hkArray<T0,hkContainerHeapAllocator> m_primaryKeyToIndex;   // 0x8
    hkArray<T0,hkContainerHeapAllocator> m_valueAndSecondaryKeys;   // 0x18
};
class hknpCompositeShape : public hknpShape
{
public:
    virtual ~hknpCompositeShape();   // slot 0 (+0x0)
    virtual hkClass const * getClassType() const;   // slot 2 (+0x10)
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;   // 0x30
    unsigned int m_shapeTagCodecInfo;   // 0x58
};
class hknpExternMeshShape : public hknpCompositeShape
{
public:
    virtual ~hknpExternMeshShape();   // slot 0 (+0x0)
    virtual hknpShapeType::Enum getType() const;   // slot 4 (+0x20)
    virtual int calcSize() const;   // slot 5 (+0x28)
    virtual void calcAabb(hkTransformf const & transform, hkAabb & aabbOut) const;   // slot 6 (+0x30)
    virtual hknpShapeSignals * getMutationSignals();   // slot 7 (+0x38)
    virtual int getShapeKeys(unsigned int * shapeKeysOut, int capacity, unsigned int previousKey, hknpShape::GetShapeKeysConfig const & config) const;   // slot 20 (+0xa0)
    virtual int getLeafShapes(unsigned int const * keys, int numKeys, hknpShapeCollector * collector) const;   // slot 21 (+0xa8)
    virtual void castRayImpl(hknpCollisionQueryContext * queryContext, hknpRayCastQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;   // slot 22 (+0xb0)
    virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector, hkAabb * nmpInOut) const;   // slot 24 (+0xc0)
    virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hkArray<unsigned int,hkContainerHeapAllocator> * hits, hkAabb * nmpInOut) const;   // slot 25 (+0xc8)
    virtual hkResult buildSurfaceGeometry(hknpShape::BuildSurfaceGeometryConfig const & config, hkGeometry * geometryOut) const;   // slot 28 (+0xe0)
    const hknpExternMeshShapeGeometry* m_geometry;   // 0x60
    const hknpExternMeshShapeData* m_boundingVolumeData;   // 0x68
};
struct hknpExternMeshShapeInternals : public hknpExternMeshShape
{
    struct BaseQuery;
    struct BaseQuery
    {
        const hknpExternMeshShape* m_targetShape;   // 0x0
    };
    template<class T0> struct AabbOverlaps : public hknpExternMeshShapeInternals::BaseQuery
    {
        void processSimdTreeLeaf(unsigned int leafData);   // the target
        hknpCollisionQueryContext* m_queryContext;   // 0x8
        const hknpAabbQuery* m_query;   // 0x10
        const hknpShapeQueryInfo* m_queryShapeInfo;   // 0x18
        const hknpShapeQueryInfo* m_targetShapeInfo;   // 0x20
        const hknpShapeTagCodec* m_shapeTagCodec;   // 0x28
        const hknpQueryFilterData* m_targetShapeFilterData;   // 0x30
        T0* m_collector;   // 0x38
    };
};
class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
    virtual void vslot4() const;   // slot 4 (+0x20)
    virtual void vslot5() const;   // slot 5 (+0x28)
    virtual unsigned short getShapeTag(unsigned int leafData) const;   // slot 6 (+0x30)
};
struct hkcdFourAabb
{
    hkVector4f m_lx;   // 0x0
    hkVector4f m_hx;   // 0x10
    hkVector4f m_ly;   // 0x20
    hkVector4f m_hy;   // 0x30
    hkVector4f m_lz;   // 0x40
    hkVector4f m_hz;   // 0x50
};
struct hkcdSimdTree : public hkBaseObject
{
    struct BuildContext;
    struct IParallelBuild;
    struct Node;
    struct Node : public hkcdFourAabb
    {
        unsigned int m_data[4];   // 0x60
    };
    struct BuildContext
    {
        virtual ~BuildContext();
        hkcdSimdTree::IParallelBuild* m_parallel;   // 0x8
        int m_numLevelToUnfold;   // 0x10
        int m_log2ClusterSize;   // 0x14
        int m_singlePassThreshold;   // 0x18
        bool m_refitOnly;   // 0x1c
        hkArray<hkVector4f,hkContainerHeapAllocator> m_points;   // 0x20
    };
    virtual ~hkcdSimdTree();   // slot 0 (+0x0)
    virtual void checkIntegrity() const;   // slot 2 (+0x10)
    hkArray<hkcdSimdTree::Node,hkContainerHeapAllocator> m_nodes;   // 0x8
};
namespace hkcdStaticTree {
    struct Codec3Axis
    {
        unsigned char m_xyz[3];   // 0x0
    };
}
namespace hkcdStaticTree {
    struct Codec3Axis6 : public hkcdStaticTree::Codec3Axis
    {
        unsigned char m_hiData;   // 0x3
        unsigned short m_loData;   // 0x4
    };
}
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage
    {
        hkArray<T0,hkContainerHeapAllocator> m_nodes;   // 0x0
    };
}
namespace hkcdStaticTree {
    class DynamicStorage6 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis6>
    {
    public:
    };
}
namespace hkcdStaticTree {
    template<class T0> class Tree : public T0
    {
    public:
        hkAabb m_domain;   // 0x10
    };
}
namespace hkcdStaticTree {
    class DefaultTreeStorage6 : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
    {
    public:
    };
}
struct hknpExternMeshShapeData : public hkReferencedObject
{
    virtual ~hknpExternMeshShapeData();   // slot 0 (+0x0)
    hkcdStaticTree::DefaultTreeStorage6 m_aabbTree;   // 0x10
    hkcdSimdTree m_simdTree;   // 0x40
    hknpExternMeshShapeBuildContext* m_buildContext;   // 0x58
};
struct hkSignal0 : public hkSignal
{
};
template<class T0> struct hkSignal1 : public hkSignal
{
};
class hknpShapeSignals
{
public:
    struct ShapeDestroyedSignal;
    struct ShapeMutatedSignal;
    struct ShapeMutatedSignal : public hkSignal1<unsigned char>
    {
    };
    struct ShapeDestroyedSignal : public hkSignal0
    {
    };
    hknpShapeSignals::ShapeMutatedSignal m_shapeMutated;   // 0x0
    hknpShapeSignals::ShapeDestroyedSignal m_shapeDestroyed;   // 0x8
};
struct hknpExternMeshShapeBuildContext : public hkcdSimdTree::BuildContext
{
    hkcdSimdTree m_backBuffer;   // 0x30
    hknpShapeSignals m_signals;   // 0x48
};
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 0x0
    const hknpShapeTagCodec* m_shapeTagCodec;   // 0x8
    hknpTriangleShape* m_queryTriangle;   // 0x10
    hknpTriangleShape* m_targetTriangle;   // 0x18
    unsigned int m_externallyAllocatedTriangles;   // 0x20
};
class hknpCollisionQueryDispatcherBase
{
public:
    enum BaseType {};
    template<class T0> struct DispatchTable
    {
        void* m_dispatchTable[11][11];   // 0x0
    };
    hknpCollisionQueryDispatcherBase::BaseType m_baseTypeMap[20];   // 0x0
    hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpClosestPointsQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *)> m_closestPointsDispatchTable;   // 0x50
    hknpCollisionQueryDispatcherBase::DispatchTable<void (__cdecl*)(hknpCollisionQueryContext *,hknpShapeCastQuery const &,hknpShapeQueryInfo const &,hknpShape const *,hknpQueryFilterData const &,hknpShapeQueryInfo const &,hkTransformf const &,bool,hknpCollisionQueryCollector *,hknpCollisionQueryCollector *)> m_shapeCastDispatchTable;   // 0x418
};
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};
    virtual void vslot4() const;   // slot 4 (+0x20)
    virtual void decode(unsigned short shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, unsigned int shapeKey, const hknpShape* shape, hknpQueryFilterData& filterDataOut) const;   // slot 5 (+0x28)
    hkEnum<hknpShapeTagCodec::Type,unsigned char> m_type;   // 0x10
};
template<class T0> class hkRelArray
{
public:
    unsigned short m_size;   // 0x0
    unsigned short m_offset;   // 0x2
};
class hkcdVertex : public hkVector4f
{
public:
};
class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;   // 0x30
    unsigned char pad_0034[0xc];
};
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face;
    struct Face
    {
        unsigned short m_firstIndex;   // 0x0
        unsigned char m_numIndices;   // 0x2
        unsigned char m_minHalfAngle;   // 0x3
    };
    hkRelArray<hkVector4f> m_planes;   // 0x40
    hkRelArray<hknpConvexPolytopeShape::Face> m_faces;   // 0x44
    hkRelArray<unsigned char> m_indices;   // 0x48
};
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
};
struct hknpMaterialIdBaseDiscriminant
{
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpQueryFilterData
{
    hknpQueryFilterData()
        : m_materialId(65535)
        , m_collisionFilterInfo(0)
        , m_userData(0)
    {}
    hknpMaterialId m_materialId;   // 0x0
    hkPadSpu<unsigned int> m_collisionFilterInfo;   // 0x4
    hkPadSpu<unsigned __int64> m_userData;   // 0x8
};
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter *> m_filter;   // 0x0
    hknpQueryFilterData m_filterData;   // 0x8
    unsigned char m_levelOfDetail;   // 0x18
};
struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;   // 0x20
};
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type {};
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;   // 0x00
        const hknpBody* m_body;             // 0x10
        const hknpShape* m_rootShape;       // 0x18
        const hknpShape* m_parentShape;     // 0x20
        unsigned int m_shapeKey;            // 0x28
        const hknpShape* m_shape;           // 0x30
    };
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool queryIsA, const FilterInput& inputA, const FilterInput& inputB) const;   // slot 5 (+0x28)
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody& bodyA, const hknpBody& bodyB) const;   // slot 4 (+0x20)
    hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;   // 0x10
};
struct hknpShapeKeyPath
{
    unsigned int m_key;   // 0x0
    int m_size;   // 0x4
};
struct hknpShapeQueryInfo
{
    hkPadSpu<hknpBody const *> m_body;   // 0x0
    hkPadSpu<hknpShape const *> m_rootShape;   // 0x8
    hkPadSpu<hknpShape const *> m_parentShape;   // 0x10
    hknpShapeKeyPath m_shapeKeyPath;   // 0x18
    hkPadSpu<hkTransformf const *> m_shapeToWorld;   // 0x20
    hkPadSpu<hknpShapeKeyMask const *> m_shapeKeyMask;   // 0x28
    hkPadSpu<float> m_shapeConvexRadius;   // 0x30
    hkPadSpu<unsigned int> m_shapeIsScaled;   // 0x34
    hkPadSpu<unsigned int> m_shapeScaleMode;   // 0x38
    hkVector4f m_shapeScale;   // 0x40
    hkVector4f m_shapeScaleOffset;   // 0x50
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
    hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpBodyQualityId : public hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>
{
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(value) {}
    hknpBodyQualityId(const hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>& handle) : hkHandle<unsigned char,255,hknpBodyQualityIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
    hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpBody
{
public:
    enum SpuFlagsEnum {};
    hkTransformf m_transform;   // 0x0
    hknpCollisionFlags m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    hknpBodyQualityId m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkFlags<hknpBody::SpuFlagsEnum,unsigned char> m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    hkPackedUnitVector<4> m_motionToBodyRotation;   // 0x80
    unsigned __int64 m_userData;   // 0x88
};
struct hknpShapeKeyMask : public hkBaseObject
{
};

typedef hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int,hkContainerHeapAllocator> > hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 64 ? 1 : -1];
typedef hknpCollisionFilter::FilterInput hkl_t_fi;
typedef char hkl_size_fi[sizeof(hkl_t_fi) == 0x38 ? 1 : -1];

// src: PC_PDB_2019 0x141692640
template<>
void hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >::processSimdTreeLeaf(unsigned int leafData)
{
    int keySize = m_targetShapeInfo->m_shapeKeyPath.m_size;
    size_t shift = sizeof(unsigned int) * 8 - (m_targetShape->m_numShapeKeyBits + keySize);
    unsigned int shapeKey = (m_targetShapeInfo->m_shapeKeyPath.m_key & hknpShapeKeyPath_usedBitsMaskTable[keySize]) | (((leafData + 1) << shift) - 1);

    if (m_queryContext->m_shapeTagCodec)
    {
        hknpQueryFilterData filterData = *m_targetShapeFilterData;
        unsigned short shapeTag = m_targetShape->m_geometry->getShapeTag(leafData);
        m_shapeTagCodec->decode(
            shapeTag,
            hknpCollisionQueryType::AABB_QUERY,
            m_targetShapeInfo->m_body,
            m_targetShapeInfo->m_rootShape,
            m_targetShape,
            shapeKey,
            0,
            filterData);

        if (m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput inputA;
            inputA.m_filterData = m_query->m_filterData;
            inputA.m_body = m_queryShapeInfo->m_body;
            inputA.m_rootShape = m_queryShapeInfo->m_rootShape;
            inputA.m_parentShape = m_queryShapeInfo->m_parentShape;
            inputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.m_key;
            inputA.m_shape = 0;

            hknpCollisionFilter::FilterInput inputB;
            inputB.m_filterData = filterData;
            inputB.m_body = m_targetShapeInfo->m_body;
            inputB.m_rootShape = m_targetShapeInfo->m_rootShape;
            inputB.m_parentShape = m_targetShape;
            inputB.m_shapeKey = shapeKey;
            inputB.m_shape = 0;

            if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::AABB_QUERY, true, inputA, inputB))
            {
                return;
            }
        }
        m_collector->pushBack(shapeKey);
    }
    else
    {
        m_collector->pushBack(shapeKey);
    }
}

