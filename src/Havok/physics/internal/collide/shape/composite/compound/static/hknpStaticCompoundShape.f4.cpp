// Functions of Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkcdRay.h"
#include "havok_base.h"
#include "shared/ContainerAllocator.h"
#include "shared/HeapAllocator.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hknpShapeKeyPath.h"
#include "shared/hknpStaticCompoundShapeInternals.h"
#include "shared/hknpStaticCompoundShapeTree.h"

// @f4 0x1415421a0  Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape.cpp:68
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpStaticCompoundShape_updateAabb {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;
class hknpCdBody;
class hknpSolverInfo;
class hkDiagonalizedMassProperties;
class hkGeometry;

typedef hkUint32 hknpShapeKey;

extern const char str_The_compound_shape_at_0x_p_has_no_enable[];
extern const char str_The_compound_shape_at_0x_p_has_no_instan[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

// src: PDB 1.10.155 (class and members)
struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

// src: PDB 1.10.155 (class and members)
struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

// src: PDB 1.10.155 (class and members)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (class and members)
class hknpShapeKeyPath
{
public:
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hknpShapeKey getKey() const { return m_key; }

    hknpShapeKey m_key;
    int m_size;
};

// src: PDB 1.10.155 (class and members)
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo() {}

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

// src: PDB 1.10.155 (class and members)
class hknpShapeTagCodec;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (class and members)
struct hknpCollisionQuery
{
    hkPadSpu<const void*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

// src: PDB 1.10.155 (class and members)
struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

// src: PDB 1.10.155 (class and members)
class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    struct MassConfig
    {
    };

    struct BuildSurfaceGeometryConfig
    {
    };

    struct SdfQuery
    {
    };

    struct SdfContactPoint
    {
    };

    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, void* collector, hkAabb* nmpInOut) const;

    int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const hkRefCountedProperties* m_properties;
};

// src: PDB 1.10.155 (class and members)
class hknpShapeInstance
{
public:
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    bool isEnabled() const { return getFlags() & IS_ENABLED; }
    const hkTransformf& getTransform() const { return m_transform; }
    const hknpShape* getShape() const { return m_shape; }
    hkUint16 getShapeTag() const { return m_shapeTag; }

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

// src: PDB 1.10.155 (class and members)
class hknpCompoundShape : public hknpShape
{
public:
    virtual int selectLevelOfDetail(const hknpSolverInfo& solverInfo, const hknpCdBody& cdBody, int lod) const;
    virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massProperties) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig& buildConfig, hkGeometry* geometry) const;
    virtual void checkConsistency() const;

    const hknpShapeInstance& getInstance(hknpShapeInstanceId instanceId) const { return m_instances[instanceId.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
    hkUint8 unknown070[0x10];
    hkAabb m_aabb;
    hkUint8 unknown0a0[0x20];
};

extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

// src: PDB 1.10.155 (class and members)
class hkcdStaticTree
{
public:
    // src: PDB 1.10.155 (class and members)
    struct Codec3Axis
    {
    public:
        static void unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB, hkAabb& aabbOutA, hkAabb& aabbOutB)
        {
            hkVector4f extent;
            extent.setSub(parent.m_max, parent.m_min);
            extent.mul(hkVector4f::getConstant<HK_QUADREAL_INV_226>());

            hkIntVector bitsA;
            hkIntVector bitsB;
            {
                hkIntVector bytes;
                bytes.load<1>(reinterpret_cast<const hkUint32*>(&childA));
                bitsA.setSplit8To32(bytes);
                bytes.load<1>(reinterpret_cast<const hkUint32*>(&childB));
                bitsB.setSplit8To32(bytes);
            }

            hkIntVector iminA, imaxA, iminB, imaxB;
            iminA.setShiftRight32(bitsA, 4);
            imaxA.setAnd(bitsA, hkcdStaticTree_Codec3Axis_v_mask);
            iminB.setShiftRight32(bitsB, 4);
            imaxB.setAnd(bitsB, hkcdStaticTree_Codec3Axis_v_mask);

            hkVector4f minA, maxA, minB, maxB;
            iminA.convertS32ToF32(minA);
            imaxA.convertS32ToF32(maxA);
            iminB.convertS32ToF32(minB);
            imaxB.convertS32ToF32(maxB);
            minA.mul(minA);
            maxA.mul(maxA);
            minB.mul(minB);
            maxB.mul(maxB);

            aabbOutA.m_min.setAddMul(parent.m_min, minA, extent);
            aabbOutA.m_max.setSubMul(parent.m_max, maxA, extent);
            aabbOutB.m_min.setAddMul(parent.m_min, minB, extent);
            aabbOutB.m_max.setSubMul(parent.m_max, maxB, extent);
        }

        hkUint8 m_xyz[3];
    };

    // src: PDB 1.10.155 (class and members)
    struct Codec3Axis6 : public Codec3Axis
    {
    public:
        unsigned int isInternal() const { return m_hiData & 0x80; }
        int getData() const { return (m_hiData << 16) | m_loData; }
        int getDelta() const { return 2 * (((m_hiData & 0x7f) << 16) | m_loData); }

        hkUint8 m_hiData;
        hkUint16 m_loData;
    };

    // src: PDB 1.10.155 (class and members)
    template <typename StorageNode>
    struct DynamicStorage
    {
    public:
        const StorageNode* getNode(int index, bool useCache) const { return &m_nodes[index]; }

        hkArray<StorageNode, hkContainerHeapAllocator> m_nodes;
    };

    // src: PDB 1.10.155 (class and members)
    class DynamicStorage6 : public DynamicStorage<Codec3Axis6>
    {
    public:
        typedef Codec3Axis6 Node;
    };

    // src: PDB 1.10.155 (class and members)
    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // src: PDB 1.10.155 (class and members)
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 unknown024[0xc];
        };

        // src: PDB 1.10.155 (class and members)
        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
            hkUint8 unknown038[8];
        };

        bool isEmpty() const { return this->m_nodes.getSize() == 0; }
        int getRoot() const { return 0; }
        void getDomain(hkAabb& domainOut) const { domainOut.m_min = m_domain.m_min; domainOut.m_max = m_domain.m_max; }

        void initializeRootContext(NodeContext& context, bool useCache) const
        {
            context.m_aabb = m_domain;
            context.m_node = this->getNode(getRoot(), useCache);
            context.m_index = getRoot();
        }

        void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const
        {
            children[0].m_index = context.m_index + 1;
            children[1].m_index = context.m_index + context.m_node->getDelta();
            children[0].m_node = this->getNode(children[0].m_index, useCache);
            children[1].m_node = this->getNode(children[1].m_index, useCache);
            Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
        }

        hkAabb m_domain;
    };
};

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hknpStaticCompoundShapeTree;

// src: PDB 1.10.155 (class and members)
class hknpStaticCompoundShapeData : public hkReferencedObject
{
public:
    hknpStaticCompoundShapeTree m_aabbTree;
};

// src: PDB 1.10.155 (class and members)
class hknpStaticCompoundShape : public hknpCompoundShape
{
public:
    virtual bool updateAabb();
    virtual void getInstanceAabb(hknpShapeInstanceId id, hkAabb& aabbOut) const;

    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

// src: PDB 1.10.155 (class and members)
class hknpStaticCompoundShapeInternals : public hknpStaticCompoundShape
{
public:
    static const hknpStaticCompoundShapeTree& getTree(const hknpStaticCompoundShape& scs)
    {
        return scs.m_boundingVolumeData->m_aabbTree;
    }

    static hknpStaticCompoundShapeTree& getTree(hknpStaticCompoundShape& scs)
    {
        return scs.m_boundingVolumeData->m_aabbTree;
    }
};

// src: PC_PDB_2019 0x1415421a0
bool hknpStaticCompoundShape::updateAabb()
{
    hkAabb aabb;
    typedef hknpStaticCompoundShapeTree::NodeContext NodeContext;
    aabb.setEmpty();
    const hknpStaticCompoundShapeTree& tree = hknpStaticCompoundShapeInternals::getTree(*this);
    if (!tree.isEmpty())
    {
        hkInplaceArray<NodeContext, 32, hkContainerHeapAllocator> stack;
        tree.initializeRootContext(stack.expandOne(), true);
        while (stack.getSize() != 0)
        {
            NodeContext node = stack.back();
            stack.popBack();
            if (node.m_node->isInternal())
            {
                tree.fetchChildren(node, stack.expandBy(2), true);
            }
            else
            {
                const hknpShapeInstance& instance = this->getInstance(hknpShapeInstanceId(node.m_node->getData()));
                if (instance.isEnabled())
                {
                    aabb.includeAabb(node.m_aabb);
                }
            }
        }
        if (aabb.isEmpty())
        {
            hkStringBuf str;
            str.printf(str_The_compound_shape_at_0x_p_has_no_enable, this);
            hkAabb domain;
            tree.getDomain(domain);
            hkVector4f center;
            domain.getCenter(center);
            aabb.includePoint(center);
        }
    }
    else
    {
        hkStringBuf str;
        str.printf(str_The_compound_shape_at_0x_p_has_no_instan, this);
        aabb.includePoint(hkVector4f::getConstant<HK_QUADREAL_0>());
    }
    if (!aabb.equals(m_aabb))
    {
        m_aabb = aabb;
        return true;
    }
    return false;
}
}   // namespace ns_hknpStaticCompoundShape_updateAabb
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141542800  Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape.cpp:126
namespace ns_hknpStaticCompoundShape_queryAabbImpl_hknpCollisionQueryCollector {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int elemSize);
};

class hkLifoAllocator : public hkMemoryAllocator {
public:
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void* allocateFromNewSlab(int numBytes);
    void slowBlockFree(void* p, int numBytesAligned);

public:
    __forceinline void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }

    __forceinline void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize &&
            static_cast<char*>(p) + numBytes == m_cur &&
            m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {};
    __forceinline hkMemoryAllocator& get() const;
};

extern "C" hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get() const
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase()
        : m_data(nullptr), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000u))
    {
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline hkArray() : hkArrayBase<T>() {}
    __forceinline ~hkArray()
    {
        int capFlags = this->m_capacityAndFlags;
        this->m_size = 0;
        if (capFlags >= 0) {
            Allocator().get().bufFree(this->m_data, (capFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
    }
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    T* m_localMemory;
    int m_initialCapacity;

    __forceinline explicit hkLocalArray(int capacity)
        : hkArray<T, hkContainerHeapAllocator>(), m_initialCapacity(capacity)
    {
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(alloc->fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        alloc->fastBlockFree(localMem, bytes);
    }
};

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    __forceinline void operator=(const hkSimdFloat32& o) { m_real = o.m_real; }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;

    __forceinline void operator=(const hkAabb& other)
    {
        m_min.m_quad = other.m_min.m_quad;
        m_max.m_quad = other.m_max.m_quad;
    }
    __forceinline void getCenter(hkVector4f& c) const
    {
        c.m_quad = _mm_mul_ps(_mm_add_ps(m_min.m_quad, m_max.m_quad), g_vectorfConstants_18_m128_f32_0);
    }
    __forceinline void getHalfExtents(hkVector4f& he) const
    {
        he.m_quad = _mm_mul_ps(_mm_sub_ps(m_max.m_quad, m_min.m_quad), g_vectorfConstants_18_m128_f32_0);
    }
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
}

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
    __forceinline T operator->() const { return m_storage; }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hknpBody;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject {
public:
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;
    uint64_t m_shapeTail;
};

namespace hkcdStaticTree {
    class DynamicStorage6 {};
    template <class STORAGE>
    struct Tree {
        struct Slot {
            hkVector4f m_vecs[3];
        };
    };
}

struct hknpDynamicCompoundShapeTree {
    typedef uint16_t NodeHandle;
    uint64_t m_treeWords[5];
};

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> {
    typedef Slot NodeHandle;
    uint64_t m_treeWords[5];
};

class hknpDynamicCompoundShapeData : public hkReferencedObject {
public:
    hknpDynamicCompoundShapeTree m_tree;
};

class hknpStaticCompoundShapeData : public hkReferencedObject {
public:
    hknpStaticCompoundShapeTree m_tree;
};

struct hknpCompoundShapeBody {
    uint64_t m_compoundWords[18];
};

class hknpDynamicCompoundShape : public hknpShape {
public:
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    hknpCompoundShapeBody m_compound;
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
};

class hknpStaticCompoundShape : public hknpShape {
public:
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    hknpCompoundShapeBody m_compound;
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery {
    uint64_t m_queryWords[4];
};

struct hknpAabbQuery : public hknpCollisionQuery {
    hkAabb m_aabb;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNoEarlyExitWrapper {
        QUERY* m_query;
        hkAabb m_aabb;

        __forceinline AabbOverlapsNoEarlyExitWrapper(const hkAabb& aabb, QUERY& query)
            : m_query(&query)
        {
            m_aabb = aabb;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper);

    template <class TREE, class WRAPPER>
    static __forceinline void unary(const TREE& tree, WRAPPER& wrapper)
    {
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }

    template <class TREE, class QUERY>
    static void aabbOverlapsNearMiss(const TREE& tree, const hkAabb& aabb, QUERY& query, hkAabb& nearMissAabb);

    template <class TREE, class QUERY>
    static __forceinline void aabbOverlapsNoEarlyExit(const TREE& tree, const hkAabb& aabb, QUERY& query)
    {
        AabbOverlapsNoEarlyExitWrapper<QUERY> masterQuery(aabb, query);
        unary(tree, masterQuery);
    }
};

struct hknpDynamicCompoundShapeInternals {
    typedef hknpDynamicCompoundShape ShapeType;
};
class hknpStaticCompoundShapeInternals {
public:
    typedef hknpStaticCompoundShape ShapeType;
};

template <class INTERNALS>
struct hknpCompoundShapeInternals : public INTERNALS {
    typedef typename INTERNALS::ShapeType ShapeType;

    template <int FILTER>
    struct Accessor {
        const ShapeType* m_targetShape;
        const hknpShapeKeyMask* m_mask;

        __forceinline void initialize(const ShapeType& targetShape, const hknpShapeKeyMask* mask)
        {
            m_targetShape = &targetShape;
            m_mask = FILTER ? mask : nullptr;
        }
    };

    template <int FILTER, class COLLECTOR>
    struct AabbOverlaps : public Accessor<FILTER> {
        COLLECTOR* m_collector;
        hkAabb m_aabb;
        hknpCollisionQueryContext* m_queryContext;
        const hknpAabbQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;

        __forceinline void initialize(
            hknpCollisionQueryContext* queryContext,
            const hknpAabbQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo,
            const ShapeType& targetShape,
            const hknpShapeQueryInfo& targetShapeInfo,
            const hknpQueryFilterData& targetShapeFilterData,
            COLLECTOR* collector)
        {
            Accessor<FILTER>::initialize(targetShape, targetShapeInfo.m_shapeKeyMask);
            m_aabb = query.m_aabb;
            m_queryContext = queryContext;
            m_query = &query;
            m_queryShapeInfo = &queryShapeInfo;
            m_targetShapeInfo = &targetShapeInfo;
            m_targetShapeFilterData = &targetShapeFilterData;
            m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
            m_collector = collector;
        }
    };

    template <int FILTER, class COLLECTOR>
    static __forceinline void queryAabbImplInline(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const ShapeType& targetShape,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        COLLECTOR* collector,
        hkAabb* nearMissAabb)
    {
        AabbOverlaps<FILTER, COLLECTOR> cmpQuery;
        cmpQuery.initialize(queryContext, query, queryShapeInfo, targetShape, targetShapeInfo, targetShapeFilterData, collector);
        if (nearMissAabb) {
            hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsNearMiss(
                targetShape.m_boundingVolumeData->m_tree, cmpQuery.m_aabb, cmpQuery, *nearMissAabb);
        } else {
            hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsNoEarlyExit(
                targetShape.m_boundingVolumeData->m_tree, cmpQuery.m_aabb, cmpQuery);
        }
    }

    template <int FILTER, class COLLECTOR>
    static void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const ShapeType& targetShape,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        COLLECTOR* collector,
        hkAabb* nearMissAabb);
};

// src: PC_PDB_2019 0x141542800
void hknpStaticCompoundShape::queryAabbImpl(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hknpCollisionQueryCollector* collector,
    hkAabb* nmpInOut) const
{
    if (targetShapeInfo.m_shapeKeyMask) {
        hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::queryAabbImplInline<1, hknpCollisionQueryCollector >(
            queryContext, query, queryShapeInfo, *this, targetShapeInfo, targetShapeFilterData, collector, nmpInOut);
    } else {
        hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::queryAabbImplInline<0, hknpCollisionQueryCollector >(
            queryContext, query, queryShapeInfo, *this, targetShapeInfo, targetShapeFilterData, collector, nmpInOut);
    }
}
}   // namespace ns_hknpStaticCompoundShape_queryAabbImpl_hknpCollisionQueryCollector

// @f4 0x141542af0  Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape.cpp:105
namespace ns_hknpStaticCompoundShape_queryAabbImpl_hkArray {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int elemSize);
};

class hkLifoAllocator : public hkMemoryAllocator {
public:
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void* allocateFromNewSlab(int numBytes);
    void slowBlockFree(void* p, int numBytesAligned);

public:
    __forceinline void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }

    __forceinline void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize &&
            static_cast<char*>(p) + numBytes == m_cur &&
            m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {};
    __forceinline hkMemoryAllocator& get() const;
};

extern "C" hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get() const
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase()
        : m_data(nullptr), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000u))
    {
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline hkArray() : hkArrayBase<T>() {}
    __forceinline ~hkArray()
    {
        int capFlags = this->m_capacityAndFlags;
        this->m_size = 0;
        if (capFlags >= 0) {
            Allocator().get().bufFree(this->m_data, (capFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
    }
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    T* m_localMemory;
    int m_initialCapacity;

    __forceinline explicit hkLocalArray(int capacity)
        : hkArray<T, hkContainerHeapAllocator>(), m_initialCapacity(capacity)
    {
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(alloc->fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        alloc->fastBlockFree(localMem, bytes);
    }
};

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    __forceinline void operator=(const hkSimdFloat32& o) { m_real = o.m_real; }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;

    __forceinline void operator=(const hkAabb& other)
    {
        m_min.m_quad = other.m_min.m_quad;
        m_max.m_quad = other.m_max.m_quad;
    }
    __forceinline void getCenter(hkVector4f& c) const
    {
        c.m_quad = _mm_mul_ps(_mm_add_ps(m_min.m_quad, m_max.m_quad), g_vectorfConstants_18_m128_f32_0);
    }
    __forceinline void getHalfExtents(hkVector4f& he) const
    {
        he.m_quad = _mm_mul_ps(_mm_sub_ps(m_max.m_quad, m_min.m_quad), g_vectorfConstants_18_m128_f32_0);
    }
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
}

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
    __forceinline T operator->() const { return m_storage; }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hknpBody;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject {
public:
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;
    uint64_t m_shapeTail;
};

namespace hkcdStaticTree {
    class DynamicStorage6 {};
    template <class STORAGE>
    struct Tree {
        struct Slot {
            hkVector4f m_vecs[3];
        };
    };
}

struct hknpDynamicCompoundShapeTree {
    typedef uint16_t NodeHandle;
    uint64_t m_treeWords[5];
};

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> {
    typedef Slot NodeHandle;
    uint64_t m_treeWords[5];
};

class hknpDynamicCompoundShapeData : public hkReferencedObject {
public:
    hknpDynamicCompoundShapeTree m_tree;
};

class hknpStaticCompoundShapeData : public hkReferencedObject {
public:
    hknpStaticCompoundShapeTree m_tree;
};

struct hknpCompoundShapeBody {
    uint64_t m_compoundWords[18];
};

class hknpDynamicCompoundShape : public hknpShape {
public:
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    hknpCompoundShapeBody m_compound;
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
};

class hknpStaticCompoundShape : public hknpShape {
public:
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    hknpCompoundShapeBody m_compound;
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery {
    uint64_t m_queryWords[4];
};

struct hknpAabbQuery : public hknpCollisionQuery {
    hkAabb m_aabb;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNoEarlyExitWrapper {
        QUERY* m_query;
        hkAabb m_aabb;

        __forceinline AabbOverlapsNoEarlyExitWrapper(const hkAabb& aabb, QUERY& query)
            : m_query(&query)
        {
            m_aabb = aabb;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper);

    template <class TREE, class WRAPPER>
    static __forceinline void unary(const TREE& tree, WRAPPER& wrapper)
    {
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }

    template <class TREE, class QUERY>
    static void aabbOverlapsNearMiss(const TREE& tree, const hkAabb& aabb, QUERY& query, hkAabb& nearMissAabb);

    template <class TREE, class QUERY>
    static __forceinline void aabbOverlapsNoEarlyExit(const TREE& tree, const hkAabb& aabb, QUERY& query)
    {
        AabbOverlapsNoEarlyExitWrapper<QUERY> masterQuery(aabb, query);
        unary(tree, masterQuery);
    }
};

struct hknpDynamicCompoundShapeInternals {
    typedef hknpDynamicCompoundShape ShapeType;
};
class hknpStaticCompoundShapeInternals {
public:
    typedef hknpStaticCompoundShape ShapeType;
};

template <class INTERNALS>
struct hknpCompoundShapeInternals : public INTERNALS {
    typedef typename INTERNALS::ShapeType ShapeType;

    template <int FILTER>
    struct Accessor {
        const ShapeType* m_targetShape;
        const hknpShapeKeyMask* m_mask;

        __forceinline void initialize(const ShapeType& targetShape, const hknpShapeKeyMask* mask)
        {
            m_targetShape = &targetShape;
            m_mask = FILTER ? mask : nullptr;
        }
    };

    template <int FILTER, class COLLECTOR>
    struct AabbOverlaps : public Accessor<FILTER> {
        COLLECTOR* m_collector;
        hkAabb m_aabb;
        hknpCollisionQueryContext* m_queryContext;
        const hknpAabbQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;

        __forceinline void initialize(
            hknpCollisionQueryContext* queryContext,
            const hknpAabbQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo,
            const ShapeType& targetShape,
            const hknpShapeQueryInfo& targetShapeInfo,
            const hknpQueryFilterData& targetShapeFilterData,
            COLLECTOR* collector)
        {
            Accessor<FILTER>::initialize(targetShape, targetShapeInfo.m_shapeKeyMask);
            m_aabb = query.m_aabb;
            m_queryContext = queryContext;
            m_query = &query;
            m_queryShapeInfo = &queryShapeInfo;
            m_targetShapeInfo = &targetShapeInfo;
            m_targetShapeFilterData = &targetShapeFilterData;
            m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
            m_collector = collector;
        }
    };

    template <int FILTER, class COLLECTOR>
    static __forceinline void queryAabbImplInline(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const ShapeType& targetShape,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        COLLECTOR* collector,
        hkAabb* nearMissAabb)
    {
        AabbOverlaps<FILTER, COLLECTOR> cmpQuery;
        cmpQuery.initialize(queryContext, query, queryShapeInfo, targetShape, targetShapeInfo, targetShapeFilterData, collector);
        if (nearMissAabb) {
            hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsNearMiss(
                targetShape.m_boundingVolumeData->m_tree, cmpQuery.m_aabb, cmpQuery, *nearMissAabb);
        } else {
            hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsNoEarlyExit(
                targetShape.m_boundingVolumeData->m_tree, cmpQuery.m_aabb, cmpQuery);
        }
    }

    template <int FILTER, class COLLECTOR>
    static void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const ShapeType& targetShape,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        COLLECTOR* collector,
        hkAabb* nearMissAabb);
};

// src: PC_PDB_2019 0x141542af0
void hknpStaticCompoundShape::queryAabbImpl(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkArray<unsigned int, hkContainerHeapAllocator>* hits,
    hkAabb* nmpInOut) const
{
    if (targetShapeInfo.m_shapeKeyMask) {
        hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::queryAabbImplInline<1, hkArray<unsigned int, hkContainerHeapAllocator> >(
            queryContext, query, queryShapeInfo, *this, targetShapeInfo, targetShapeFilterData, hits, nmpInOut);
    } else {
        hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::queryAabbImplInline<0, hkArray<unsigned int, hkContainerHeapAllocator> >(
            queryContext, query, queryShapeInfo, *this, targetShapeInfo, targetShapeFilterData, hits, nmpInOut);
    }
}
}   // namespace ns_hknpStaticCompoundShape_queryAabbImpl_hkArray

// @f4 0x141542e30  Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape.cpp:158
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpStaticCompoundShape_castShapeImpl {

#define HK_DISABLE_MATH_CONSTRUCTORS

// Private stand-ins for the hknp types the compound shape cast touches (layouts from the 2019 PDB).
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;

// Per-thread Havok timer stream (hkMonitorStream::m_instance is a thread-local slot).
extern unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        __forceinline void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static __forceinline hkMonitorStream* getInstancePtr() { return (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance); }
    __forceinline hkBool32 memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* end) { m_end = end; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};


// Scoped timer: begins a "Tt" block on construction and closes it with "Et" on destruction.
class hkTimeBlock
{
public:
    __forceinline hkTimeBlock(const char* name) : m_stream(hkMonitorStream::getInstancePtr())
    {
        if (m_stream->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)m_stream->getEnd();
            h->m_commandAndMonitor = name;
            h->setTime();
            m_stream->setEnd((char*)(h + 1));
        }
    }
    __forceinline ~hkTimeBlock()
    {
        if (m_stream->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)m_stream->getEnd();
            h->m_commandAndMonitor = "Et";
            h->setTime();
            m_stream->setEnd((char*)(h + 1));
        }
    }
    hkMonitorStream* m_stream;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_size;
};

class hkRefCountedProperties;
class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    hkUint32 m_memSizeAndFlags;
    hkUint32 m_referenceCount;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    hkUint64 unk28;
};

class hknpCompoundShape : public hknpShape
{
public:
    hkUint64 unk30;
    hkUint64 unk38;
    hkUint64 unk40;
    hkUint64 unk48;
    hkUint64 unk50;
    hkUint64 unk58;
    hkUint64 unk60;
    hkUint64 unk68;
    hkUint64 unk70;
    hkUint64 unk78;
    hkUint64 unk80;
    hkUint64 unk88;
    hkUint64 unk90;
    hkUint64 unk98;
    hkUint64 unkA0;
    hkUint64 unkA8;
    hkUint64 unkB0;
    hkUint64 unkB8;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    __forceinline void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction)
    {
        hkVector4f dir;
        dir.setXYZ_W(direction, hkVector4f::getConstant<HK_QUADREAL_1>());
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f invDir;
        invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        invDir.setInt24W(dir.greaterEqualZero().getMask(hkVector4ComparisonMask::MASK_XYZ));
        m_direction = dir;
        m_origin = origin;
        m_invDirection = invDir;
    }

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpStaticCompoundShapeTree
{
    hkUint64 unk00;
};

struct hknpStaticCompoundShapeData
{
    void* unk00;
    hkUint64 unk08;
    hknpStaticCompoundShapeTree m_aabbTree;
};

class hknpStaticCompoundShape : public hknpCompoundShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);

    hknpStaticCompoundShapeData* m_boundingVolumeData;
    hkUint64 unkC8;
};

class hknpStaticCompoundShapeInternals
{
public:
    typedef hknpStaticCompoundShape CompoundShape;
    typedef hknpStaticCompoundShapeTree Tree;

    static __forceinline const Tree& getTree(const CompoundShape& shape) { return shape.m_boundingVolumeData->m_aabbTree; }
};

namespace hkcdTreeQueriesStacks
{
struct Dynamic
{
};
}

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename QUERY>
    static void aabbCastExternal(const TREE& tree, const hkcdRay& ray, const hkVector4f& halfExtents, QUERY& query);
};

template <typename INTERNALS>
struct hknpCompoundShapeInternals : INTERNALS
{
    typedef typename INTERNALS::CompoundShape CompoundShape;

    template <int USE_INSTANCE_FILTER>
    struct ShapeCast
    {
        __forceinline void initialize(const CompoundShape* compoundShape, const hknpShapeKeyMask* shapeKeyMask,
            hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery* query,
            const hknpShapeQueryInfo* queryShapeInfo, const hknpQueryFilterData* targetShapeFilterData,
            const hknpShapeQueryInfo* targetShapeInfo, bool queryAndTargetSwapped,
            hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
        {
            m_compoundShape = compoundShape;
            m_shapeKeyMask = shapeKeyMask;
            m_queryContext = queryContext;
            m_query = query;
            m_queryShapeInfo = queryShapeInfo;
            m_targetShapeFilterData = targetShapeFilterData;
            m_targetShapeInfo = targetShapeInfo;
            m_shapeTagCodec = queryContext->m_shapeTagCodec;
            m_queryAndTargetSwapped = queryAndTargetSwapped;
            m_collector = collector;
            m_startCollector = startCollector;
        }

        const CompoundShape* m_compoundShape;
        const hknpShapeKeyMask* m_shapeKeyMask;
        hknpCollisionQueryContext* m_queryContext;
        const hknpShapeCastQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;
        hknpCollisionQueryCollector* m_startCollector;
    };

    template <int USE_INSTANCE_FILTER>
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const CompoundShape& targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

template <typename INTERNALS>
template <int USE_INSTANCE_FILTER>
__forceinline void hknpCompoundShapeInternals<INTERNALS>::castShapeImpl(
    hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const CompoundShape& targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    hkTimeBlock timeBlock("TtCompoundCastShape");

    hkTransformf queryToTargetWithScale;
    {
        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
        queryToTargetWithScale.getColumn(0).setMul(queryToTarget.getColumn(0), queryShapeInfo.m_shapeScale.getComponent<0>());
        queryToTargetWithScale.getColumn(1).setMul(queryToTarget.getColumn(1), queryShapeInfo.m_shapeScale.getComponent<1>());
        queryToTargetWithScale.getColumn(2).setMul(queryToTarget.getColumn(2), queryShapeInfo.m_shapeScale.getComponent<2>());
        queryToTargetWithScale.getColumn(3).setAdd(queryToTarget.getColumn(3), queryShapeInfo.m_shapeScaleOffset);
    }

    hkAabb localQueryAabb;
    query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);

    hkSimdFloat32 aabbExpansion;
    aabbExpansion.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::fromFloat(query.m_startTolerance));
    localQueryAabb.expandBy(aabbExpansion);

    {
        hkVector4f rayStart;
        localQueryAabb.getCenter(rayStart);
        hkcdRay localRay;
        localRay.setOriginDirection(rayStart, query.m_ray.m_direction);

        hkVector4f localQueryAabbHalfExtents;
        localQueryAabb.getHalfExtents(localQueryAabbHalfExtents);

        ShapeCast<USE_INSTANCE_FILTER> cmpQuery;
        cmpQuery.initialize(&targetShape, targetShapeInfo.m_shapeKeyMask, queryContext, &query, &queryShapeInfo,
            &targetShapeFilterData, &targetShapeInfo, queryAndTargetSwapped, collector, startCollector);

        hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbCastExternal(
            getTree(targetShape), localRay, localQueryAabbHalfExtents, cmpQuery);
    }

}

// src: PC_PDB_2019 0x141542e30
void hknpStaticCompoundShape::castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    const hknpStaticCompoundShape* compoundShape = static_cast<const hknpStaticCompoundShape*>(targetShape);
    if (targetShapeInfo.m_shapeKeyMask)
    {
        hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::castShapeImpl<1>(queryContext, query,
            queryShapeInfo, *compoundShape, targetShapeFilterData, targetShapeInfo, queryAndTargetSwapped, collector,
            startCollector);
    }
    else
    {
        hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::castShapeImpl<0>(queryContext, query,
            queryShapeInfo, *compoundShape, targetShapeFilterData, targetShapeInfo, queryAndTargetSwapped, collector,
            startCollector);
    }
}
}   // namespace ns_hknpStaticCompoundShape_castShapeImpl
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141546160  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:250
namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpStaticCompoundShape {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct hkAabb {
    __m128 lower;
    __m128 upper;
};

struct Query {
    void* argument;
    hkAabb first;
    hkAabb second;
};

struct Owner;

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 48 + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * 48 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 48);
        }
    }
};

void hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_hkcdStaticTree_Tree_hknpStaticCompoundShape(Owner* owner, LocalArray* array, Query* query);

void hkcdTreeQueries_aabbOverlapsNearMiss_hknpStaticCompoundShapeTree(Owner* tree, const hkAabb* aabb, void* query, hkAabb* nearMissAabb)
{
    Query masterQuery = { query, *aabb, *nearMissAabb };
    {
        LocalArray array(64);
        hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_hkcdStaticTree_Tree_hknpStaticCompoundShape(tree, &array, &masterQuery);
    }
    nearMissAabb->lower = masterQuery.second.lower;
    nearMissAabb->upper = masterQuery.second.upper;
}

}   // namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpStaticCompoundShape

// @f4 0x141546c60  Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:1109
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompoundShapeInternals_calcAabbImpl_hknpStaticCompoundShapeInternals {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
#pragma pack(push, 2)
    struct Codec3Axis6
    {
        union
        {
            hkUint32 uiUnknown00;  // meaning unknown
            struct
            {
                hkUint16 uiUnknown00;  // meaning unknown
                hkUint8 uiUnknown02;  // meaning unknown
                hkUint8 uiUnknown03;  // meaning unknown
            } uiUnknown00Bytes;
        };
        hkUint16 uiUnknown04;  // meaning unknown
    };

#pragma pack(pop)

    template<class NODE>
    struct DynamicStorage
    {
        hkArray<NODE> uiUnknown00;  // meaning unknown
        hkAabb uiUnknown10;  // meaning unknown
    };

    class DynamicStorage6 : public DynamicStorage<Codec3Axis6>
    {
    };

    template<class STORAGE>
    struct Tree : STORAGE
    {
        struct Slot
        {
            hkAabb uiUnknown00;  // meaning unknown
            int uiUnknown20;  // meaning unknown
        };

        struct NodeContext : Slot
        {
            const Codec3Axis6* m_node;
        };
    };
};

struct hknpStaticCompoundShapeTree : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
};

class hknpStaticCompoundShapeData : public hkReferencedObject
{
public:
    hknpStaticCompoundShapeTree uiUnknown10;  // meaning unknown
};

class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

template<class T>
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

struct hknpShapeInstance
{
    hkTransformf m_transform;
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

template<class T, class ID, int BLOCK_SIZE, class OPERATIONS>
struct hkFreeListArray
{
    hkArray<T> uiUnknown00;  // meaning unknown
    int uiUnknown10;  // meaning unknown
};

struct hknpShapeSignals
{
    void* uiUnknown00;  // meaning unknown
    void* uiUnknown08;  // meaning unknown
};

class hknpCompoundShape : public hknpCompositeShape
{
public:
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};

class hknpStaticCompoundShape : public hknpCompoundShape
{
public:
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

class hknpStaticCompoundShapeInternals;

template<class T>
struct hknpCompoundShapeInternals
{
    template<class TREE>
    static void calcAabbImpl(const hknpStaticCompoundShape* shape, hkAabb& aabbOut);
};

extern const char str_The_compound_shape_at_0x_p_has_no_enable[];
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;
extern const char str_The_compound_shape_at_0x_p_has_no_instan[];

// src: PC_PDB_2019 0x141546c60
template<> template<>
void hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::calcAabbImpl<hknpStaticCompoundShapeTree>(
    const hknpStaticCompoundShape* shape, hkAabb& aabbOut)
{
    typedef hknpStaticCompoundShapeTree::NodeContext NodeContext;
    const hkLong instanceStride = 128;

    aabbOut.setEmpty();
    const hknpStaticCompoundShapeTree& tree = shape->m_boundingVolumeData->uiUnknown10;
    if (tree.uiUnknown00.getSize() != 0)
    {
        hkInplaceArray<NodeContext, 32> stack;
        NodeContext& root = stack.expandOne();
        root.uiUnknown00 = tree.uiUnknown10;
        root.uiUnknown20 = 0;
        root.m_node = &tree.uiUnknown00[0];
        do
        {
            NodeContext node = stack.back();
            stack.popBack();
            if ((node.m_node->uiUnknown00Bytes.uiUnknown03 & 0x80) != 0)
            {
                NodeContext* children = stack.expandBy(2);
                children[0].uiUnknown20 = node.uiUnknown20 + 1;
                const int childOffset = ((node.m_node->uiUnknown00Bytes.uiUnknown03 & 0x7f) << 16)
                    | node.m_node->uiUnknown04;
                children[1].uiUnknown20 = node.uiUnknown20 + childOffset * 2;
                children[0].m_node = &tree.uiUnknown00[children[0].uiUnknown20];
                children[1].m_node = &tree.uiUnknown00[children[1].uiUnknown20];

                hkVector4f scale;
                scale.setSub(node.uiUnknown00.m_max, node.uiUnknown00.m_min);
                scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

                hkIntVector packed0;
                packed0.load<1>(&children[0].m_node->uiUnknown00);
                hkIntVector zero;
                zero.setZero();
                packed0.setCombineHead8To16(zero, packed0);
                packed0.setCombineHead16To32(zero, packed0);
                hkIntVector packed1;
                packed1.load<1>(&children[1].m_node->uiUnknown00);
                packed1.setCombineHead8To16(zero, packed1);
                packed1.setCombineHead16To32(zero, packed1);

                hkIntVector high0, low0, high1, low1;
                low1.setAnd(packed1, hkcdStaticTree_Codec3Axis_v_mask);
                high0.setShiftRight32<4>(packed0);
                low0.setAnd(packed0, hkcdStaticTree_Codec3Axis_v_mask);
                high1.setShiftRight32<4>(packed1);
                hkVector4f high0F, low0F, high1F, low1F;
                high0.convertS32ToF32(high0F);
                low0.convertS32ToF32(low0F);
                high1.convertS32ToF32(high1F);
                low1.convertS32ToF32(low1F);
                high0F.mul(high0F);
                high1F.mul(high1F);
                low0F.mul(low0F);
                low1F.mul(low1F);
                children[0].uiUnknown00.m_min.setAddMul(node.uiUnknown00.m_min, high0F, scale);
                children[0].uiUnknown00.m_max.setSubMul(node.uiUnknown00.m_max, low0F, scale);
                children[1].uiUnknown00.m_min.setAddMul(node.uiUnknown00.m_min, high1F, scale);
                children[1].uiUnknown00.m_max.setSubMul(node.uiUnknown00.m_max, low1F, scale);
            }
            else
            {
                const hkInt16 instanceIndex = static_cast<hkInt16>(node.m_node->uiUnknown04);
                const hknpShapeInstance* instance = hkAddByteOffsetConst(
                    shape->m_instances.uiUnknown00.begin(), instanceIndex * instanceStride);
                const hkVector4f& firstColumn = instance->m_transform.getColumn<0>();
                const bool enabled = (static_cast<hkUint32>(firstColumn.getInt24W()) >> 6) & 1;
                if (enabled)
                {
                    aabbOut.includeAabb(node.uiUnknown00);
                }
            }
        } while (stack.getSize() != 0);

        if (aabbOut.isEmpty())
        {
            hkStringBuf str;
            str.printf(str_The_compound_shape_at_0x_p_has_no_enable, shape);
            hkVector4f center;
            const hkAabb& domain = tree.uiUnknown10;
            domain.getCenter(center);
            aabbOut.includePoint(center);
        }
    }
    else
    {
        hkStringBuf str;
        str.printf(str_The_compound_shape_at_0x_p_has_no_instan, shape);
        aabbOut.includePoint(hkVector4f::getZero());
    }
}
}   // namespace ns_hknpCompoundShapeInternals_calcAabbImpl_hknpStaticCompoundShapeInternals
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14154a9f0  Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:1181
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompoundShapeInternals_castShapeImpl_hknpStaticCompoundShapeInternals_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Private stand-ins for the hknp types the compound shape cast touches (layouts from the 2019 PDB).
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;

// Per-thread Havok timer stream (hkMonitorStream::m_instance is a thread-local slot).
extern unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        __forceinline void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static __forceinline hkMonitorStream* getInstancePtr() { return (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance); }
    __forceinline hkBool32 memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* end) { m_end = end; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};


// Scoped timer: begins a "Tt" block on construction and closes it with "Et" on destruction.
class hkTimeBlock
{
public:
    __forceinline hkTimeBlock(const char* name) : m_stream(hkMonitorStream::getInstancePtr())
    {
        if (m_stream->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)m_stream->getEnd();
            h->m_commandAndMonitor = name;
            h->setTime();
            m_stream->setEnd((char*)(h + 1));
        }
    }
    __forceinline ~hkTimeBlock()
    {
        if (m_stream->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)m_stream->getEnd();
            h->m_commandAndMonitor = "Et";
            h->setTime();
            m_stream->setEnd((char*)(h + 1));
        }
    }
    hkMonitorStream* m_stream;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_size;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    __forceinline void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction)
    {
        hkVector4f dir;
        dir.setXYZ_W(direction, hkVector4f::getConstant<HK_QUADREAL_1>());
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f invDir;
        invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        invDir.setInt24W(dir.greaterEqualZero().getMask(hkVector4ComparisonMask::MASK_XYZ));
        m_direction = dir;
        m_origin = origin;
        m_invDirection = invDir;
    }

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

// A transform with the query shape's scale baked into its rotation columns.
struct hknpTransformWithScale
{
    __forceinline void setTransformWithScale(const hkTransformf& t, hkVector4fParameter scale, hkVector4fParameter offset)
    {
        m_transform.getColumn(0).setMul(t.getColumn(0), scale.getComponent<0>());
        m_transform.getColumn(1).setMul(t.getColumn(1), scale.getComponent<1>());
        m_transform.getColumn(3).setAdd(t.getColumn(3), offset);
        m_transform.getColumn(2).setMul(t.getColumn(2), scale.getComponent<2>());
    }

    __forceinline operator const hkTransformf&() const { return m_transform; }

    hkTransformf m_transform;
};

// Q14: hkTransformf::_setMulInverseMul (Havok 2014.1 hkTransformf.inl) written out, with the rotation copied for the
// translation part: the copy decides the register choice of the inlined translation rotate (found by the permuter).
__forceinline void _setMulInverseMul(hkTransformf& out, const hkTransformf& bTa, const hkTransformf& bTc)
{
    int i = 3;
    do
    {
        out.getColumn(i)._setRotatedInverseDir(bTa.getRotation(), bTc.getColumn(i));
    } while (--i >= 0);
    hkVector4f h;
    h.setSub(bTc.getTranslation(), bTa.getTranslation());
    hkRotationf rotation = bTa.getRotation();
    out.getTranslation()._setRotatedInverseDir(rotation, h);
}

struct hknpStaticCompoundShapeTree
{
    hkUint8 m_storage[0x40];
};

struct hknpStaticCompoundShapeData
{
    hkUint8 m_pad0[0x10];
    hknpStaticCompoundShapeTree m_aabbTree;
};

class hknpStaticCompoundShape
{
public:
    hkUint8 m_pad0[0xc0];
    hknpStaticCompoundShapeData* m_boundingVolumeData;
    hkUint8 m_padC8[0x8];
};

class hknpStaticCompoundShapeInternals
{
public:
    typedef hknpStaticCompoundShape CompoundShape;
    typedef hknpStaticCompoundShapeTree Tree;

    static __forceinline const Tree& getTree(const CompoundShape& shape) { return shape.m_boundingVolumeData->m_aabbTree; }
};

namespace hkcdTreeQueriesStacks
{
struct Dynamic
{
};
}

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename QUERY>
    static void aabbCastExternal(const TREE& tree, const hkcdRay& ray, const hkVector4f& halfExtents, QUERY& query);
};

template <typename INTERNALS>
struct hknpCompoundShapeInternals : INTERNALS
{
    typedef typename INTERNALS::CompoundShape CompoundShape;

    template <int USE_INSTANCE_FILTER>
    struct ShapeCast
    {
        __forceinline void initialize(const CompoundShape* compoundShape, const hknpShapeKeyMask* shapeKeyMask,
            hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery* query,
            const hknpShapeQueryInfo* queryShapeInfo, const hknpQueryFilterData* targetShapeFilterData,
            const hknpShapeQueryInfo* targetShapeInfo, bool queryAndTargetSwapped,
            hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
        {
            m_compoundShape = compoundShape;
            m_shapeKeyMask = shapeKeyMask;
            m_queryContext = queryContext;
            m_query = query;
            m_queryShapeInfo = queryShapeInfo;
            m_targetShapeFilterData = targetShapeFilterData;
            m_targetShapeInfo = targetShapeInfo;
            m_shapeTagCodec = queryContext->m_shapeTagCodec;
            m_queryAndTargetSwapped = queryAndTargetSwapped;
            m_collector = collector;
            m_startCollector = startCollector;
        }

        const CompoundShape* m_compoundShape;
        const hknpShapeKeyMask* m_shapeKeyMask;
        hknpCollisionQueryContext* m_queryContext;
        const hknpShapeCastQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;
        hknpCollisionQueryCollector* m_startCollector;
    };

    template <int USE_INSTANCE_FILTER>
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const CompoundShape& targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

// src: PC_PDB_2019 0x14154a9f0
// Builds on earlier contributors' 845-byte near misses of 2026-12-03 (frame blocks, ray setup, ShapeCast
// initialize, scoped timer object); port of the matched dynamic-compound twin 0x1415284f0.
// Matches without /EHsc (the game function has no exception frame).
template <>
template <>
void hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::castShapeImpl<1>(
    hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpStaticCompoundShape& targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    hkTimeBlock timeBlock("TtCompoundCastShape");

    hknpTransformWithScale queryToTargetWithScale;
    {
        hkTransformf queryToTarget;
        _setMulInverseMul(queryToTarget, *targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
        queryToTargetWithScale.setTransformWithScale(queryToTarget, queryShapeInfo.m_shapeScale, queryShapeInfo.m_shapeScaleOffset);
    }

    hkAabb localQueryAabb;
    query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);

    hkSimdFloat32 aabbExpansion;
    aabbExpansion.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::fromFloat(query.m_startTolerance));
    localQueryAabb.expandBy(aabbExpansion);

    {
        hkVector4f rayStart;
        localQueryAabb.getCenter(rayStart);
        hkcdRay localRay;
        localRay.setOriginDirection(rayStart, query.m_ray.m_direction);

        hkVector4f localQueryAabbHalfExtents;
        localQueryAabb.getHalfExtents(localQueryAabbHalfExtents);

        ShapeCast<1> cmpQuery;
        cmpQuery.initialize(&targetShape, targetShapeInfo.m_shapeKeyMask, queryContext, &query, &queryShapeInfo,
            &targetShapeFilterData, &targetShapeInfo, queryAndTargetSwapped, collector, startCollector);

        hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbCastExternal(
            getTree(targetShape), localRay, localQueryAabbHalfExtents, cmpQuery);
    }

}
}   // namespace ns_hknpCompoundShapeInternals_castShapeImpl_hknpStaticCompoundShapeInternals_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14154b090  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:433
namespace ns_hkcdTreeQueries_closest_hknpStaticCompoundShapeTree_1 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int elemSize);
};

class hkLifoAllocator : public hkMemoryAllocator {
public:
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void* allocateFromNewSlab(int numBytes);
    void slowBlockFree(void* p, int numBytesAligned);

public:
    __forceinline void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }

    __forceinline void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize &&
            static_cast<char*>(p) + numBytes == m_cur &&
            m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {};
    __forceinline hkMemoryAllocator& get() const;
};

extern "C" hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get() const
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase()
        : m_data(nullptr), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000u))
    {
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline hkArray() : hkArrayBase<T>() {}
    __forceinline ~hkArray()
    {
        int capFlags = this->m_capacityAndFlags;
        this->m_size = 0;
        if (capFlags >= 0) {
            Allocator().get().bufFree(this->m_data, (capFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
    }
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    T* m_localMemory;
    int m_initialCapacity;

    __forceinline explicit hkLocalArray(int capacity)
        : hkArray<T, hkContainerHeapAllocator>(), m_initialCapacity(capacity)
    {
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(alloc->fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        alloc->fastBlockFree(localMem, bytes);
    }
};

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    __forceinline void operator=(const hkSimdFloat32& o) { m_real = o.m_real; }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;

    __forceinline void operator=(const hkAabb& other)
    {
        m_min.m_quad = other.m_min.m_quad;
        m_max.m_quad = other.m_max.m_quad;
    }
    __forceinline void getCenter(hkVector4f& c) const
    {
        c.m_quad = _mm_mul_ps(_mm_add_ps(m_min.m_quad, m_max.m_quad), g_vectorfConstants_18_m128_f32_0);
    }
    __forceinline void getHalfExtents(hkVector4f& he) const
    {
        he.m_quad = _mm_mul_ps(_mm_sub_ps(m_max.m_quad, m_min.m_quad), g_vectorfConstants_18_m128_f32_0);
    }
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
}

namespace hkcdStaticTree { class DynamicStorage6 {}; template <class S> struct Tree { struct Slot { hkVector4f m_vecs[3]; }; }; }
struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> { typedef Slot NodeHandle; };
template <class I> struct hknpCompoundShapeInternals { template <int F> struct ClosestPointsToConvexQuery {}; };

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct ClosestFromAabbWrapper {
        QUERY* m_query;
        hkAabb m_aabb;
        hkVector4f m_center;
        hkVector4f m_halfExtents;
        hkSimdFloat32 m_bestDistanceSquared;
        uint32_t m_hasHit;

        __forceinline ClosestFromAabbWrapper(const hkAabb& aabb, QUERY& query, const hkSimdFloat32& initDistSq)
            : m_query(&query), m_hasHit(0)
        {
            aabb.getCenter(m_center);
            aabb.getHalfExtents(m_halfExtents);
            m_aabb = aabb;
            m_bestDistanceSquared = initDistSq;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper);

    template <class TREE, class WRAPPER>
    static __forceinline void unary(const TREE& tree, WRAPPER& wrapper)
    {
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }

    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(
        const TREE& tree,
        const hkAabb& aabb,
        QUERY& query,
        const hkSimdFloat32& initialDistanceSquared);
};

// src: PC_PDB_2019 0x14154b090
template <>
template <>
hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest<
    hknpStaticCompoundShapeTree,
    hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1> >(
    const hknpStaticCompoundShapeTree& tree,
    const hkAabb& aabb,
    hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1>& query,
    const hkSimdFloat32& initialDistanceSquared)
{
    ClosestFromAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1> > masterQuery(aabb, query, initialDistanceSquared);
    unary(tree, masterQuery);
    return masterQuery.m_bestDistanceSquared;
}
}   // namespace ns_hkcdTreeQueries_closest_hknpStaticCompoundShapeTree_1

// @f4 0x14154b230  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:433
namespace ns_hkcdTreeQueries_closest_hknpStaticCompoundShapeTree_hknpStaticCompoundShapeInternals {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int elemSize);
};

class hkLifoAllocator : public hkMemoryAllocator {
public:
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void* allocateFromNewSlab(int numBytes);
    void slowBlockFree(void* p, int numBytesAligned);

public:
    __forceinline void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }

    __forceinline void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize &&
            static_cast<char*>(p) + numBytes == m_cur &&
            m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {};
    __forceinline hkMemoryAllocator& get() const;
};

extern "C" hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get() const
{
    return hkContainerHeapAllocator_s_alloc;
}


template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline hkArray() : hkArrayBase<T>() {}
    __forceinline ~hkArray()
    {
        int capFlags = this->m_capacityAndFlags;
        this->m_size = 0;
        if (capFlags >= 0) {
            Allocator().get().bufFree(this->m_data, (capFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
    }
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    T* m_localMemory;
    int m_initialCapacity;

    __forceinline explicit hkLocalArray(int capacity)
        : hkArray<T, hkContainerHeapAllocator>(), m_initialCapacity(capacity)
    {
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(alloc->fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        alloc->fastBlockFree(localMem, bytes);
    }
};

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    __forceinline void operator=(const hkSimdFloat32& o) { m_real = o.m_real; }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;

    __forceinline void operator=(const hkAabb& other)
    {
        m_min.m_quad = other.m_min.m_quad;
        m_max.m_quad = other.m_max.m_quad;
    }
    __forceinline void getCenter(hkVector4f& c) const
    {
        c.m_quad = _mm_mul_ps(_mm_add_ps(m_min.m_quad, m_max.m_quad), g_vectorfConstants_18_m128_f32_0);
    }
    __forceinline void getHalfExtents(hkVector4f& he) const
    {
        he.m_quad = _mm_mul_ps(_mm_sub_ps(m_max.m_quad, m_min.m_quad), g_vectorfConstants_18_m128_f32_0);
    }
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
}

namespace hkcdStaticTree { class DynamicStorage6 {}; template <class S> struct Tree { struct Slot { hkVector4f m_vecs[3]; }; }; }
struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> { typedef Slot NodeHandle; };
template <class I> struct hknpCompoundShapeInternals { template <int F> struct ClosestPointsToConvexQuery {}; };

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct ClosestFromAabbWrapper {
        QUERY* m_query;
        hkAabb m_aabb;
        hkVector4f m_center;
        hkVector4f m_halfExtents;
        hkSimdFloat32 m_bestDistanceSquared;
        uint32_t m_hasHit;

        __forceinline ClosestFromAabbWrapper(const hkAabb& aabb, QUERY& query, const hkSimdFloat32& initDistSq)
            : m_query(&query), m_hasHit(0)
        {
            aabb.getCenter(m_center);
            aabb.getHalfExtents(m_halfExtents);
            m_aabb = aabb;
            m_bestDistanceSquared = initDistSq;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper);

    template <class TREE, class WRAPPER>
    static __forceinline void unary(const TREE& tree, WRAPPER& wrapper)
    {
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }

    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(
        const TREE& tree,
        const hkAabb& aabb,
        QUERY& query,
        const hkSimdFloat32& initialDistanceSquared);
};

// src: PC_PDB_2019 0x14154b230
template <>
template <>
hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest<
    hknpStaticCompoundShapeTree,
    hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<0> >(
    const hknpStaticCompoundShapeTree& tree,
    const hkAabb& aabb,
    hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<0>& query,
    const hkSimdFloat32& initialDistanceSquared)
{
    ClosestFromAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<0> > masterQuery(aabb, query, initialDistanceSquared);
    unary(tree, masterQuery);
    return masterQuery.m_bestDistanceSquared;
}
}   // namespace ns_hkcdTreeQueries_closest_hknpStaticCompoundShapeTree_hknpStaticCompoundShapeInternals

// @f4 0x141560bc0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpStaticCompoundShape_14 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
extern hkUint32 hkMonitorStream_m_instance;
extern const char str_Et[];
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];
}

class hknpShape;
class hknpCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpDynamicCompoundShapeInternals;
struct hknpCollisionQueryDispatcherBase;

struct hkMonitorStreamLite {
    struct Entry {
        const char* m_name;
        hkUint32 m_ticks;
        hkUint32 m_pad0c;
    };
    void* m_pad00;
    Entry* m_end;
    void* m_pad10;
    Entry* m_capacityEnd;
};

__forceinline void timerMark(hkMonitorStreamLite* ms, const char* name)
{
    if (ms->m_end < ms->m_capacityEnd) {
        hkMonitorStreamLite::Entry* e = ms->m_end;
        e->m_name = name;
        e->m_ticks = static_cast<hkUint32>(__rdtsc());
        ms->m_end = e + 1;
    }
}

struct hknpCollisionQueryType {
    enum Enum {
        QUERY_AABB = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        GET_CLOSEST_POINTS = 3
    };
};

typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;

    __forceinline hknpQueryFilterData()
        : m_materialId(0xffff)
        , m_collisionFilterInfo(0)
        , m_userData(0)
    {}
};

struct hknpShapeKeyPath {
    hkUint32 m_key;
    hkInt32 m_size;

    __forceinline hknpShapeKeyPath()
        : m_key(0xffffffffu)
        , m_size(0)
    {}

    __forceinline void appendSubKey(hkUint32 key, hkUint8 numBits) {
        const hkInt32 oldSize = m_size;
        const hkUint8 newSize = static_cast<hkUint8>(oldSize + numBits);
        __assume(newSize <= 32);
        m_key = (((key + 1) << static_cast<hkUint8>(32 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[oldSize]);
        m_size += numBits;
    }
};

class hknpBody;

struct hknpShapeKeyMask {
    void* m_vtable;
    hkUint64 m_pad08;
    hknpShapeKeyMask** m_childMasks;
    hkUint64 m_pad18;
    const hkUint32* m_enabledBits;
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    hkUint32 m_parentShapeSize;
    hkUint32 m_f34;
    hkUint32 m_f38;
    hkUint32 m_pad3c;
    hkVector4f m_v40;
    hkVector4f m_v50;

    __forceinline hknpShapeQueryInfo()
        : m_shapeKeyPath()
    {}

    __forceinline hknpShapeQueryInfo& operator=(const hknpShapeQueryInfo& o) {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = nullptr;
        m_f34 = o.m_f34;
        m_f38 = o.m_f38;
        m_v40 = o.m_v40;
        m_v50 = o.m_v50;
        m_parentShapeSize = o.m_parentShapeSize;
        return *this;
    }
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hkUint8 m_pad19[7];
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    __forceinline void setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction) {
        hkVector4f d;
        d.setXYZ_W(direction, fraction);
        d.zeroIfTrue(d.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
        inv.setInt24W(d.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_direction = d;
        m_invDirection = inv;
    }
};

struct hknpRayCastQuery : public hknpCollisionQuery {
    hkcdRay m_ray;
    hkVector4f m_v50;
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        hkUint32 m_pad2c;
        const hknpShape* m_shape;
    };

    virtual void vslot4() = 0;
    virtual bool isCollisionEnabled(
        hknpCollisionQueryType::Enum queryType,
        bool queryAndTargetSwapped,
        const FilterInput& inputA,
        const FilterInput& inputB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* shape,
        hknpQueryFilterData* filterData) const = 0;
    virtual void decode(
        hkUint16 shapeTag,
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* parentShape,
        hkUint32 shapeKey,
        const hknpShape* shape,
        hknpQueryFilterData* dataOut) const = 0;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;
    virtual void addHit(const void* hit) = 0;
    virtual bool hasHit() const = 0;

    hkInt32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

class hknpShape : public hkReferencedObject {
public:
    virtual int getType() const = 0;
    virtual int calcSize() const = 0;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const = 0;
    virtual void* getMutationSignals() = 0;
    virtual int getNumberOfSupportVertices() const = 0;
    virtual const void* getSupportVertices(void*, int) const = 0;
    virtual void getSupportingVertex(const hkVector4f&, void*) const = 0;
    virtual void convertVertexIdsToVertices(const hkUint8*, int, void*) const = 0;
    virtual int getNumberOfFaces() const = 0;
    virtual void getFaceInfo(int, hkVector4f&, int&) const = 0;
    virtual int getFaceVertices(int, hkVector4f&, void*) const = 0;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const void*, bool, int, hkVector4f&, int&) const = 0;
    virtual float calcMinAngleBetweenFaces() const = 0;
    virtual void getSignedDistances(const void*, void*) const = 0;
    virtual int getSignedDistanceContacts(const void*, float, int, void*) const = 0;
    virtual hknpShapeKeyMask* createShapeKeyMask() const = 0;
    virtual int getShapeKeys(hkUint32*, int, hkUint32, const void*) const = 0;
    virtual int getLeafShapes(const hkUint32*, int, void*) const = 0;
    virtual void castRayImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const = 0;

    hkUint8 m_flags;
    hkUint8 m_type;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
};

struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_pad5c[0x24];

    __forceinline hkUint32 getFlags() const {
        return reinterpret_cast<const hkUint32*>(&m_transform)[3];
    }
};

class hknpCompoundShape : public hknpShape {
public:
    hkUint8 m_pad18[0x48];
    hknpShapeInstance* m_instances;
};

struct hknpCompoundShapeRayCastChildCollector {
    void* m_vtable;
    hkInt32 m_hints;
    hkUint32 m_pad0c;
    hkSimdFloat32 m_earlyOutThreshold;
    hkVector4f m_scale;
    hkVector4f m_invScale;
    const hkTransformf* m_childToWorld;
    hknpCollisionQueryCollector* m_parentCollector;
};

namespace hkcdStaticTree {
class DynamicStorage6 {
public:
    struct Node {
        hkUint8 m_aabb[3];
        hkUint8 m_dataHi;
        hkUint16 m_dataLo;
    };
};

template <typename STORAGE>
struct Tree {
    struct Slot {
        hkUint32 m_data;
    };
    struct NodeContext {
        hkAabb m_aabb;
        hkInt32 m_index;
        hkUint32 m_pad24[3];
        const typename STORAGE::Node* m_node;
    };
    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

namespace hkcdDynamicTree {
struct DynamicStorage16 {
    struct Node {
        hkUint8 m_pad[0x1e];
        hkUint16 m_data;
    };
};

template <typename STORAGE>
struct Tree {
    struct NodeContext {
        hkAabb m_aabb;
        const typename STORAGE::Node* m_node;
    };
    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> {};
struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> {};

namespace hkcdTreeQueriesStacks {
template <int N, typename SLOT>
struct Dynamic {};
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <typename QUERY>
    struct RayCastWrapperExternal {
        QUERY* m_query;

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf) const;
    };

    template <typename QUERY>
    struct VisibilityWrapper {
        QUERY* m_query;
        hkUint8 m_pad08[0x38];
        hkBool m_keepGoing;

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline {
        template <typename TREE, typename STACK2, typename VISITOR>
        static void processLeaf(
            const TREE& tree,
            STACK2& stack,
            VISITOR& visitor,
            const typename TREE::NodeContext& leaf);
    };
};

template <typename Internals>
class hknpCompoundShapeInternals {
public:
    template <int N>
    struct RayCast {
        const hknpCompoundShape* m_shape;
        const hknpShapeKeyMask* m_shapeKeyMask;
        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
        hknpCompoundShapeRayCastChildCollector m_childCollector;

        template <typename NODE_CONTEXT>
        bool processLeaf(const NODE_CONTEXT& leaf, const hkcdRay& ray);
    };
};

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<1> StaticRayCast1;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0> StaticRayCast0;
typedef hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0> DynamicRayCast0;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext StaticNodeContext;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext DynamicNodeContext;

__forceinline void _mulTransformTransform(hkTransformf& out, const hkTransformf& a, const hkTransformf& b)
{
    const hkRotationf rot = a.getRotation();
    hkVector4f* dst = reinterpret_cast<hkVector4f*>(&out);
    const hkVector4f* src = reinterpret_cast<const hkVector4f*>(&b);
    for (int i = 3; i >= 0; i--) {
        dst[i]._setRotatedDir(rot, src[i]);
    }
    out.getTranslation().add(a.getTranslation());
}

template <typename RAYCAST>
__forceinline bool rayFilterAllows(
    RAYCAST* rc,
    const hknpQueryFilterData& filterData,
    hkUint32 shapeKey,
    const hknpShape* childShape)
{
    const hknpCollisionFilter* filter = rc->m_query->m_filter;
    if (filter == nullptr) {
        return true;
    }
    hknpCollisionFilter::FilterInput inputA;
    inputA.m_filterData = hknpQueryFilterData();
    inputA.m_filterData.m_materialId = rc->m_query->m_filterData.m_materialId;
    inputA.m_filterData.m_collisionFilterInfo = rc->m_query->m_filterData.m_collisionFilterInfo;
    inputA.m_filterData.m_userData = rc->m_query->m_filterData.m_userData;
    inputA.m_body = nullptr;
    inputA.m_rootShape = nullptr;
    inputA.m_parentShape = nullptr;
    inputA.m_shapeKey = 0xffffffffu;
    inputA.m_shape = nullptr;

    hknpCollisionFilter::FilterInput inputB;
    inputB.m_filterData = filterData;
    inputB.m_body = rc->m_targetShapeInfo->m_body;
    inputB.m_rootShape = rc->m_targetShapeInfo->m_rootShape;
    inputB.m_parentShape = rc->m_shape;
    inputB.m_shapeKey = shapeKey;
    inputB.m_shape = childShape;

    return filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, inputA, inputB);
}

template <bool USE_MASK, typename RAYCAST>
__forceinline void castRayIntoInstance(
    RAYCAST* rc,
    const hknpShapeInstance& instance,
    hkInt32 instanceId,
    const hknpShape* childShape,
    const hknpQueryFilterData& filterData,
    const hknpShapeKeyPath& path)
{
    const hkVector4f scale = instance.m_scale;
    hkVector4f invScale;
    invScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(scale);
    hkTransformf childToWorld;
    _mulTransformTransform(childToWorld, *rc->m_targetShapeInfo->m_shapeToWorld, instance.m_transform);
    const hknpRayCastQuery* query = rc->m_query;
    hknpCollisionQueryCollector* collector = rc->m_collector;
    hknpRayCastQuery localQuery = *query;

    hkVector4f localOrigin;
    {
        hkVector4f t0;
        t0.setSub(query->m_ray.m_origin, instance.m_transform.getTranslation());
        const hkMatrix3f& r = instance.m_transform.getRotation();
        hkVector4f c0 = r.getColumn<0>();
        hkVector4f c1 = r.getColumn<1>();
        hkVector4f c2 = r.getColumn<2>();
        const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
        c2.m_quad = ctmp;
        const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
        const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
        const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
        localOrigin.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0.m_quad, b0), _mm_mul_ps(c1.m_quad, b1)), _mm_mul_ps(b2, c2.m_quad));
    }
    localOrigin.mul(invScale);

    hkVector4f localDir;
    localDir._setRotatedInverseDir(instance.m_transform.getRotation(), query->m_ray.m_direction);
    localDir.mul(invScale);
    localQuery.m_ray.setDirection(localDir, collector->m_earlyOutThreshold);
    localQuery.m_ray.m_origin = localOrigin;
    hkTransformf identity;
    identity = *reinterpret_cast<const hkTransformf*>(&g_vectorfConstants[HK_QUADREAL_1000]);
    hknpShapeQueryInfo childInfo;
    childInfo = *rc->m_targetShapeInfo;
    childInfo.m_shapeToWorld = &identity;
    childInfo.m_parentShape = rc->m_shape;
    childInfo.m_shapeKeyPath = path;
    const hknpShapeKeyMask* childMask = (USE_MASK && rc->m_shapeKeyMask != nullptr) ? rc->m_shapeKeyMask->m_childMasks[instanceId] : nullptr;
    childInfo.m_shapeKeyMask = childMask;

    hknpCompoundShapeRayCastChildCollector& cc = rc->m_childCollector;
    cc.m_parentCollector = collector;
    cc.m_childToWorld = &childToWorld;
    cc.m_scale = scale;
    cc.m_invScale = invScale;
    cc.m_hints = collector->m_hints;
    cc.m_earlyOutThreshold = collector->m_earlyOutThreshold;

    childShape->castRayImpl(
        rc->m_queryContext,
        localQuery,
        filterData,
        childInfo,
        reinterpret_cast<hknpCollisionQueryCollector*>(&cc));
}

__forceinline hkInt32 readInstanceId(const StaticNodeContext& leaf) {
    const hkcdStaticTree::DynamicStorage6::Node* node = leaf.m_node;
    return (node->m_dataHi << 16) | node->m_dataLo;
}

__forceinline hkInt32 readInstanceId(const DynamicNodeContext& leaf) {
    return leaf.m_node->m_data;
}

template <bool USE_MASK>
__forceinline bool checkLeafMask(const hknpShapeKeyMask* leafMask, const StaticNodeContext& leaf) {
    if (USE_MASK && leafMask != nullptr) {
        const hkInt32 index = leaf.m_index;
        if (((leafMask->m_enabledBits[index / 32] >> (index % 32)) & 1) == 0) {
            return false;
        }
    }
    return true;
}

template <bool USE_MASK>
__forceinline bool checkLeafMask(const hknpShapeKeyMask* /*leafMask*/, const DynamicNodeContext& /*leaf*/) {
    return true;
}

struct ScopeTimer {
    hkMonitorStreamLite* m_ms;
    const char* m_endName;
    __forceinline ScopeTimer(hkMonitorStreamLite* ms, const char* s, const char* e) : m_ms(ms), m_endName(e) { timerMark(m_ms, s); }
    __forceinline ~ScopeTimer() { timerMark(m_ms, m_endName); }
};

template <bool USE_MASK, typename RAYCAST, typename NODE_CONTEXT>
__forceinline void processRayCastLeaf(RAYCAST* rc, const NODE_CONTEXT& leaf)
{
    if (!checkLeafMask<USE_MASK>(rc->m_shapeKeyMask, leaf)) {
        return;
    }

    const hkInt32 instanceId = readInstanceId(leaf);
    const hknpShapeInstance& instance = rc->m_shape->m_instances[static_cast<hkInt16>(instanceId)];
    if ((static_cast<hkUint8>(instance.getFlags() >> 6) & 1) == 0) {
        return;
    }

    {
    const hknpShape* childShape = instance.m_shape;
    hknpQueryFilterData filterData = *rc->m_targetShapeFilterData;
    hknpShapeKeyPath path = rc->m_targetShapeInfo->m_shapeKeyPath;
    path.appendSubKey(static_cast<hkUint32>(instanceId), rc->m_shape->m_numShapeKeyBits);

    if (rc->m_queryContext->m_shapeTagCodec != nullptr) {
        rc->m_targetShapeTagCodec->decode(
            instance.m_shapeTag,
            hknpCollisionQueryType::RAY_CAST,
            rc->m_targetShapeInfo->m_body,
            rc->m_targetShapeInfo->m_rootShape,
            rc->m_shape,
            path.m_key,
            childShape,
            &filterData);

        if (!rayFilterAllows(rc, filterData, path.m_key, childShape)) {
            return;
        }
    }

    castRayIntoInstance<USE_MASK>(rc, instance, instanceId, childShape, filterData, path);
    }
}

template <bool USE_MASK, typename RAYCAST, typename NODE_CONTEXT>
__forceinline hkBool processRayCastLeafKeepGoing(RAYCAST* rc, const NODE_CONTEXT& leaf)
{
    processRayCastLeaf<USE_MASK>(rc, leaf);
    return !rc->m_collector->hasHit();
}

template <> template <> template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>, 0>::processLeaf<
    hknpStaticCompoundShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapperExternal<StaticRayCast0> >(
    const hknpStaticCompoundShapeTree&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapperExternal<StaticRayCast0>& wrapper,
    const StaticNodeContext& leaf) {
    StaticRayCast0* rc = wrapper.m_query;
    hkMonitorStreamLite* ms = static_cast<hkMonitorStreamLite*>(TlsGetValue(hkMonitorStream_m_instance));
    ScopeTimer _t(ms, "TtprocessLeaf", str_Et);
    processRayCastLeaf<false>(rc, leaf);
    rc->m_collector->hasHit();
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpStaticCompoundShape_14
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141563da0  Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:1263
namespace ns_hknpCompoundShapeInternals_queryAabbImpl_1_hkArray {
class hknpCollisionQueryCollector {};

namespace hkcdStaticTree {
    class DynamicStorage6 {};
    template <typename Storage>
    struct Tree {
        struct Slot {
            char pad[0x30];
        };
    };
}

template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        int numBytes = ((capacity * (int)sizeof(T) + 0x7f) & ~0x7f);
        T* mem = (T*)hkMemoryRouter::getInstance().stack().fastBlockAlloc(numBytes);
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray() {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int numBytes = ((m_initialCapacity * (int)sizeof(T) + 0x7f) & ~0x7f);
        hkMemoryRouter::getInstance().stack().fastBlockFree(localMem, numBytes);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
};

template <typename Internals>
struct hknpCompoundShapeInternals {
    template <int Flag, typename Collector>
    struct AabbOverlaps {
        typedef Collector CollectorType;
        void* m_shape;        // +0x00
        void* m_p4_28;        // +0x08
        void* m_p6;           // +0x10
        void* m_pad18;        // +0x18
        hkAabb m_aabb;        // +0x20
        void* m_a;            // +0x40
        void* m_b;            // +0x48
        void* m_c;            // +0x50
        void* m_p5;           // +0x58
        void* m_p4;           // +0x60
        void* m_a_8;          // +0x68
    };
};

template <template <int, typename> class StackType, int StackSize, int Flags>
struct hkcdTreeQueries {
    template <typename Query>
    struct AabbOverlapsNoEarlyExitWrapper {
        Query* m_query;
        hkAabb m_aabb;
    };

    template <typename TreeType, typename Query>
    static void aabbOverlapsNearMiss(const TreeType& tree, const hkAabb& aabb, Query& query, hkAabb& nearMiss);

    template <typename TreeType, typename Stack, typename Wrapper>
    static void unary(const TreeType& tree, Stack& stack, Wrapper& wrapper);
};

class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpAabbQuery {
    char pad0[0x20];
    hkAabb m_aabb;
};

struct hknpStaticCompoundShapeData {
    char pad0[0x10];
    hknpStaticCompoundShapeTree m_tree;
};

struct hknpStaticCompoundShape {
    char pad0[0xc0];
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    char pad0[0x28];
    hknpShapeKeyMask* m_shapeKeyMask;
};

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1, hkArray<hkUint32> > QueryType;
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> QueriesType;

void hknpCompoundShapeInternals_queryAabbImpl_1_hkArray(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery* query,
    void* queryShapeInfo,
    hknpStaticCompoundShape* targetShape,
    hknpShapeQueryInfo* targetShapeInfo,
    void* targetShapeFilterData,
    void* collector,
    hkAabb* nearMissAabb)
{
    QueryType cmpQuery;
    cmpQuery.m_shape = targetShape;
    cmpQuery.m_p4_28 = targetShapeInfo->m_shapeKeyMask;
    cmpQuery.m_aabb = query->m_aabb;
    cmpQuery.m_a = queryContext;
    cmpQuery.m_b = (void*)query;
    cmpQuery.m_c = queryShapeInfo;
    cmpQuery.m_p5 = targetShapeFilterData;
    cmpQuery.m_p4 = targetShapeInfo;
    cmpQuery.m_a_8 = queryContext->m_shapeTagCodec;
    cmpQuery.m_p6 = collector;

    if (nearMissAabb) {
        QueriesType::aabbOverlapsNearMiss(targetShape->m_boundingVolumeData->m_tree, cmpQuery.m_aabb, cmpQuery, *nearMissAabb);
    } else {
        const hknpStaticCompoundShapeTree& tree = targetShape->m_boundingVolumeData->m_tree;
        QueriesType::AabbOverlapsNoEarlyExitWrapper<QueryType> wrapper;
        wrapper.m_aabb = cmpQuery.m_aabb;
        wrapper.m_query = &cmpQuery;
        hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> stack;
        QueriesType::unary(tree, stack, wrapper);
    }
}
}   // namespace ns_hknpCompoundShapeInternals_queryAabbImpl_1_hkArray

// @f4 0x141563f80  Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:1263
namespace ns_hknpCompoundShapeInternals_queryAabbImpl_1_hknpCollisionQueryCollector {
class hknpCollisionQueryCollector {};

namespace hkcdStaticTree {
    class DynamicStorage6 {};
    template <typename Storage>
    struct Tree {
        struct Slot {
            char pad[0x30];
        };
    };
}

template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        int numBytes = ((capacity * (int)sizeof(T) + 0x7f) & ~0x7f);
        T* mem = (T*)hkMemoryRouter::getInstance().stack().fastBlockAlloc(numBytes);
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray() {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int numBytes = ((m_initialCapacity * (int)sizeof(T) + 0x7f) & ~0x7f);
        hkMemoryRouter::getInstance().stack().fastBlockFree(localMem, numBytes);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
};

template <typename Internals>
struct hknpCompoundShapeInternals {
    template <int Flag, typename Collector>
    struct AabbOverlaps {
        typedef Collector CollectorType;
        void* m_shape;        // +0x00
        void* m_p4_28;        // +0x08
        void* m_p6;           // +0x10
        void* m_pad18;        // +0x18
        hkAabb m_aabb;        // +0x20
        void* m_a;            // +0x40
        void* m_b;            // +0x48
        void* m_c;            // +0x50
        void* m_p5;           // +0x58
        void* m_p4;           // +0x60
        void* m_a_8;          // +0x68
    };
};

template <template <int, typename> class StackType, int StackSize, int Flags>
struct hkcdTreeQueries {
    template <typename Query>
    struct AabbOverlapsNoEarlyExitWrapper {
        Query* m_query;
        hkAabb m_aabb;
    };

    template <typename TreeType, typename Query>
    static void aabbOverlapsNearMiss(const TreeType& tree, const hkAabb& aabb, Query& query, hkAabb& nearMiss);

    template <typename TreeType, typename Stack, typename Wrapper>
    static void unary(const TreeType& tree, Stack& stack, Wrapper& wrapper);
};

class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpAabbQuery {
    char pad0[0x20];
    hkAabb m_aabb;
};

struct hknpStaticCompoundShapeData {
    char pad0[0x10];
    hknpStaticCompoundShapeTree m_tree;
};

struct hknpStaticCompoundShape {
    char pad0[0xc0];
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    char pad0[0x28];
    hknpShapeKeyMask* m_shapeKeyMask;
};

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1, hknpCollisionQueryCollector > QueryType;
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> QueriesType;

void hknpCompoundShapeInternals_queryAabbImpl_1_hknpCollisionQueryCollector(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery* query,
    void* queryShapeInfo,
    hknpStaticCompoundShape* targetShape,
    hknpShapeQueryInfo* targetShapeInfo,
    void* targetShapeFilterData,
    void* collector,
    hkAabb* nearMissAabb)
{
    QueryType cmpQuery;
    cmpQuery.m_shape = targetShape;
    cmpQuery.m_p4_28 = targetShapeInfo->m_shapeKeyMask;
    cmpQuery.m_aabb = query->m_aabb;
    cmpQuery.m_a = queryContext;
    cmpQuery.m_b = (void*)query;
    cmpQuery.m_c = queryShapeInfo;
    cmpQuery.m_p5 = targetShapeFilterData;
    cmpQuery.m_p4 = targetShapeInfo;
    cmpQuery.m_a_8 = queryContext->m_shapeTagCodec;
    cmpQuery.m_p6 = collector;

    if (nearMissAabb) {
        QueriesType::aabbOverlapsNearMiss(targetShape->m_boundingVolumeData->m_tree, cmpQuery.m_aabb, cmpQuery, *nearMissAabb);
    } else {
        const hknpStaticCompoundShapeTree& tree = targetShape->m_boundingVolumeData->m_tree;
        QueriesType::AabbOverlapsNoEarlyExitWrapper<QueryType> wrapper;
        wrapper.m_aabb = cmpQuery.m_aabb;
        wrapper.m_query = &cmpQuery;
        hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> stack;
        QueriesType::unary(tree, stack, wrapper);
    }
}
}   // namespace ns_hknpCompoundShapeInternals_queryAabbImpl_1_hknpCollisionQueryCollector

// @f4 0x141564160  Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:1263
namespace ns_hknpCompoundShapeInternals_queryAabbImpl_hkArray_uint {
class hknpCollisionQueryCollector {};

namespace hkcdStaticTree {
    class DynamicStorage6 {};
    template <typename Storage>
    struct Tree {
        struct Slot {
            char pad[0x30];
        };
    };
}

template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        int numBytes = ((capacity * (int)sizeof(T) + 0x7f) & ~0x7f);
        T* mem = (T*)hkMemoryRouter::getInstance().stack().fastBlockAlloc(numBytes);
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray() {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int numBytes = ((m_initialCapacity * (int)sizeof(T) + 0x7f) & ~0x7f);
        hkMemoryRouter::getInstance().stack().fastBlockFree(localMem, numBytes);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
};

template <typename Internals>
struct hknpCompoundShapeInternals {
    template <int Flag, typename Collector>
    struct AabbOverlaps {
        typedef Collector CollectorType;
        void* m_shape;        // +0x00
        void* m_p4_28;        // +0x08
        void* m_p6;           // +0x10
        void* m_pad18;        // +0x18
        hkAabb m_aabb;        // +0x20
        void* m_a;            // +0x40
        void* m_b;            // +0x48
        void* m_c;            // +0x50
        void* m_p5;           // +0x58
        void* m_p4;           // +0x60
        void* m_a_8;          // +0x68
    };
};

template <template <int, typename> class StackType, int StackSize, int Flags>
struct hkcdTreeQueries {
    template <typename Query>
    struct AabbOverlapsNoEarlyExitWrapper {
        Query* m_query;
        hkAabb m_aabb;
    };

    template <typename TreeType, typename Query>
    static void aabbOverlapsNearMiss(const TreeType& tree, const hkAabb& aabb, Query& query, hkAabb& nearMiss);

    template <typename TreeType, typename Stack, typename Wrapper>
    static void unary(const TreeType& tree, Stack& stack, Wrapper& wrapper);
};

class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpAabbQuery {
    char pad0[0x20];
    hkAabb m_aabb;
};

struct hknpStaticCompoundShapeData {
    char pad0[0x10];
    hknpStaticCompoundShapeTree m_tree;
};

struct hknpStaticCompoundShape {
    char pad0[0xc0];
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    char pad0[0x28];
    hknpShapeKeyMask* m_shapeKeyMask;
};

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0, hkArray<hkUint32> > QueryType;
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> QueriesType;

void hknpCompoundShapeInternals_queryAabbImpl_0_hkArray(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery* query,
    void* queryShapeInfo,
    hknpStaticCompoundShape* targetShape,
    hknpShapeQueryInfo* targetShapeInfo,
    void* targetShapeFilterData,
    void* collector,
    hkAabb* nearMissAabb)
{
    QueryType cmpQuery;
    cmpQuery.m_shape = targetShape;
    cmpQuery.m_p4_28 = targetShapeInfo->m_shapeKeyMask;
    cmpQuery.m_aabb = query->m_aabb;
    cmpQuery.m_a = queryContext;
    cmpQuery.m_b = (void*)query;
    cmpQuery.m_c = queryShapeInfo;
    cmpQuery.m_p5 = targetShapeFilterData;
    cmpQuery.m_p4 = targetShapeInfo;
    cmpQuery.m_a_8 = queryContext->m_shapeTagCodec;
    cmpQuery.m_p6 = collector;

    if (nearMissAabb) {
        QueriesType::aabbOverlapsNearMiss(targetShape->m_boundingVolumeData->m_tree, cmpQuery.m_aabb, cmpQuery, *nearMissAabb);
    } else {
        const hknpStaticCompoundShapeTree& tree = targetShape->m_boundingVolumeData->m_tree;
        QueriesType::AabbOverlapsNoEarlyExitWrapper<QueryType> wrapper;
        wrapper.m_aabb = cmpQuery.m_aabb;
        wrapper.m_query = &cmpQuery;
        hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> stack;
        QueriesType::unary(tree, stack, wrapper);
    }
}
}   // namespace ns_hknpCompoundShapeInternals_queryAabbImpl_hkArray_uint

// @f4 0x141564340  Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:1263
namespace ns_hknpCompoundShapeInternals_queryAabbImpl_hknpStaticCompoundShapeInternals {
class hknpCollisionQueryCollector {};

namespace hkcdStaticTree {
    class DynamicStorage6 {};
    template <typename Storage>
    struct Tree {
        struct Slot {
            char pad[0x30];
        };
    };
}

template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        int numBytes = ((capacity * (int)sizeof(T) + 0x7f) & ~0x7f);
        T* mem = (T*)hkMemoryRouter::getInstance().stack().fastBlockAlloc(numBytes);
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray() {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int numBytes = ((m_initialCapacity * (int)sizeof(T) + 0x7f) & ~0x7f);
        hkMemoryRouter::getInstance().stack().fastBlockFree(localMem, numBytes);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

struct hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
};

template <typename Internals>
struct hknpCompoundShapeInternals {
    template <int Flag, typename Collector>
    struct AabbOverlaps {
        typedef Collector CollectorType;
        void* m_shape;        // +0x00
        void* m_p4_28;        // +0x08
        void* m_p6;           // +0x10
        void* m_pad18;        // +0x18
        hkAabb m_aabb;        // +0x20
        void* m_a;            // +0x40
        void* m_b;            // +0x48
        void* m_c;            // +0x50
        void* m_p5;           // +0x58
        void* m_p4;           // +0x60
        void* m_a_8;          // +0x68
    };
};

template <template <int, typename> class StackType, int StackSize, int Flags>
struct hkcdTreeQueries {
    template <typename Query>
    struct AabbOverlapsNoEarlyExitWrapper {
        Query* m_query;
        hkAabb m_aabb;
    };

    template <typename TreeType, typename Query>
    static void aabbOverlapsNearMiss(const TreeType& tree, const hkAabb& aabb, Query& query, hkAabb& nearMiss);

    template <typename TreeType, typename Stack, typename Wrapper>
    static void unary(const TreeType& tree, Stack& stack, Wrapper& wrapper);
};

class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpAabbQuery {
    char pad0[0x20];
    hkAabb m_aabb;
};

struct hknpStaticCompoundShapeData {
    char pad0[0x10];
    hknpStaticCompoundShapeTree m_tree;
};

struct hknpStaticCompoundShape {
    char pad0[0xc0];
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    char pad0[0x28];
    hknpShapeKeyMask* m_shapeKeyMask;
};

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0, hknpCollisionQueryCollector > QueryType;
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> QueriesType;

void hknpCompoundShapeInternals_queryAabbImpl_0_hknpCollisionQueryCollector(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery* query,
    void* queryShapeInfo,
    hknpStaticCompoundShape* targetShape,
    hknpShapeQueryInfo* targetShapeInfo,
    void* targetShapeFilterData,
    void* collector,
    hkAabb* nearMissAabb)
{
    QueryType cmpQuery;
    cmpQuery.m_shape = targetShape;
    cmpQuery.m_p4_28 = targetShapeInfo->m_shapeKeyMask;
    cmpQuery.m_aabb = query->m_aabb;
    cmpQuery.m_a = queryContext;
    cmpQuery.m_b = (void*)query;
    cmpQuery.m_c = queryShapeInfo;
    cmpQuery.m_p5 = targetShapeFilterData;
    cmpQuery.m_p4 = targetShapeInfo;
    cmpQuery.m_a_8 = queryContext->m_shapeTagCodec;
    cmpQuery.m_p6 = collector;

    if (nearMissAabb) {
        QueriesType::aabbOverlapsNearMiss(targetShape->m_boundingVolumeData->m_tree, cmpQuery.m_aabb, cmpQuery, *nearMissAabb);
    } else {
        const hknpStaticCompoundShapeTree& tree = targetShape->m_boundingVolumeData->m_tree;
        QueriesType::AabbOverlapsNoEarlyExitWrapper<QueryType> wrapper;
        wrapper.m_aabb = cmpQuery.m_aabb;
        wrapper.m_query = &cmpQuery;
        hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> stack;
        QueriesType::unary(tree, stack, wrapper);
    }
}
}   // namespace ns_hknpCompoundShapeInternals_queryAabbImpl_hknpStaticCompoundShapeInternals

// @f4 0x141564860  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_AabbCastWrapperExternal_ShapeCast_1 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void hkcdTreeQueries_unary_AabbCastWrapperExternal_ShapeCast_1(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_AabbCastWrapperExternal_ShapeCast(void* tree, void* query)
{
    LocalArray stack(64);
    hkcdTreeQueries_unary_AabbCastWrapperExternal_ShapeCast_1(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_AabbCastWrapperExternal_ShapeCast_1

// @f4 0x141564990  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_AabbCastWrapperExternal_ShapeCast {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void hkcdTreeQueries_unary_DynamicStorage6_AabbCastWrapperExternal_ShapeCast(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_AabbCastWrapperExternal_ShapeCast(void* tree, void* query)
{
    LocalArray stack(64);
    hkcdTreeQueries_unary_DynamicStorage6_AabbCastWrapperExternal_ShapeCast(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_AabbCastWrapperExternal_ShapeCast

// @f4 0x141564ac0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShape {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_hkcdStaticTree_Tree_hknpStaticCompoundShape(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void hkcdTreeQueries_unary_hknpStaticCompoundShape(void* tree, void* query)
{
    LocalArray stack(64);
    hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_hkcdStaticTree_Tree_hknpStaticCompoundShape(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShape

// @f4 0x141564bf0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShape_2 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void hkcdTreeQueries_unary_DynamicStorage6_AabbOverlapsNearMissAabbWrapper_1_hknpCollisionQueryCollector(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void hkcdTreeQueries_unary_hknpStaticCompoundShape_2(void* tree, void* query)
{
    LocalArray stack(64);
    hkcdTreeQueries_unary_DynamicStorage6_AabbOverlapsNearMissAabbWrapper_1_hknpCollisionQueryCollector(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShape_2

// @f4 0x141564d20  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShape_3 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_hkcdStaticTree_Tree_hknpStaticCompoundShape_2(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void hkcdTreeQueries_unary_hknpStaticCompoundShape_3(void* tree, void* query)
{
    LocalArray stack(64);
    hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_hkcdStaticTree_Tree_hknpStaticCompoundShape_2(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShape_3

// @f4 0x141564e50  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShape_4 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void hkcdTreeQueries_unary_DynamicStorage6_AabbOverlapsNearMissAabbWrapper_hknpCollisionQueryCollector(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void hkcdTreeQueries_unary_hknpStaticCompoundShape_4(void* tree, void* query)
{
    LocalArray stack(64);
    hkcdTreeQueries_unary_DynamicStorage6_AabbOverlapsNearMissAabbWrapper_hknpCollisionQueryCollector(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShape_4

// @f4 0x141564f80  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShape_5 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_hkcdStaticTree_Tree_hknpStaticCompoundShape_3(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void hkcdTreeQueries_unary_hknpStaticCompoundShape_5(void* tree, void* query)
{
    LocalArray stack(64);
    hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_hkcdStaticTree_Tree_hknpStaticCompoundShape_3(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShape_5

// @f4 0x1415650b0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShape_6 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void hkcdTreeQueries_unary_DynamicStorage6_AabbOverlapsNoEarlyExitWrapper_1_hknpCollisionQueryCollector(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void hkcdTreeQueries_unary_hknpStaticCompoundShape_6(void* tree, void* query)
{
    LocalArray stack(64);
    hkcdTreeQueries_unary_DynamicStorage6_AabbOverlapsNoEarlyExitWrapper_1_hknpCollisionQueryCollector(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShape_6

// @f4 0x1415651e0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShape_7 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_hkcdStaticTree_Tree_hknpStaticCompoundShape_4(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void hkcdTreeQueries_unary_hknpStaticCompoundShape_7(void* tree, void* query)
{
    LocalArray stack(64);
    hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_hkcdStaticTree_Tree_hknpStaticCompoundShape_4(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShape_7

// @f4 0x141565310  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShape_8 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void hkcdTreeQueries_unary_DynamicStorage6_AabbOverlapsNoEarlyExitWrapper_hknpCollisionQueryCollector(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void hkcdTreeQueries_unary_hknpStaticCompoundShape_8(void* tree, void* query)
{
    LocalArray stack(64);
    hkcdTreeQueries_unary_DynamicStorage6_AabbOverlapsNoEarlyExitWrapper_hknpCollisionQueryCollector(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShape_8

// @f4 0x141565440  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_ClosestFromAabbWrapper {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void hkcdTreeQueries_unary_DynamicStorage6_ClosestFromAabbWrapper_ClosestPointsToConvexQuery_1(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_ClosestFromAabbWrapper(void* tree, void* query)
{
    LocalArray stack(64);
    hkcdTreeQueries_unary_DynamicStorage6_ClosestFromAabbWrapper_ClosestPointsToConvexQuery_1(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_ClosestFromAabbWrapper

// @f4 0x141565570  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_ClosestFromAabbWrapper_ClosestPointsToConvexQuery {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void hkcdTreeQueries_unary_DynamicStorage6_ClosestFromAabbWrapper_ClosestPointsToConvexQuery(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_ClosestFromAabbWrapper_ClosestPointsToConvexQuery(void* tree, void* query)
{
    LocalArray stack(64);
    hkcdTreeQueries_unary_DynamicStorage6_ClosestFromAabbWrapper_ClosestPointsToConvexQuery(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_ClosestFromAabbWrapper_ClosestPointsToConvexQuery

// @f4 0x14156d450  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_DynamicStorage6_VisibilityWrapper_RayCast_1 {
// src: PC_PDB_2019 0x14156d450 (names/layouts); Havok 2014.1.0 SDK hkTransformUtil.inl, hkcdRay.inl, hkcdIntersectRayAabb.inl, hkMonitorStream.h/.inl, hkThreadLocalData.h, hkTraitIsPod.h
// hknpStaticCompoundShapeTree traversal with VisibilityWrapper<RayCast<1>>.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;
extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// src: Havok 2014.1.0 SDK Common/Base/Monitor/hkMonitorStream.h:53-168, .inl:161-267, 326-328 (no SDK #include)
class hkMonitorStream
{
public:
    static __forceinline hkMonitorStream* getInstancePtr()
    {
        extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
        return hkMonitorStream__m_instance.getData();
    }
    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    typedef hkUint32 TimerValue;
    struct Command
    {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : public Command
    {
        TimerValue m_time0;
        TimerValue m_time1;
        __forceinline void setTime() { m_time0 = static_cast<TimerValue>(__rdtsc()); }
    };
};

class hkTimeFunctionHelper
{
public:
    __forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
    __forceinline ~hkTimeFunctionHelper()
    {
        if (m_streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    hkMonitorStream* m_streamPtr;
};

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
    template<class T0> class Tree;
    struct Codec3Axis;
    struct Codec3Axis6;
    class DynamicStorage6;
    class DefaultTreeStorage6;
}
template<class T0> class hkLocalArray;
template<class T0> class hknpSparseCompactMap;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0> struct hkSignal1;
template<class T0> struct hknpCompoundShapeInternals;

struct hkSlot;
class hkRefCountedProperties;
struct hkcdRayQueryFlags { enum Enum {}; };
struct hkcdTreeQueriesStacks;
class hknpBody;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpCollisionQueryType;
class hknpCompositeShape;
class hknpCompoundShape;
struct hknpCompoundShapeInternalsKeyMask;
struct hknpCompoundShapeKeyMask;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeInstance;
struct hknpShapeInstanceIdDiscriminant;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
class hknpStaticCompoundShape;
struct hknpStaticCompoundShapeData;
class hknpStaticCompoundShapeInternals;
struct hknpStaticCompoundShapeTree;
class hknpTriangleShape;
class hknpCollisionQueryDispatcherBase;

// src: Havok 2014.1.0 SDK Geometry/Internal/Types/hkcdRay.inl:10-36 (hkcdRay.h is data-only; free helper mirrors hkcdRay::setOriginDirection)
__forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* __restrict ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());

    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

static __forceinline void setOriginDirection(hkcdRay& ray, hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkcdRay_setDirection(direction, fraction, &ray);
    ray.m_origin = origin;
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-75 (no SDK #include)
__forceinline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4fParameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
    hkVector4f dNearTemp; dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;  dFarTemp.setMul(aabb.m_max, rayInvDirection);

    hkVector4f dNear; dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;  dFar.setMax(dNearTemp, dFarTemp);

    const hkSimdFloat32 fraction = *fractionInOut;

    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();

    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);

    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

// src: Havok 2014.1.0 SDK Common/Base/Math/Matrix/hkTransformUtil.inl:46-52 (no SDK #include)
template<typename FT>
struct hkTransformUtilImpl
{
    static __forceinline void _mulTransformTransform(const hkTransformf& aTb, const hkTransformf& bTc, hkTransformf* __restrict tOut)
    {
        hkVector4UtilImpl<FT>::rotatePoints(aTb.getRotation(), &bTc.getRotation().getColumn<0>(), 4, &tOut->getRotation().getColumn<0>());
        tOut->getTranslation().add(aTb.getTranslation());
    }
};

namespace hkcdStaticTree {
    // src: PC_PDB_2019 (hkcdstatictreecodecs.h:32, size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];

        static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& nodeA, const Codec3Axis& nodeB, hkAabb& aabbA, hkAabb& aabbB)
        {
            hkVector4f extent;
            extent.setSub(parent.m_max, parent.m_min);
            extent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

            hkIntVector bitsA; bitsA.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(&nodeA));
            bitsA.setSplit8To32(bitsA);
            hkIntVector bitsB; bitsB.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(&nodeB));
            bitsB.setSplit8To32(bitsB);

            hkIntVector imaxA; imaxA.setAnd(bitsA, hkcdStaticTree_Codec3Axis_v_mask);
            hkIntVector iminA; iminA.setShiftRight32<4>(bitsA);
            hkIntVector imaxB; imaxB.setAnd(bitsB, hkcdStaticTree_Codec3Axis_v_mask);
            hkIntVector iminB; iminB.setShiftRight32<4>(bitsB);

            hkVector4f minA; iminA.convertS32ToF32(minA); minA.mul(minA);
            hkVector4f maxA; imaxA.convertS32ToF32(maxA); maxA.mul(maxA);
            hkVector4f minB; iminB.convertS32ToF32(minB); minB.mul(minB);
            hkVector4f maxB; imaxB.convertS32ToF32(maxB); maxB.mul(maxB);

            aabbA.m_min.setAddMul(parent.m_min, minA, extent);
            aabbA.m_max.setSubMul(parent.m_max, maxA, extent);
            aabbB.m_min.setAddMul(parent.m_min, minB, extent);
            aabbB.m_max.setSubMul(parent.m_max, maxB, extent);
        }
    };

    // src: PC_PDB_2019 (hkcdstatictreecodecs.h:247, size 0x6)
    struct Codec3Axis6 : public Codec3Axis
    {
        unsigned char m_hiData;
        unsigned short m_loData;

        __forceinline hkBool32 isInternal() const { return m_hiData & 0x80; }
        __forceinline int getDelta() const { return ((m_hiData & 0x7f) << 16) | m_loData; }
        __forceinline int getData() const { return m_loData | (m_hiData << 16); }
    };

    // src: PC_PDB_2019 (hkcdstatictreestorages.h:26, size 0x10)
    template<class T0> struct DynamicStorage
    {
        typedef T0 Codec;
        hkArray<T0, hkContainerHeapAllocator> m_nodes;
        __forceinline const T0* getNode(int index, bool) const { return &m_nodes[index]; }
    };

    class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

    // src: PC_PDB_2019 (hkcdstatictree.h:39, size 0x30)
    template<class T0> class Tree : public T0
    {
    public:
        typedef typename T0::Codec Codec;
        struct Slot
        {
            // src: Havok 2014.1.0 SDK Common/Base/Types/Traits/hkTraitIsPod.h (HK_DECLARE_POD_TYPE)
            hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
            __forceinline const Slot& operator=(const Slot& other)
            {
                m_aabb.m_min = other.m_aabb.m_min;
                m_aabb.m_max = other.m_aabb.m_max;
                m_index = other.m_index;
                return *this;
            }
        };
        struct NodeContext : public Slot
        {
            const Codec* m_node;
            __forceinline const NodeContext& operator=(const NodeContext& other)
            {
                m_aabb.m_min = other.m_aabb.m_min;
                m_aabb.m_max = other.m_aabb.m_max;
                m_index = other.m_index;
                m_node = other.m_node;
                return *this;
            }
        };
        hkAabb m_domain;

        __forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

        __forceinline void initializeRootContext(NodeContext& context, bool) const
        {
            context.m_aabb = m_domain;
            context.m_node = this->getNode(0, false);
            context.m_index = 0;
        }

        __forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool) const
        {
            const int idx = context.m_index;
            children[0].m_index = idx + 1;
            children[1].m_index = idx + context.m_node->getDelta() * 2;
            children[0].m_node = this->getNode(children[0].m_index, false);
            children[1].m_node = this->getNode(children[1].m_index, false);
            Codec::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
        }

        __forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool) const
        {
            context.m_index = slot.m_index;
            context.m_node = this->getNode(slot.m_index, false);
            context.m_aabb = slot.m_aabb;
        }

        __forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
        {
            slot = context;
        }

        template<class Query>
        __forceinline void processLeaf(Query& query, const NodeContext& context) const
        {
            query.processLeaf(context);
        }
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};

    template<int BITS> struct Filtering
    {
        static __forceinline int get(const unsigned int* words, int index)
        {
            return (words[index / 32] >> (index % 32)) & 1;
        }
    };
}

// src: PC_PDB_2019 (hknpcompoundshapeinternals.h:27, size 0x30)
struct hknpStaticCompoundShapeTree : public hkcdStaticTree::DefaultTreeStorage6 {};

// src: PC_PDB_2019 (hklocalarray.h:22, size 0x20)
template<class T0> class hkLocalArray : public hkArray<T0, hkContainerHeapAllocator>
{
public:
    T0* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 (hkcdtreequeriesstacks.inl:14)
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic
    {
        hkLocalArray<T1> m_stack;
        __forceinline T1& push() { return m_stack.expandOne(); }
        __forceinline const T1& pop()
        {
            const T1& v = m_stack[m_stack.getSize() - 1];
            m_stack.popBack();
            return v;
        }
    };
};

// src: PC_PDB_2019 (hkfreelistarray.h:63)
template<class T0> struct hkFreeListArrayElement
{
    T0 m_value;
};

template<class T0, class T1, int V2, class T3> struct hkFreeListArray
{
    hkArray<hkFreeListArrayElement<T0>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;

    __forceinline const T0& operator[](T1 id) const { return m_elements[id.value()].m_value; }
    __forceinline const T0& getAtWithCache(T1 id) const { return (*this)[id]; }
};

struct hkSignal
{
    hkPtrAndInt<hkSlot, unsigned int, 3> m_slots;
};
struct hkSignal0 : public hkSignal {};
template<class T0> struct hkSignal1 : public hkSignal {};

// src: PC_PDB_2019 (hknpshapesignals.h:17, size 0x10)
class hknpShapeSignals
{
public:
    struct ShapeMutatedSignal : public hkSignal1<unsigned char> {};
    struct ShapeDestroyedSignal : public hkSignal0 {};
    ShapeMutatedSignal m_shapeMutated;
    ShapeDestroyedSignal m_shapeDestroyed;
};

// src: PC_PDB_2019 (hknpshapetype.h)
struct hknpCollisionDispatchType { enum Enum {}; };
struct hknpShapeType { enum Enum {}; };
struct hknpCollisionQueryType { enum Enum { CAST_RAY = 1 }; };

// src: PC_PDB_2019 (hknpshape.h:45, size 0x30)
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum { IS_CONVEX_SHAPE = 1 };
    enum ScaleMode { SCALE_SURFACE = 0, SCALE_VERTICES = 1 };

    virtual ~hknpShape();
    virtual void vslot_4();
    virtual void vslot_5();
    virtual void vslot_6();
    virtual void vslot_7();
    virtual void vslot_8();
    virtual void vslot_9();
    virtual void vslot_10();
    virtual void vslot_11();
    virtual void vslot_12();
    virtual void vslot_13();
    virtual void vslot_14();
    virtual void vslot_15();
    virtual void vslot_16();
    virtual void vslot_17();
    virtual void vslot_18();
    virtual void vslot_19();
    virtual void vslot_20();
    virtual void vslot_21();
    virtual void castRay(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;

    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char pad_0028[0x8];
};

// src: PC_PDB_2019 (hknpsparsecompactmap.h:32, size 0x28)
template<class T0> class hknpSparseCompactMap
{
public:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<T0, hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T0, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

// src: PC_PDB_2019 (hknpcompositeshape.h:20, size 0x60)
class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
};

// src: PC_PDB_2019 (hknpshapeinstance.h:17, size 0x80)
struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<hknpShape const> m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    unsigned char m_padding[30];

    __forceinline unsigned int getFlags() const { return reinterpret_cast<const unsigned int*>(&m_transform.getColumn<0>())[3]; }
    __forceinline bool isEnabled() const { return ((getFlags() >> 6) & 1u) != 0; }
};

struct hknpShapeInstanceIdDiscriminant {};
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

// src: PC_PDB_2019 (hknpcompoundshape.h:65, size 0xc0)
class hknpCompoundShape : public hknpCompositeShape
{
public:
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;

    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const
    {
        return m_instances.getAtWithCache(id);
    }
};

// src: PC_PDB_2019 (hknpstaticcompoundshape.h:22, size 0xd0)
class hknpStaticCompoundShape : public hknpCompoundShape
{
public:
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

// src: PC_PDB_2019 (hknpstaticcompoundshapeinternals.h:18, size 0xd0)
class hknpStaticCompoundShapeInternals : public hknpStaticCompoundShape {};

// src: PC_PDB_2019 (hknpshapekeymask.h:16, size 0x8)
struct hknpShapeKeyMask : public hkBaseObject {};
struct hknpCompoundShapeKeyMask : public hknpShapeKeyMask {};

// src: PC_PDB_2019 (hknpcompoundshapeinternals.h:218, size 0x30)
struct hknpCompoundShapeInternalsKeyMask : public hknpCompoundShapeKeyMask
{
    const hknpCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*, hkContainerHeapAllocator> m_instanceMasks;
    hkArray<unsigned int, hkContainerHeapAllocator> m_filter;

    __forceinline hkBool32 getNode(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context) const
    {
        return hkcdStaticTree::Filtering<1>::get(m_filter.begin(), context.m_index);
    }
    // @f4-second-body 0x14153d050
    __forceinline const hknpShapeKeyMask* getInstanceMask(int index) const
    {
        return m_instanceMasks[index];
    }
};

// src: PC_PDB_2019 (hknpmaterialid.h:18, size 0x2)
struct hknpMaterialIdBaseDiscriminant {};
struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    // @f4-second-body 0x14001fa20
    __forceinline hknpMaterialId() {}
    // @f4-second-body 0x140237970
    __forceinline explicit hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
};

// src: PC_PDB_2019 (hknptypes.h:397, size 0x10)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    // @f4-second-body 0x14001fa30
    __forceinline hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId(0xffff);
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }
};

// src: PC_PDB_2019 (hknptypes.h:138, size 0x8)
struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;

    __forceinline void reset()
    {
        m_key = 0xffffffff;
        m_size = 0;
    }
    // @f4-second-body 0x1400650c0
    __forceinline hknpShapeKeyPath() { reset(); }

    // @f4-second-body 0x140069570
    __forceinline unsigned int makeKey(unsigned int subKey, int numBits) const
    {
        const int size = m_size + numBits;
        unsigned int shiftedSubkey = ((subKey + 1u) << (sizeof(unsigned int) * 8 - (unsigned int)size)) - 1u;
        unsigned int maskedOldKey = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
        return maskedOldKey | shiftedSubkey;
    }
    // @f4-second-body 0x140067bf0
    __forceinline void appendSubKey(unsigned int subKey, int numBits)
    {
        m_key = makeKey(subKey, numBits);
        m_size += numBits;
    }
};

// src: PC_PDB_2019 (hknpcollisionquery.h:111, size 0x60)
struct hknpShapeQueryInfo
{
    hkPadSpu<hknpBody const*> m_body;
    hkPadSpu<hknpShape const*> m_rootShape;
    hkPadSpu<hknpShape const*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<hkTransformf const*> m_shapeToWorld;
    hkPadSpu<hknpShapeKeyMask const*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    // @f4-second-body 0x140069810
    __forceinline void setFromInfo(const hknpShapeQueryInfo& info)
    {
        m_body = info.m_body;
        m_rootShape = info.m_rootShape;
        m_parentShape = info.m_parentShape;
        m_shapeKeyPath = info.m_shapeKeyPath;
        m_shapeToWorld = info.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = info.m_shapeIsScaled;
        m_shapeScaleMode = info.m_shapeScaleMode;
        m_shapeScale = info.m_shapeScale;
        m_shapeScaleOffset = info.m_shapeScaleOffset;
        m_shapeConvexRadius = info.m_shapeConvexRadius;
    }

    // @f4-second-body 0x1400650e0
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo* info)
    {
        setFromInfo(*info);
    }
};

// src: PC_PDB_2019 (hknpcollisionquery.h:65, size 0x28)
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PC_PDB_2019 (hknpcollisionfilter.h)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void vslot_4();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool queryAndTargetInOrder, const FilterInput& inputA, const FilterInput& inputB) const;
};

// src: PC_PDB_2019 (hknpshapetagcodec.h:24, size 0x18)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};
    virtual ~hknpShapeTagCodec();
    virtual void vslot_4();
    virtual void decode(unsigned short shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, unsigned int shapeKey, const hknpShape* shape, hknpQueryFilterData* filterDataOut) const;
    hkEnum<Type, unsigned char> m_type;
};

// src: PC_PDB_2019 (hknpcollisionquery.h:160, 235)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;
};

// src: PC_PDB_2019 (hknpcollisionquerycollector.h:17, size 0x20)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vslot_1();
    virtual void vslot_2();
    virtual bool hasHit() const;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PC_PDB_2019 (hknpcompoundshapeinternals.h:338, 381, 670)
template<class T0> struct hknpCompoundShapeInternals : public T0
{
    typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext;

    class ScaleAndTransformCollector : public hknpCollisionQueryCollector
    {
    public:
        hkVector4f m_scale;
        hkVector4f m_invScale;
        const hkTransformf* m_transform;
        hknpCollisionQueryCollector* m_childCollector;

        __forceinline void init(const hkTransformf* transform, const hkVector4f& scale, const hkVector4f& invScale, hknpCollisionQueryCollector* childCollector)
        {
            m_scale = scale;
            m_invScale = invScale;
            m_transform = transform;
            m_childCollector = childCollector;
            m_hints = childCollector->m_hints;
            m_earlyOutThreshold = childCollector->m_earlyOutThreshold;
        }
    };

    template<int V0> struct Accessor
    {
        const hknpStaticCompoundShape* m_targetShape;
        const hknpCompoundShapeInternalsKeyMask* m_mask;

        // @f4-second-body 0x141572cf0
        __forceinline hkBool32 filterNode(const NodeContext& context) const
        {
            return !m_mask || m_mask->getNode(context);
        }

        // @f4-second-body 0x141572f10
        __forceinline const hknpShapeKeyMask* getInstanceMask(int index) const
        {
            return m_mask ? m_mask->getInstanceMask(index) : 0;
        }
    };

    template<int V0> struct RayCast : public Accessor<V0>
    {
        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
        ScaleAndTransformCollector m_scaleAndTransformCollector;

        __forceinline bool processLeaf(const NodeContext& context, const hkcdRay&)
        {
            hkMonitorStream* _timerStreamPtr692 = hkMonitorStream::getInstancePtr();
            if (_timerStreamPtr692->memoryAvailable())
            {
                hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(_timerStreamPtr692->getEnd());
                h->m_commandAndMonitor = "TtprocessLeaf";
                h->setTime();
                _timerStreamPtr692->setEnd(reinterpret_cast<char*>(h + 1));
            }
            hkTimeFunctionHelper _timerHelper692(_timerStreamPtr692);

            if (this->filterNode(context))
            {
                const int instanceIndex = context.m_node->getData();
                const hknpShapeInstance& instance = this->m_targetShape->getInstance(hknpShapeInstanceId(instanceIndex));
                if (instance.isEnabled())
                {
                    hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
                    hknpShapeKeyPath targetChildShapeKeyPath = m_targetShapeInfo->m_shapeKeyPath;
                    const hknpShape* targetChildShape = instance.m_shape.val();
                    targetChildShapeKeyPath.appendSubKey(instanceIndex, this->m_targetShape->m_numShapeKeyBits);

                    bool passed = true;
                    if (m_queryContext->m_shapeTagCodec)
                    {
                        m_shapeTagCodec->decode(
                            instance.m_shapeTag,
                            hknpCollisionQueryType::CAST_RAY,
                            m_targetShapeInfo->m_body,
                            m_targetShapeInfo->m_rootShape,
                            this->m_targetShape,
                            targetChildShapeKeyPath.m_key,
                            targetChildShape,
                            &targetChildShapeFilterData);

                        if (m_query->m_filter)
                        {
                            hknpCollisionFilter::FilterInput shapeFilterInputA;
                            shapeFilterInputA.m_filterData = m_query->m_filterData;
                            shapeFilterInputA.m_body = 0;
                            shapeFilterInputA.m_rootShape = 0;
                            shapeFilterInputA.m_parentShape = 0;
                            shapeFilterInputA.m_shapeKey = 0xffffffff;
                            shapeFilterInputA.m_shape = 0;

                            hknpCollisionFilter::FilterInput shapeFilterInputB;
                            shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                            shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                            shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                            shapeFilterInputB.m_parentShape = this->m_targetShape;
                            shapeFilterInputB.m_shapeKey = targetChildShapeKeyPath.m_key;
                            shapeFilterInputB.m_shape = targetChildShape;

                            passed = m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::CAST_RAY, true, shapeFilterInputA, shapeFilterInputB);
                        }
                    }

                    if (passed)
                    {
                        hkVector4f scale; scale = instance.m_scale;
                        hkVector4f invScale;
                        invScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(scale);

                        hkTransformf targetChildShapeToWorld;
                        hkTransformUtilImpl<float>::_mulTransformTransform(*m_targetShapeInfo->m_shapeToWorld, instance.m_transform, &targetChildShapeToWorld);

                        hknpRayCastQuery targetChildShapeQuery = *m_query;
                        hkVector4f origin;
                        origin._setTransformedInversePos(instance.m_transform, m_query->m_ray.m_origin);
                        origin.mul(invScale);
                        hkVector4f direction;
                        direction._setRotatedInverseDir(instance.m_transform.getRotation(), m_query->m_ray.m_direction);
                        direction.mul(invScale);
                        setOriginDirection(targetChildShapeQuery.m_ray, origin, direction, m_collector->m_earlyOutThreshold);

                        hkTransformf identity;
                        identity = hkTransformf::getIdentity();

                        hknpShapeQueryInfo targetChildShapeInfo(m_targetShapeInfo);
                        targetChildShapeInfo.m_shapeToWorld = &identity;
                        targetChildShapeInfo.m_parentShape = this->m_targetShape;
                        targetChildShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;
                        targetChildShapeInfo.m_shapeKeyMask = this->getInstanceMask(instanceIndex);

                        m_scaleAndTransformCollector.init(&targetChildShapeToWorld, scale, invScale, m_collector);
                        targetChildShape->castRay(m_queryContext, targetChildShapeQuery, targetChildShapeFilterData, targetChildShapeInfo, &m_scaleAndTransformCollector);
                    }
                }
            }
            return !m_collector->hasHit();
        }
    };
};

// src: PC_PDB_2019 (hkcdtreequeries.h:68, hkcdtreequeriesinternals.inl:710)
template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries
{
    enum IfProcessChildrenResult { IPC_NONE = 0, IPC_LEFT = 1, IPC_RIGHT = 2, IPC_BOTH = 3 };

    template<class Q> struct IfGetFront
    {
        struct Default
        {
            template<class T, class NC> static __forceinline void call(Q&, int, const T& t, NC& c) { t.initializeRootContext(c, false); }
        };
        template<class T, class NC> static __forceinline void call(Q& q, int i, const T& t, NC& c) { Default::call(q, i, t, c); }
    };

    template<class Q, class NC> struct IfFilterNode
    {
        struct Member
        {
            static __forceinline hkBool32 call(Q& q, const NC& c) { return q.filterNode(c); }
        };
        static __forceinline hkBool32 call(Q& q, const NC& c) { return Member::call(q, c); }
    };

    template<class Q, class T> struct IfProcessChildren
    {
        struct Default
        {
            template<class NC> static __forceinline int call(Q& q, const NC* c) { return (q.processNode(c[0]) ? 1 : 0) | (q.processNode(c[1]) ? 2 : 0); }
        };
        template<class NC> static __forceinline IfProcessChildrenResult call(Q& q, const NC* c) { return static_cast<IfProcessChildrenResult>(Default::call(q, c)); }
    };

    template<class TQ, int V> struct UnaryTrampoline
    {
        template<class T, class S, class Q, class NC> static __forceinline void processLeaf(const T& t, S&, Q& q, const NC& c)
        {
            t.processLeaf(q, c);
        }
    };

    template<class Q> struct BaseWrapper
    {
        Q& m_query;

        template<class NodeContext>
        __forceinline hkBool32 filterNode(const NodeContext& context) const
        {
            return IfFilterNode<Q, NodeContext>::call(m_query, context);
        }
    };

    template<class Q> struct VisibilityWrapper : public BaseWrapper<Q>
    {
        hkcdRay m_ray;
        bool m_visible;

        template<class NodeContext>
        __forceinline hkBool32 processNode(const NodeContext& context) const
        {
            if (m_visible && this->filterNode(context))
            {
                hkSimdFloat32 fraction = this->m_query.m_collector->m_earlyOutThreshold;
                return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction);
            }
            return 0;
        }

        template<class NodeContext>
        __forceinline void processLeaf(const NodeContext& context)
        {
            if (m_visible)
            {
                m_visible = m_visible && this->m_query.processLeaf(context, m_ray);
            }
        }
    };

    template<class TreeT, class StackT, class QueryT>
    static void unary(const TreeT& tree, StackT& stackInstance, QueryT& query)
    {
        if (!tree.isEmpty())
        {
            typename TreeT::NodeContext context;
            const int stackBase = stackInstance.m_stack.getSize();
            IfGetFront<QueryT>::call(query, 0, tree, context);
            if (query.processNode(context))
            {
                for (;;)
                {
                    if (context.m_node->isInternal())
                    {
                        typename TreeT::NodeContext children[2];
                        tree.fetchChildren(context, children, false);
                        switch (IfProcessChildren<QueryT, TreeT>::call(query, children))
                        {
                        case IPC_LEFT:
                            context = children[0];
                            continue;
                        case IPC_RIGHT:
                            context = children[1];
                            continue;
                        case IPC_BOTH:
                            tree.setSlotFromContext(children[1], stackInstance.push());
                            context = children[0];
                            continue;
                        case IPC_NONE:
                            goto pop_label;
                        }
                    }
                    else
                    {
                        UnaryTrampoline<hkcdTreeQueries, V2>::processLeaf(tree, stackInstance, query, context);
                    }
                    pop_label:
                    if (stackInstance.m_stack.getSize() <= stackBase)
                    {
                        return;
                    }
                    tree.setContextFromSlot(stackInstance.pop(), context, false);
                }
            }
        }
    }
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> QueriesT;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> StackT;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<1> InnerQueryT;
typedef QueriesT::VisibilityWrapper<InnerQueryT> QueryT;

template void QueriesT::unary<hknpStaticCompoundShapeTree, StackT, QueryT>(
    const hknpStaticCompoundShapeTree&, StackT&, QueryT&);
}   // namespace ns_hkcdTreeQueries_unary_DynamicStorage6_VisibilityWrapper_RayCast_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14156e8b0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_RayCastWrapperExternal_RayCast_1 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void hkcdTreeQueries_unary_DynamicStorage6_RayCastWrapperExternal_RayCast_1(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_RayCastWrapperExternal_RayCast_1(void* tree, void* query)
{
    LocalArray stack(64);
    hkcdTreeQueries_unary_DynamicStorage6_RayCastWrapperExternal_RayCast_1(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_RayCastWrapperExternal_RayCast_1

// @f4 0x14156e9e0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_RayCastWrapperExternal_RayCast {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void hkcdTreeQueries_unary_DynamicStorage6_RayCastWrapperExternal_RayCast(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_RayCastWrapperExternal_RayCast(void* tree, void* query)
{
    LocalArray stack(64);
    hkcdTreeQueries_unary_DynamicStorage6_RayCastWrapperExternal_RayCast(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_RayCastWrapperExternal_RayCast

// @f4 0x14156eb10  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_VisibilityWrapper_RayCast_1 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void hkcdTreeQueries_unary_DynamicStorage6_VisibilityWrapper_RayCast_1(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_VisibilityWrapper_RayCast_1(void* tree, void* query)
{
    LocalArray stack(64);
    hkcdTreeQueries_unary_DynamicStorage6_VisibilityWrapper_RayCast_1(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_VisibilityWrapper_RayCast_1

// @f4 0x14156ec40  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_VisibilityWrapper_RayCast {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
};

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

// src: Havok 2014.1.0 (names and layouts)
struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            hkLifoAllocator_slowBlockFree(this, block, rounded);
        }
    }
};

__forceinline Element* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    return static_cast<Element*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(Element* block, int count)
{
    int bytes = (count * static_cast<int>(sizeof(Element)) + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    Element* data;
    int size;
    int capacityAndFlags;
    Element* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? hkAllocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        hkDeallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element)));
        }
    }
};

void hkcdTreeQueries_unary_DynamicStorage6_VisibilityWrapper_RayCast(void* object, LocalArray* array, void* argument);

// Fills a stack-backed scratch array of 64 elements through a helper, then releases it.
void hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_VisibilityWrapper_RayCast(void* tree, void* query)
{
    LocalArray stack(64);
    hkcdTreeQueries_unary_DynamicStorage6_VisibilityWrapper_RayCast(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpStaticCompoundShapeTree_VisibilityWrapper_RayCast

// @f4 0x14156f960  Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShapeInternals.h:70
namespace ns_hknpStaticCompoundShapeKeyMask_ctor {
struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int;
}
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk {
  struct Cache;
};
template <class T> class hkBlockStream {
public:
  class Writer;
};
class hkRefCountedProperties;
struct __declspec(align(16)) hknpShape : hkReferencedObject {
  enum ScaleMode { Surface, Vertices };
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  hkRefCountedProperties* m_properties;
  struct SdfQuery;
  struct SdfContactPoint;
  struct GetShapeKeysConfig;
  virtual hknpShapeType::Enum getType(void) const;
  virtual int calcSize(void) const;
  virtual void calcAabb(hkTransformf const &, hkAabb &) const;
  virtual hknpShapeSignals *getMutationSignals(void);
  virtual int getNumberOfSupportVertices(void) const;
  virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
  virtual void getSupportingVertex(hkVector4f const &, hkcdVertex *) const;
  virtual void convertVertexIdsToVertices(unsigned char const *, int,
                                          hkcdVertex *) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f &, int &) const;
  virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
  virtual int getSupportingFace(hkVector4f const &, hkVector4f const &,
                                hkcdGsk::Cache const *, bool, unsigned int,
                                hkVector4f &, int &) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
  virtual int
  getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                            hkBlockStream<SdfContactPoint>::Writer &) const;
  virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
};
class hknpCompositeShape : public hknpShape {
  char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>
    hknpShapeInstanceId;
struct hknpShapeInstance {
  hkTransformf m_transform;
  hkVector4f m_scale;
  hkRefPtr<const hknpShape> m_shape;
  hkUint16 m_shapeTag, m_destructionTag;
  hkUint8 m_padding[30];
  bool isFree() const { return m_padding[4] != 0; }
};
struct InstanceArray {
  struct Element {
    hknpShapeInstance m_pod;
  };
  hkArray<Element> m_elements;
  int m_firstFree;
  const hknpShapeInstance &operator[](hknpShapeInstanceId index) const {
    return m_elements[index.value()].m_pod;
  }
  int getSize() const { return m_elements.getSize(); }
};
class hknpCompoundShape : public hknpCompositeShape {
public:
  InstanceArray m_instances;
  const hknpShapeInstance &getInstance(hknpShapeInstanceId id) const {
    return m_instances[id];
  }
  void getAllInstanceIds(hkArray<hknpShapeInstanceId> &ids) const {
    const int count = m_instances.getSize();
    ids.reserve(count);
    for (int i = 0; i < count; ++i) {
      hknpShapeInstanceId id(i);
      if (!m_instances[id].isFree())
        ids.pushBackUnchecked(id);
    }
  }
  hkAabb m_aabb;
  hkBool m_isMutable;
  void *m_mutationSignals[3];
};
struct hknpStaticCompoundShapeData : hkReferencedObject {
  struct AabbTree {
    hkArray<hkUint64> m_nodes;
  } m_aabbTree;
};
class hknpStaticCompoundShape : public hknpCompoundShape {
public:
  hknpStaticCompoundShapeData *m_boundingVolumeData;
};
struct hknpShapeKeyMask : hkBaseObject {
  virtual bool commitChanges() = 0;
};
struct hknpCompoundShapeKeyMask : hknpShapeKeyMask {};
struct hknpCompoundShapeInternalsKeyMask : hknpCompoundShapeKeyMask {
  const hknpCompoundShape *m_shape;
  hkArray<hknpShapeKeyMask *> m_instanceMasks;
  hkArray<unsigned> m_filter;
};
class hknpStaticCompoundShapeKeyMask
    : public hknpCompoundShapeInternalsKeyMask {
public:
  hknpStaticCompoundShapeKeyMask(const hknpStaticCompoundShape *);
  virtual bool commitChanges();
};
// src: PC_PDB_2019 0x14156f960
hknpStaticCompoundShapeKeyMask::hknpStaticCompoundShapeKeyMask(
    const hknpStaticCompoundShape *shape) {
  m_shape = shape;
  m_filter.setSize(
      (shape->m_boundingVolumeData->m_aabbTree.m_nodes.getSize() + 31) / 32,
      ~0u);
  hkArray<hknpShapeInstanceId> ids;
  shape->getAllInstanceIds(ids);
  int maxId = 0;
  for (int i = 0; i < ids.getSize(); ++i)
    maxId = hkMath::max2(maxId, int(ids[i].value()));
  m_instanceMasks.setSize(maxId + 1, 0);
  for (int i = 0; i < ids.getSize(); ++i) {
    const hknpShapeInstanceId id = ids[i];
    const hknpShapeInstance &instance = shape->getInstance(id);
    const hknpShape *subShape = instance.m_shape;
    if (subShape->m_dispatchType == 2)
      m_instanceMasks[id.value()] = instance.m_shape->createShapeKeyMask();
  }
  hknpStaticCompoundShapeKeyMask::commitChanges();
}
}   // namespace ns_hknpStaticCompoundShapeKeyMask_ctor

// @f4 0x141570680  Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:241
namespace ns_hknpCompoundShapeInternalsKeyMask_dtor {
class hkMemoryAllocator {
public:
    virtual void Unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Deallocate(void* memory, uint32_t size);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

template <class T>
struct hkArray {
    __forceinline ~hkArray() {
        size = 0;
        int32_t current = capacityAndFlags;
        if (current >= 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->Deallocate(data, (current & 0x3fffffff) * static_cast<uint32_t>(sizeof(T)));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

// src: RTTI
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    uint32_t memSizeAndRefCount;
    uint32_t unk0c;
};

class hknpShapeKeyMask {
public:
    virtual ~hknpShapeKeyMask();
};

// src: RTTI
class hknpCompoundShapeInternalsKeyMask : public hkReferencedObject {
public:
    __forceinline ~hknpCompoundShapeInternalsKeyMask() {
        for (int32_t i = 0; i < instanceMasks.size; ++i) {
            if (instanceMasks.data[i]) {
                delete instanceMasks.data[i];
            }
        }
    }

    hkArray<hknpShapeKeyMask*> instanceMasks;
    hkArray<uint32_t> filter;
};

// Destroys the key mask (non-deleting).
void hknpCompoundShapeInternalsKeyMask_dtor(hknpCompoundShapeInternalsKeyMask* mask) {
    mask->hknpCompoundShapeInternalsKeyMask::~hknpCompoundShapeInternalsKeyMask();
}
}   // namespace ns_hknpCompoundShapeInternalsKeyMask_dtor

// @f4 0x141570fb0
namespace ns_hknpStaticCompoundShapeData_scalar_deleting_dtor {
extern "C" void* (__stdcall* imp_TlsGetValue)(unsigned long dwTlsIndex);   // TlsGetValue import
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(imp_TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t m_stack_m_impl;
    uint64_t unk10;
    uint64_t m_stack_m_cur;
    uint64_t m_stack_m_end;
    uint64_t m_stack_m_firstNonLifoEnd;
    uint64_t m_stack_m_cachedEmptySlab;
    uint64_t m_stack_m_slabAllocator;
    uint64_t m_stack_m_largeAllocator;
    uint64_t m_stack_m_internalAllocator;
    uint64_t m_temp;
    hkMemoryAllocator* m_heap;   // 58
};
template <typename T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSize == 0xffff ? static_cast<int>(nbytes) : b->m_memSize);
    }
    uint16_t m_referenceCount;   // 08
    uint16_t m_memSize;          // 0a
    uint32_t m_pad0c;
};
struct hknpStaticCompoundShapeDataInstanceEntry { uint16_t m_a, m_b, m_c; };
class __declspec(novtable) hknpStaticCompoundShapeData : public hkReferencedObject {
public:
    virtual ~hknpStaticCompoundShapeData() {}
    void* hknpStaticCompoundShapeData_scalar_deleting_dtor(unsigned flags);   // scalar deleting destructor
    hkArray<hknpStaticCompoundShapeDataInstanceEntry> m_triangleIndices;   // 10
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// unnamed: hknpStaticCompoundShapeData scalar deleting destructor
void* hknpStaticCompoundShapeData::hknpStaticCompoundShapeData_scalar_deleting_dtor(unsigned flags) {
    this->hknpStaticCompoundShapeData::~hknpStaticCompoundShapeData();
    if (flags & 1)
        hknpStaticCompoundShapeData::operator delete(this, sizeof(hknpStaticCompoundShapeData));
    return this;
}
}   // namespace ns_hknpStaticCompoundShapeData_scalar_deleting_dtor
