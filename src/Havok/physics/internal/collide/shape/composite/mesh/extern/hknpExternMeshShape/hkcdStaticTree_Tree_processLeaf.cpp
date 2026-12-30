#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x141680260

extern "C" const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

namespace hkcdStaticTree {
    struct Codec3Axis6 {
        uint8_t pad[3];
        uint8_t m_keyHi;
        uint16_t m_keyLo;
    };

    class DynamicStorage6;

    template <typename Storage>
    class Tree;

    template <>
    class Tree<DynamicStorage6> {
    public:
        struct NodeContext {
            char pad[48];
            const Codec3Axis6* m_node;
        };

        template <typename Query>
        void processLeaf(Query& q, const NodeContext& leaf) const;
    };
}

class hknpExternMeshShapeGeometry {
public:
    virtual ~hknpExternMeshShapeGeometry();
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();
    virtual void unk1();
    virtual int getNumTriangles() const;
    virtual void getTriangleVertices(int triangleIndex, void* verticesOut) const;
    virtual unsigned short getTriangleShapeTag(int triangleIndex) const;
};

class hknpShape {
public:
    char pad[0x12];
    uint8_t m_numShapeKeyBits;
    char pad2[0x60 - 0x13];
    const hknpExternMeshShapeGeometry* m_geometry;
};

struct hknpBody;

struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    char pad[0x18 - 0x10];
    uint32_t m_parentShapeKey;
    int32_t m_parentShapeKeyNumBits;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;

    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};

class hknpShapeTagCodec {
public:
    virtual ~hknpShapeTagCodec();
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();
    virtual void unk1();
    virtual void overrideInitialFilterData();
    virtual void decode(
        unsigned short shapeTag,
        int queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* shape,
        unsigned int shapeKey,
        const hknpShape* parentShape,
        hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionFilter {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_shape;
        unsigned int m_shapeKey;
        int pad;
        const hknpShape* m_parentShape;
    };

    virtual ~hknpCollisionFilter();
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();
    virtual void unk1();
    virtual void filterBodyPairs();
    virtual bool isCollisionEnabled(
        int queryType,
        bool isQuery,
        const FilterInput& queryInput,
        const FilterInput& targetInput) const;
};

struct FilterHolder {
    const hknpCollisionFilter* m_collisionFilter;
    hknpQueryFilterData m_filterData;
};

struct QueryInputHolder {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_shape;
    unsigned int m_shapeKey;
};

struct ExternMeshShapeData {
    char pad[8];
    const void* m_shapeTagCodecInfo;
};

namespace hknpExternMeshShapeInternals {
    template <typename OutputArray>
    struct AabbOverlaps {
        const hknpShape* m_shape;
        const ExternMeshShapeData* m_shapeData;
        const FilterHolder* m_filterHolder;
        const QueryInputHolder* m_queryInput;
        const hknpShapeQueryInfo* m_queryInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpQueryFilterData* m_filterData;
        OutputArray* m_hits;
    };
}

namespace hkcdTreeQueriesStacks {
    struct Dynamic;
}

template <typename Stack, int A, int B>
struct hkcdTreeQueries {
    template <typename Child>
    struct AabbOverlapsNoEarlyExitWrapper {
        Child* m_query;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<
    hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> >
> QueryType;

template <>
void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::processLeaf<QueryType>(
    QueryType& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& leaf) const
{
    auto query = q.m_query;
    unsigned int primitiveKey = ((unsigned int)leaf.m_node->m_keyHi << 16) | leaf.m_node->m_keyLo;
    int parentBits = query->m_queryInfo->m_parentShapeKeyNumBits;
    int rawSum = query->m_shape->m_numShapeKeyBits + parentBits;
    struct Bits { unsigned int lo : 8; }; Bits b; b.lo = rawSum;
    unsigned short shift = 32 - b.lo;
    unsigned int shapeKey = (((primitiveKey + 1) << shift) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[parentBits] & (query->m_queryInfo->m_parentShapeKey | (rawSum & 0)));

    if (query->m_shapeData->m_shapeTagCodecInfo != 0) {
        hknpQueryFilterData filterData = *query->m_filterData;
        unsigned short shapeTag = query->m_shape->m_geometry->getTriangleShapeTag(primitiveKey);
        query->m_shapeTagCodec->decode(shapeTag, 5, query->m_queryInfo->m_body, query->m_queryInfo->m_rootShape, query->m_shape, shapeKey, nullptr, &filterData);

        if (query->m_filterHolder->m_collisionFilter != 0) {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData.m_materialId = query->m_filterHolder->m_filterData.m_materialId;
            queryInput.m_filterData.m_collisionFilterInfo = query->m_filterHolder->m_filterData.m_collisionFilterInfo;
            queryInput.m_filterData.m_userData = query->m_filterHolder->m_filterData.m_userData;
            queryInput.m_body = query->m_queryInput->m_body;
            queryInput.m_rootShape = query->m_queryInput->m_rootShape;
            queryInput.m_shape = query->m_queryInput->m_shape;
            queryInput.m_shapeKey = query->m_queryInput->m_shapeKey;
            queryInput.m_parentShape = nullptr;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData.m_materialId = filterData.m_materialId;
            targetInput.m_filterData.m_collisionFilterInfo = filterData.m_collisionFilterInfo;
            targetInput.m_filterData.m_userData = filterData.m_userData;
            targetInput.m_body = query->m_queryInfo->m_body;
            targetInput.m_rootShape = query->m_queryInfo->m_rootShape;
            targetInput.m_shape = query->m_shape;
            targetInput.m_shapeKey = shapeKey;
            targetInput.m_parentShape = nullptr;

            if (!query->m_filterHolder->m_collisionFilter->isCollisionEnabled(5, true, queryInput, targetInput)) {
                return;
            }
        }
        query->m_hits->pushBack(shapeKey);
    } else {
        query->m_hits->pushBack(shapeKey);
    }
}

