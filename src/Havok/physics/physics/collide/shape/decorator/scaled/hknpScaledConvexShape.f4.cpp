// Functions of Havok/physics/physics/collide/shape/decorator/scaled/hknpScaledConvexShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "hknpCollisionTypes.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeQueryInfo.h"
#include "hknpSolverInfo.h"
#include "shared/hkSignal.h"
#include "havok_base.h"
#include "types/hkGeometry.h"
#include "types/hkRefCountedProperties.h"
#include "types/hkSignal0.h"

// @f4 0x1416df360  Havok/physics/physics/collide/shape/decorator/scaled/hknpScaledConvexShape.cpp:118
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpScaledConvexShapeBase_ctor_hknpConvexShape {
// src: Havok/Physics/Physics/Collide/Shape/Decorator/Scaled/hknpScaledConvexShape.cpp (PC_PDB_2019 hknpScaledConvexShapeBase::hknpScaledConvexShapeBase, params childShape/scale/mode)
// Layout and virtual order: PC_PDB_2019 class records for hknpShape, hknpConvexShape, hknpDecoratorShape and hknpScaledConvexShapeBase; hkRelArray begin/getSize // src: hk2014_1_0_r1 hkRelArray.inl:41-56
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream
{
public:
	class Writer;
};
class hkcdVertex;
namespace hkcdGsk {
	struct Cache;
}
struct hknpAabbQuery;
class hknpCollisionQueryCollector;
struct hknpPointQuery;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeCollector;
struct hknpShapeKeyMask;
class hknpShapeSignals;
template<class T0> struct hkSignal1;
template<> struct hkSignal1<unsigned char> : public hkSignal
{
	void fire(unsigned char value);
};
class hknpShapeSignals
{
public:
	struct ShapeMutatedSignal : public hkSignal1<unsigned char>
	{
	};
	struct ShapeDestroyedSignal : public hkSignal0
	{
	};
	enum MutationFlagsEnum {};
	ShapeMutatedSignal m_shapeMutated;
	ShapeDestroyedSignal m_shapeDestroyed;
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
	enum ScaleMode {};
	virtual ~hknpShape();
	virtual hknpShapeType::Enum getType() const;
	virtual int calcSize() const;
	virtual void calcAabb(hkTransformf const & transform, hkAabb & aabbOut) const;
	virtual hknpShapeSignals * getMutationSignals();
	virtual int getNumberOfSupportVertices() const;
	virtual hkcdVertex const * getSupportVertices(hkcdVertex * vertexBuffer, int bufferSize) const;
	virtual void getSupportingVertex(hkVector4f const & direction, hkcdVertex * vertexBufferOut) const;
	virtual void convertVertexIdsToVertices(unsigned char const * ids, int numIds, hkcdVertex * verticesOut) const;
	virtual int getNumberOfFaces() const;
	virtual void getFaceInfo(int faceId, hkVector4f & planeOut, int & minAngleOut) const;
	virtual int getFaceVertices(int faceId, hkVector4f & planeOut, hkcdVertex * const vertexBufferOut) const;
	virtual int getSupportingFace(hkVector4f const & direction, hkVector4f const & surfacePoint, hkcdGsk::Cache const * gskCache, bool useB, unsigned int prevFaceId, hkVector4f & planeOut, int & minAngleOut) const;
	virtual float calcMinAngleBetweenFaces() const;
	virtual void getSignedDistances(hknpShape::SdfQuery const & query, hknpShape::SdfContactPoint * contactsOut) const;
	virtual int getSignedDistanceContacts(hknpCdBody const & queryBody, float maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer & contactPointsOut) const;
	virtual hknpShapeKeyMask * createShapeKeyMask() const;
	virtual int getShapeKeys(unsigned int * shapeKeysOut, int capacity, unsigned int previousKey, hknpShape::GetShapeKeysConfig const & config) const;
	virtual int getLeafShapes(unsigned int const * keys, int numKeys, hknpShapeCollector * collector) const;
	virtual void castRayImpl(hknpCollisionQueryContext * queryContext, hknpRayCastQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
	virtual void queryPointImpl(hknpCollisionQueryContext * queryContext, hknpPointQuery const & query, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hknpCollisionQueryCollector * collector, hkAabb * nmpInOut) const;
	virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, hknpAabbQuery const & query, hknpShapeQueryInfo const & queryShapeInfo, hknpQueryFilterData const & targetShapeFilterData, hknpShapeQueryInfo const & targetShapeInfo, hkArray<unsigned int,hkContainerHeapAllocator> * hits, hkAabb * nmpInOut) const;
	virtual int selectLevelOfDetail(hknpSolverInfo const & si, hknpCdBody const & partner, int previousLevelOfDetail) const;
	virtual void buildMassProperties(hknpShape::MassConfig const & massConfig, hkDiagonalizedMassProperties & massPropertiesOut) const;
	virtual hkResult buildSurfaceGeometry(hknpShape::BuildSurfaceGeometryConfig const & config, hkGeometry * geometryOut) const;
	virtual void checkConsistency() const;
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
template<> class hkRelArray<hkcdVertex>
{
public:
	const hkcdVertex * begin() const { return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const char*>(this) + m_offset); }
	unsigned short getSize() const { return m_size; }
	unsigned short m_size;
	unsigned short m_offset;
};
class hkcdVertex : public hkVector4f
{
public:
};
class hknpConvexShape : public hknpShape
{
public:
	hkRelArray<hkcdVertex> m_vertices;
	unsigned char pad_0034[0xc];
};
class hknpDecoratorShape : public hknpShape
{
public:
	hknpDecoratorShape(const hknpShape* shape);
	const hknpShape* m_coreShape;
	int m_coreShapeSize;
};
class hknpShapeUtil
{
public:
	static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex * __restrict vertices, int numVertices, hknpShape::ScaleMode mode, hkVector4f * __restrict scaleInOut, float * __restrict radiusInOut, hkVector4f * __restrict offsetOut);
};
class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
	hknpScaledConvexShapeBase(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode);
	__forceinline void setScale(const hkVector4f& scale, hknpShape::ScaleMode mode)
	{
		m_scale = scale;
		m_convexRadius = m_coreShape->m_convexRadius;
		hknpShapeUtil::calcScalingParameters(m_coreShape->getType(), static_cast<const hknpConvexShape*>(m_coreShape)->m_vertices.begin(), static_cast<const hknpConvexShape*>(m_coreShape)->m_vertices.getSize(), mode, &m_scale, &m_convexRadius, &m_translation);
		m_scale.setInt24W(m_scale.allComponentsEqual<3>());
		if (getMutationSignals())
		{
			getMutationSignals()->m_shapeMutated.fire(3);
		}
	}
	hkVector4f m_scale;
	hkVector4f m_translation;
protected:
	__forceinline void init(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode)
	{
		m_coreShape = childShape;
		m_coreShapeSize = 0;
		m_flags.orWith(childShape->m_flags.get(0x110));
		setScale(scale, mode);
	}
};
hknpScaledConvexShapeBase::hknpScaledConvexShapeBase(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode)
	: hknpDecoratorShape(childShape)
{
	init(childShape, scale, mode);
}
}   // namespace ns_hknpScaledConvexShapeBase_ctor_hknpConvexShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416e2b20  Havok/physics/physics/collide/shape/decorator/scaled/hknpScaledConvexShape.cpp:648
namespace ns_hknpScaledConvexShape_dtor {

class hkSignal
{
public:
    void destroy();
    ~hkSignal() throw() { destroy(); }

    void* m_slots;
};

class hkSignal0 : public hkSignal
{
public:
    void fire();
};

struct hknpShapeSignals
{
    hkSignal m_shapeMutated;        // 0x00
    hkSignal0 m_shapeDestroyed;     // 0x08
};

class hknpShape_dtor_ : public hkReferencedObject
{
public:
    ~hknpShape_dtor_() throw();

    char pad10[0x20];
};

class hknpScaledConvexShapeBase : public hknpShape_dtor_
{
public:
    hkReferencedObject* m_coreShape;    // 0x30
    char pad38[0x28];
};

class hknpScaledConvexShape : public hknpScaledConvexShapeBase
{
public:
    virtual ~hknpScaledConvexShape();

    hknpShapeSignals m_mutationSignals;     // 0x60
};

// src: PC_PDB_2019 0x1416e2b20
hknpScaledConvexShape::~hknpScaledConvexShape()
{
    m_mutationSignals.m_shapeDestroyed.fire();
    m_coreShape->removeReference();
}
}   // namespace ns_hknpScaledConvexShape_dtor
