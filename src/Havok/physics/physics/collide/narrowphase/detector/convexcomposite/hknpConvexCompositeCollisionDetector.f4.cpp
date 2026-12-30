// Functions of Havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpConvexCompositeCollisionDetector in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeQueryInfo.h"
#include "hknpCollisionTypes.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x141782e50  Havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpConvexCompositeCollisionDetector.cpp:839
namespace ns_hknpConvexCompositeCollisionDetector_queryAabbWithNmp {
struct hknpAabbQuery;
struct hknpPointQuery;
struct hknpRayCastQuery;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
class hknpCollisionQueryCollector;
class hknpShapeSignals;

namespace hknpShapeType
{
enum Enum : int;
}

namespace hkcdGsk
{
struct Cache;
}

template <typename T>
class hkBlockStream
{
public:
    class Writer;
};

class hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int face, hkVector4f& plane, int& minAngle) const;
    virtual int getFaceVertices(int face, hkVector4f& plane, hkcdVertex* const vertices) const;
    virtual int getSupportingFace(const hkVector4f& surfacePoint, const hkVector4f& direction,
                                  const hkcdGsk::Cache* cache, bool useB, hkUint32 previousFace,
                                  hkVector4f& plane, int& minAngle) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contacts) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& body, float maxDistance, int vertexOffset,
                                          hkBlockStream<SdfContactPoint>::Writer& writer) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32* keys, int capacity, hkUint32 previousKey,
                             const GetShapeKeysConfig& config) const;
    virtual int getLeafShapes(const hkUint32* keys, int numKeys, hknpShapeCollector* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* context, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& targetFilterData, const hknpShapeQueryInfo& targetInfo,
                             hknpCollisionQueryCollector* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                const hknpQueryFilterData& targetFilterData, const hknpShapeQueryInfo& targetInfo,
                                hknpCollisionQueryCollector* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryInfo, const hknpQueryFilterData& targetFilterData,
                               const hknpShapeQueryInfo& targetInfo, hkArray<hkUint32>* hits, hkAabb* nmp) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryInfo, const hknpQueryFilterData& targetFilterData,
                               const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* collector,
                               hkAabb* nmp) const;
};

class hknpQueryAabbNmpUtil
{
public:
    static void resetNmp(hkAabb* nmp);
};

struct hknpQueryAabbTimers
{
    struct Sample
    {
        const char* m_command;
        hkUint32 m_tick;
        hkUint32 m_auxTick;
    };

    struct Counter
    {
        const char* m_command;
        hkUint32 m_ticks;
        hkUint32 m_disabled;
        hkUint32 m_samples;

        inline void start(Sample& sample) const
        {
            if (!m_disabled) {
                sample.m_tick = static_cast<hkUint32>(__rdtsc());
            }
        }

        inline void stop(const Sample& sample)
        {
            if (!m_disabled) {
                const hkUint32 startTick = sample.m_tick;
                const hkUint32 endTick = static_cast<hkUint32>(__rdtsc());
                m_ticks += startTick > endTick ? 0xffffffffu - startTick + endTick : endTick - startTick;
                ++m_samples;
            }
        }
    };

    struct Scope
    {
        Counter* m_counter;
        Sample m_start;

        explicit Scope(Counter* counter) : m_counter(counter) { m_counter->start(m_start); }
        ~Scope() { m_counter->stop(m_start); }
    };

    Counter m_query;
    Counter m_sort;
    hkUint32 m_numHits;
};

namespace hkAlgorithm
{
static __forceinline void explicitStackQuickSort(hkUint32* data, int size)
{
    if (size <= 1) {
        return;
    }

    hkUint32* firstStack[64];
    hkUint32* lastStack[64];
    int top = 0;
    firstStack[0] = data;
    lastStack[0] = data + (size - 1);

    do {
        hkUint32* first = firstStack[top];
        hkUint32* last = lastStack[top];
        for (;;) {
            hkUint32* left = first;
            hkUint32* right = last;
            const hkUint32 pivot = first[(last - first) >> 1];
            do {
                while (*left < pivot) {
                    ++left;
                }
                while (pivot < *right) {
                    --right;
                }
                if (right < left) {
                    break;
                }
                if (right != left) {
                    const hkUint32 key = *right;
                    *right = *left;
                    *left = key;
                }
                --right;
                ++left;
            } while (left <= right);

            if (first < right) {
                if (left < last) {
                    // Defer the larger partition and sort the smaller one first.
                    if (last - left > right - first) {
                        firstStack[top] = left;
                        lastStack[top] = last;
                        ++top;
                        last = right;
                    } else {
                        firstStack[top] = first;
                        lastStack[top] = right;
                        ++top;
                        first = left;
                    }
                    continue;
                }
                last = right;
                continue;
            }
            if (left < last) {
                first = left;
                continue;
            }
            break;
        }
    } while (--top >= 0);
}
}

class hknpConvexCompositeCollisionDetector
{
public:
    static int queryAabbWithNmp(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                                const hknpShapeQueryInfo& queryInfo, const hknpShape& targetShape,
                                const hknpShapeQueryInfo& targetInfo, const hknpQueryFilterData& targetFilterData,
                                hkArray<hkUint32>* hits, hkAabb* __restrict nmp,
                                hknpQueryAabbTimers* __restrict timers);
};

// src: PC_PDB_2019 0x141782e50
int hknpConvexCompositeCollisionDetector::queryAabbWithNmp(
    hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape& targetShape, const hknpShapeQueryInfo& targetShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
    hkArray<hkUint32>* hitLeafs, hkAabb* __restrict nmpInOut, hknpQueryAabbTimers* __restrict collideTimers)
{
    {
        hknpQueryAabbTimers::Scope queryTimer(&collideTimers->m_query);
        hknpQueryAabbNmpUtil::resetNmp(nmpInOut);
        targetShape.queryAabbImpl(queryContext, query, queryShapeInfo, targetShapeFilterData, targetShapeInfo, hitLeafs, nmpInOut);
    }

    const int numHits = hitLeafs->getSize();
    collideTimers->m_numHits += numHits;

    {
        hknpQueryAabbTimers::Scope sortTimer(&collideTimers->m_sort);
        hkAlgorithm::explicitStackQuickSort(hitLeafs->begin(), numHits);
    }
    return numHits;
}
}   // namespace ns_hknpConvexCompositeCollisionDetector_queryAabbWithNmp

// @f4 0x141784c00  Havok/physics/physics/collide/narrowphase/detector/convexcomposite/hknpConvexCompositeCollisionDetector.cpp:933
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConvexCompositeCollisionDetector_collideWithChildren {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Stand-in types for the Havok Physics classes the shared headers lack. Layouts and names follow the
// PC_PDB_2019 facts; inline bodies follow the Havok 2014.1 SDK text where the SDK has them.

// Our names include the unknown virtual slots, body flag masks, MAX_NUM_* limits,
// collideKeys, narrowPhase and descriptive locals for intermediate values.
typedef hkUint32 hknpShapeKey;

class hknpWorld;
class hknpMotionProperties;
class hknpCollisionFilter;
class hknpWeldingModifier;
class hknpCollisionDetector;
class hknpShapeKeyMask;
class hknpSpaceSplitter;
class hknpCollisionQueryDispatcherBase;
struct hknpCsContactJacInjector;
struct hknpJacobianConsumer;
struct hknpCdBody;

// hkMonitorStream.h
class hkMonitorStream
{
public:
    typedef hkUint32 TimerValue;

    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        TimerValue m_time0;
        TimerValue m_time1;

        __forceinline void setTime() { m_time0 = (TimerValue)__rdtsc(); }

        static __forceinline TimerValue subtract(TimerValue a, TimerValue b)
        {
            if (b > a)   // wrap around
            {
                return a + (TimerValue(-1) - b);
            }
            else
            {
                return a - b;
            }
        }

        __forceinline TimerCommand& operator+=(const TimerCommand& rhs)
        {
            m_time0 += rhs.m_time0;
            m_time1 += rhs.m_time1;
            return *this;
        }
    };

    struct MultiTimerCommand
    {
        TimerCommand m_timerCommand;
        hkUint32 m_callCount;
    };
};

__forceinline void hkAppendScopeToMultiTimer(hkMonitorStream::MultiTimerCommand* multiTimer,
                                             const hkMonitorStream::TimerCommand* scopeTime)
{
    multiTimer->m_timerCommand += *scopeTime;
    ++multiTimer->m_callCount;
}

class hkMultiTimerScopeHelper
{
public:
    __forceinline hkMultiTimerScopeHelper(hkMonitorStream::MultiTimerCommand* timer) : m_timer(timer)
    {
        if (m_timer->m_timerCommand.m_time1 == 0)
        {
            m_scopeTime.setTime();
        }
    }

    __forceinline ~hkMultiTimerScopeHelper()
    {
        if (m_timer->m_timerCommand.m_time1 == 0)
        {
            hkMonitorStream::TimerCommand curTime;
            curTime.setTime();
            curTime.m_time0 = hkMonitorStream::TimerCommand::subtract(curTime.m_time0, m_scopeTime.m_time0);
            curTime.m_time1 = 0;
            hkAppendScopeToMultiTimer(m_timer, &curTime);
        }
    }

    hkMonitorStream::MultiTimerCommand* m_timer;
    hkMonitorStream::TimerCommand m_scopeTime;
};
class hkMultiTimer
{
public:
    __forceinline void begin(const hkMonitorStream::MultiTimerCommand& timer)
    {
        if (timer.m_timerCommand.m_time1 == 0)
        {
            m_scopeTime.setTime();
        }
    }

    __forceinline void end(hkMonitorStream::MultiTimerCommand& timer) const
    {
        if (timer.m_timerCommand.m_time1 == 0)
        {
            hkMonitorStream::TimerCommand curTime;
            curTime.setTime();
            curTime.m_time0 = hkMonitorStream::TimerCommand::subtract(curTime.m_time0, m_scopeTime.m_time0);
            curTime.m_time1 = 0;
            hkAppendScopeToMultiTimer(&timer, &curTime);
        }
    }

    hkMonitorStream::MultiTimerCommand* m_timer;
    hkMonitorStream::TimerCommand m_scopeTime;
};

// hkIntSpaceUtil.h
class hkIntSpaceUtil
{
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iZero;
        iZero.setZero();
        hkIntVector intAabb;
        intAabb.load<4>((const hkUint32*)&aabbI);

        hkIntVector iMi;
        iMi.setCombineHead16To32(iZero, intAabb);
        hkIntVector iMa;
        iMa.setCombineTail16To32(iZero, intAabb);

        hkVector4 mi;
        iMi.convertS32ToF32(mi);
        hkVector4 ma;
        iMa.convertS32ToF32(ma);

        mi.mul(m_bitScaleInv);
        ma.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.sub(m_bitOffsetLow);

        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4 m_bitOffsetLow;    // 00
    hkVector4 m_bitOffsetHigh;   // 10
    hkVector4 m_bitScale;        // 20
    hkVector4 m_bitScaleInv;     // 30
    hkAabb m_aabb;               // 40
};

// hkAabbUtil.h
hkSimdReal hknpQueryAabbNmpUtil_calcTIMWithNmp(const hkAabb& innerAabb, const hkAabb& outerAabb);   // hkAabbUtil::calcMinGap

namespace hkAabbUtil
{
    __forceinline void transformAabbIntoLocalSpace(const hkTransform& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
    {
        hkVector4 center;
        aabb.getCenter(center);
        hkVector4 halfExtents;
        aabb.getHalfExtents(halfExtents);

        hkRotation rot;
        rot._setTranspose(localToWorld.getRotation());

        hkVector4 transformedX;
        transformedX.setMul(halfExtents.getComponent<0>(), rot.getColumn<0>());
        hkVector4 transformedY;
        transformedY.setMul(halfExtents.getComponent<1>(), rot.getColumn<1>());
        hkVector4 transformedZ;
        transformedZ.setMul(halfExtents.getComponent<2>(), rot.getColumn<2>());
        transformedX.setAbs(transformedX);
        transformedY.setAbs(transformedY);
        transformedZ.setAbs(transformedZ);

        hkVector4 max;
        max.setAdd(transformedX, transformedY);
        max.add(transformedZ);

        hkVector4 min;
        min.setNeg<4>(max);

        hkVector4 temp;
        temp._setTransformedInversePos(localToWorld, center);

        min.add(temp);
        max.add(temp);

        aabbOut.m_max = max;
        aabbOut.m_min = min;
    }

    __forceinline void expandAabbByMotion(const hkAabb& aabbIn, const hkVector4& motion, hkAabb& aabbOut)
    {
        hkVector4 minOffset;
        minOffset.setAdd(aabbIn.m_min, motion);
        hkVector4 maxOffset;
        maxOffset.setAdd(aabbIn.m_max, motion);
        hkVector4 newMin;
        newMin.setMin(minOffset, aabbIn.m_min);
        hkVector4 newMax;
        newMax.setMax(maxOffset, aabbIn.m_max);

        aabbOut.m_min = newMin;
        aabbOut.m_max = newMax;
    }
}

// hkBlockStream.h
class hkBlockStreamBase
{
public:
    class Stream;

    struct Block
    {
        enum { BLOCK_DATA_SIZE = 4064 };

        __forceinline void* begin() { return m_data; }

        hkUint32 m_numElementsAndBytesUsed;   // 00
        int m_blockIndexInStream;             // 04
        Block* m_next;                        // 08
        hkBlockStreamAllocator* m_allocator;  // 10
        Stream* m_blockStream;                // 18
        hkUint8 m_data[BLOCK_DATA_SIZE];      // 20
    };

    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;                    // 00
        int m_numTotalElements;                                 // 08
        Stream* m_blockStreamPpu;                               // 10
        hkBool m_partiallyFreed;                                // 18
        hkBool m_zeroNewBlocks;                                 // 19
        hkBool m_isLocked;                                      // 1a
        hkBool m_spuWronglySentConsumedBlockStreamBack;         // 1b
        hkInplaceArrayAligned16<Block*, 24> m_blocks;           // 20
    };

    class Range
    {
    public:
        Block* m_startBlock;                  // 00
        hkUint16 m_startByteLocation;         // 08
        hkUint16 m_startBlockNumElements;     // 0a
        int m_numElements;                    // 0c
    };

    class Reader
    {
    public:
        __forceinline const void* access() { return m_currentByteLocation; }

        const Block* m_currentBlock;              // 00
        const char* m_currentByteLocation;        // 08
        int m_numElementsToReadInOtherBlocks;     // 10
        int m_numElementsToReadInThisBlock;       // 14
    };

    class Writer
    {
    public:
        __forceinline void advance(int numBytes)
        {
            int nextLocation = m_currentByteLocation + numBytes;
            int numElements = m_currentBlockNumElems + 1;
            m_currentByteLocation = nextLocation;
            m_currentBlockNumElems = numElements;
        }

        __forceinline void* reserveBytes(int numBytes)
        {
            int nextLocation = m_currentByteLocation + numBytes;
            if (nextLocation <= Block::BLOCK_DATA_SIZE)
            {
                return hkAddByteOffset(m_currentBlock->begin(), m_currentByteLocation);
            }
            else
            {
                return allocateAndAccessNewBlock();
            }
        }

    protected:
        void* allocateAndAccessNewBlock();

    public:
        Stream* m_blockStream;                             // 00
        Block* m_currentBlock;                             // 08
        int m_currentByteLocation;                         // 10
        int m_currentBlockNumElems;                        // 14
        hkThreadLocalBlockStreamAllocator* m_tlAllocator;  // 18
        hkBool m_finalized;                                // 20
        int m_accessSize;                                  // 24
    };

    class Consumer : public Reader
    {
    public:
        void setToRange(hkThreadLocalBlockStreamAllocator* allocator, Stream* stream, Stream* streamPpu, const Range* range);

        __forceinline const void* consumeAndAccessNext(int thisElemSize)
        {
            int numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
            const char* nextLocation = hkAddByteOffsetConst(m_currentByteLocation, thisElemSize);
            m_numElementsToReadInThisBlock = numElementsToReadInThisBlock;
            if (numElementsToReadInThisBlock > 0)
            {
                m_currentByteLocation = nextLocation;
                return nextLocation;
            }
            else
            {
                const void* data = freeAndAdvanceToNewBlock();
                return data;
            }
        }

    protected:
        const void* freeAndAdvanceToNewBlock();

    public:
        Stream* m_blockStream;                             // 18
        int m_numElementsToFreeInThisBlock;                // 20
        hkThreadLocalBlockStreamAllocator* m_allocator;    // 28
    };
};

// hknpCollisionCache.h
struct hknpCollisionCache
{
    enum { KEY_ARRAY_CACHE = 6 };

    __forceinline int getSizeInBytes() const { return m_sizeDiv16 << 4; }

    hkUint32 m_bodyA;                         // 00
    hkUint32 m_bodyB;                         // 04
    hkUint8 m_type;                           // 08
    hkUint8 m_sizeDiv16;                      // 09
    hkUint16 m_scratch;                       // 0a
    hkUint16 m_linearTim;                     // 0c
    hkUint16 m_qualityFlagsOrTriggerFlags;    // 0e
};

class hknpCollisionCacheStream : public hkBlockStreamBase::Stream
{
};

class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hknpCollisionCacheConsumer : public hkBlockStreamBase::Consumer
{
public:
    __forceinline const hknpCollisionCache* access() { return (const hknpCollisionCache*)hkBlockStreamBase::Reader::access(); }
};

class hknpCollisionCacheWriter : public hkBlockStreamBase::Writer
{
};

struct hknpCollisionShapeKeyArrayCache : public hknpCollisionCache
{
    static hknpCollisionShapeKeyArrayCache* construct(const hknpShapeKey* keys, int numKeys, hknpCollisionCacheWriter* writer);

    int m_capacity;             // 10
    int m_numKeys;              // 14
    hknpShapeKey m_firstKey;    // 18
};

struct hknpCompositeCollisionCache : public hknpCollisionCache
{
    struct NmpBuffer
    {
        // Q14: Align the NMP buffer for the stored AABB.
        __declspec(align(16)) hkUint8 m_buffer[32];
    };

    __forceinline hkAabb* getNmpAabb() { return (hkAabb*)&m_nmpBuffer; }

    hkUint32 m_numHits;                         // 10
    hkUint8 m_nmpTimeToLive;                    // 14
    hkUint8 m_contactCacheAngularTim;           // 15
    hkUint16 m_contactCacheLinearTim;           // 16
    hkUint8 m_levelOfDetail;                    // 18
    hknpCollisionCacheRange m_childCacheRange;  // 20
    NmpBuffer m_nmpBuffer;                      // 30
};

// hknpMaterial.h
struct hknpCollisionFlags : public hkFlags<void, int>
{
    __forceinline hknpCollisionFlags() {}
    __forceinline explicit hknpCollisionFlags(const int& flags) : hkFlags<void, int>(flags) {}
};

class hknpSurfaceVelocity;
class hknpMaterial
{
public:
    const char* m_name;                         // 00
    hkUint32 m_isExclusive;                     // 08
    hknpCollisionFlags m_flags;                           // 0c
    hkUint8 m_triggerType;                      // 10
    hkUint8 m_triggerManifoldTolerance;         // 11
    hkHalf m_dynamicFriction;                   // 12
    hkHalf m_staticFriction;                    // 14
    hkHalf m_restitution;                       // 16
    hkUint8 m_frictionCombinePolicy;            // 18
    hkUint8 m_restitutionCombinePolicy;         // 19
    hkHalf m_weldingTolerance;                  // 1a
    float m_maxContactImpulse;                  // 1c
    float m_fractionOfClippedImpulseToApply;    // 20
    hkUint8 m_massChangerCategory;              // 24
    hkHalf m_massChangerHeavyObjectFactor;      // 26
    hkHalf m_softContactForceFactor;            // 28
    hkHalf m_softContactDampFactor;             // 2a
    hkUint8 m_softContactSeperationVelocity;    // 2c
    hknpSurfaceVelocity* m_surfaceVelocity;                    // 30
    hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;   // 38
    hkUint64 m_userData;                        // 40
    hkBool m_isShared;                          // 48
};

// hknpShape.h
class hknpShape : public hkReferencedObject
{
public:
    virtual void getType() = 0;
    virtual void calcSize() = 0;
    virtual void calcAabb() = 0;
    virtual void getMutationSignals() = 0;
    virtual void getNumberOfSupportVertices() = 0;
    virtual void getSupportVertices() = 0;
    virtual void getSupportingVertex() = 0;
    virtual void convertVertexIdsToVertices() = 0;
    virtual void getNumberOfFaces() = 0;
    virtual void getFaceInfo() = 0;
    virtual void getFaceVertices() = 0;
    virtual void getSupportingFace() = 0;
    virtual void calcMinAngleBetweenFaces() = 0;
    virtual void getSignedDistances() = 0;
    virtual void getSignedDistanceContacts() = 0;
    virtual void createShapeKeyMask() = 0;
    virtual void getShapeKeys() = 0;
    virtual void getLeafShapes() = 0;
    virtual void castRayImpl() = 0;
    virtual void queryPointImpl() = 0;
    virtual void unknownC0() = 0;
    virtual void unknownC8() = 0;
    virtual hkUint8 calcLevelOfDetail(const hknpSolverInfo* solverInfo, const hknpCdBody* queryBody, hkUint8 currentLevelOfDetail) const = 0;   // d0

    hkUint16 m_flags;              // 10
    hkUint8 m_numShapeKeyBits;     // 12
    hkUint8 m_dispatchType;        // 13
    float m_convexRadius;          // 14
    hkUint64 m_userData;           // 18
    hkRefCountedProperties* m_properties;            // 20
};

class hknpTriangleShape : public hknpShape
{
};

// hknpBody.h
class hknpBody
{
public:
    enum
    {
        IS_STATIC = 1 << 0,
        IS_DYNAMIC = 1 << 1,
        DONT_USE_NMP_FLAGS = 0x1400,
        DONT_REUSE_CONTACT_CACHE = 0x2000
    };

    __forceinline const hkTransform& getTransform() const { return m_transform; }

    hkTransform m_transform;                    // 00
    hknpCollisionFlags m_flags;                           // 40
    hkUint32 m_collisionFilterInfo;             // 44
    const hknpShape* m_shape;                   // 48
    hkAabb16 m_aabb;                            // 50
    hkUint32 m_id;                              // 60
    hkUint32 m_nextAttachedBodyId;              // 64
    hkUint32 m_motionId;                        // 68
    hkUint32 m_broadPhaseId;                    // 6c
    hkUint16 m_materialId;                      // 70
    hkUint8 m_qualityId;                        // 72
    hkUint8 m_timAngle;                         // 73
    hkUint16 m_maxTimDistance;                  // 74
    hkUint16 m_maxContactDistance;              // 76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;   // 78
    hkHalf m_radiusOfComCenteredBoundingSphere; // 7c
    hkUint8 m_spuFlags;                         // 7e
    hkUint8 m_shapeSizeDiv16;                   // 7f
    hkPackedUnitVector<4> m_motionToBodyRotation;         // 80
    hkUint64 m_userData;                        // 88
};

// hknpMotion.h
class hknpMotion
{
public:
    __forceinline const hkVector4& getCenterOfMassInWorld() const { return m_centerOfMassAndMassFactor; }

    __forceinline void _getAngularVelocity(hkVector4& angVelWorldOut) const
    {
        angVelWorldOut._setRotatedDir(m_orientation, m_angularVelocity);
    }

    __forceinline void _getPointVelocity(hkVector4Parameter position, hkVector4& velOut) const
    {
        hkVector4 relPos;
        relPos.setSub(position, getCenterOfMassInWorld());
        hkVector4 angVelWorld;
        _getAngularVelocity(angVelWorld);
        hkVector4 vel;
        vel.setCross(angVelWorld, relPos);
        vel.add(m_linearVelocity);
        velOut = vel;
    }

    hkVector4 m_centerOfMassAndMassFactor;      // 00
    hkQuaternion m_orientation;                 // 10
    hkHalf m_inverseInertia[4];                 // 20
    hkUint32 m_firstAttachedBodyId;             // 28
    hkUint32 m_solverId;                        // 2c
    hkHalf m_linearVelocityCage[3];             // 30
    hkHalf m_integrationFactor;                 // 36
    hkUint16 m_motionPropertiesId;              // 38
    hkHalf m_maxLinearAccelerationDistancePerStep;   // 3a
    hkHalf m_maxRotationToPreventTunneling;     // 3c
    hkUint8 m_cellIndex;                        // 3e
    hkUint8 m_spaceSplitterWeight;              // 3f
    hkVector4 m_linearVelocity;                 // 40
    hkVector4 m_angularVelocity;                // 50
    hkVector4 m_previousStepLinearVelocity;     // 60
    hkVector4 m_previousStepAngularVelocity;    // 70
};

// hknpCdBody.h
struct hknpCdBodyBase
{
    const hknpBody* m_body;               // 00
    const hknpBodyQuality* m_quality;     // 08
    const hknpMotion* m_motion;           // 10
    const hknpShape* m_rootShape;         // 18
    const hknpMaterial* m_material;       // 20
    hknpShapeKey m_shapeKey;              // 28
};

struct hknpCdBody : public hknpCdBodyBase
{
    const hknpShape* m_leafShape;         // 30
    const hkTransform* m_transform;       // 38
};

// hknpCollisionQuery.h
struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_materialId(0xffff)
    {
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }

    __forceinline void setFromBody(const hknpBody& body)
    {
        m_materialId = body.m_materialId;
        m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_userData = body.m_userData;
    }

    hkUint16 m_materialId;              // 00
    hkUint32 m_collisionFilterInfo;     // 04
    hkUint64 m_userData;                // 08
};

struct hknpCollisionQuery
{
    __forceinline hknpCollisionQuery()
    {
        // Q14: Assign both scalars after m_filterData constructs.
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hknpCollisionFilter* m_filter;      // 00
    hknpQueryFilterData m_filterData;   // 08
    hkUint8 m_levelOfDetail;            // 18
};

struct hknpAabbQuery : public hknpCollisionQuery
{
    __forceinline hknpAabbQuery() { m_aabb.setEmpty(); }

    hkAabb m_aabb;                      // 20
};

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hknpShapeKey m_key;     // 00
    int m_size;             // 04
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo()
    {
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        // Q14: Initialize both vectors before clearing the radius.
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
        m_shapeConvexRadius = 0.0f;
    }

    __forceinline void setFromBody(const hknpBody& body, const hknpShape* rootShape)
    {
        m_body = &body;
        m_rootShape = rootShape;
        m_shapeToWorld = &body.getTransform();
    }

    const hknpBody* m_body;                     // 00
    const hknpShape* m_rootShape;               // 08
    const hknpShape* m_parentShape;             // 10
    hknpShapeKeyPath m_shapeKeyPath;            // 18
    const hkTransform* m_shapeToWorld;          // 20
    const hknpShapeKeyMask* m_shapeKeyMask;     // 28
    float m_shapeConvexRadius;                  // 30
    hkUint32 m_shapeIsScaled;                   // 34
    hkUint32 m_shapeScaleMode;                  // 38
    hkVector4 m_shapeScale;                     // 40
    hkVector4 m_shapeScaleOffset;               // 50
};

// hknpShapeTagCodec.h
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(int context, const hknpBody* body, const hknpShape* rootShape, hknpQueryFilterData* filterDataInOut) const = 0;   // 20

    hkUint8 m_type;   // 10
};

struct hknpCollisionQueryContext
{
    __forceinline hknpCollisionQueryContext(hknpTriangleShape* queryTriangle, hknpTriangleShape* targetTriangle)
        : m_dispatcher(0), m_queryTriangle(queryTriangle), m_targetTriangle(targetTriangle), m_externallyAllocatedTriangles(true)
    {
    }

    __forceinline ~hknpCollisionQueryContext()
    {
        if (!m_externallyAllocatedTriangles)
        {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }

    const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 00
    const hknpShapeTagCodec* m_shapeTagCodec;               // 08
    hknpTriangleShape* m_queryTriangle;                     // 10
    hknpTriangleShape* m_targetTriangle;                    // 18
    hkUint32 m_externallyAllocatedTriangles;                // 20
};

// hknpModifier.h
class hknpSimulationThreadContext;
class hknpModifierSharedData;

class hknpModifier
{
public:
    enum FunctionType
    {
        FUNCTION_POST_COMPOSITE_QUERY_AABB = 7,
        FUNCTION_MAX = 10
    };

    virtual void unknown00() = 0;
    virtual void getEnabledFunctions() = 0;
    virtual void manifoldCreatedCallback() = 0;
    virtual void manifoldProcessCallback() = 0;
    virtual void manifoldDestroyedCallback() = 0;
    virtual void postContactJacobianSetup() = 0;
    virtual void postContactJacobianReused() = 0;
    virtual void postContactSolve() = 0;
    virtual void postContactImpulseClipped() = 0;
    virtual void postConstraintExport() = 0;
    virtual int postCompositeQueryAabb(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                                       const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                                       const hknpShapeQueryInfo& targetShapeInfo, hknpShapeKey* keys, int numKeys,
                                       int keysCapacity) = 0;   // 50
};

// hknpConstraintSolver.h
class hknpConstraintSolver : public hkReferencedObject
{
public:
    virtual void allocateTemps() = 0;
    virtual void solveJacobians() = 0;
    virtual void getContactSolverType() = 0;
    virtual void createInjectors() = 0;
    virtual void destroyInjectors() = 0;
    virtual void bindInjectors() = 0;
    virtual void flushInjectors() = 0;
    virtual void initInjector() = 0;
    virtual void setMergeFriction() = 0;
    virtual void injectJacobian() = 0;
    virtual void initConstants() = 0;
    virtual void hintUsingSameBodies() = 0;
    virtual void flushJacobians(hknpCsContactJacInjector* jacInjector) = 0;   // 80
};

// hknpModifierManager.h
class hknpModifierManager
{
public:
    struct ModifierEntry
    {
        hknpCollisionFlags m_enablingFlags;   // 00
        hknpModifier* m_modifier;   // 08
    };

    struct ModifierEntries
    {
        int m_allEnablingFlags;         // 00
        int m_numModifiers;             // 04
        ModifierEntry m_entries[8];     // 08
    };

    ModifierEntries m_modifiersPerFunction[hknpModifier::FUNCTION_MAX];   // 000
    hknpWeldingModifier* m_neighborWeldingModifier;                       // 550
    hknpWeldingModifier* m_motionWeldingModifier;                         // 558
    hknpWeldingModifier* m_triangleWeldingModifier;                       // 560
    hknpConstraintSolver* m_constraintSolvers[8];                         // 568
    hknpCollisionDetector* m_collisionDetectors[8];                       // 5a8
    hknpCollisionFilter* m_collisionFilter;                               // 5e8
    hknpCollisionFlags m_globalBodyFlags;                                           // 5f0
    hkUint8 m_globalBodyFlagCounts[32];                                   // 5f4
};

// hknpSimulationThreadContext.h
class hknpInplaceTriangleShape
{
public:
    // Q14: Align the in-place triangle storage to a vector boundary.
    __declspec(align(16)) hkUint8 m_buffer[240];
};

class hknpSimulationThreadContext
{
public:
    hkPadSpu<hknpWorld*> m_world;                                 // 000
    hkPadSpu<const hknpBodyQuality*> m_qualities;                 // 008
    hkPadSpu<hkUint32> m_numQualities;                            // 010
    hkPadSpu<const hknpMaterial*> m_materials;                    // 018
    hkPadSpu<hkUint32> m_numMaterials;                            // 020
    hkPadSpu<const hknpMotionProperties*> m_motionProperties;     // 028
    hkPadSpu<hknpModifierManager*> m_modifierManager;             // 030
    hkPadSpu<const hknpShapeTagCodec*> m_shapeTagCodec;           // 038
    int m_contactSolverType;                                      // 040
    hknpInplaceTriangleShape m_triangleShapePrototype0;           // 050
    hknpInplaceTriangleShape m_triangleShapePrototype1;           // 140
    hkPadSpu<hknpTriangleShape*> m_triangleShapePrototypes[2];    // 230
    hkPadSpu<void*> m_deactivationData;                           // 240
    hkPadSpu<void*> m_solverStepInfo;                             // 248
    hkPadSpu<void*> m_deactivationStepInfo;                       // 250
    hkPadSpu<void*> m_cellIdxToGlobalSolverId;                    // 258
    hkPadSpu<void*> m_spaceSplitterData;                          // 260
    hkPadSpu<bool> m_useHeapMemoryForJacobians;                   // 268
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_tempAllocator; // 270
    hkPadSpu<hkThreadLocalBlockStreamAllocator*> m_heapAllocator; // 278
};

// hknpModifierSharedData / hknpInternalCollideSharedData
class hknpModifierSharedData
{
public:
    void* m_lastFrameContactData;           // 00
    hknpSpaceSplitter* m_spaceSplitter;     // 08
    hkUint32 m_spaceSplitterSize;           // 10
    const hknpSolverInfo* m_solverInfo;     // 18
    hkSimdReal m_collisionTolerance;        // 20
};

class hknpInternalCollideSharedData : public hknpModifierSharedData
{
public:
    hkPadSpu<hknpBody*> m_bodies;                     // 30
    hkPadSpu<hknpMotion*> m_motions;                  // 38
    hkPadSpu<hkIntSpaceUtil*> m_intSpaceUtil;         // 40
};


struct hknpManifoldBase : public hkcdManifold4
{
};

class hknpManifoldCollisionCache;
struct hknpManifold : public hknpManifoldBase
{
    hkVector4 m_gskPosition;                    // 80
    hkUint8 m_manifoldType;                     // 90
    hkUint8 m_useIncreasedIterations;           // 91
    hkUint8 m_isNewSurface;                     // 92
    hkUint8 m_isNewManifold;                    // 93
    int m_numVerticesOfQuad;                    // 94
    const hknpMaterial* m_materialB;            // 98
    hknpShapeKey m_shapeKeyA;                   // a0
    hknpShapeKey m_shapeKeyB;                   // a4
    hknpManifoldCollisionCache* m_collisionCache;                     // a8
    hknpManifoldCollisionCache* m_collisionCacheInMainMemory;         // b0
    hkVector4 m_comAOffset;                     // c0
    hkVector4 m_comBOffset;                     // d0
    hkVector4 m_invInertiaAndMassFactorA;       // e0
    hkVector4 m_invInertiaAndMassFactorB;       // f0
};

// hknpCollideTimers.h
struct hknpCheckContactCacheTimers
{
    hkMonitorStream::MultiTimerCommand m_checkContactCache;   // 00
    hkUint32 m_maxRotationExceeded;                           // 18
    hkUint32 m_maxPositionExceeded;                           // 1c
};

struct hknpReuseContactCacheTimers
{
    hkMonitorStream::MultiTimerCommand m_reuseContactCache;   // 00
    hkUint32 m_compositeNumCachesReused;                      // 18
};

struct hknpCvxCvxCollideTimers
{
    hkMonitorStream::MultiTimerCommand m_CvxCvx;    // 00
    hkMonitorStream::MultiTimerCommand m_Gsk;       // 18
    hkUint32 m_rerunGskBecauseOfNormal;             // 30
    hkUint32 m_skippedSinceNoPredictedHit;          // 34
};

struct hknpCvxCvxDetectorTimers
{
    hkMonitorStream::MultiTimerCommand m_CvxCvx;        // 00
    hknpCheckContactCacheTimers m_checkCacheTimers;     // 18
    hknpReuseContactCacheTimers m_reuseContactCache;    // 38
    hknpCvxCvxCollideTimers m_cvxCvxTimers;             // 58
    hkMonitorStream::MultiTimerCommand m_buildJac;      // 90
};

struct hknpSdfDetectorTimers
{
    hkMonitorStream::MultiTimerCommand m_Sdf;       // 00
    hkMonitorStream::MultiTimerCommand m_buildJac;  // 18
};

struct hknpQueryAabbTimers
{
    hkMonitorStream::MultiTimerCommand m_queryAabb;   // 00
    hkMonitorStream::MultiTimerCommand m_sort;        // 18
    hkUint32 m_numHits;                               // 30
};

struct hknpCvxCompositeKeysTimers : public hknpCheckContactCacheTimers
{
    hkMonitorStream::MultiTimerCommand m_getData;           // 20
    hkMonitorStream::MultiTimerCommand m_getLeafShapes;     // 38
    hkMonitorStream::MultiTimerCommand m_createNewCache;    // 50
    hknpCvxCvxCollideTimers m_cvxCvxTimers;                 // 68
    hkMonitorStream::MultiTimerCommand m_CvxVsPlane;        // a0
    hkMonitorStream::MultiTimerCommand m_buildJac;          // b8
    hkMonitorStream::MultiTimerCommand m_weldingModifier;   // d0
    hkMonitorStream::MultiTimerCommand m_processModifiers;  // e8
};

struct hknpCvxCompositeTimers
{
    hkMonitorStream::MultiTimerCommand m_CvxVsComposite;        // 00
    hknpQueryAabbTimers m_queryAabbTimers;                      // 18
    hknpReuseContactCacheTimers m_reuseContactCacheTimers;      // 50
    hknpCheckContactCacheTimers m_checkCacheTimers;             // 70
    hknpCvxCompositeKeysTimers m_cvxCompositeKeysTimers;        // 90
};

class hknpCollideTimers
{
public:
    hknpCvxCvxDetectorTimers m_cvxCvxTimers;        // 000
    hknpSdfDetectorTimers m_sdfTimers;              // 0a8
    hknpCvxCompositeTimers m_cvxCompositeTimers;    // 0d8
};

// hknpQueryAabbNmpUtil.h
class hknpQueryAabbNmpUtil
{
public:
    static bool checkNmpStillValid(const hkAabb& aabb, const hkAabb& nmpAabb, hkUint8* __restrict nmpTimeToLive);
};

// hknpCollisionDetector.h
class hknpCollisionDetector
{
public:
    virtual ~hknpCollisionDetector();

    hkUint32 m_useChildCaches;   // 08
};

class hknpCompositeCollisionDetector : public hknpCollisionDetector
{
};

// hknpConvexCompositeCollisionDetector.h
class hknpConvexCompositeCollisionDetector : public hknpCompositeCollisionDetector
{
public:
    enum { MAX_NUM_HITS = 1024, MAX_NUM_MANIFOLDS = 128 };

    virtual void collideWithChildren(const hknpSimulationThreadContext& tl, const hknpInternalCollideSharedData& sharedData,
                                     hknpCdBody* __restrict cdBodyA, const hknpShape* shapeA, hknpCdBody* __restrict cdBodyB,
                                     const hknpShape* shapeB, hknpCompositeCollisionCache* compositeCache,
                                     hknpCollisionCacheStream* childCacheStream, hknpCollisionCacheStream* childCacheStreamPpu,
                                     hknpCollisionCacheWriter* childCachesOut, hknpJacobianConsumer* __restrict jacobianConsumer,
                                     hknpCsContactJacInjector* __restrict jacInjector, hknpCollideTimers* __restrict collideTimers);

    static hkUint16 getMaximumLinearTim(const hknpSolverInfo* solverInfo, const hknpCdBody* cdBodyA, const hknpCdBody* cdBodyB);

    static int queryAabbWithNmp(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                                const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape,
                                const hknpShapeQueryInfo& targetShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                                hkArray<hknpShapeKey>* hits, hkAabb* __restrict nmpInOut, hknpQueryAabbTimers* __restrict timers);

    static void reuseConvexWithComposite(const hknpSimulationThreadContext& tl, const hknpInternalCollideSharedData& sharedData,
                                         const hknpCdBody& cdBodyA, hknpCdBody* __restrict cdBodyB, int numHits,
                                         hknpCollisionCacheConsumer* __restrict childCacheConsumer,
                                         hknpCollisionCacheWriter* __restrict childCachesOut,
                                         hknpJacobianConsumer* __restrict jacobianConsumer,
                                         hknpCsContactJacInjector* __restrict jacInjector,
                                         hknpReuseContactCacheTimers* __restrict timers);

    static void collideConvexWithCompositeKeys(const hknpSimulationThreadContext& tl,
                                               const hknpInternalCollideSharedData& sharedData, const hknpCdBody& cdBodyA,
                                               hknpCdBody* __restrict cdBodyB, const hknpShapeKey* hitKeys,
                                               int hitKeysStriding, int numHits, hknpCollisionShapeKeyArrayCache* keyArrayCache,
                                               hknpCollisionCacheConsumer* __restrict childCacheConsumer,
                                               hknpCollisionCacheWriter* __restrict childCachesOut,
                                               hknpManifold* __restrict manifolds,
                                               hknpJacobianConsumer* __restrict jacobianConsumer,
                                               hknpCsContactJacInjector* __restrict jacInjector,
                                               hkUint16* __restrict linearTimOut, hkUint32* __restrict angularTimOut,
                                               hknpCvxCompositeKeysTimers* __restrict timers);

    // Q14: Scope the angular output to key processing and return the narrowed value.
    // The writable arguments are distinct, as in collideConvexWithCompositeKeys.
    static __forceinline hkUint8 collideKeys(
        const hknpSimulationThreadContext& tl, const hknpInternalCollideSharedData& sharedData,
        const hknpCdBody& cdBodyA, hknpCdBody* __restrict cdBodyB, const hknpShapeKey* hitKeys, int hitKeysStriding,
        int numHits, hknpCollisionShapeKeyArrayCache* keyArrayCache,
        hknpCollisionCacheConsumer* __restrict childCacheConsumer, hknpCollisionCacheWriter* __restrict childCachesOut,
        hknpManifold* __restrict manifolds, hknpJacobianConsumer* __restrict jacobianConsumer,
        hknpCsContactJacInjector* __restrict jacInjector, hknpCompositeCollisionCache* compositeCache,
        hknpCvxCompositeKeysTimers* __restrict timers)
    {
        hkUint32 angularTim = 50;
        compositeCache->m_contactCacheLinearTim = getMaximumLinearTim(sharedData.m_solverInfo, &cdBodyA, cdBodyB);

        collideConvexWithCompositeKeys(tl, sharedData, cdBodyA, cdBodyB, hitKeys, hitKeysStriding, numHits,
                                       keyArrayCache, childCacheConsumer, childCachesOut, manifolds, jacobianConsumer,
                                       jacInjector, &compositeCache->m_contactCacheLinearTim, &angularTim, timers);

        return (hkUint8)angularTim;
    }
};

// src: PC_PDB_2019 0x141784c00
void hknpConvexCompositeCollisionDetector::collideWithChildren(
    const hknpSimulationThreadContext& tl, const hknpInternalCollideSharedData& sharedData,
    hknpCdBody* __restrict cdBodyA, const hknpShape* shapeA, hknpCdBody* __restrict cdBodyB, const hknpShape* shapeB,
    hknpCompositeCollisionCache* compositeCache, hknpCollisionCacheStream* childCacheStream,
    hknpCollisionCacheStream* childCacheStreamPpu, hknpCollisionCacheWriter* childCachesOut,
    hknpJacobianConsumer* __restrict jacobianConsumer, hknpCsContactJacInjector* __restrict jacInjector,
    hknpCollideTimers* __restrict collideTimers)
{
    hknpCvxCompositeTimers& timers = collideTimers->m_cvxCompositeTimers;
    hkMultiTimerScopeHelper _multiTimerHelper936(&timers.m_CvxVsComposite);

    cdBodyA->m_leafShape = shapeA;

    hkAabb localSpaceAabbBodyA;
    hkInplaceArray<hknpShapeKey, MAX_NUM_HITS> hits;

    cdBodyB->m_leafShape = 0;
    cdBodyB->m_transform = 0;

    // Q14: Read both bodies after clearing the leaf and transform. Reuse bodyB for the static test.
    const hknpBody* bodyA = cdBodyA->m_body;
    const hknpBody* bodyB = cdBodyB->m_body;

    int numHits;
    const hknpShapeKey* hitKeys;
    int hitKeysStriding;
    // Q14: The output key array is separate from the cache being consumed.
    hknpCollisionShapeKeyArrayCache* __restrict keyArrayCache = 0;

    // Q14: Use one pass for the early distance exit. Cached hits jump straight to narrowPhase.
    do
    {
        // A static composite that is not being modified can keep using last frame's hits.
        if ((bodyB->m_flags.get() & hknpBody::IS_STATIC) &&
            !((bodyA->m_flags.get() | bodyB->m_flags.get()) & hknpBody::DONT_USE_NMP_FLAGS))
        {
            if (compositeCache->m_nmpTimeToLive == 0)
            {
                compositeCache->m_nmpTimeToLive = 0xff;
            }
            else
            {
                numHits = compositeCache->m_numHits;
                hitKeys = 0;
                hitKeysStriding = 0;
                if (numHits != 0)
                {
                    goto narrowPhase;
                }
            }
        }

        {
            {
                hkAabb worldSpaceAabbBodyA;
                sharedData.m_intSpaceUtil->restoreAabb(bodyA->m_aabb, worldSpaceAabbBodyA);
                hkAabbUtil::transformAabbIntoLocalSpace(bodyB->getTransform(), worldSpaceAabbBodyA,
                                                        localSpaceAabbBodyA);
            }

            if (bodyB->m_flags.get() & hknpBody::IS_DYNAMIC)
            {
                // Sweep the box by the composite's motion relative to body A over this step.
                hkVector4 velocity;
                cdBodyB->m_motion->_getPointVelocity(cdBodyA->m_motion->getCenterOfMassInWorld(), velocity);
                velocity.setNeg<4>(velocity);
                hkVector4 localVelocity;
                localVelocity._setRotatedInverseDir(bodyB->getTransform().getRotation(), velocity);
                // Q14: Scale in place and expand the local box directly.
                localVelocity.mul(sharedData.m_solverInfo->m_deltaTime);
                hkAabbUtil::expandAabbByMotion(localSpaceAabbBodyA, localVelocity, localSpaceAabbBodyA);
            }

            // Q14: The writable lifetime byte is separate from both input boxes.
            hkUint8* __restrict nmpTimeToLive = &compositeCache->m_nmpTimeToLive;
            if (hknpQueryAabbNmpUtil::checkNmpStillValid(localSpaceAabbBodyA, *compositeCache->getNmpAabb(),
                                                         nmpTimeToLive) &&
                (hkUint16)(bodyB->m_maxTimDistance | bodyA->m_maxTimDistance) != 0xffff)
            {
                numHits = compositeCache->m_numHits;
                hitKeys = 0;
                hitKeysStriding = 0;
                if (numHits == 0)
                {
                    // Nothing near: remember how far body A may travel before the test must be redone.
                    hkSimdReal dist = hknpQueryAabbNmpUtil_calcTIMWithNmp(localSpaceAabbBodyA, *compositeCache->getNmpAabb());
                    (sharedData.m_solverInfo->m_distanceToLinearTim * dist)
                        .storeSaturateUint16(&compositeCache->m_linearTim);
                    break;
                }
            }
            else
            {
                hknpCollisionQueryContext aabbQueryContext(0, 0);
                aabbQueryContext.m_shapeTagCodec = tl.m_shapeTagCodec;
                hknpAabbQuery aabbQuery;

                hkUint8 levelOfDetail = cdBodyB->m_rootShape->calcLevelOfDetail(sharedData.m_solverInfo, cdBodyA,
                                                                                compositeCache->m_levelOfDetail);

                aabbQuery.m_aabb = localSpaceAabbBodyA;
                aabbQuery.m_filterData.m_collisionFilterInfo = bodyA->m_collisionFilterInfo;
                aabbQuery.m_filterData.m_materialId = bodyA->m_materialId;
                aabbQuery.m_filterData.m_userData = bodyA->m_userData;
                compositeCache->m_levelOfDetail = levelOfDetail;
                aabbQuery.m_filter = tl.m_modifierManager->m_collisionFilter;
                aabbQuery.m_levelOfDetail = levelOfDetail;
                tl.m_shapeTagCodec->decode(5, bodyA, cdBodyA->m_rootShape, &aabbQuery.m_filterData);

                hknpShapeQueryInfo queryShapeInfo;
                queryShapeInfo.setFromBody(*bodyA, cdBodyA->m_rootShape);

                hknpQueryFilterData targetShapeFilterData;
                targetShapeFilterData.setFromBody(*bodyB);

                hknpShapeQueryInfo targetShapeInfo;
                targetShapeInfo.setFromBody(*bodyB, cdBodyB->m_rootShape);

                tl.m_shapeTagCodec->decode(5, bodyB, cdBodyB->m_rootShape, &targetShapeFilterData);

                numHits = queryAabbWithNmp(&aabbQueryContext, aabbQuery, queryShapeInfo, *cdBodyB->m_rootShape,
                                           targetShapeInfo, targetShapeFilterData, &hits, compositeCache->getNmpAabb(),
                                           &timers.m_queryAabbTimers);
                hitKeysStriding = sizeof(hknpShapeKey);

                // Let the modifiers filter the hits.
                hknpModifierManager* modifierManager = tl.m_modifierManager;
                // Q14: Combine material, body and global flags in that order before the modifier loop.
                const hknpCollisionFlags enablingFlags(tl.m_materials[cdBodyB->m_body->m_materialId].m_flags.get() |
                                                       tl.m_materials[cdBodyA->m_body->m_materialId].m_flags.get() |
                                                       cdBodyB->m_body->m_flags.get() | cdBodyA->m_body->m_flags.get() |
                                                       modifierManager->m_globalBodyFlags.get());
                const hknpModifierManager::ModifierEntries& entries =
                    modifierManager->m_modifiersPerFunction[hknpModifier::FUNCTION_POST_COMPOSITE_QUERY_AABB];
                if (entries.m_allEnablingFlags & enablingFlags.get())
                {
                    int numKeys = hits.getSize();
                    int i = 0;
                    do
                    {
                        if (entries.m_entries[i].m_enablingFlags.anyIsSet(enablingFlags.get()))
                        {
                            numKeys = entries.m_entries[i].m_modifier->postCompositeQueryAabb(
                                tl, sharedData, aabbQuery, queryShapeInfo, targetShapeInfo, hits.begin(),
                                hits.getSize(), hits.getCapacity());
                        }
                    } while (++i < entries.m_numModifiers);
                    hits.setSize(numKeys);
                }

                compositeCache->m_numHits = numHits;
                hitKeys = hits.begin();
                if (numHits > 0)
                {
                    keyArrayCache = hknpCollisionShapeKeyArrayCache::construct(hits.begin(), numHits, childCachesOut);
                }
            }
        }

    narrowPhase:
        if (numHits > 0 || compositeCache->m_childCacheRange.m_numElements != 0)
        {
            compositeCache->m_linearTim = 0;

            hknpCollisionCacheConsumer childCacheConsumer;
            childCacheConsumer.setToRange(tl.m_heapAllocator, childCacheStream, childCacheStreamPpu,
                                          &compositeCache->m_childCacheRange);

            // Carry last frame's key array over when no new one was built.
            const hknpCollisionCache* oldCache = childCacheConsumer.access();
            if (oldCache && oldCache->m_type == hknpCollisionCache::KEY_ARRAY_CACHE)
            {
                const int cacheSize = oldCache->getSizeInBytes();
                if (!keyArrayCache)
                {
                    keyArrayCache = (hknpCollisionShapeKeyArrayCache*)childCachesOut->reserveBytes(cacheSize);
                    hkString::memCpy16NonEmpty(keyArrayCache, oldCache, oldCache->m_sizeDiv16);
                    childCachesOut->advance(cacheSize);
                }
                childCacheConsumer.consumeAndAccessNext(cacheSize);
            }

            // Q14: Update the cache independently of the bodies. Read both flags after storing linear TIM.
            hknpCompositeCollisionCache* __restrict cache = compositeCache;
            bool reused = false;
            if (!hitKeys && (cache->m_qualityFlagsOrTriggerFlags & 0x400))
            {
                hknpCheckContactCacheTimers& check = timers.m_checkCacheTimers;
                hkMultiTimer _multiTimerHelper1129;
                _multiTimerHelper1129.begin(check.m_checkContactCache);
                int angularTim = cache->m_contactCacheAngularTim - bodyB->m_timAngle - bodyA->m_timAngle;
                if (angularTim <= 0)
                {
                    check.m_maxRotationExceeded++;
                    _multiTimerHelper1129.end(check.m_checkContactCache);
                }
                else
                {
                    cache->m_contactCacheAngularTim = (hkUint8)angularTim;
                    int linearTim = cache->m_contactCacheLinearTim - bodyB->m_maxTimDistance - bodyA->m_maxTimDistance;
                    if (linearTim <= 0)
                    {
                        check.m_maxPositionExceeded++;
                        cache->m_contactCacheLinearTim = 0;
                        _multiTimerHelper1129.end(check.m_checkContactCache);
                    }
                    else
                    {
                        cache->m_contactCacheLinearTim = (hkUint16)linearTim;
                        if ((bodyA->m_flags.get() | bodyB->m_flags.get()) & hknpBody::DONT_REUSE_CONTACT_CACHE)
                        {
                            _multiTimerHelper1129.end(check.m_checkContactCache);
                        }
                        else
                        {
                            reuseConvexWithComposite(tl, sharedData, *cdBodyA, cdBodyB, numHits, &childCacheConsumer,
                                                     childCachesOut, jacobianConsumer, jacInjector,
                                                     &timers.m_reuseContactCacheTimers);
                            _multiTimerHelper1129.end(check.m_checkContactCache);
                            reused = true;
                        }
                    }
                }
            }
            if (!reused)
            {
                hknpManifold* manifolds = hkAllocateStack<hknpManifold>(MAX_NUM_MANIFOLDS);

                cache->m_contactCacheAngularTim =
                    collideKeys(tl, sharedData, *cdBodyA, cdBodyB, hitKeys, hitKeysStriding, numHits, keyArrayCache,
                                &childCacheConsumer, childCachesOut, manifolds, jacobianConsumer, jacInjector, cache,
                                &timers.m_cvxCompositeKeysTimers);
                hkDeallocateStack(manifolds, MAX_NUM_MANIFOLDS);
            }
        }

    } while (0);
    // Q14: Release the hit storage before flushing Jacobians.
    hits.clearAndDeallocate();

    tl.m_modifierManager->m_constraintSolvers[0]->flushJacobians(jacInjector);
}
}   // namespace ns_hknpConvexCompositeCollisionDetector_collideWithChildren
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
