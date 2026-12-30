#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hknpShapeKeyPath.h"
#include "shared/hknpQueryFilterData.h"

struct hknpCollisionQueryContext
{
    const struct hknpCollisionQueryDispatcherBase* m_dispatcher;
    const struct hknpShapeTagCodec* m_shapeTagCodec;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const struct hknpBody*> m_body;
    hkPadSpu<const class hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const struct hknpShapeKeyMask*> m_shapeKeyMask;
};

struct hknpAabbQuery;
class hknpCompressedMeshShape;

namespace hkcdStaticTree
{
    struct Codec3Axis5;
    class DynamicStorage5
    {
    public:
        hkArray<Codec3Axis5, hkContainerHeapAllocator> m_nodes;
    };

    template <class Storage>
    struct Tree : Storage
    {
        hkAabb m_domain;
    };
}

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct CodecParameters
    {
        hkVector4f m_offset;
        hkVector4f m_scale;
    };

    struct Primitive;
    struct Section;
    int m_numPrimitiveKeys;
    int m_bitsPerKey;
};

struct hknpCompressedMeshShapeTree;
struct hknpCompressedMeshShapeTreeDataRun;
struct hkcdSimdTree
{
    struct LeafCollector
    {
        virtual ~LeafCollector();
    };
};

extern const __declspec(align(16)) float hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64[4]; // invBitScalesBuffer

template <class Config, class DataRun>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
    // Decoder member names inferred from their use when entering a mesh section.
    struct Decoder
    {
        CodecParameters m_meshParams;
        CodecParameters m_sectionParams;
        const hkcdStaticMeshTree* m_mesh;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_cachedSectionIndex;
        int m_sectionIndex;

        // Name inferred from the mesh bounds and quantization factors.
        static void setupParameters(const hkAabb& domain, CodecParameters& params)
        {
            hkVector4f invBitScales;
            invBitScales.load<4>(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64);
            domain.getExtents(params.m_scale);
            params.m_offset = domain.m_min;
            params.m_scale.mul(invBitScales);
        }

        void initialize(const hkcdStaticMeshTree* mesh)
        {
            m_mesh = mesh;
            m_section = 0;
            m_primitives = 0;
            m_packedVertices = 0;
            m_sharedVertices = 0;
            m_sharedVerticesIndex = 0;
            m_dataRuns = 0;
            m_numPackedVertices = 0;
            m_cachedSectionIndex = m_sectionIndex = -1;
            setupParameters(mesh->m_domain, m_meshParams);
        }
    };

    struct BaseUnaryQuery : Decoder {};
};

template <class Packed, class Shared, int X, int Y> struct hkcdStaticMeshTreeCommonConfig;
typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun> MeshTree;

struct hknpCompressedMeshShapeTree : MeshTree {};

struct hknpCompressedMeshShapeInternals
{
    struct BaseUnaryQuery : MeshTree::BaseUnaryQuery
    {
        int m_keyShift;
        const hknpShapeKeyMask* m_shapeKeyMask;

        void initialize(const hknpCompressedMeshShapeTree* mesh, const hknpShapeKeyMask* mask)
        {
            MeshTree::BaseUnaryQuery::initialize(mesh);
            m_keyShift = 32 - mesh->m_bitsPerKey;
            m_shapeKeyMask = mask;
        }
    };

    template <class T>
    struct AabbOverlaps : hkcdSimdTree::LeafCollector, BaseUnaryQuery
    {
        hknpCollisionQueryContext* m_queryContext;
        const hknpAabbQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpCompressedMeshShape* m_targetShape;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkPadSpu<T*> m_collector;

        void initialize(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                        const hknpCompressedMeshShape&, const hknpCompressedMeshShapeTree*,
                        const hknpShapeQueryInfo&, const hknpQueryFilterData&, T*);
    };

    typedef hkArray<unsigned int, hkContainerHeapAllocator> KeyArray;
};

// src: PC_PDB_2019 0x1415e8610
template <>
void hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCompressedMeshShapeInternals::KeyArray>::initialize(
    hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpCompressedMeshShape& targetShape, const hknpCompressedMeshShapeTree* mesh,
    const hknpShapeQueryInfo& targetShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
    KeyArray* collector)
{
    BaseUnaryQuery::initialize(mesh, targetShapeInfo.m_shapeKeyMask);
    m_queryContext = queryContext;
    m_query = &query;
    m_queryShapeInfo = &queryShapeInfo;
    m_targetShape = &targetShape;
    m_targetShapeInfo = &targetShapeInfo;
    m_shapeTagCodec = queryContext->m_shapeTagCodec;
    m_targetShapeFilterData = &targetShapeFilterData;
    m_collector = collector;
}
