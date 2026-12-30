// Functions of Havok/physics/internal/collide/process/cvxhelper/hknpCvxCollisionProcessHelper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x141901b30  Havok/physics/internal/collide/process/cvxhelper/hknpCvxCollisionProcessHelper.cpp:41
namespace ns_hknpConvexConvexShapeBaseInterface_unpackCacheImpl {
class hkcdVertex;
// src: PDB 1.10.155
// Unpack a packed collision cache for two shape interfaces.

struct hknpCacheHeader
{
    unsigned int  unk00;
    unsigned char flags;
};

struct hknpShape
{
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void getType() = 0;
    virtual void calcSize() = 0;
    virtual void calcAabb() = 0;
    virtual void getMutationSignals() = 0;
    virtual void getNumberOfSupportVertices() = 0;
    virtual void getSupportVertices() = 0;
    virtual void getSupportingVertex() = 0;
    virtual void unpack(const void* cache, int flags, void* extra) = 0;
};

void hknpConvexConvexShapeBaseInterface_unpackCacheImpl(void*,
                   const hknpCacheHeader* cache,
                   hknpShape* shapeA,
                   hknpShape* shapeB,
                   int* dimA,
                   hkcdVertex* verticesOfAinA,
                   int* dimB,
                   hkcdVertex* verticesOfBinB)
{
    *dimA = cache->flags >> 6;
    *dimB = cache->flags & 3;
    shapeA->unpack(cache, *dimA, verticesOfAinA);
    shapeB->unpack((const unsigned char*)cache + (cache->flags >> 6), *dimB, verticesOfBinB);
}
}   // namespace ns_hknpConvexConvexShapeBaseInterface_unpackCacheImpl

// @f4 0x1419060a0
namespace ns_hknpConvexConvexShapeBaseInterface_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkcdGskBase_ShapeInterface_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpConvexConvexShapeBaseInterface_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkcdGskBase_ShapeInterface_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hknpConvexConvexShapeBaseInterface_scalar_deleting_dtor

// @f4 0x1419060e0  Havok/physics/internal/collide/process/cvxhelper/hknpCvxCollisionProcessHelper.h:127
namespace ns_hknpConvexConvexShapeBaseInterface_unpackCache {
// src: PC_PDB_2019 0x1419060e0

namespace hkcdGsk
{
	struct Cache
	{
		unsigned char m_vertexIds[4];
		unsigned char m_dimAb;
	};
}



template <typename T>
class hkPadSpu
{
public:
	T m_storage;
};

namespace hkcdGskBase
{
	class ShapeInterface
	{
	public:
		virtual void getSupportMapping() = 0;
		virtual void getVertices() = 0;
		virtual void getAabb() = 0;
		virtual void getCenter() = 0;
		virtual void getExtents() = 0;
		virtual void getNumVertices() = 0;
		virtual void getVertex() = 0;
		virtual void isConvex() = 0;
		virtual void getRadius() = 0;
		virtual void getScaling() = 0;
		virtual void getTransform() = 0;
		virtual void unpackCache(hkcdGsk::Cache const* cache, int dim, hkcdVertex* vertices) const = 0;
	};
}

class hknpConvexConvexShapeBaseInterface : public hkcdGskBase::ShapeInterface
{
public:
	void _unpackCache(hkcdGsk::Cache const* cache, void const* shapeA, void const* shapeB,
	                  hkPadSpu<int>& dimA, hkcdVertex* verticesOfAinA,
	                  hkPadSpu<int>& dimB, hkcdVertex* verticesOfBinB) const;
};

void hknpConvexConvexShapeBaseInterface::_unpackCache(
	hkcdGsk::Cache const* cache, void const* shapeA, void const* shapeB,
	hkPadSpu<int>& dimA, hkcdVertex* verticesOfAinA,
	hkPadSpu<int>& dimB, hkcdVertex* verticesOfBinB) const
{
	dimA.m_storage = static_cast<int>(cache->m_dimAb) >> 6;
	dimB.m_storage = static_cast<int>(cache->m_dimAb) & 3;

	static_cast<hkcdGskBase::ShapeInterface const*>(shapeA)->unpackCache(
		cache, dimA.m_storage, verticesOfAinA);
	static_cast<hkcdGskBase::ShapeInterface const*>(shapeB)->unpackCache(
		reinterpret_cast<hkcdGsk::Cache const*>(reinterpret_cast<unsigned char const*>(cache)
			+ (static_cast<int>(cache->m_dimAb) >> 6)), dimB.m_storage, verticesOfBinB);
}
}   // namespace ns_hknpConvexConvexShapeBaseInterface_unpackCache

// @f4 0x141906160  Havok/physics/internal/collide/process/cvxhelper/hknpCvxCollisionProcessHelper.h:110
namespace ns_hknpConvexConvexShapeBaseInterface_unpackCacheInlinedImpl {
// src: PC_PDB_2019 0x141906160 (Havok/Physics/Internal/Collide/Process/CvxHelper/hknpCvxCollisionProcessHelper.cpp)
// Unpacks a GSK cache: the dimensions of both sides, then each shape turns its vertex ids into vertices.

typedef unsigned char hkUint8;




// src: PC_PDB_2019 (hkcdGsk::Cache)
namespace hkcdGsk {
struct Cache
{
    int getDimA() const { return m_dimAb >> 6; }
    int getDimB() const { return m_dimAb & 3; }

    hkUint8 m_vertexIds[4];   // +0
    hkUint8 m_dimAb;          // +4
};
}


// src: PC_PDB_2019 (hkcdGskBase::ShapeInterface)
namespace hkcdGskBase {
struct ShapeInterface
{
};
}

// src: PC_PDB_2019 (hknpConvexConvexShapeBaseInterface)
struct hknpConvexConvexShapeBaseInterface : public hkcdGskBase::ShapeInterface
{
    void _unpackCacheInlinedImpl(const hkcdGsk::Cache* cache, const void* shapeA, const void* shapeB, hkPadSpu<int>& dimA,
                                 hkcdVertex* verticesOfAinA, hkPadSpu<int>& dimB, hkcdVertex* verticesOfBinB) const;
};

void hknpConvexConvexShapeBaseInterface::_unpackCacheInlinedImpl(const hkcdGsk::Cache* cache, const void* shapeA,
                                                                 const void* shapeB, hkPadSpu<int>& dimA,
                                                                 hkcdVertex* verticesOfAinA, hkPadSpu<int>& dimB,
                                                                 hkcdVertex* verticesOfBinB) const
{
    const hknpShape* sA = static_cast<const hknpShape*>(shapeA);
    const hknpShape* sB = static_cast<const hknpShape*>(shapeB);
    dimA = cache->getDimA();
    dimB = cache->getDimB();
    sA->convertVertexIdsToVertices(cache->m_vertexIds, dimA, verticesOfAinA);
    sB->convertVertexIdsToVertices(cache->m_vertexIds + cache->getDimA(), dimB, verticesOfBinB);
}
}   // namespace ns_hknpConvexConvexShapeBaseInterface_unpackCacheInlinedImpl

// @f4 0x1419083b0  Havok/physics/internal/collide/process/cvxhelper/hknpCvxCollisionProcessHelper.h:91
namespace ns_hknpConvexConvexShapeBaseInterface_getSupportingVertices {

class hknpShape
{
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex& vertexOut) const;
};

class hknpConvexConvexShapeBaseInterface
{
public:
    virtual void UnknownVirtual00();
    virtual void getSupportingVertices(const void* __restrict shapeA, const hkVector4f& directionA, const void* __restrict shapeB, const hkTransformf& aTb, hkcdVertex* __restrict vertexAinAOut, hkcdVertex* __restrict vertexBinBOut, hkVector4f* vertexBinAout) const;
};

// src: PC_PDB_2019 0x1419083b0
void hknpConvexConvexShapeBaseInterface::getSupportingVertices(const void* __restrict shapeA, const hkVector4f& directionA, const void* __restrict shapeB, const hkTransformf& aTb, hkcdVertex* __restrict vertexAinAOut, hkcdVertex* __restrict vertexBinBOut, hkVector4f* vertexBinAout) const
{
    static_cast<const hknpShape*>(shapeA)->getSupportingVertex(directionA, *vertexAinAOut);

    hkVector4f negDir;
    negDir.setNeg<4>(directionA);
    hkVector4f directionB;
    directionB._setRotatedInverseDir(aTb.getRotation(), negDir);
    static_cast<const hknpShape*>(shapeB)->getSupportingVertex(directionB, *vertexBinBOut);

    const hkcdVertex& vertexBinB = *vertexBinBOut;
    hkVector4f vertexB;
    vertexB._setTransformedPos(aTb, vertexBinB);
    vertexBinAout->setXYZ_W(vertexB, vertexBinB);
}
}   // namespace ns_hknpConvexConvexShapeBaseInterface_getSupportingVertices
