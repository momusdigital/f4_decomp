// Functions of Havok/physics/internal/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "shared/ContainerAllocator.h"
#include "shared/HeapAllocator.h"
#include "shared/hknpDynamicCompoundShapeInternals.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hknpShapeKeyPath.h"

// @f4 0x1415227b0  Havok/physics/internal/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape.cpp:196
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpDynamicCompoundShape_castRayImpl {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t pad_0c;
};

struct TimerBuffer {
    uint64_t pad_00;
    TimerEntry* cursor;
    uint64_t pad_10;
    TimerEntry* end;
};

class hknpShapeTagCodec;
struct hknpCollisionQueryContext {
    uint8_t pad_00[8];
    hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpRayCastQuery {
    uint8_t pad_00[0x20];
    hkcdRay m_ray;
};

struct hknpQueryFilterData {
    uint8_t pad_00[8];
};

class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    uint8_t pad_00[0x28];
    hknpShapeKeyMask* m_shapeKeyMask;
};

extern char str_Et;
extern __m128 g_vectorfConstants_34_m128_f32_0;
extern uint32_t hkMonitorStream_m_instance;

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    hknpCollisionQueryCollector()
        : m_hints(0)
        , m_earlyOutThreshold(g_vectorfConstants_34_m128_f32_0)
    {
    }
    int32_t m_hints;
    __m128 m_earlyOutThreshold;
};

struct hknpDynamicCompoundShapeTree {
    uint8_t pad_00[0x10];
};

struct hknpDynamicCompoundShapeData {
    uint8_t pad_00[0x10];
    hknpDynamicCompoundShapeTree m_aabbTree;
};

class hknpDynamicCompoundShape {
public:
    uint8_t pad_00[0xb8];
    hknpDynamicCompoundShapeData* m_boundingVolumeData;

    virtual void castRayImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const;
};

struct hknpCollisionResult;

template <typename T>
struct hknpCompoundShapeInternals {
    class ScaleAndTransformCollector : public hknpCollisionQueryCollector {
    public:
        __m128 m_scale;
        __m128 m_offset;
        const float* m_transform;
        void* m_child;

        virtual void addHit(const hknpCollisionResult&);
    };

    template <int N>
    struct RayCast {
        const hknpDynamicCompoundShape* m_shape;
        void* m_shapeKeyMask;
        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        void* m_shapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
        ScaleAndTransformCollector m_scaleAndTransformCollector;
    };
};

struct hkcdTreeQueriesStacks {
    struct Dynamic {};
};

template <typename Stack, int StackSize, int Flags>
struct hkcdTreeQueries {
    template <typename Tree, typename Collector>
    static unsigned int visible(const Tree& tree, const hkcdRay& ray, Collector& collector);

    template <typename Tree, typename Collector>
    static void rayCastExternal(const Tree& tree, const hkcdRay& ray, Collector& collector);
};

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

struct hkTimerScope {
    TimerBuffer* m_timers;
    hkTimerScope(const char* label)
        : m_timers((TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance))
    {
        RecordTimer(m_timers, label);
    }
    ~hkTimerScope()
    {
        RecordTimer(m_timers, &str_Et);
    }
};

// src: PC_PDB_2019 0x1415227b0
void hknpDynamicCompoundShape::castRayImpl(
    hknpCollisionQueryContext* queryContext,
    const hknpRayCastQuery& query,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hknpCollisionQueryCollector* collector) const
{
    hkTimerScope timer("TtCompoundCastRay");

    hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0> rc;
    rc.m_shapeKeyMask = targetShapeInfo.m_shapeKeyMask;
    rc.m_targetShapeInfo = &targetShapeInfo;
    rc.m_collector = collector;
    rc.m_shapeTagCodec = queryContext->m_shapeTagCodec;
    rc.m_shape = this;
    rc.m_query = &query;
    rc.m_queryContext = queryContext;
    rc.m_targetShapeFilterData = &targetShapeFilterData;
    if (collector->m_hints & 1)
        hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::visible(
            m_boundingVolumeData->m_aabbTree, query.m_ray, rc);
    else
        hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::rayCastExternal(
            m_boundingVolumeData->m_aabbTree, query.m_ray, rc);
}
}   // namespace ns_hknpDynamicCompoundShape_castRayImpl
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141522900  Havok/physics/internal/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape.cpp:227
namespace ns_hknpDynamicCompoundShape_queryAabbImpl_hkArray {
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
            m_mask = mask;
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

// src: PC_PDB_2019 0x141522900
void hknpDynamicCompoundShape::queryAabbImpl(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkArray<unsigned int, hkContainerHeapAllocator>* hits,
    hkAabb* nmpInOut) const
{
    hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::queryAabbImplInline<0, hkArray<unsigned int, hkContainerHeapAllocator> >(
        queryContext, query, queryShapeInfo, *this, targetShapeInfo, targetShapeFilterData, hits, nmpInOut);
}
}   // namespace ns_hknpDynamicCompoundShape_queryAabbImpl_hkArray

// @f4 0x141522ae0  Havok/physics/internal/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape.cpp:236
namespace ns_hknpDynamicCompoundShape_queryAabbImpl_hknpCollisionQueryCollector {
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
            m_mask = mask;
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

// src: PC_PDB_2019 0x141522ae0
void hknpDynamicCompoundShape::queryAabbImpl(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hknpCollisionQueryCollector* collector,
    hkAabb* nmpInOut) const
{
    hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::queryAabbImplInline<0, hknpCollisionQueryCollector >(
        queryContext, query, queryShapeInfo, *this, targetShapeInfo, targetShapeFilterData, collector, nmpInOut);
}
}   // namespace ns_hknpDynamicCompoundShape_queryAabbImpl_hknpCollisionQueryCollector

// @f4 0x1415231d0  Havok/physics/internal/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape.cpp:71
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpDynamicCompoundShape_buildBoundingVolume {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree {
struct Codec32 {
    hkAabb m_aabb;
    // Free nodes link through the low halfword. Live nodes keep both children in W.
    hkUint16 nextFree() const { return reinterpret_cast<const hkUint16 *>(&m_aabb.m_min)[0]; }
    bool isLeaf() { return getChild(0) == 0; }
    hkUint16 getChild(int i) { return children()[i]; }
    hkUint16 parent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
    void setParent(hkUint16 id) { m_aabb.m_min.setInt24W(id); }
    hkUint16 *children() { return reinterpret_cast<hkUint16 *>(&m_aabb.m_max.m_quad.m128_f32[3]); }
    void getUpperXYZ(hkVector4f &upper) const {
        const __m128i high = _mm_castps_si128(m_aabb.m_max.m_quad);
        upper.m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(high, 4), 4));
    }
    void getAabb(hkAabb &out) const {
        out.m_min = m_aabb.m_min;
        getUpperXYZ(out.m_max);
    }
    void include(const hkAabb &bounds) {
        hkAabb merged;
        merged.m_min.setMin(bounds.m_min, m_aabb.m_min);
        hkVector4f upper;
        getUpperXYZ(upper);
        hkVector4f &lowerBound = m_aabb.m_min;
        hkVector4f &upperBound = m_aabb.m_max;
        merged.m_max.setMax(bounds.m_max, upper);
        lowerBound.setXYZ(merged.m_min);
        upperBound.setXYZ(merged.m_max);
    }
    void setAabb(const hkAabb &bounds) {
        m_aabb.m_min.setXYZ(bounds.m_min);
        m_aabb.m_max.setXYZ(bounds.m_max);
    }
};
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
    };
    template <class Node>
    __forceinline int metricSelect(const MetricData &leaf, const Node *a, const Node *b) const {
        hkAabb aabbA, aabbB;
        hkVector4f centerA, extentA, centerB, extentB;
        a->getAabb(aabbA);
        b->getAabb(aabbB);
        centerA.setAdd(aabbA.m_min, aabbA.m_max);
        extentA.setSub(aabbA.m_max, aabbA.m_min);
        centerA.sub(leaf.m_center);
        extentA.add(leaf.m_extent);
        centerB.setAdd(aabbB.m_min, aabbB.m_max);
        extentB.setSub(aabbB.m_max, aabbB.m_min);
        centerB.sub(leaf.m_center);
        extentB.add(leaf.m_extent);
        const hkSimdFloat32 distanceA = centerA.dot<3>(centerA);
        const hkSimdFloat32 costA = distanceA * extentA.horizontalAdd<3>();
        const hkSimdFloat32 distanceB = centerB.dot<3>(centerB);
        const hkSimdFloat32 costB = distanceB * extentB.horizontalAdd<3>();
        return (costA > costB) ? 1 : 0;
    }
};
template <int N, class Metric, class Codec> struct DynamicStorage : Metric {
    hkArray<Codec> m_nodes;
    hkUint16 m_firstFree;
    hkResult reserveNodes(int numAdditionalNodes);
    __forceinline hkUint16 allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        const hkUint16 index = m_firstFree;
        m_firstFree = m_nodes[m_firstFree].nextFree();
        return index;
    }
    Codec *node(hkUint16 index) { return &m_nodes[index]; }
    hkUint16 indexOf(const Codec *n) const { return (hkUint16)(n - m_nodes.begin()); }
};
struct DynamicStorage16 : DynamicStorage<0, AnisotropicMetric, Codec32> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    hkUint16 m_root;
    void compactIndices();
    hkResult rebuildBranchSAH(hkUint16 branch, hkBool minimize, int numBins, int bottomUpThreshold);

    __forceinline hkResult rebuildSAH() { return rebuildBranchSAH(m_root, true, 32, 16); }
    __forceinline hkUint16 nextLeftNode(hkUint16 branch, hkUint16 &current) {
        if (current) {
            hkUint16 left = node(current)->getChild(0);
            if (left) {
                return left;
            } else {
                hkUint16 parent = node(current)->parent();
                while (parent != branch && node(parent)->getChild(1) == current) {
                    current = parent;
                    parent = node(current)->parent();
                }
                hkUint16 right = parent ? node(parent)->getChild(1) : current;
                return parent == branch && right == current ? 0 : right;
            }
        }
        return 0;
    }
    __forceinline void collectLeaves(hkArray<hkUint16> &leaves) {
        const hkUint16 branch = m_root;
        if (!branch)
            return;
        if (!node(branch)->isLeaf()) {
            for (hkUint16 i = node(branch)->getChild(0); i; i = nextLeftNode(branch, i))
                if (node(i)->isLeaf())
                    leaves.pushBack(i);
        } else {
            leaves.pushBack(branch);
        }
    }

    __forceinline hkUint16 insert(const hkAabb &aabb, hkUint16 data) {
        const hkUint16 leaf = allocateNode();
        Codec32 *added = node(leaf);
        added->children()[0] = 0;
        added->children()[1] = data;
        added->setAabb(aabb);
        hkAabb bounds;
        node(leaf)->getAabb(bounds);
        const hkUint16 root = m_root;
        if (root) {
            const hkUint16 branch = allocateNode();
            Codec32 *parent = node(branch);
            Codec32 *sibling = node(root);
            hkUint16 left;
            while ((left = sibling->getChild(0)) != 0) {
                MetricData metric;
                metric.m_center.setAdd(bounds.m_min, bounds.m_max);
                metric.m_extent.setSub(bounds.m_max, bounds.m_min);
                Codec32 *children[2] = {node(left), node(sibling->getChild(1))};
                sibling->include(bounds);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            const hkUint16 parentId = indexOf(parent);
            if (sibling->parent()) {
                const hkUint16 previous = sibling->parent();
                const bool right = node(previous)->getChild(1) == indexOf(sibling);
                node(previous)->children()[right] = parentId;
            } else {
                m_root = parentId;
            }
            parent->setParent(sibling->parent());
            parent->children()[0] = indexOf(sibling);
            parent->children()[1] = leaf;
            sibling->setParent(parentId);
            node(leaf)->setParent(parentId);
            hkAabb merged;
            sibling->getAabb(merged);
            merged.includeAabb(bounds);
            parent->setAabb(merged);
        } else {
            m_root = leaf;
            node(leaf)->setParent(0);
        }
        ++m_numLeaves;
        return leaf;
    }
};
struct DefaultTree32Storage : Tree<DynamicStorage16> {
    DefaultTree32Storage();
};
} // namespace hkcdDynamicTree
struct hknpDynamicCompoundShapeTree : hkcdDynamicTree::DefaultTree32Storage {};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    class hkRefCountedProperties *m_properties;
};
template <class T> struct hknpSparseCompactMap {
    hkUint32 m_secondaryKeyMask, m_sencondaryKeyBits;
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape {
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};
struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag, m_destructionTag;
    hkUint8 tagData[4];
    hkUint8 m_isFree;
    hkUint8 m_padding[25];
    void calculateAabb(hkAabb &) const;
    __forceinline void setLeafIndex(int leaf) { m_transform.getTranslation().setInt24W(leaf); }
};
template <class T> struct hkFreeListArrayElement {
    T m_pod;
};
template <class T, class Handle, int Growth, class Operations> struct hkFreeListArray {
    hkArray<hkFreeListArrayElement<T>> m_elements;
    int m_firstFree;
    int getCapacity() const { return m_elements.getSize(); }
    const T &operator[](Handle handle) const { return m_elements[handle.value()].m_pod; }
};
struct hknpShapeSignals {
    struct ShapeMutatedSignal {
        void *m_slots;
    } m_shapeMutated;
    struct ShapeDestroyedSignal {
        void *m_slots;
    } m_shapeDestroyed;
};
typedef hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
class hknpCompoundShape : public hknpCompositeShape {
  protected:
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};
struct hknpDynamicCompoundShapeData : hkReferencedObject {
    hknpDynamicCompoundShapeTree m_aabbTree;
};
class hknpDynamicCompoundShape : public hknpCompoundShape {
    hknpDynamicCompoundShapeData *m_boundingVolumeData;

  protected:
    void buildBoundingVolume();
    struct Iterator {
        const hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> &instances;
        int index;
        Iterator(const hknpDynamicCompoundShape &s) : instances(s.m_instances), index(-1) { nextLeftNode(); }
        void nextLeftNode() {
            while (hkBool(++index < instances.getCapacity()))
                if (!instances.m_elements[static_cast<short>(index)].m_pod.m_isFree)
                    return;
            index = -1;
        }
        short getIndex() const { return static_cast<short>(index); }
        const hknpShapeInstance &get() const { return instances[hknpShapeInstanceId(getIndex())]; }
    };
};
template <class T> class hkLocalArray : public hkArray<T> {
  public:
    __forceinline hkLocalArray(int capacity) {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray() {
        if (m_localMemory == this->m_data) {
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T *m_localMemory;
    int m_initialCapacity;
};

static_assert(sizeof(hknpCompoundShape) == 192, "compound shape size");
static_assert(sizeof(hknpShapeInstance) == 128, "instance stride");
static_assert(sizeof(hknpDynamicCompoundShapeData) == 56, "bounding volume data size");

// src: PC_PDB_2019 0x1415231d0
void hknpDynamicCompoundShape::buildBoundingVolume() {
    hknpDynamicCompoundShapeTree &tree = (m_boundingVolumeData = new hknpDynamicCompoundShapeData)->m_aabbTree;
    tree.reserveNodes(2 * m_instances.getCapacity());
    if (m_instances.getCapacity() > 0) {
        int numInstances = 0;
        for (Iterator it(*this); it.index != -1; it.nextLeftNode()) {
            hkAabb aabb;
            it.get().calculateAabb(aabb);
            tree.insert(aabb, it.getIndex());
            ++numInstances;
        }
        if (tree.rebuildSAH() == HK_SUCCESS)
            tree.compactIndices();

        hkLocalArray<hkUint16> leaves(numInstances);
        tree.collectLeaves(leaves);
        for (int i = 0, count = leaves.getSize(); i < count; ++i) {
            const hkLong leaf = leaves[i];
            const short id = static_cast<short>(tree.m_nodes.begin()[leaf].getChild(1));
            m_instances.m_elements[id].m_pod.setLeafIndex(static_cast<int>(leaf));
        }
    }
}
}   // namespace ns_hknpDynamicCompoundShape_buildBoundingVolume
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141526330  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:250
namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpDynamicCompoundShape {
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

struct hknpDynamicCompoundShapeTree { typedef uint16_t NodeHandle; };
template <class I> struct hknpCompoundShapeInternals { template <int F, class C> struct AabbOverlaps {}; };

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNearMissAabbWrapper {
        QUERY* m_query;
        hkAabb m_aabb;
        hkAabb m_nearMissAabb;

        __forceinline AabbOverlapsNearMissAabbWrapper(const hkAabb& aabb, QUERY& query, const hkAabb& nearMissAabb)
            : m_query(&query)
        {
            m_aabb = aabb;
            m_nearMissAabb = nearMissAabb;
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
    static void aabbOverlapsNearMiss(
        const TREE& tree,
        const hkAabb& aabb,
        QUERY& query,
        hkAabb& nearMissAabb);
};

// src: PC_PDB_2019 0x141526330
template <>
template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsNearMiss<
    hknpDynamicCompoundShapeTree,
    hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0, hkArray<unsigned int, hkContainerHeapAllocator> > >(
    const hknpDynamicCompoundShapeTree& tree,
    const hkAabb& aabb,
    hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0, hkArray<unsigned int, hkContainerHeapAllocator> >& query,
    hkAabb& nearMissAabb)
{
    AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0, hkArray<unsigned int, hkContainerHeapAllocator> > > masterQuery(aabb, query, nearMissAabb);
    unary(tree, masterQuery);
    nearMissAabb = masterQuery.m_nearMissAabb;
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpDynamicCompoundShape

// @f4 0x1415264b0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:250
namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpDynamicCompoundShape_2 {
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

class hknpCollisionQueryCollector;
struct hknpDynamicCompoundShapeTree { typedef uint16_t NodeHandle; };
template <class I> struct hknpCompoundShapeInternals { template <int F, class C> struct AabbOverlaps {}; };

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNearMissAabbWrapper {
        QUERY* m_query;
        hkAabb m_aabb;
        hkAabb m_nearMissAabb;

        __forceinline AabbOverlapsNearMissAabbWrapper(const hkAabb& aabb, QUERY& query, const hkAabb& nearMissAabb)
            : m_query(&query)
        {
            m_aabb = aabb;
            m_nearMissAabb = nearMissAabb;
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
    static void aabbOverlapsNearMiss(
        const TREE& tree,
        const hkAabb& aabb,
        QUERY& query,
        hkAabb& nearMissAabb);
};

// src: PC_PDB_2019 0x1415264b0
template <>
template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsNearMiss<
    hknpDynamicCompoundShapeTree,
    hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0, hknpCollisionQueryCollector > >(
    const hknpDynamicCompoundShapeTree& tree,
    const hkAabb& aabb,
    hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0, hknpCollisionQueryCollector >& query,
    hkAabb& nearMissAabb)
{
    AabbOverlapsNearMissAabbWrapper<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::AabbOverlaps<0, hknpCollisionQueryCollector > > masterQuery(aabb, query, nearMissAabb);
    unary(tree, masterQuery);
    nearMissAabb = masterQuery.m_nearMissAabb;
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsNearMiss_hknpDynamicCompoundShape_2

// @f4 0x1415268e0  Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:1109
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompoundShapeInternals_calcAabbImpl_hknpDynamicCompoundShapeInternals {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
    // 32-byte node: the AABB with the parent index in min.w and the two child indices in max.w.
    struct Codec32
    {
        union
        {
            hkQuadFloat32 m_min;
            struct
            {
                hkReal m_minXYZ[3];
                hkUint32 m_parent;
            };
        };
        union
        {
            hkQuadFloat32 m_max;
            struct
            {
                hkReal m_maxXYZ[3];
                hkUint16 m_children[2];
            };
        };

        bool isInternal() const { return m_children[0] != 0; }
    };

    struct DynamicStorage16
    {
        typedef Codec32 Node;
        typedef hkUint16 Index;

        hkArray<Node> m_nodes;
        Index m_firstFree;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        typedef typename STORAGE::Node Node;
        typedef typename STORAGE::Index Index;

        struct NodeContext
        {
            hkAabb m_aabb;
            const Node* m_node;
            Index m_index;

            bool isInternal() const { return m_node->isInternal(); }
        };

        bool isEmpty() const { return m_root == 0; }

        void initializeRootContext(NodeContext& context) const
        {
            context.m_index = m_root;
            context.m_node = &this->m_nodes[context.m_index];
            hkVector4f max; max.m_quad = context.m_node->m_max;
            context.m_aabb.m_max.setXYZ_0(max);
            context.m_aabb.m_min.m_quad = context.m_node->m_min;
        }

        void fetchChildren(const NodeContext& parent, NodeContext* children) const
        {
            {
                NodeContext& child = children[0];
                child.m_index = parent.m_node->m_children[0];
                child.m_node = &this->m_nodes[child.m_index];
                hkVector4f max; max.m_quad = child.m_node->m_max;
                child.m_aabb.m_max.setXYZ_0(max);
                child.m_aabb.m_min.m_quad = child.m_node->m_min;
            }
            {
                NodeContext& child = children[1];
                child.m_index = parent.m_node->m_children[1];
                child.m_node = &this->m_nodes[child.m_index];
                hkVector4f max; max.m_quad = child.m_node->m_max;
                child.m_aabb.m_max.setXYZ_0(max);
                child.m_aabb.m_min.m_quad = child.m_node->m_min;
            }
        }

        void getDomain(hkAabb& domainAabb) const
        {
            if (m_root)
            {
                const Node& node = this->m_nodes[m_root];
                hkVector4f max; max.m_quad = node.m_max;
                domainAabb.m_max.setXYZ_0(max);
                domainAabb.m_min.m_quad = node.m_min;
            }
            else
                domainAabb.setEmpty();
        }

        int m_numLeaves;
        hkUint32 m_path;
        Index m_root;
    };
}

struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>
{
};

struct hknpDynamicCompoundShapeData : public hkReferencedObject
{
    hknpDynamicCompoundShapeTree m_aabbTree;
};

class hknpShape;
struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint8 m_destructionTag;
    hkUint8 m_padding[37];
};

class hknpDynamicCompoundShape
{
public:
    void* m_vtable;
    char m_shapeBase[0x58];
    hkArray<hknpShapeInstance> m_instances;
    char m_compoundBase[0x50];
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
};

struct hknpDynamicCompoundShapeInternals
{
    static const hknpDynamicCompoundShapeTree* getTree(const hknpDynamicCompoundShape* shape)
    {
        return &shape->m_boundingVolumeData->m_aabbTree;
    }

    static const hknpShapeInstance& getInstance(const hknpDynamicCompoundShape* shape, hkInt16 instanceId)
    {
        return shape->m_instances[instanceId];
    }
};

template <typename INTERNALS>
struct hknpCompoundShapeInternals : public INTERNALS
{
    template <typename TREE>
    static void calcAabbImpl(const hknpDynamicCompoundShape* shape, hkAabb& aabbOut);
};

extern const char str_The_compound_shape_at_0x_p_has_no_enable[];
extern const char str_The_compound_shape_at_0x_p_has_no_instan[];

// src: PC_PDB_2019 0x1415268e0
template <>
template <>
void hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::calcAabbImpl<hknpDynamicCompoundShapeTree>(
    const hknpDynamicCompoundShape* shape, hkAabb& aabbOut)
{
    typedef hknpDynamicCompoundShapeTree TREE;
    aabbOut.setEmpty();
    const TREE* tree = getTree(shape);
    if (!tree->isEmpty())
    {
        hkInplaceArray<TREE::NodeContext, 32> stack;
        tree->initializeRootContext(stack.expandOne());
        do
        {
            TREE::NodeContext node = stack.back();
            stack.popBack();
            if (node.isInternal())
            {
                tree->fetchChildren(node, stack.expandBy(2));
            }
            else
            {
                const hknpShapeInstance& instance = getInstance(shape, node.m_node->m_children[1]);
                // Q14: the instance flags are a hkUint16 in column 0 W; bit 6 = enabled
                if ((hkUint16)((hkUint32)instance.m_transform.getColumn<0>().getInt24W() >> 6) & 1)
                    aabbOut.includeAabb(node.m_aabb);
            }
        } while (stack.getSize());

        if (aabbOut.isEmpty())
        {
            hkStringBuf str;
            str.printf(str_The_compound_shape_at_0x_p_has_no_enable, shape);
            hkAabb domainAabb;
            tree->getDomain(domainAabb);
            hkVector4f center;
            domainAabb.getCenter(center);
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
}   // namespace ns_hknpCompoundShapeInternals_calcAabbImpl_hknpDynamicCompoundShapeInternals
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141528b90  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:761
namespace ns_hkcdDynamicTree_Tree_copyTo_DynamicStorage16 {
namespace hkcdDynamicTree
{
struct AnisotropicMetric;

struct Codec32
{
    typedef hkUint16 Index;

    hkVector4 m_min;
    hkVector4 m_max;

    Index getNextFree() const { return m_min.getQuad().m128_u16[0]; }
    void setParent(Index parent) { m_min.setInt24W(parent); }
    Index& child(int side) { return m_max.getQuad().m128_u16[6 + side]; }
    Index child(int side) const { return m_max.getQuad().m128_u16[6 + side]; }
    bool isLeaf() const { return m_max.getInt16W() == 0; }

    void getAabb(hkAabb& bounds) const
    {
        bounds.m_min = m_min;
        bounds.m_max.setXYZ_0(m_max);
    }

    void setAabb(const hkAabb& bounds)
    {
        m_min.setXYZ(bounds.m_min);
        m_max.setXYZ(bounds.m_max);
    }
};

template <int StorageFlags, typename Metric, typename Codec>
struct DynamicStorage
{
    typedef typename Codec::Index Index;
    typedef Codec Node;

    hkArray<Node> m_nodes;
    Index m_firstFree;

    hkResult reserveNodes(int count);

    Index allocateNode()
    {
        if (!m_firstFree) {
            reserveNodes(1);
        }
        const Index index = m_firstFree;
        m_firstFree = m_nodes.begin()[m_firstFree].getNextFree();
        return index;
    }
};

struct DynamicStorage16 : DynamicStorage<0, AnisotropicMetric, Codec32>
{
};

template <typename Storage>
struct Tree : Storage
{
    typedef typename Storage::Index Index;
    typedef typename Storage::Node Node;

    int m_numLeaves;
    unsigned int m_optimizePath;
    Index m_root;

    void clear()
    {
        this->m_nodes.clearAndDeallocate();
        this->m_firstFree = 0;
        m_root = 0;
        m_numLeaves = 0;
        m_optimizePath = 0;
    }

    template <typename Destination>
    void copyTo(Destination& destination) const;
};

// src: symbol map 0x141528b90
template <typename Storage>
template <typename Destination>
void Tree<Storage>::copyTo(Destination& output) const
{
    typedef typename Destination::Index DestinationIndex;
    output.clear();
    output.reserveNodes(m_numLeaves * 2);

    if (m_root) {
        hkArray<DestinationIndex> parents;
        parents.setSize(this->m_nodes.getSize(), 0);
        Index srcIndex = m_root;
        hkInplaceArray<Index, 64> stack;
        stack.pushBack(0);
        int side = 0;
        do {
            const Node& srcPtr = this->m_nodes[srcIndex];
            const DestinationIndex dstParent = parents[srcIndex];
            hkAabb bounds;
            srcPtr.getAabb(bounds);

            const DestinationIndex index = output.allocateNode();
            typename Destination::Node& dstNode = output.m_nodes[index];
            dstNode.setParent(dstParent);
            dstNode.setAabb(bounds);
            if (dstParent) {
                output.m_nodes[dstParent].child(side) = index;
            } else {
                output.m_root = index;
            }

            srcIndex = srcPtr.child(0);
            const Index children = srcPtr.child(1);
            if (!srcPtr.isLeaf()) {
                parents[srcIndex] = index;
                parents[children] = index;
                stack.pushBack(children);
                side = 0;
            } else {
                dstNode.child(0) = srcIndex;
                dstNode.child(1) = children;
                srcIndex = stack.back();
                stack.popBack();
                side = 1;
            }
        } while (srcIndex);
    }
    output.m_numLeaves = m_numLeaves;
    output.m_optimizePath = m_optimizePath;
}

template void Tree<DynamicStorage16>::copyTo<Tree<DynamicStorage16> >(Tree<DynamicStorage16>&) const;
}
}   // namespace ns_hkcdDynamicTree_Tree_copyTo_DynamicStorage16

// @f4 0x141530b80  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:883
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_RayCastWrapperExternal_processLeaf_hknpDynamicCompoundShapeInternals {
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

    __forceinline void appendSubKey(hkUint32 key, int numBits) {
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
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapperExternal<DynamicRayCast0>::processLeaf<DynamicNodeContext>(const DynamicNodeContext& leaf) const {
    DynamicRayCast0* rc = m_query;
    hkMonitorStreamLite* ms = static_cast<hkMonitorStreamLite*>(TlsGetValue(hkMonitorStream_m_instance));
    ScopeTimer _t(ms, "TtprocessLeaf", str_Et);
    processRayCastLeaf<false>(rc, leaf);
    rc->m_collector->hasHit();
}
}   // namespace ns_hkcdTreeQueries_RayCastWrapperExternal_processLeaf_hknpDynamicCompoundShapeInternals
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141535840  Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:1263
namespace ns_hknpCompoundShapeInternals_queryAabbImpl_hknpDynamicCompoundShapeInternals_0_hkArray {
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
            m_mask = mask;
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

// src: PC_PDB_2019 0x141535840
template <>
template <>
void hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::queryAabbImpl<0, hkArray<unsigned int, hkContainerHeapAllocator> >(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpDynamicCompoundShape& targetShape,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    hkArray<unsigned int, hkContainerHeapAllocator>* collector,
    hkAabb* nearMissAabb)
{
    queryAabbImplInline<0, hkArray<unsigned int, hkContainerHeapAllocator> >(queryContext, query, queryShapeInfo, targetShape, targetShapeInfo, targetShapeFilterData, collector, nearMissAabb);
}
}   // namespace ns_hknpCompoundShapeInternals_queryAabbImpl_hknpDynamicCompoundShapeInternals_0_hkArray

// @f4 0x141535a20  Havok/physics/internal/collide/shape/composite/compound/hknpcompoundshapeinternals.h:1263
namespace ns_hknpCompoundShapeInternals_queryAabbImpl_hknpDynamicCompoundShapeInternals_0_hknpCollisionQueryCollector {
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
            m_mask = mask;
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

// src: PC_PDB_2019 0x141535a20
template <>
template <>
void hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::queryAabbImpl<0, hknpCollisionQueryCollector >(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpDynamicCompoundShape& targetShape,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    hknpCollisionQueryCollector* collector,
    hkAabb* nearMissAabb)
{
    queryAabbImplInline<0, hknpCollisionQueryCollector >(queryContext, query, queryShapeInfo, targetShape, targetShapeInfo, targetShapeFilterData, collector, nearMissAabb);
}
}   // namespace ns_hknpCompoundShapeInternals_queryAabbImpl_hknpDynamicCompoundShapeInternals_0_hknpCollisionQueryCollector

// @f4 0x141535da0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_AabbCastWrapperExternal_ShapeCast {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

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

__forceinline uint16_t* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 2 + 127) & ~127;
    return static_cast<uint16_t*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(uint16_t* block, int count)
{
    int bytes = (count * 2 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint16_t* localMemory;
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
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

void hkcdTreeQueries_unary_ushort_AabbCastWrapperExternal_ShapeCast(void* object, LocalArray* array, void* argument);

// Fills a temporary local array through a helper call and releases it.
void hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_AabbCastWrapperExternal_ShapeCast(void* tree, void* query)
{
    LocalArray stack(0x40);
    hkcdTreeQueries_unary_ushort_AabbCastWrapperExternal_ShapeCast(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_AabbCastWrapperExternal_ShapeCast

// @f4 0x141535ed0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpDynamicCompoundShape {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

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

__forceinline uint16_t* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 2 + 127) & ~127;
    return static_cast<uint16_t*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(uint16_t* block, int count)
{
    int bytes = (count * 2 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint16_t* localMemory;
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
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

void hkcdTreeQueries_unary_hknpDynamicCompoundShape_3(void* object, LocalArray* array, void* argument);

// Fills a temporary local array through a helper call and releases it.
void hkcdTreeQueries_unary_hknpDynamicCompoundShape(void* tree, void* query)
{
    LocalArray stack(0x40);
    hkcdTreeQueries_unary_hknpDynamicCompoundShape_3(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpDynamicCompoundShape

// @f4 0x141536000  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpDynamicCompoundShape_2 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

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

__forceinline uint16_t* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 2 + 127) & ~127;
    return static_cast<uint16_t*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(uint16_t* block, int count)
{
    int bytes = (count * 2 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint16_t* localMemory;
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
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

void hkcdTreeQueries_unary_hknpDynamicCompoundShape_4(void* object, LocalArray* array, void* argument);

// Fills a temporary local array through a helper call and releases it.
void hkcdTreeQueries_unary_hknpDynamicCompoundShape_2(void* tree, void* query)
{
    LocalArray stack(0x40);
    hkcdTreeQueries_unary_hknpDynamicCompoundShape_4(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpDynamicCompoundShape_2

// @f4 0x141536130  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_hknpDynamicCompoundShapeInternals_hkArray {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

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

__forceinline uint16_t* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 2 + 127) & ~127;
    return static_cast<uint16_t*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(uint16_t* block, int count)
{
    int bytes = (count * 2 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint16_t* localMemory;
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
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

void hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_ushort_hknpDynamicCompoundShapeInternals_hkArray(void* object, LocalArray* array, void* argument);

// Fills a temporary local array through a helper call and releases it.
void hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_hknpDynamicCompoundShapeInternals_hkArray(void* tree, void* query)
{
    LocalArray stack(0x40);
    hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_ushort_hknpDynamicCompoundShapeInternals_hkArray(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_hknpDynamicCompoundShapeInternals_hkArray

// @f4 0x141536260  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_AabbOverlapsNoEarlyExitWrapper {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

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

__forceinline uint16_t* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 2 + 127) & ~127;
    return static_cast<uint16_t*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(uint16_t* block, int count)
{
    int bytes = (count * 2 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint16_t* localMemory;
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
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

void hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_ushort_AabbOverlapsNoEarlyExitWrapper(void* object, LocalArray* array, void* argument);

// Fills a temporary local array through a helper call and releases it.
void hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_AabbOverlapsNoEarlyExitWrapper(void* tree, void* query)
{
    LocalArray stack(0x40);
    hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_ushort_AabbOverlapsNoEarlyExitWrapper(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_AabbOverlapsNoEarlyExitWrapper

// @f4 0x141536390  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_ClosestFromAabbWrapper_ClosestPointsToConvexQuery {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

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

__forceinline uint16_t* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 2 + 127) & ~127;
    return static_cast<uint16_t*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(uint16_t* block, int count)
{
    int bytes = (count * 2 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint16_t* localMemory;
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
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

void hkcdTreeQueries_unary_ushort_ClosestPointsToConvexQuery(void* object, LocalArray* array, void* argument);

// Fills a temporary local array through a helper call and releases it.
void hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_ClosestFromAabbWrapper_ClosestPointsToConvexQuery(void* tree, void* query)
{
    LocalArray stack(0x40);
    hkcdTreeQueries_unary_ushort_ClosestPointsToConvexQuery(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_ClosestFromAabbWrapper_ClosestPointsToConvexQuery

// @f4 0x1415392d0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_ushort_RayCastWrapperExternal {
// src: PC_PDB_2019 0x1415392d0 (names/layouts); Havok 2014.1.0 SDK hkTransformUtil.inl, hkcdRay.inl, hkcdIntersectRayAabb.inl, hkMonitorStream.h/inl, hkFreeListArray.h, hkLocalArray.h, hkTraitIsPod.h
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK Common/Base/Monitor/hkMonitorStream.h:59-167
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
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    static __forceinline hkMonitorStream* getInstancePtr()
    {
        return hkMonitorStream__m_instance.getData();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
    __forceinline char* getCapacityMinus16() const { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() const { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }
};

class hkTimeFunctionHelper
{
public:
    __forceinline hkTimeFunctionHelper(hkMonitorStream* streamPtr) : m_streamPtr(streamPtr) {}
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

// src: Havok 2014.1.0 SDK Common/Base/Math/Matrix/hkTransformUtil.inl:46-52
template <typename FT>
class hkTransformUtilImpl
{
public:
    static __forceinline void __cdecl _mulTransformTransform(
        const typename hkRealTypes<FT>::Transform& aTb,
        const typename hkRealTypes<FT>::Transform& bTc,
        typename hkRealTypes<FT>::Transform* __restrict tOut)
    {
        hkVector4UtilImpl<FT>::rotatePoints(
            aTb.getRotation(),
            &bTc.getRotation().template getColumn<0>(),
            4,
            &tOut->getRotation().template getColumn<0>());
        tOut->getTranslation().add(aTb.getTranslation());
    }
};

// src: Havok 2014.1.0 SDK Geometry/Internal/Types/hkcdRay.inl:10-36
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

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-75
__forceinline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4fParameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
    hkVector4f dNearTemp;
    hkVector4f dFarTemp;
    hkVector4f dNear;
    hkVector4f dFar;
    dNearTemp.setMul(aabb.m_min, rayInvDirection);
    dFarTemp.setMul(aabb.m_max, rayInvDirection);
    dNear.setMin(dNearTemp, dFarTemp);
    dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax; nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin; farMin = dFar.horizontalMin<3>();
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

// src: Havok 2014.1.0 SDK Common/Base/Container/FreeListArray/hkFreeListArray.h
template <class T0>
struct hkFreeListArrayElement
{
    T0 m_pod;
};

template <class T0, class T1, int V2, class T3>
struct hkFreeListArray
{
    hkArray<hkFreeListArrayElement<T0>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;

    __forceinline const T0& operator[](T1 id) const { return (const T0&)m_elements[id.value()]; }
    __forceinline const T0& getAtWithCache(T1 id) const { return (*this)[id]; }
};

template <class T0>
class hkLocalArray : public hkArray<T0, hkContainerHeapAllocator>
{
public:
    T0* m_localMemory;
    int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
    template <int V0, class T1>
    struct Dynamic
    {
        hkLocalArray<T1> m_stack;

        __forceinline int getSize() const { return m_stack.getSize(); }
        __forceinline T1& push() { return m_stack.expandOne(); }
        __forceinline const T1& pop()
        {
            const T1& v = m_stack[m_stack.getSize() - 1];
            m_stack.popBack();
            return v;
        }
    };
};

// src: PC_PDB_2019 (hkcdDynamicTree)
namespace hkcdDynamicTree
{
    struct Codec32
    {
        hkAabb m_aabb;

        __forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
        __forceinline unsigned short getChild(int i) const
        {
            return reinterpret_cast<const unsigned short*>(&m_aabb.m_max)[6 + i];
        }
        __forceinline unsigned short getLeafData() const { return getChild(1); }
        __forceinline void getAabb(hkAabb& aabb) const
        {
            aabb.m_max.setXYZ_0(m_aabb.m_max);
            aabb.m_min = m_aabb.m_min;
        }
    };

    struct AnisotropicMetric {};

    template <int V0, class T1, class T2>
    struct DynamicStorage : public T1
    {
        typedef T2 Codec;
        hkArray<T2, hkContainerHeapAllocator> m_nodes;
        unsigned short m_firstFree;
    };

    template <class T0>
    struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, T0> {};

    struct DynamicStorage16 : public DefaultDynamicStorage<Codec32> {};

    template <class T0>
    struct Tree : public T0
    {
        typedef unsigned short Slot;
        struct NodeContext
        {
            hkAabb m_aabb;
            const Codec32* m_node;
            unsigned short m_index;
            __forceinline const Codec32* operator->() const { return m_node; }
            // src: Havok 2014.1.0 SDK Common/Base/Types/Traits/hkTraitIsPod.h
            __forceinline hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
        };

        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned short m_root;

        __forceinline bool isEmpty() const { return m_root == 0; }
        __forceinline const Codec32* getNode(unsigned short index, bool) const { return &this->m_nodes[index]; }
        __forceinline void setContextFromSlot(const unsigned short& slot, NodeContext& context, bool prefetch) const
        {
            context.m_index = slot;
            context.m_node = getNode(slot, prefetch);
            context.m_node->getAabb(context.m_aabb);
        }
        __forceinline void initializeRootContext(NodeContext& context, bool prefetch) const
        {
            setContextFromSlot(m_root, context, prefetch);
        }
        __forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool prefetch) const
        {
            setContextFromSlot(context.m_node->getChild(0), children[0], prefetch);
            setContextFromSlot(context.m_node->getChild(1), children[1], prefetch);
        }
        __forceinline void setSlotFromContext(const NodeContext& context, unsigned short& slot) const
        {
            slot = context.m_index;
        }
        template <class Query> __forceinline void processLeaf(Query& query, const NodeContext& context) const { query.processLeaf(context); }
    };

    class DefaultTree32Storage : public Tree<DynamicStorage16> {};
}

// src: PC_PDB_2019 (hknp types/layouts)
struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::DefaultTree32Storage {};

struct hknpDynamicCompoundShapeData : public hkReferencedObject
{
    hknpDynamicCompoundShapeTree m_aabbTree;
};

struct hknpCollisionDispatchType { enum Enum {}; };
struct hknpShapeType { enum Enum {}; };
struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        CLOSEST_POINTS = 4
    };
};
struct hkcdRayQueryFlags { enum Enum {}; };

class hkRefCountedProperties;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
struct hknpRayCastQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpShapeKeyMask;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpMaterialIdBaseDiscriminant {};
struct hknpShapeInstanceIdDiscriminant {};

typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum { IS_CONVEX_SHAPE = 1 };

    virtual ~hknpShape();
    virtual hknpShapeType::Enum getType() const; // slot 4 (+0x20)
    virtual void vfn_5();
    virtual void vfn_6();
    virtual void vfn_7();
    virtual void vfn_8();
    virtual void vfn_9();
    virtual void vfn_10();
    virtual void vfn_11();
    virtual void vfn_12();
    virtual void vfn_13();
    virtual void vfn_14();
    virtual void vfn_15();
    virtual void vfn_16();
    virtual void vfn_17();
    virtual void vfn_18();
    virtual void vfn_19();
    virtual void vfn_20();
    virtual void vfn_21();
    virtual void castRayImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const; // slot 22 (+0xb0)

    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char pad_0028[0x8];
};

template <class T0>
class hknpSparseCompactMap
{
public:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<T0, hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T0, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
};

struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    unsigned char m_padding[30];

    __forceinline hkUint32 getFlags() const { return reinterpret_cast<const hkUint32*>(&m_transform.getColumn<0>())[3]; }
    __forceinline bool isEnabled() const { return ((getFlags() >> 6) & 1) != 0; }
};

template <class T0, class T1, int V2>
class hkPtrAndInt
{
public:
    unsigned __int64 m_ptrAndInt;
};

struct hkSlot;
struct hkSignal { hkPtrAndInt<hkSlot, unsigned int, 3> m_slots; };
struct hkSignal0 : public hkSignal {};
template <class T0> struct hkSignal1 : public hkSignal {};

class hknpShapeSignals
{
public:
    struct ShapeMutatedSignal : public hkSignal1<unsigned char> {};
    struct ShapeDestroyedSignal : public hkSignal0 {};
    ShapeMutatedSignal m_shapeMutated;
    ShapeDestroyedSignal m_shapeDestroyed;
};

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

class hknpDynamicCompoundShape : public hknpCompoundShape
{
public:
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
};

struct hknpDynamicCompoundShapeInternals : public hknpDynamicCompoundShape {};

struct hknpShapeKeyMask : public hkBaseObject {};
struct hknpCompoundShapeKeyMask : public hknpShapeKeyMask {};
struct hknpCompoundShapeInternalsKeyMask : public hknpCompoundShapeKeyMask
{
    const hknpCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*, hkContainerHeapAllocator> m_instanceMasks;
    hkArray<unsigned int, hkContainerHeapAllocator> m_filter;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(handle) {}
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    __forceinline hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }
};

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

struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;

    __forceinline void reset()
    {
        m_key = 0xffffffff;
        m_size = 0;
    }

    __forceinline hknpShapeKeyPath() { reset(); }

    __forceinline unsigned int makeKey(unsigned int subKey, int numBits) const
    {
        const int size = m_size + numBits;
        unsigned int shiftedSubkey = ((subKey + 1) << (sizeof(unsigned int) * 8 - (unsigned int)size)) - 1;
        unsigned int maskedOldKey = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
        return maskedOldKey | shiftedSubkey;
    }

    __forceinline void appendSubKey(unsigned int subKey, int numBits)
    {
        const int size = m_size + numBits;
        m_key = makeKey(subKey, numBits);
        m_size = size;
    }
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

    __forceinline void setFromInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo* other) { setFromInfo(*other); }
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};

    virtual ~hknpShapeTagCodec();
    virtual void overrideInitialFilterData(
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;
    virtual void decode(
        unsigned short shapeTag,
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* parentShape,
        unsigned int shapeKey,
        const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;

    hkEnum<Type, unsigned char> m_type;
};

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
    virtual void vfn_4();
    virtual bool isCollisionEnabled(
        hknpCollisionQueryType::Enum queryType,
        bool isQueryA,
        const FilterInput& inputA,
        const FilterInput& inputB) const;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void vfn_2();
    virtual void vfn_3();
    virtual bool hasHit() const; // slot 4 (+0x20)

    __forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

template <class T0>
struct hknpCompoundShapeInternals : public T0
{
    template <int V0>
    struct Accessor
    {
        const hknpDynamicCompoundShape* m_targetShape;
        const hknpCompoundShapeInternalsKeyMask* m_mask;
    };

    class ScaleAndTransformCollector : public hknpCollisionQueryCollector
    {
    public:
        hkVector4f m_scale;
        hkVector4f m_invScale;
        const hkTransformf* m_transform;
        hknpCollisionQueryCollector* m_childCollector;

        __forceinline void init(const hkTransformf* transform, hkVector4fParameter scale, hkVector4fParameter invScale, hknpCollisionQueryCollector* childCollector)
        {
            m_transform = transform;
            m_scale = scale;
            m_invScale = invScale;
            m_childCollector = childCollector;
            m_hints = childCollector->m_hints;
            m_earlyOutThreshold = childCollector->m_earlyOutThreshold;
        }
    };

    template <int V0>
    struct RayCast : public Accessor<V0>
    {
        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
        ScaleAndTransformCollector m_scaleAndTransformCollector;

        __forceinline hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }

        template <class NodeContext>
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
            hkTimeFunctionHelper _timerHelper(_timerStreamPtr692);

            const int instanceIndex = context->getLeafData();
            const hknpShapeInstance& instance = this->m_targetShape->getInstance(hknpShapeInstanceId((short)instanceIndex));
            if (instance.isEnabled())
            {
                hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
                hknpShapeKeyPath targetChildShapeKeyPath = m_targetShapeInfo->m_shapeKeyPath;
                targetChildShapeKeyPath.appendSubKey(instanceIndex, this->m_targetShape->m_numShapeKeyBits);
                const hknpShape* targetChildShape = instance.m_shape.val();

                bool ok = true;
                if (m_queryContext->m_shapeTagCodec)
                {
                    m_shapeTagCodec->decode(
                        instance.m_shapeTag,
                        hknpCollisionQueryType::RAY_CAST,
                        m_targetShapeInfo->m_body,
                        m_targetShapeInfo->m_rootShape,
                        this->m_targetShape,
                        targetChildShapeKeyPath.m_key,
                        targetChildShape,
                        &targetChildShapeFilterData);

                    if (m_query->m_filter.val())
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

                        if (!m_query->m_filter.val()->isCollisionEnabled(
                                hknpCollisionQueryType::RAY_CAST,
                                true,
                                shapeFilterInputA,
                                shapeFilterInputB))
                        {
                            ok = false;
                        }
                    }
                }

                if (ok)
                {
                    // src: hkMath::quadReciprocal in hkPlanarPrelude.h
                    // Q14: Take the estimate from the instance and refine using the
                    // saved scale. The collector needs both the scale and its inverse.
                    hkVector4f scale;
                    scale = instance.m_scale;
                    hkVector4f estimate;
                    estimate.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(instance.m_scale);
                    hkVector4f two;
                    two.m_quad = _mm_load_ps(reinterpret_cast<const float*>(hkMath::hkSse_floatTwo));
                    hkVector4f product = scale;
                    product.mul(estimate);
                    hkVector4f correction;
                    correction.setSub(two, product);
                    hkVector4f invScale;
                    invScale.setMul(estimate, correction);

                    hkTransformf targetChildShapeToWorld;
                    hkTransformUtilImpl<float>::_mulTransformTransform(
                        *m_targetShapeInfo->m_shapeToWorld,
                        instance.m_transform,
                        &targetChildShapeToWorld);

                    hknpRayCastQuery targetChildShapeQuery = *m_query;
                    hkVector4f origin;
                    origin._setTransformedInversePos(instance.m_transform, m_query->m_ray.m_origin);
                    origin.setMul(origin, invScale);
                    hkVector4f direction;
                    direction._setRotatedInverseDir(instance.m_transform.getRotation(), m_query->m_ray.m_direction);
                    direction.setMul(direction, invScale);
                    setOriginDirection(targetChildShapeQuery.m_ray, origin, direction, m_collector->m_earlyOutThreshold);

                    hkTransformf identity;
                    identity = hkTransformf::getIdentity();
                    hknpShapeQueryInfo targetChildShapeInfo(m_targetShapeInfo);
                    targetChildShapeInfo.m_shapeToWorld = &identity;
                    targetChildShapeInfo.m_parentShape = this->m_targetShape;
                    targetChildShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;
                    targetChildShapeInfo.m_shapeKeyMask = 0;

                    m_scaleAndTransformCollector.init(&targetChildShapeToWorld, scale, invScale, m_collector);
                    targetChildShape->castRayImpl(
                        m_queryContext,
                        targetChildShapeQuery,
                        targetChildShapeFilterData,
                        targetChildShapeInfo,
                        &m_scaleAndTransformCollector);
                }
            }
            return m_collector->hasHit();
        }
    };
};

template <template <int, class> class T0, int V1, int V2>
struct hkcdTreeQueries
{
    template <class T0>
    struct BaseWrapper
    {
        T0& m_query;
    };

    template <class T0>
    struct RayCastWrapperExternal : public BaseWrapper<T0>
    {
        hkcdRay m_ray;
        int m_selectResult;

        template <class NodeContext>
        __forceinline unsigned int processNode(const NodeContext& context) const
        {
            hkSimdFloat32 fraction = this->m_query.getFraction();
            return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction);
        }

        template <class NodeContext>
        __forceinline int processChildren(const NodeContext* children)
        {
            const hkSimdFloat32 frac = this->m_query.getFraction();
            hkSimdFloat32 f0 = frac;
            hkSimdFloat32 f1 = frac;
            const int ret = (hkcdIntersectRayAabb(m_ray, children[0].m_aabb, &f0) ? 1 : 0) |
                            (hkcdIntersectRayAabb(m_ray, children[1].m_aabb, &f1) ? 2 : 0);
            if (ret == 3)
            {
                m_selectResult = (f1 < f0) ? 1 : 0;
            }
            return ret;
        }

        template <class NodeContext>
        __forceinline void processLeaf(const NodeContext& context)
        {
            this->m_query.processLeaf(context, m_ray);
        }
    };

    enum IfProcessChildrenResult { IPC_NONE = 0, IPC_LEFT = 1, IPC_RIGHT = 2, IPC_BOTH = 3 };
    template <class Q> struct IfGetFront {
        struct Default { template <class T, class NC> static __forceinline void call(Q&, int, const T& t, NC& c) { t.initializeRootContext(c, false); } };
        template <class T, class NC> static __forceinline void call(Q& q, int i, const T& t, NC& c) { Default::call(q, i, t, c); }
    };
    template <class Q, class T> struct IfProcessChildren {
        struct Member { template <class NC> static __forceinline int call(Q& q, const NC* c) { return q.processChildren(c); } };
        template <class NC> static __forceinline IfProcessChildrenResult call(Q& q, const NC* c) { return static_cast<IfProcessChildrenResult>(Member::call(q, c)); }
    };
    template <class TQ, int V> struct UnaryTrampoline {
        template <class T, class S, class Q, class NC> static __forceinline void processLeaf(const T& t, S&, Q& q, const NC& c) { t.processLeaf(q, c); }
    };

    template <class T0u, class T1u, class T2u>
    static void unary(const T0u& tree, T1u& stackInstance, T2u& query)
    {
        if (!tree.isEmpty())
        {
            typename T0u::NodeContext context;
            const int stackBase = stackInstance.getSize();
            IfGetFront<T2u>::call(query, 0, tree, context);
            if (query.processNode(context))
            {
                for (;;)
                {
                    if (context->isInternal())
                    {
                        typename T0u::NodeContext children[2];
                        tree.fetchChildren(context, children, false);
                        switch (IfProcessChildren<T2u, T0u>::call(query, children))
                        {
                        case IPC_LEFT: context = children[0]; continue;
                        case IPC_RIGHT: context = children[1]; continue;
                        case IPC_BOTH:
                            {
                                // Q14: Save the int selection before growing the stack. Widen the
                                // active child index once the deferred child has a slot.
                                const int firstChild = query.m_selectResult;
                                hkUint16& slot = stackInstance.push();
                                const hkLong first = firstChild;
                                tree.setSlotFromContext(children[1 - int(first)], slot);
                                context = children[first];
                            }
                            continue;
                        case IPC_NONE: goto pop_label;
                        }
                    }
                    else
                    {
                        UnaryTrampoline<hkcdTreeQueries, V2>::processLeaf(tree, stackInstance, query, context);
                    }
                    pop_label:
                    if (stackInstance.getSize() <= stackBase)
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
typedef hkcdTreeQueriesStacks::Dynamic<64, unsigned short> StackT;
typedef QueriesT::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0> > QueryT;
template void QueriesT::unary<hknpDynamicCompoundShapeTree, StackT, QueryT>(const hknpDynamicCompoundShapeTree&, StackT&, QueryT&);
}   // namespace ns_hkcdTreeQueries_unary_ushort_RayCastWrapperExternal
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14153a460  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_RayCastWrapperExternal_RayCast {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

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

__forceinline uint16_t* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 2 + 127) & ~127;
    return static_cast<uint16_t*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(uint16_t* block, int count)
{
    int bytes = (count * 2 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint16_t* localMemory;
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
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

void hkcdTreeQueries_unary_ushort_RayCastWrapperExternal(void* object, LocalArray* array, void* argument);

// Fills a temporary local array through a helper call and releases it.
void hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_RayCastWrapperExternal_RayCast(void* tree, void* query)
{
    LocalArray stack(0x40);
    hkcdTreeQueries_unary_ushort_RayCastWrapperExternal(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_RayCastWrapperExternal_RayCast

// @f4 0x14153a590  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_VisibilityWrapper_RayCast {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator& containerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct StackAllocator;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* stack, int bytes);
void hkLifoAllocator_slowBlockFree(StackAllocator* stack, void* block, int bytes);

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

__forceinline uint16_t* hkAllocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (count * 2 + 127) & ~127;
    return static_cast<uint16_t*>(stack->fastBlockAlloc(bytes));
}

__forceinline void hkDeallocateStack(uint16_t* block, int count)
{
    int bytes = (count * 2 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint16_t* localMemory;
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
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

void hkcdTreeQueries_unary_ushort_VisibilityWrapper(void* object, LocalArray* array, void* argument);

// Fills a temporary local array through a helper call and releases it.
void hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_VisibilityWrapper_RayCast(void* tree, void* query)
{
    LocalArray stack(0x40);
    hkcdTreeQueries_unary_ushort_VisibilityWrapper(tree, &stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hknpDynamicCompoundShapeTree_VisibilityWrapper_RayCast

// @f4 0x14153b560
namespace ns_hknpDynamicCompoundShapeData_dtor {

extern void* hkContainerHeapAllocator_s_alloc;



struct hknpDynamicCompoundShapeTree {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class __declspec(novtable) hknpDynamicCompoundShapeData : public hkReferencedObject {
public:
    virtual ~hknpDynamicCompoundShapeData();
    hknpDynamicCompoundShapeTree m_aabbTree;
};

// src: PC_PDB_2019 0x14153b560
hknpDynamicCompoundShapeData::~hknpDynamicCompoundShapeData() {
    m_aabbTree.m_size = 0;
    if (m_aabbTree.m_capacityAndFlags >= 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_aabbTree.m_data, (m_aabbTree.m_capacityAndFlags & 0x3fffffff) * 32);
    }
    m_aabbTree.m_data = 0;
    m_aabbTree.m_capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace ns_hknpDynamicCompoundShapeData_dtor
