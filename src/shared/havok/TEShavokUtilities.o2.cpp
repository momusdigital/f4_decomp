// Functions of shared/havok/TEShavokUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "types/hknpCollisionQuery.h"

// @f4 0x140640080  Havok/physics/physics/collide/shape/hknpShapeQueryInterface.inl:245
namespace ns_hknpShapeQueryInterface_getClosestPoints_hknpShapeQueryInfo {
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeKeyMask;

class hknpShape : public hkReferencedObject
{
public:
    hkReal getConvexRadius() const { return m_convexRadius; }

private:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
};


struct hknpClosestPointsQuery
{
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUlong m_reserved;
    const hknpShape* m_shape;
    hkReal m_maxDistance;

    hkReal getMaxDistance() const { return m_maxDistance; }
};


struct hknpShapeScaling
{
    hkPadSpu<hkReal> m_convexRadius;
    hkBool32 m_isScaled;
    hkBool32 m_isFlipped;
    hkVector4f m_scale;
    hkVector4f m_offset;

    hknpShapeScaling(const hknpShapeScaling& other)
        : m_isScaled(other.m_isScaled), m_isFlipped(other.m_isFlipped), m_scale(other.m_scale), m_offset(other.m_offset)
    {
        m_convexRadius = other.m_convexRadius;
    }
};

struct hknpShapeQueryInfo
{
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    hknpShapeScaling m_shapeScaling;

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : m_body(other.m_body), m_rootShape(other.m_rootShape), m_parentShape(other.m_parentShape),
          m_shapeKeyPath(other.m_shapeKeyPath), m_shapeToWorld(other.m_shapeToWorld), m_shapeKeyMask(nullptr),
          m_shapeScaling(other.m_shapeScaling)
    {}
};

class hknpCollisionQueryCollector
{
public:
    const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }
    void setEarlyOutThreshold(hkSimdFloat32Parameter threshold) { m_earlyOutThreshold = threshold; }

private:
    virtual ~hknpCollisionQueryCollector();
    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
};

class hknpCollisionQueryDispatcherBase
{
public:
    void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query,
                          const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                          const hknpQueryFilterData& targetFilterData, const hknpShapeQueryInfo& targetShapeInfo,
                          const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
                          hknpCollisionQueryCollector* collector) const;
};

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    bool memoryAvailable() const { return m_end < m_capacityMinusPadding; }
    TimerCommand* getEnd() const { return m_end; }
    void setEnd(TimerCommand* end) { m_end = end; }

    void addTimerCommand(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* command = getEnd();
            command->m_command = name;
            command->m_time0 = static_cast<hkUint32>(__rdtsc());
            setEnd(command + 1);
        }
    }

private:
    TimerCommand* m_start;
    TimerCommand* m_end;
    TimerCommand* m_capacity;
    TimerCommand* m_capacityMinusPadding;
};

extern const char str_Et[]; // Monitor timer end command.

inline void endQueryTimer(hkMonitorStream& monitor)
{
    monitor.addTimerCommand(str_Et);
}

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

class hknpShapeQueryInterface
{
public:
    static void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape,
                                 const hknpQueryFilterData& targetFilterData, const hknpShapeQueryInfo& targetShapeInfo,
                                 hknpCollisionQueryCollector* collector);
};

namespace
{
__forceinline hkVector4f inverseRotateQueryColumn(const hkMatrix3f& rotation, hkVector4fParameter column)
{
    hkVector4f x = rotation.getColumn<0>();
    hkVector4f y = rotation.getColumn<1>();
    hkVector4f z = rotation.getColumn<2>();
    const __m128 xyLow = _mm_unpacklo_ps(x.getQuad(), y.getQuad());
    const __m128 rowZ = _mm_shuffle_ps(_mm_unpackhi_ps(x.getQuad(), y.getQuad()), z.getQuad(), _MM_SHUFFLE(3, 2, 1, 0));
    x.getQuad() = _mm_movelh_ps(xyLow, z.getQuad());
    y.getQuad() = _mm_shuffle_ps(_mm_movehl_ps(x.getQuad(), xyLow), z.getQuad(), _MM_SHUFFLE(3, 1, 1, 0));
    z.getQuad() = rowZ;

    const __m128 columnX = _mm_shuffle_ps(column.getQuad(), column.getQuad(), _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 columnY = _mm_shuffle_ps(column.getQuad(), column.getQuad(), _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 columnZ = _mm_shuffle_ps(column.getQuad(), column.getQuad(), _MM_SHUFFLE(2, 2, 2, 2));
    const __m128 productX = _mm_mul_ps(x.getQuad(), columnX);
    const __m128 productY = _mm_mul_ps(y.getQuad(), columnY);
    const __m128 productZ = _mm_mul_ps(columnZ, z.getQuad());
    hkVector4f result;
    result.getQuad() = _mm_add_ps(_mm_add_ps(productX, productY), productZ);
    return result;
}

__forceinline void setQueryToTarget(hkTransformf& result, const hkTransformf& targetToWorld, const hkTransformf& queryToWorld)
{
    int column = 3;
    do
    {
        result.getColumn(column) = inverseRotateQueryColumn(targetToWorld.getRotation(), queryToWorld.getColumn(column));
    } while (--column >= 0);

    hkVector4f translation;
    translation.setSub(queryToWorld.getTranslation(), targetToWorld.getTranslation());
    result.getTranslation()._setRotatedInverseDir(targetToWorld.getRotation(), translation);
}
}

// src: shared symbol map
void hknpShapeQueryInterface::getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                               const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape,
                                               const hknpQueryFilterData& targetShapeFilterData,
                                               const hknpShapeQueryInfo& targetShapeInfo,
                                               hknpCollisionQueryCollector* collector)
{
    hkMonitorStream* monitor = hkMonitorStream_m_instance.getData();
    monitor->addTimerCommand("TtGetClosestPoints");

    hknpShapeQueryInfo queryShapeInfoWithConvexRadius(queryShapeInfo);
    queryShapeInfoWithConvexRadius.m_shapeScaling.m_convexRadius = query.m_shape->getConvexRadius();
    hknpShapeQueryInfo targetShapeInfoWithConvexRadius(targetShapeInfo);
    targetShapeInfoWithConvexRadius.m_shapeScaling.m_convexRadius = targetShape.getConvexRadius();

    const hkTransformf& queryToWorld = *queryShapeInfo.m_shapeToWorld;
    const hkTransformf& targetToWorld = *targetShapeInfo.m_shapeToWorld;
    hkTransformf queryToTarget;
    setQueryToTarget(queryToTarget, targetToWorld, queryToWorld);

    hkSimdFloat32 threshold;
    threshold.setMin(collector->getEarlyOutThreshold(), hkSimdFloat32::fromFloat(query.getMaxDistance()));
    collector->setEarlyOutThreshold(threshold);
    queryContext->m_dispatcher->getClosestPoints(queryContext, query, queryShapeInfoWithConvexRadius, &targetShape, targetShapeFilterData, targetShapeInfoWithConvexRadius,
                                            queryToTarget, false, collector);

    endQueryTimer(*monitor);
}
}   // namespace ns_hknpShapeQueryInterface_getClosestPoints_hknpShapeQueryInfo

// @f4 0x140640320  Havok/physics/physics/collide/shape/hknpShapeQueryInterface.inl:222
namespace ns_hknpShapeQueryInterface_getClosestPoints_hkTransformf {
extern unsigned long hkMonitorStream_m_instance;     // monitor stream thread-local slot

class hknpCollisionQueryCollector;
struct hknpShapeKeyMask;
class hknpCollisionFilter;
struct hknpCollisionQueryContext;

class hkMonitorStream
{
public:
	struct TimerCommand
	{
		const char* pUnknown00; // meaning unknown
		unsigned int uiUnknown08; // meaning unknown
	};

	char* pUnknown00; // meaning unknown
	TimerCommand* pUnknown08; // meaning unknown
	char* pUnknown10; // meaning unknown
	TimerCommand* pUnknown18; // meaning unknown
};

// src: reasoned
struct hknpMaterialId
{
	unsigned short uiUnknown00; // meaning unknown
};

// src: PC_PDB_2019 0x140828ed0
struct hknpQueryFilterData
{
	hknpQueryFilterData()
	{
		m_materialId.uiUnknown00 = 0xffff;
		m_collisionFilterInfo = 0;
		m_userData = 0;
	}

	hknpMaterialId m_materialId;                    // 0x00
	hkPadSpu<unsigned int> m_collisionFilterInfo;   // 0x04
	hkPadSpu<unsigned __int64> m_userData;          // 0x08
};

// src: reasoned
struct hknpShapeKeyPath
{
	hknpShapeKeyPath()
	{
		uiUnknown00 = 0xffffffff;
		iUnknown04 = 0;
	}

	unsigned int uiUnknown00; // meaning unknown
	int iUnknown04; // meaning unknown
};

// src: PC_PDB_2019 0x140828ed0
struct hknpShapeQueryInfo
{
	hknpShapeQueryInfo()
	{
		m_body = 0;
		m_rootShape = 0;
		m_parentShape = 0;
		m_shapeToWorld = 0;
		m_shapeKeyMask = 0;
		m_shapeConvexRadius = 0.0f;
		m_shapeIsScaled = 0;
		m_shapeScaleMode = 0;
		m_shapeScale.set(1.0f, 1.0f, 1.0f, 1.0f);
		m_shapeScaleOffset.setZero();
	}

	hkPadSpu<const hknpBody*> m_body;                   // 0x00
	hkPadSpu<const hknpShape*> m_rootShape;             // 0x08
	hkPadSpu<const hknpShape*> m_parentShape;           // 0x10
	hknpShapeKeyPath m_shapeKeyPath;                    // 0x18
	hkPadSpu<const hkTransformf*> m_shapeToWorld;       // 0x20
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;   // 0x28
	hkPadSpu<float> m_shapeConvexRadius;                // 0x30
	hkPadSpu<unsigned int> m_shapeIsScaled;             // 0x34
	hkPadSpu<unsigned int> m_shapeScaleMode;            // 0x38
	hkVector4f m_shapeScale;                            // 0x40
	hkVector4f m_shapeScaleOffset;                      // 0x50
};


// src: PC_PDB_2019 0x140640320
struct hknpClosestPointsQuery : hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;     // 0x20
	hkPadSpu<float> m_maxDistance;          // 0x28
};


// src: PC_PDB_2019 0x140640320
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;                        // 0x08
	hkSimdFloat32 m_earlyOutThreshold;  // 0x10
};

// src: PC_PDB_2019 0x1415789e0
class hknpCollisionQueryDispatcherBase
{
public:
	void getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
		const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
		const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
		const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector) const;
};

// src: PC_PDB_2019 0x140640320
struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 0x00
};

// src: PC_PDB_2019 0x140640320
class hknpShapeQueryInterface
{
public:
	static void getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
		const hkTransformf& queryShapeToWorld, const hknpShape& targetShape,
		const hkTransformf& targetShapeToWorld, hknpCollisionQueryCollector* collector);
};

// src: PC_PDB_2019 0x140640320
void hknpShapeQueryInterface::getClosestPoints(hknpCollisionQueryContext* queryContext,
	const hknpClosestPointsQuery& query, const hkTransformf& queryShapeToWorld, const hknpShape& targetShape,
	const hkTransformf& targetShapeToWorld, hknpCollisionQueryCollector* collector)
{
	hkMonitorStream* monitorStream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	if (monitorStream->pUnknown08 < monitorStream->pUnknown18)
	{
		hkMonitorStream::TimerCommand* command = monitorStream->pUnknown08;
		command->pUnknown00 = "TtGetClosestPoints";
		command->uiUnknown08 = static_cast<unsigned int>(__rdtsc());
		monitorStream->pUnknown08 = command + 1;
	}

	hknpShapeQueryInfo queryShapeInfo;
	queryShapeInfo.m_shapeToWorld = &queryShapeToWorld;
	queryShapeInfo.m_shapeConvexRadius = query.m_shape.val()->m_convexRadius;

	hknpQueryFilterData targetShapeFilterData;

	hknpShapeQueryInfo targetShapeInfo;
	targetShapeInfo.m_shapeToWorld = &targetShapeToWorld;

	{
		hkMonitorStream* dispatcherMonitorStream = static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
		if (dispatcherMonitorStream->pUnknown08 < dispatcherMonitorStream->pUnknown18)
		{
			hkMonitorStream::TimerCommand* command = dispatcherMonitorStream->pUnknown08;
			command->pUnknown00 = "TtGetClosestPoints";
			command->uiUnknown08 = static_cast<unsigned int>(__rdtsc());
			dispatcherMonitorStream->pUnknown08 = command + 1;
		}

		hknpShapeQueryInfo queryInfo;
		queryInfo = queryShapeInfo;
		queryInfo.m_shapeConvexRadius = query.m_shape.val()->m_convexRadius;
		hknpShapeQueryInfo targetInfo;
		targetInfo = targetShapeInfo;
		targetInfo.m_shapeConvexRadius = targetShape.m_convexRadius;

		const hkTransformf& targetTransform = *targetInfo.m_shapeToWorld.val();
		const hkTransformf& queryTransform = *queryInfo.m_shapeToWorld.val();
		// Transform from the query shape space into the target shape space.
		hkTransformf queryToTarget;
		int i = 3;
		do
		{
			queryToTarget.getColumn(i)._setRotatedInverseDir(targetTransform.getRotation(), queryTransform.getColumn(i));
		} while (--i >= 0);
		hkVector4f translationDifference;
		translationDifference.setSub(queryTransform.getTranslation(), targetTransform.getTranslation());
		queryToTarget.getColumn(3)._setRotatedInverseDir(targetTransform.getRotation(), translationDifference);

		collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold,
			hkSimdFloat32::fromFloat(query.m_maxDistance.val()));

		queryContext->m_dispatcher->getClosestPoints(queryContext, query, queryInfo, &targetShape,
			targetShapeFilterData, targetInfo, queryToTarget, false, collector);

		if (dispatcherMonitorStream->pUnknown08 < dispatcherMonitorStream->pUnknown18)
		{
			hkMonitorStream::TimerCommand* command = dispatcherMonitorStream->pUnknown08;
			command->pUnknown00 = "Et";
			command->uiUnknown08 = static_cast<unsigned int>(__rdtsc());
			dispatcherMonitorStream->pUnknown08 = command + 1;
		}
	}

	if (monitorStream->pUnknown08 < monitorStream->pUnknown18)
	{
		hkMonitorStream::TimerCommand* command = monitorStream->pUnknown08;
		command->pUnknown00 = "Et";
		command->uiUnknown08 = static_cast<unsigned int>(__rdtsc());
		monitorStream->pUnknown08 = command + 1;
	}
}
}   // namespace ns_hknpShapeQueryInterface_getClosestPoints_hkTransformf
