// Functions of Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <tmmintrin.h>
#include <nmmintrin.h>
#include <intrin.h>
#include <string.h>
#include "shared/hkSignal.h"
#include "types/hknpExternMeshShapeGeometry.h"
#include "types/hkRefCountedProperties.h"
#include "hknpCollisionTypes.h"
#include "types/hknpCompositeShape.h"
#include "shared/hknpCollisionQueryContext.h"

// @f4 0x14165d860  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape.cpp:75
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpExternMeshShape_rebuild {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const char str_Not_enough_bits_reserved_for_shape_keys[];
extern const char str_Collide_Shape_Composite_Mesh_Extern_hknp[];

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;

        __forceinline void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = hkUint32(ticks);
        }
    };

    static __forceinline hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    __forceinline hkBool memoryAvailable() { return m_end < m_capacityMinusReserve; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    __forceinline void addTimer(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = name;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusReserve;
    hkBool m_isBufferAllocatedOnTheHeap;
};

class hkTimeBlock
{
public:
    __forceinline hkTimeBlock(hkMonitorStream* __restrict& stream) : m_stream(stream) {}
    __forceinline ~hkTimeBlock() { m_stream->addTimer("Et"); }

    hkMonitorStream* __restrict& m_stream;
};

// Q14: the Prepare block keeps its own copy of the stream pointer (taken by const reference)
class hkTimeBlockCopy
{
public:
    __forceinline hkTimeBlockCopy(hkMonitorStream* __restrict const& stream) : m_stream(stream) {}
    __forceinline ~hkTimeBlockCopy() { m_stream->addTimer("Et"); }

    hkMonitorStream* m_stream;
};

template <typename T>
class hkSignal1
{
public:
    void fire(T value);

    void* m_slots;
};

class hkcdSimdTree
{
public:
    struct Node
    {
        hkVector4 m_lx;
        hkVector4 m_hx;
        hkVector4 m_ly;
        hkVector4 m_hy;
        hkVector4 m_lz;
        hkVector4 m_hz;
        hkUint32 m_data[4];
    };

    struct BuildContext
    {
        hkUint64 m_unk00;
        hkUint64 m_unk08;
        hkUint64 m_unk10;
        hkUint32 m_unk18;
        hkBool m_fitOnly;
        hkArray<hkVector4> m_points;
    };

    void clear();
    void buildFromAabbs(BuildContext& context, const hkAabb* aabbs);

    hkUint64 m_unk00;
    hkArray<Node> m_nodes;
};

namespace hkcdTriangleUtil
{
    hkBool32 __cdecl isDegenerate(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkSimdFloat32& tolerance);
}

struct hknpExternMeshShapeBuildContext : public hkcdSimdTree::BuildContext
{
    hkcdSimdTree m_tree;
    hkSignal1<hkUint8> m_treeChangedSignal;
};

struct hknpExternMeshShapeData : public hkReferencedObject
{
    hkUint64 m_unk10;
    hkUint64 m_unk18;
    hkUint64 m_unk20;
    hkUint64 m_unk28;
    hkUint64 m_unk30;
    hkUint64 m_unk38;
    hkcdSimdTree m_simdTree;
    hknpExternMeshShapeBuildContext* m_buildContext;
};




class hknpExternMeshShape : public hknpCompositeShape
{
public:
    enum RebuildFlagsEnum
    {
        REBUILD_TREE_INCREMENTAL = 1,
        REBUILD_KEEP_POINTS = 2,
    };

    hkResult rebuild(hkFlags<RebuildFlagsEnum, hkUint32> flags, hkReal degenerateTriangleTolerance);

    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_boundingVolumeData;
};

// src: PC_PDB_2019 0x14165d860
hkResult hknpExternMeshShape::rebuild(hkFlags<RebuildFlagsEnum, hkUint32> flags, hkReal degenerateTriangleTolerance)
{
    // Q14: restrict-qualified timer stream pointers, as the library's timer macro declares them
    hkMonitorStream* __restrict _timerStreamPtr76 = hkMonitorStream::getInstancePtr();
    _timerStreamPtr76->addTimer("TthknpExternMeshShape::rebuild");
    hkTimeBlock timer76(_timerStreamPtr76);

    hknpExternMeshShapeData* data = const_cast<hknpExternMeshShapeData*>(m_boundingVolumeData);
    hknpExternMeshShapeBuildContext& buildContext = *data->m_buildContext;
    buildContext.m_fitOnly = flags.anyIsSet(REBUILD_KEEP_POINTS) != 0;

    const int numTriangles = m_geometry->getNumTriangles();
    const int shapeKeyMask = (1 << m_numShapeKeyBits) - 1;
    const int maxTriangleIndex = numTriangles - 1;
    if (!(maxTriangleIndex <= shapeKeyMask))
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << str_Not_enough_bits_reserved_for_shape_keys;
        if (hkError::messageError(0xcccbf76d, assertBuf, str_Collide_Shape_Composite_Mesh_Extern_hknp, 94))
        {
            __debugbreak();
        }
    }

    if (numTriangles != buildContext.m_points.getSize())
    {
        buildContext.m_points.setSize(numTriangles);
        for (int i = 0; i < numTriangles; i++)
        {
            buildContext.m_points[i].setInt24W(i);
        }
        buildContext.m_fitOnly = false;
    }

    hkArray<hkAabb, hkContainerTempAllocator> tempAabbs(numTriangles);

    {
        hkMonitorStream* __restrict _timerStreamPtr110 = hkMonitorStream::getInstancePtr();
        _timerStreamPtr110->addTimer("TtGather AABBs");
        hkTimeBlock timer110(_timerStreamPtr110);

        const bool checkAndInvalidateDegeneratedTriangles = degenerateTriangleTolerance > 0.0f;
        const hkSimdReal tolerance = hkSimdReal::fromFloat(degenerateTriangleTolerance);
        const hkSimdReal invalidTriangleMargin = hkSimdReal::getConstant<HK_QUADREAL_EPS>() * hkSimdReal::getConstant<HK_QUADREAL_2>();

        for (int triangleIndex = 0; triangleIndex < numTriangles; triangleIndex++)
        {
            hkVector4 vertices[3];
            m_geometry->getTriangleVertices(triangleIndex, vertices);

            // Q14: restrict-qualified AABB pointer: the max corner is stored before the min corner
            hkAabb* __restrict aabb = &tempAabbs[triangleIndex];
            aabb->setFromTriangle(vertices[0], vertices[1], vertices[2]);

            if (vertices[0].equal(vertices[1]).allAreSet<hkVector4ComparisonMask::MASK_XYZ>() ||
                (checkAndInvalidateDegeneratedTriangles &&
                 hkcdTriangleUtil::isDegenerate(vertices[0], vertices[1], vertices[2], tolerance)))
            {
                hkVector4 centroid;
                centroid.setInterpolate(aabb->m_min, aabb->m_max, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
                aabb->m_min.setAdd(centroid, invalidTriangleMargin);
                aabb->m_max.setSub(centroid, invalidTriangleMargin);
            }
        }
    }

    if (!buildContext.m_fitOnly)
    {
        hkMonitorStream* __restrict _timerStreamPtr132 = hkMonitorStream::getInstancePtr();
        // Q14: the command pointer is read before the space check in this block
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(_timerStreamPtr132->getEnd());
        if (_timerStreamPtr132->memoryAvailable())
        {
            h->m_commandAndMonitor = "TtPrepare";
            h->setTime();
            _timerStreamPtr132->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeBlockCopy timer132(_timerStreamPtr132);

        // Q14: restrict-qualified point pointer lets the half constant and the stream limit stay in registers
        hkVector4* __restrict points = buildContext.m_points.begin();
        for (int i = 0; i < numTriangles; i++)
        {
            hkVector4 centroid;
            tempAabbs[points[i].getInt24W()].getCenter(centroid);
            points[i].setXYZ(centroid);
        }
    }

    {
        hkMonitorStream* __restrict _timerStreamPtr144 = hkMonitorStream::getInstancePtr();
        _timerStreamPtr144->addTimer("TtRebuild");
        hkTimeBlock timer144(_timerStreamPtr144);

        if (flags.anyIsSet(REBUILD_TREE_INCREMENTAL))
        {
            if (buildContext.m_fitOnly)
            {
                buildContext.m_tree.m_nodes.clear();
                buildContext.m_tree.m_nodes.append(data->m_simdTree.m_nodes);
            }
            buildContext.m_tree.buildFromAabbs(buildContext, tempAabbs.begin());
        }
        else
        {
            buildContext.m_tree.clear();
            data->m_simdTree.buildFromAabbs(buildContext, tempAabbs.begin());
            buildContext.m_treeChangedSignal.fire(3);
        }
    }

    return HK_SUCCESS;
}
}   // namespace ns_hknpExternMeshShape_rebuild
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14165e0a0  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape.cpp:192
namespace ns_hknpExternMeshShape_queryAabbImpl_hkArray {
// src: RTTI
struct hkcdSimdTree {
  struct Node {
    char bounds[112];
    __m128 lx, hx;
  };
  struct LeafCollector {
    virtual ~LeafCollector() {}
    virtual void unk00(const unsigned *, int) = 0;
  };
  int m_storage;
  Node *m_nodes;
};

struct hknpExternMeshShapeData {
  char reference[16];
  char staticTree[48];
  hkcdSimdTree m_simdTree;
};
struct hknpExternMeshShape {
  char shapeData[0x68];
  hknpExternMeshShapeData *m_boundingVolumeData;
};
struct hknpAabbQuery {
  char filter[32];
  hkAabb bounds;
};
struct MeshQuery {
  const hknpExternMeshShape *shape;
  hknpCollisionQueryContext *context;
  const hknpAabbQuery *query;
  const void *queryInfo, *targetInfo, *codec, *filter;
  void *collector;
};
extern void hkcdSimdTree_aabbOverlapsNearMiss_hkArray(const hkcdSimdTree *, const hkAabb &, MeshQuery *,
                          hkAabb &, unsigned);
extern void hkcdSimdTree_aabbOverlaps_hkArray_hkContainerHeapAllocator_hkAabb(const hkcdSimdTree *, const hkAabb &, MeshQuery *,
                          unsigned);
extern void hkcdTreeQueries_aabbOverlapsNearMiss_hkcdStaticTree_DefaultTreeStorage6_hknpExternMeshShapeInternals_hkArray(const void *, const hkAabb &, MeshQuery *, hkAabb &);
extern void hkcdTreeQueries_unary_DefaultTreeStorage6_hknpExternMeshShapeInternals_hkArray(const void *, void *, void *);
struct TreeSlot {
  hkAabb m_bounds;
  int m_index;
};
// src: PC_PDB_2019 0x140235a70
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  // src: PC_PDB_2019 0x140235a70
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  // src: PC_PDB_2019 0x14023a1e0
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct OverlapWrapper {
  MeshQuery &m_query;
  hkAabb m_aabb;
};

void hknpExternMeshShape_queryAabbImpl_hkArray(const hknpExternMeshShape *shape, hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query,
                   const void *queryShapeInfo, const void *targetShapeFilterData,
                   const void *targetShapeInfo, void *hits, hkAabb *nmpInOut) {
  hknpExternMeshShapeData *data = shape->m_boundingVolumeData;
  MeshQuery emsQuery = {shape,      queryContext,        &query, queryShapeInfo,
                        targetShapeInfo, queryContext->m_shapeTagCodec, targetShapeFilterData, hits};
  if (_mm_movemask_ps(_mm_cmple_ps(data->m_simdTree.m_nodes->lx,
                                   data->m_simdTree.m_nodes->hx))) {
    if (nmpInOut)
      hkcdSimdTree_aabbOverlapsNearMiss_hkArray(&data->m_simdTree, query.bounds, &emsQuery, *nmpInOut, 1);
    else
      hkcdSimdTree_aabbOverlaps_hkArray_hkContainerHeapAllocator_hkAabb(&data->m_simdTree, query.bounds, &emsQuery, 1);
  } else if (nmpInOut)
    hkcdTreeQueries_aabbOverlapsNearMiss_hkcdStaticTree_DefaultTreeStorage6_hknpExternMeshShapeInternals_hkArray(data->staticTree, query.bounds, &emsQuery, *nmpInOut);
  else {
    OverlapWrapper wrapper = {emsQuery, query.bounds};
    hkLocalArray<TreeSlot> stack(64);
    hkcdTreeQueries_unary_DefaultTreeStorage6_hknpExternMeshShapeInternals_hkArray(data->staticTree, &stack, &wrapper);
  }
}
}   // namespace ns_hknpExternMeshShape_queryAabbImpl_hkArray

// @f4 0x14165e2c0  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShape.cpp:232
namespace ns_hknpExternMeshShape_queryAabbImpl_hknpCollisionQueryCollector {
class hknpCollisionQueryCollector;
struct hkcdSimdTree {
  struct Node {
    char bounds[112];
    __m128 lx, hx;
  };
  struct LeafCollector {
    virtual ~LeafCollector() {}
    virtual void addLeaves(const unsigned *, int) = 0;
  };
  int m_storage;
  Node *m_nodes;
};

struct hknpExternMeshShapeData {
  char reference[16];
  char staticTree[48];
  hkcdSimdTree simdTree;
};
struct hknpExternMeshShape {
  char shapeData[0x68];
  hknpExternMeshShapeData *m_boundingVolumeData;
};
struct hknpAabbQuery {
  char filter[32];
  hkAabb bounds;
};
struct MeshQuery {
  const hknpExternMeshShape *shape;
  hknpCollisionQueryContext *context;
  const hknpAabbQuery *query;
  const void *queryInfo, *targetInfo, *codec, *filter;
  void *collector;
};
extern void hkcdSimdTree_aabbOverlapsNearMiss_hknpCollisionQueryCollector(const hkcdSimdTree *, const hkAabb &, MeshQuery *,
                          hkAabb &, unsigned);
extern void hkcdSimdTree_aabbOverlaps_hknpCollisionQueryCollector_hkAabb(const hkcdSimdTree *, const hkAabb &, MeshQuery *,
                          unsigned);
extern void hkcdTreeQueries_aabbOverlapsNearMiss_hknpExternMeshShape(const void *, const hkAabb &, MeshQuery *, hkAabb &);
extern void hkcdTreeQueries_unary_DefaultTreeStorage6_hknpExternMeshShapeInternals_hknpCollisionQueryCollector(const void *, void *, void *);
struct TreeSlot {
  hkAabb m_bounds;
  int m_index;
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct OverlapWrapper {
  MeshQuery &m_query;
  hkAabb m_aabb;
};

void hknpExternMeshShape_queryAabbImpl_hknpCollisionQueryCollector(const hknpExternMeshShape *shape, hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query,
                   const void *queryShapeInfo, const void *targetShapeFilterData,
                   const void *targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb *nmpInOut) {
  hknpExternMeshShapeData *data = shape->m_boundingVolumeData;
  MeshQuery emsQuery = {shape,      queryContext,        &query, queryShapeInfo,
                        targetShapeInfo, queryContext->m_shapeTagCodec, targetShapeFilterData, collector};
  if (_mm_movemask_ps(_mm_cmple_ps(data->simdTree.m_nodes->lx,
                                   data->simdTree.m_nodes->hx))) {
    if (nmpInOut)
      hkcdSimdTree_aabbOverlapsNearMiss_hknpCollisionQueryCollector(&data->simdTree, query.bounds, &emsQuery, *nmpInOut, 1);
    else
      hkcdSimdTree_aabbOverlaps_hknpCollisionQueryCollector_hkAabb(&data->simdTree, query.bounds, &emsQuery, 1);
  } else if (nmpInOut)
    hkcdTreeQueries_aabbOverlapsNearMiss_hknpExternMeshShape(data->staticTree, query.bounds, &emsQuery, *nmpInOut);
  else {
    OverlapWrapper wrapper = {emsQuery, query.bounds};
    hkLocalArray<TreeSlot> stack(64);
    hkcdTreeQueries_unary_DefaultTreeStorage6_hknpExternMeshShapeInternals_hknpCollisionQueryCollector(data->staticTree, &stack, &wrapper);
  }
}
}   // namespace ns_hknpExternMeshShape_queryAabbImpl_hknpCollisionQueryCollector

// @f4 0x1416730d0  Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree.inl:746
namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Trampoline_hknpCollisionQueryCollector {
struct hknpCpuFeatures {
    unsigned int m_words[5];
    unsigned int m_flags;
};

extern "C" {
    extern const hknpCpuFeatures* hkSingleton_hkHardwareInfo_s_instance;
    extern const union { float f[4]; __m128 q; } g_vectorfConstants_46_m128_f32_0;
    extern const __m128i hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[16];
    extern const int hkcdSimdTreeUtils_Tables_g_maskToBitCount[16];
    extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[32];
    extern const char str_P_P4_Other_DevRel_Clients_Bethesda_Insti_2[];
}

static __forceinline void splitOverlap(hkVector4fComparison ov, const hkVector4fComparison& isInt, hkVector4fComparison& ovInt, hkVector4fComparison& ovLeaf) {
    ovInt.setAnd(isInt, ov);
    ovLeaf.setAndNot(ov, isInt);
}
static __forceinline void storeIntVec(unsigned int* dst, hkIntVector v) {
    v.storeNotAligned<4>(dst);
}

struct hkcdSimdTree {
    struct Node {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkUint32 m_data[4];
    };
    void* m_alloc;
    const Node* m_nodes;
    int m_numNodes;
    int m_capacityAndFlags;
};

struct hknpBodyId {
    unsigned int m_serialAndIndex;
    __forceinline hknpBodyId() : m_serialAndIndex(0x7fffffffu) {}
    __forceinline explicit hknpBodyId(unsigned int v) : m_serialAndIndex(v) {}
};

struct hknpBody {
    unsigned char m_fields[0x60];
    hknpBodyId m_id;
};

struct hknpExternMeshShapeGeometry {
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual void u5();
    virtual unsigned short getMaterialId(unsigned int leafIdx);
};

struct hknpExternMeshShape {
    unsigned char m_header[0x12];
    unsigned char m_numShapeKeyBits;
    unsigned char m_fields[0x4d];
    hknpExternMeshShapeGeometry* m_geometry;
};

struct hknpFilterInfo {
    void* m_unused;
    void* m_filter;
};

struct hknpCollisionFilterData {
    unsigned short m_materialId;
    unsigned short m_pad0;
    unsigned int m_collisionFilterInfo;
    unsigned long long m_userData;
};

struct hknpShapeTagCodec {
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual void filter(unsigned short matId, int queryType, const hknpBody* body, const void* rootShape, const void* leafShape, unsigned int shapeKey, void* unused, hknpCollisionFilterData* outData);
};

struct hknpFilterInput {
    unsigned short m_materialId;
    unsigned short m_pad0;
    unsigned int m_collisionFilterInfo;
    unsigned long long m_userData;
    const hknpBody* m_body;
    const void* m_rootShape;
    const void* m_leafShape;
    unsigned int m_shapeKey;
    unsigned int m_pad1;
    void* m_extra;
    __forceinline hknpFilterInput() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};

struct hknpCollisionFilter {
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual bool isCollisionEnabled(int queryType, bool flag, const hknpFilterInput* a, const hknpFilterInput* b);
};

struct hknpCollisionFilterContext {
    hknpCollisionFilter* m_filter;
    hknpCollisionFilterData m_filterData;
};

struct hknpQueryTarget {
    const hknpBody* m_body;
    const void* m_rootShape;
    const void* m_leafShape;
    unsigned int m_key;
    int m_usedBits;
};

struct hknpCollisionResult {
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    unsigned int m_pad0;
    hknpBodyId m_queryBodyId;
    unsigned short m_queryMatId;
    unsigned short m_pad1;
    unsigned int m_queryShapeKey;
    unsigned int m_queryFilterInfo;
    unsigned long long m_queryUserData;
    hknpBodyId m_hitBodyId;
    unsigned short m_hitMatId;
    unsigned short m_pad2;
    unsigned int m_hitShapeKey;
    unsigned int m_hitFilterInfo;
    unsigned long long m_hitUserData;
    unsigned long long m_queryType;

    __forceinline hknpCollisionResult() {
        m_fraction = 3.40282e38f;
        m_queryBodyId = hknpBodyId(0x7fffffffu);
        m_position.m_quad = _mm_setzero_ps();
        m_normal.m_quad = _mm_setzero_ps();
        m_queryShapeKey = 0xffffffffu;
        m_queryMatId = 0xffff;
        m_queryFilterInfo = 0;
        m_queryUserData = 0;
        m_hitBodyId = hknpBodyId(0x7fffffffu);
        m_hitShapeKey = 0xffffffffu;
        m_hitMatId = 0xffff;
        m_hitFilterInfo = 0;
        m_hitUserData = 0;
        m_queryType = 5;
    }
};

class hknpCollisionQueryCollector {
public:
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void addHit(const hknpCollisionResult& result);
};

namespace hknpExternMeshShapeInternals {
    template <typename COLLECTOR>
    struct AabbOverlaps {
        const hknpExternMeshShape* m_shape;
        const hknpFilterInfo* m_filterInfo;
        const hknpCollisionFilterContext* m_collisionFilter;
        const hknpQueryTarget* m_queryTarget;
        const hknpQueryTarget* m_hitTarget;
        hknpShapeTagCodec* m_materialFilter;
        const hknpCollisionFilterData* m_defaultFilterData;
        COLLECTOR* m_collector;

        static __forceinline unsigned int composeShapeKeySizeof(unsigned int baseKey, int usedBits, unsigned int leafIdx, unsigned char numBits) {
            unsigned int totalBits = (unsigned int)numBits + (unsigned int)usedBits;
            return (((leafIdx + 1u) << ((sizeof(unsigned int) * 8) - (totalBits & 0xffu))) - 1u) | (baseKey & hknpShapeKeyPath_usedBitsMaskTable[usedBits]);
        }

        static __forceinline hknpBodyId getBodyId(const hknpBody* body) {
            return body ? body->m_id : hknpBodyId();
        }

        static __forceinline void addFilteredHit(const hknpBody* queryBody, const hknpBody* hitBody, const hknpCollisionFilterData& queryFilter, COLLECTOR* collector, unsigned int shapeKey, const hknpCollisionFilterData& hitFilter) {
            hknpCollisionResult res;
            res.m_queryBodyId = getBodyId(queryBody);
            res.m_queryMatId = queryFilter.m_materialId;
            res.m_queryFilterInfo = queryFilter.m_collisionFilterInfo;
            res.m_queryUserData = queryFilter.m_userData;
            res.m_hitBodyId = getBodyId(hitBody);
            res.m_hitShapeKey = shapeKey;
            res.m_hitMatId = hitFilter.m_materialId;
            res.m_hitFilterInfo = hitFilter.m_collisionFilterInfo;
            res.m_hitUserData = hitFilter.m_userData;
            collector->addHit(res);
        }

        __forceinline void processLeaf(unsigned int leafIdx) {
            unsigned int shapeKey = composeShapeKeySizeof(m_hitTarget->m_key, m_hitTarget->m_usedBits, leafIdx, m_shape->m_numShapeKeyBits);

            if (m_filterInfo->m_filter != 0) {
                hknpCollisionFilterData fdata = *m_defaultFilterData;
                unsigned short matId = m_shape->m_geometry->getMaterialId(leafIdx);
                m_materialFilter->filter(matId, 5, m_hitTarget->m_body, m_hitTarget->m_rootShape, m_shape, shapeKey, 0, &fdata);

                if (m_collisionFilter->m_filter != 0) {
                    hknpFilterInput inA;
                    const hknpCollisionFilterContext* cf = m_collisionFilter;
                    inA.m_materialId = cf->m_filterData.m_materialId;
                    inA.m_collisionFilterInfo = cf->m_filterData.m_collisionFilterInfo;
                    inA.m_userData = cf->m_filterData.m_userData;
                    inA.m_body = m_queryTarget->m_body;
                    inA.m_rootShape = m_queryTarget->m_rootShape;
                    inA.m_leafShape = m_queryTarget->m_leafShape;
                    inA.m_shapeKey = m_queryTarget->m_key;
                    inA.m_extra = 0;

                    hknpFilterInput inB;
                    inB.m_materialId = fdata.m_materialId;
                    inB.m_collisionFilterInfo = fdata.m_collisionFilterInfo;
                    inB.m_userData = fdata.m_userData;
                    inB.m_body = m_hitTarget->m_body;
                    inB.m_rootShape = m_hitTarget->m_rootShape;
                    inB.m_leafShape = m_shape;
                    inB.m_shapeKey = shapeKey;
                    inB.m_extra = 0;

                    if (!m_collisionFilter->m_filter->isCollisionEnabled(5, true, &inA, &inB)) {
                        return;
                    }
                }

                addFilteredHit(m_queryTarget->m_body, m_hitTarget->m_body, m_collisionFilter->m_filterData, m_collector, shapeKey, fdata);
            } else {
                const hknpBody* hitBody = m_hitTarget->m_body;
                const hknpBody* queryBody = m_queryTarget->m_body;
                COLLECTOR* col = m_collector;
                hknpCollisionResult res;
                res.m_queryBodyId = getBodyId(queryBody);
                res.m_hitBodyId = getBodyId(hitBody);
                res.m_hitShapeKey = shapeKey;
                col->addHit(res);
            }
        }
    };
}

namespace hkcdSimdTreeUtils {
    struct TransposedAabb {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;

        __forceinline hkVector4fComparison overlaps(const hkcdSimdTree::Node& n) const {
            hkVector4fComparison oy, ox, oz;
            oy.setAnd(m_ly.lessEqual(n.m_hy), n.m_ly.lessEqual(m_hy));
            ox.setAnd(m_lx.lessEqual(n.m_hx), n.m_lx.lessEqual(m_hx));
            oz.setAnd(n.m_hz.greaterEqual(m_lz), n.m_lz.lessEqual(m_hz));
            oy.setAnd(oy, ox);
            oy.setAnd(oy, oz);
            return oy;
        }
    };

    // Compare helpers in the shape of the Havok 2014.1 SDK (Common/Base/Math/Vector/hkVectorSort.h).
    struct hkVectorSort {
        template <hkMathSortDir ORDER>
        static __forceinline hkVector4Comparison vectorCompareT(const hkIntVector& a, const hkIntVector& b) { return (ORDER == HK_SORT_ASCENDING) ? a.compareLessThanS32(b) : b.compareLessThanS32(a); }

        template <hkMathSortDir ORDER>
        static __forceinline hkVector4Comparison vectorCompareT(const hkVector4& a, const hkVector4& b) { return (ORDER == HK_SORT_ASCENDING) ? a.less(b) : b.less(a); }
    };

    struct CompactAndCount_SSE42 {
        static __forceinline int compact(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector& valsOut) {
            int m = mask.getMask();
            int cnt = (int)_mm_popcnt_u32((unsigned int)m);
            valsOut.m_quad = _mm_shuffle_epi8(vals.m_quad, hkcdSimdTreeUtils_CompactAndCount_SSE_Base_g_compactVectorTable[m]);
            return cnt;
        }
    };

    struct CompactAndCount_GenericSimd {
        static __forceinline int compact(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector& valsOut) {
            __m128 kw = _mm_load_ps(g_vectorfConstants_46_m128_f32_0.f);
            int m = mask.getMask();
            hkVector4f keys;
            keys.m_quad = _mm_and_ps(kw, mask.m_mask);

            hkIntVector yxwz_v; yxwz_v.m_quad = _mm_shuffle_epi32(vals.m_quad, 0xb1);
            hkVector4f yxwz_k; yxwz_k.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, 0xb1);
            hkVector4f yyww; yyww.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, 0xf5);
            hkVector4f xxzz; xxzz.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, 0xa0);
            hkVector4fComparison c1 = hkVectorSort::vectorCompareT<HK_SORT_DESCENDING>(yyww, xxzz);
            hkVector4f k1; k1.setSelect(c1, yxwz_k, keys);
            hkIntVector v1; v1.setSelect(c1, yxwz_v, vals);

            hkIntVector zwxy_v; zwxy_v.m_quad = _mm_shuffle_epi32(v1.m_quad, 0x4e);
            hkVector4f zwxy_k; zwxy_k.m_quad = _mm_shuffle_ps(k1.m_quad, k1.m_quad, 0x4e);
            hkVector4f zwzw; zwzw.m_quad = _mm_movehl_ps(k1.m_quad, k1.m_quad);
            hkVector4f xyxy; xyxy.m_quad = _mm_movelh_ps(k1.m_quad, k1.m_quad);
            hkVector4fComparison c2 = hkVectorSort::vectorCompareT<HK_SORT_DESCENDING>(zwzw, xyxy);
            hkVector4f k2; k2.setSelect(c2, zwxy_k, k1);
            hkIntVector v2; v2.setSelect(c2, zwxy_v, v1);

            hkIntVector xzyw_v; xzyw_v.m_quad = _mm_shuffle_epi32(v2.m_quad, 0xd8);
            hkVector4f xzzw; xzzw.m_quad = _mm_shuffle_ps(k2.m_quad, k2.m_quad, 0xe8);
            hkVector4f xyyw; xyyw.m_quad = _mm_shuffle_ps(k2.m_quad, k2.m_quad, 0xd4);
            hkVector4fComparison c3 = hkVectorSort::vectorCompareT<HK_SORT_DESCENDING>(xzzw, xyyw);
            valsOut.setSelect(c3, xzyw_v, v2);
            return hkcdSimdTreeUtils_Tables_g_maskToBitCount[m];
        }
    };

    template <typename QUERY>
    static __forceinline void emitLeaves(QUERY& query, const hkIntVector& leafIds, int nLeaf) {
        switch (nLeaf) {
            case 4: query.processLeaf((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(leafIds.m_quad, 0xff)));
            case 3: query.processLeaf((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(leafIds.m_quad, 0xaa)));
            case 2: query.processLeaf((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(leafIds.m_quad, 0x55)));
            case 1: query.processLeaf((unsigned int)_mm_cvtsi128_si32(leafIds.m_quad));
            default: break;
        }
    }

    static __forceinline hkVector4fComparison nodeOverlaps(const TransposedAabb& aabb, const hkcdSimdTree::Node& n) {
        return aabb.overlaps(n);
    }

    template <typename COMPACT, typename QUERY>
    static __forceinline void traverseLoop(
        const hkcdSimdTree::Node* nodes,
        const TransposedAabb& aabb,
        QUERY& query,
        unsigned int* stack,
        unsigned int* top)
    {
        hkIntVector zero;
        zero.setZero();
        long long count = 1;
        do {
            if ((unsigned long long)count >= 2) {
                const unsigned int index0 = top[-2];
                const unsigned int index1 = top[-1];
                const hkcdSimdTree::Node& n0 = nodes[index0];
                const hkcdSimdTree::Node& n1 = nodes[index1];

                hkIntVector data0;
                data0.load<4>(n0.m_data);
                hkIntVector sh0;
                sh0.setShiftRight32<1>(data0);
                hkIntVector flag0;
                flag0.setShiftLeft32<31>(data0);
                hkVector4fComparison isInt0 = flag0.compareEqualS32(zero);
                hkVector4fComparison ov0 = nodeOverlaps(aabb, n0);
                hkVector4fComparison ovInt0, ovLeaf0;
                splitOverlap(ov0, isInt0, ovInt0, ovLeaf0);
                hkIntVector intIds0;
                int nInt0 = COMPACT::compact(ovInt0, sh0, intIds0);
                storeIntVec(top - 2, intIds0);
                top = (top + nInt0) - 2;
                hkIntVector leafIds0;
                int nLeaf0 = COMPACT::compact(ovLeaf0, sh0, leafIds0);
                emitLeaves(query, leafIds0, nLeaf0);

                hkIntVector data1;
                data1.load<4>(n1.m_data);
                hkIntVector sh1;
                sh1.setShiftRight32<1>(data1);
                hkIntVector flag1;
                flag1.setShiftLeft32<31>(data1);
                hkVector4fComparison isInt1 = flag1.compareEqualS32(zero);
                hkVector4fComparison ov1 = nodeOverlaps(aabb, n1);
                hkVector4fComparison ovInt1, ovLeaf1;
                splitOverlap(ov1, isInt1, ovInt1, ovLeaf1);
                hkIntVector intIds1;
                int nInt1 = COMPACT::compact(ovInt1, sh1, intIds1);
                storeIntVec(top, intIds1);
                top += nInt1;
                hkIntVector leafIds1;
                int nLeaf1 = COMPACT::compact(ovLeaf1, sh1, leafIds1);
                emitLeaves(query, leafIds1, nLeaf1);
            } else {
                const hkcdSimdTree::Node& n0 = nodes[*--top];
                hkIntVector data0;
                data0.load<4>(n0.m_data);
                hkIntVector sh0;
                sh0.setShiftRight32<1>(data0);
                hkIntVector flag0;
                flag0.setShiftLeft32<31>(data0);
                hkVector4fComparison isInt0 = flag0.compareEqualS32(zero);
                hkVector4fComparison ov0 = nodeOverlaps(aabb, n0);
                hkVector4fComparison ovInt0, ovLeaf0;
                splitOverlap(ov0, isInt0, ovInt0, ovLeaf0);
                hkIntVector intIds0;
                int nInt0 = COMPACT::compact(ovInt0, sh0, intIds0);
                storeIntVec(top, intIds0);
                top += nInt0;
                hkIntVector leafIds0;
                int nLeaf0 = COMPACT::compact(ovLeaf0, sh0, leafIds0);
                emitLeaves(query, leafIds0, nLeaf0);
            }
            count = top - stack;
        } while (count != 0);
    }

    template <int N, typename QUERY>
    void aabbOverlaps_Trampoline(
        const hkcdSimdTree* tree,
        const TransposedAabb& aabbT,
        QUERY& query,
        unsigned int root);

    // src: PC_PDB_2019 0x1416730d0
    template <>
    void aabbOverlaps_Trampoline<0, hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >(
        const hkcdSimdTree* tree,
        const TransposedAabb& aabbT,
        hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>& query,
        unsigned int root)
    {
        unsigned int buffer[256];
        unsigned int* top = buffer;
        const hkcdSimdTree::Node* nodes = tree->m_nodes;
        buffer[255] = 0xcf213844u;
        *top++ = root;

        if ((hkSingleton_hkHardwareInfo_s_instance->m_flags & 0x820040u) == 0x820040u) {
            traverseLoop<CompactAndCount_SSE42>(nodes, aabbT, query, buffer, top);
        } else {
            traverseLoop<CompactAndCount_GenericSimd>(nodes, aabbT, query, buffer, top);
        }

        if (buffer[255] != 0xcf213844u) {
            char assertBuf[0x200];
            hkErrStream ostr(assertBuf, 0x200);
            ostr << "Stack overflow";
            if (hkError::messageError((int)0xca3f6c0f, assertBuf, str_P_P4_Other_DevRel_Clients_Bethesda_Insti_2, 0x2f3)) {
                __debugbreak();
            }
        }
    }
}
}   // namespace ns_hkcdSimdTreeUtils_aabbOverlaps_Trampoline_hknpCollisionQueryCollector

// @f4 0x14167be80  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:761
namespace hkcdDynamicTree
{
struct AnisotropicMetric;
struct CodecRawUint;

template <int, typename, typename>
struct DynamicStorage
{
    typedef hkUint32 Index;

    struct Node
    {
        hkAabb m_bounds;
        Index m_parent;
        Index m_children[2];

        // Unused nodes store the free-list link in the first word of the bounds.
        Index getNextFree() const
        {
            Index nextFree;
            memcpy(&nextFree, &m_bounds.m_min, sizeof(nextFree));
            return nextFree;
        }
    };

    hkArray<Node> m_nodes;
    int m_firstFree;

    hkResult reserveNodes(int count);

    Index allocateNode()
    {
        if (m_firstFree == 0) {
            reserveNodes(1);
        }
        Index index = m_firstFree;
        m_firstFree = m_nodes[m_firstFree].getNextFree();
        return index;
    }
};

struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint>
{};

template <typename Storage>
struct Tree : Storage
{
    typedef typename Storage::Index Index;
    typedef typename Storage::Node Node;

    int m_numLeaves;
    hkUint32 m_optimizationPath;
    Index m_root;

    void clear()
    {
        this->m_nodes.clearAndDeallocate();
        this->m_firstFree = 0;
        m_root = 0;
        m_optimizationPath = 0;
        m_numLeaves = 0;
    }

    template <typename Destination>
    void copyTo(Destination& destination) const;
};

// src: shared symbol map
template <typename Storage>
template <typename Destination>
void Tree<Storage>::copyTo(Destination& destination) const
{
    destination.clear();
    destination.reserveNodes(m_numLeaves * 2);

    if (m_root != 0) {
        hkArray<Index> parents;
        parents.setSize(this->m_nodes.getSize(), 0);

        Index sourceIndex = m_root;
        hkInplaceArray<Index, 64> pending;
        // The null index marks the end of the depth-first traversal.
        pending.pushBack(0);
        int childSlot = 0;
        do {
            const Node& source = this->m_nodes.begin()[sourceIndex];
            const Index parent = parents[sourceIndex];
            const hkAabb bounds = source.m_bounds;

            const typename Destination::Index index = destination.allocateNode();
            typename Destination::Node& node = destination.m_nodes.begin()[index];
            node.m_parent = parent;
            node.m_bounds = bounds;
            if (parent != 0) {
                destination.m_nodes.begin()[parent].m_children[childSlot] = index;
            } else {
                destination.m_root = index;
            }

            const Index left = source.m_children[0];
            const Index right = source.m_children[1];
            if (source.m_children[0] != 0) {
                parents[left] = index;
                parents[right] = index;
                pending.pushBack(right);
                sourceIndex = left;
                childSlot = 0;
            } else {
                node.m_children[0] = left;
                node.m_children[1] = right;
                sourceIndex = pending.back();
                pending.popBack();
                childSlot = 1;
            }
        } while (sourceIndex != 0);
    }

    destination.m_numLeaves = m_numLeaves;
    destination.m_optimizationPath = m_optimizationPath;
}

template void Tree<DynamicStorage32>::copyTo(Tree<DynamicStorage32>&) const;
}

// @f4 0x141684ff0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpExternMeshShape_3 {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
    extern unsigned long hkMemoryRouter_s_memoryRouter;
}

struct hkMemoryAllocator {
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void blockFree(void* p, int numBytes);
};

struct hkContainerHeapAllocatorObj : public hkMemoryAllocator {};
extern "C" hkContainerHeapAllocatorObj hkContainerHeapAllocator_s_alloc;




namespace hknpExternMeshShapeInternals {
    template <typename T>
    struct AabbOverlaps {};
}

namespace hkcdStaticTree {
    class DefaultTreeStorage6 {};
    class DynamicStorage6 {};

    template <typename Storage>
    struct Tree {
        struct Slot {
            unsigned int m_data[12];
        };
    };
}

namespace hkcdTreeQueriesStacks {
    template <int SIZE, typename T>
    struct Dynamic {
        T* m_data;
        int m_size;
        int m_capacityAndFlags;
        void* m_initialMemory;
        int m_initialCapacity;

        __forceinline Dynamic() {
            m_data = 0;
            m_size = 0;
            m_capacityAndFlags = (int)0x80000000;
            m_initialCapacity = SIZE;
            hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* mem = alloc->fastBlockAlloc(SIZE * (int)sizeof(T));
            m_data = (T*)mem;
            m_initialMemory = mem;
            m_capacityAndFlags = (int)(0x80000000 | SIZE);
        }

        __forceinline ~Dynamic() {
            void* p = m_initialMemory;
            if (p == m_data) {
                m_size = 0;
            }
            int numBytes = ((m_initialCapacity * (int)sizeof(T)) + 0x7f) & ~0x7f;
            hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            alloc->fastBlockFree(p, numBytes);
            m_size = 0;
            if ((m_capacityAndFlags & (int)0x80000000) == 0) {
                ((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->blockFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
            }
        }
    };
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper {};

    template <typename TREE, typename STACK_TYPE, typename QUERY>
    static void unary(const TREE& tree, STACK_TYPE& stack, QUERY& query);

    template <typename TREE, typename QUERY>
    static void unary(const TREE& tree, QUERY& query);
};

// src: PC_PDB_2019 0x141684ff0
template <>
template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdStaticTree::DefaultTreeStorage6,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<
        hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > > >(
    const hkcdStaticTree::DefaultTreeStorage6& tree,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNoEarlyExitWrapper<
        hknpExternMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > >& query)
{
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> stack;
    unary(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpExternMeshShape_3

// @f4 0x14168d660  Havok/physics/internal/collide/shape/composite/mesh/extern/hknpExternMeshShapeInternals.h:48
// Havok's g_vectorfConstants[HK_QUADREAL_MAX] (the table itself is not in the shared symbol map).
extern const hkQuadFloat32 g_vectorfConstants_33_m128_f32_0;

class hknpExternMeshShapeBuildContext;

namespace hkcdStaticTree {
    // A compressed tree node (6-byte AABB encoding).  src: PC_PDB_2019 (struct name).  Reasoned layout.
    struct Codec3Axis6 {
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint16 m_loData;
    };

    // The nodes of a static tree and the domain they are quantized in.  src: PC_PDB_2019 (struct layout)
    struct DefaultTreeStorage6 {
        DefaultTreeStorage6()
        {
            // hkAabb::setEmpty(), with the HK_QUADREAL_MAX constant named as data.
            m_domain.m_min.m_quad = g_vectorfConstants_33_m128_f32_0;
            m_domain.m_max.setNeg<4>(m_domain.m_min);
        }

        hkArray<Codec3Axis6> m_nodes;
        hkAabb m_domain;
    };
}

// A SIMD-friendly AABB tree.  src: PC_PDB_2019 (class name and member)
class hkcdSimdTree {
public:
    struct Node {
        hkVector4 m_lx;
    };

    hkcdSimdTree() { clear(); }
    virtual ~hkcdSimdTree();

    void clear();

    hkArray<Node> m_nodes;
};

// src: PC_PDB_2019 (struct layout)
struct hknpExternMeshShapeData : public hkReferencedObject {
    hknpExternMeshShapeData();

    hkcdStaticTree::DefaultTreeStorage6 m_aabbTree;
    hkcdSimdTree m_simdTree;
    hknpExternMeshShapeBuildContext* m_buildContext;
};

// src: PC_PDB_2019 0x14168d660
hknpExternMeshShapeData::hknpExternMeshShapeData() : m_buildContext(nullptr)
{
}

// @f4 0x14168dc70
namespace ns_hknpExternMeshShapeBuildContext_dtor {
struct OwnedShapeSignal : public hkSignal { ~OwnedShapeSignal() { destroy(); } };
class hknpShapeSignals {
public:
    OwnedShapeSignal m_shapeMutated,m_shapeDestroyed;
};
struct hkcdSimdTree : public hkBaseObject {
    struct Node { unsigned char storage[112]; };
    struct BuildContext {
        virtual ~BuildContext();
        void* m_parallel;
        int m_numLevelToUnfold,m_log2ClusterSize,m_singlePassThreshold;
        bool m_refitOnly;
        hkArray<hkVector4f> m_points;
    };
    virtual ~hkcdSimdTree() {}
    hkArray<Node> m_nodes;
};
struct __declspec(novtable) hknpExternMeshShapeBuildContext : public hkcdSimdTree::BuildContext {
    virtual ~hknpExternMeshShapeBuildContext();
    hkcdSimdTree m_backBuffer;
    hknpShapeSignals m_signals;
};
// src: PC_PDB_2019 0x14168dc70
hknpExternMeshShapeBuildContext::~hknpExternMeshShapeBuildContext() {}
}   // namespace ns_hknpExternMeshShapeBuildContext_dtor
