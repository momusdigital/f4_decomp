#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCompressedMeshShape
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkcdRay.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];
extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
public:
	__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
	__forceinline int getSize() const { return m_size; }
	__forceinline void _setSize(int size) { m_size = hkUint16(size); }
	__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

	hkUint16 m_size;
	hkUint16 m_offset;
};

template <typename ElementType>
class hkLocalArray : public hkArray<ElementType, hkContainerHeapAllocator>
{
public:
	ElementType* m_localMemory;
	int m_initialCapacity;
};

namespace hkcdStaticTree
{
struct Codec3Axis
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

	hkUint8 m_xyz[3];

	static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);
	static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB, hkAabb& aabbOutA, hkAabb& aabbOutB)
	{
		hkVector4f extent;
		extent.setSub(parent.m_max, parent.m_min);
		extent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

		hkIntVector bits0, bits1;
		bits0.load<1>(reinterpret_cast<const hkUint32*>(&childA));
		bits0.setSplit8To32(bits0);
		bits1.load<1>(reinterpret_cast<const hkUint32*>(&childB));
		bits1.setSplit8To32(bits1);

		hkIntVector iminA; iminA.setShiftRight32<4>(bits0);
		hkIntVector iminB; iminB.setShiftRight32<4>(bits1);
		hkIntVector imaxA; imaxA.setAnd(bits0, hkcdStaticTree_Codec3Axis_v_mask);
		hkIntVector imaxB; imaxB.setAnd(bits1, hkcdStaticTree_Codec3Axis_v_mask);

		hkVector4f minA; iminA.convertS32ToF32(minA); minA.mul(minA);
		hkVector4f maxA; imaxA.convertS32ToF32(maxA); maxA.mul(maxA);
		hkVector4f minB; iminB.convertS32ToF32(minB); minB.mul(minB);
		hkVector4f maxB; imaxB.convertS32ToF32(maxB); maxB.mul(maxB);

		aabbOutA.m_min.setAddMul(parent.m_min, extent, minA);
		aabbOutA.m_max.setSubMul(parent.m_max, extent, maxA);
		aabbOutB.m_min.setAddMul(parent.m_min, extent, minB);
		aabbOutB.m_max.setSubMul(parent.m_max, extent, maxB);
	}
};

struct Codec3Axis4 : Codec3Axis
{
	hkUint8 m_data;

	__forceinline hkUint32 isInternal() const { return m_data & 1; }
	__forceinline int getDelta() const { return m_data & 0xfe; }
	__forceinline int getData() const { return m_data >> 1; }
};

struct Codec3Axis5 : Codec3Axis
{
	hkUint8 m_hiData;
	hkUint8 m_loData;
};

template <typename CodecType>
struct DynamicStorage
{
	typedef CodecType Codec;

	hkArray<CodecType, hkContainerHeapAllocator> m_nodes;

	__forceinline int getNumNodes() const { return m_nodes.getSize(); }
	__forceinline const CodecType* getNode(int index, bool useCache = true) const { (void)useCache; return &m_nodes[index]; }
};

class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{
};

class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{
};

template <typename StorageType>
class Tree : public StorageType
{
public:
	typedef typename StorageType::Codec Codec;

	struct Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkAabb m_aabb;
		hkPadSpu<int> m_index;

		__forceinline Slot() {}
		__forceinline const Slot& operator=(const Slot& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			return *this;
		}
	};

	struct NodeContext : Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		const Codec* m_node;

		__forceinline NodeContext() {}
		__forceinline const NodeContext& operator=(const NodeContext& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			m_node = s.m_node;
			return *this;
		}
		__forceinline const Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	__forceinline bool isEmpty() const { return this->m_nodes.isEmpty(); }
	__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

	__forceinline void initializeRootContext(NodeContext& context, bool useCache = true) const
	{
		context.m_aabb = m_domain;
		context.m_node = this->m_nodes.begin();
		context.m_index = 0;
		(void)useCache;
	}

	__forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache = true) const
	{
		children[0].m_index = context.m_index + 1;
		children[1].m_index = context.m_index + context.m_node->getDelta();
		children[0].m_node = this->getNode(children[0].m_index, useCache);
		children[1].m_node = this->getNode(children[1].m_index, useCache);
		Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
	}

	__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool useCache = true) const
	{
		context.m_index = slot.m_index;
		context.m_node = this->getNode(slot.m_index, useCache);
		context.m_aabb = slot.m_aabb;
	}

	__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
	{
		slot = context;
	}

	template <typename QueryType>
	__forceinline void processLeaf(const NodeContext& context, QueryType& query) const
	{
		query.processLeaf(context);
	}
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase
{
	struct Section;

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		__forceinline hkUint8 getIndex(int i) const { return m_indices[i]; }

		hkUint8 m_indices[4];
	};

	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
enum { BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y, MASK_X = (1 << BITS_X) - 1, MASK_Y = (1 << BITS_Y) - 1, MASK_Z = (1 << BITS_Z) - 1 };
static __forceinline void decode(const T& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& output)
{
static __declspec(align(16)) const hkUint32 maskX[4] = { MASK_X, 0, 0, 0 };
static __declspec(align(16)) const hkUint32 maskY[4] = { 0, MASK_Y, 0, 0 };
static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, MASK_Z, 0 };
hkVector4f v;
hkIntVector value, x, y, z, xyz;
if (sizeof(T) == 8)
{
value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
hkIntVector zs; zs.setShiftRight32<10>(value); z.setBroadcast<1>(zs); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
hkIntVector ys; ys.setShiftRight128<2>(value); y.setShiftRight32<5>(ys); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
hkIntVector xz; xz.setOr(z, x); xyz.setOr(xz, y);
}
else if (sizeof(T) == 4)
{
value.load<1>(reinterpret_cast<const hkUint32*>(&packed));
hkIntVector zs; zs.setShiftRight32<22>(value); z.setBroadcast<0>(zs); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
hkIntVector ys; ys.setShiftRight32<11>(value); y.setBroadcast<0>(ys); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
hkIntVector xz; xz.setOr(z, x); xyz.setOr(xz, y);
}
else if (sizeof(T) == 2)
{
const hkUint32 word = hkUint32(packed);
const int ix = int(word & MASK_X);
const int iy = int((word >> 5) & MASK_Y);
const int iz = int(T(packed >> 10));
xyz.set(ix, iy, iz, 0);
}
else
{
// Q14: this branch is never taken for the vertex types used here and leaves no instructions.
// It was chosen for the bytes; the message text, id, file path and line number are inferred.
char assertBuf[512];
hkErrStream ostr(assertBuf, sizeof(assertBuf));
ostr << "Unsupported vertex format";
if (hkError::messageError(0x902f09ec, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 120))
{
__debugbreak();
}
}
xyz.convertS32ToF32(v);
v.mul(scale); v.add(offset); output = v;
}
		static __forceinline void setupParameters(const hkAabb& aabb, hkcdStaticMeshTreeBase::VertexDecoder& config)
		{
			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = { 1.0f / hkFloat32(MASK_X), 1.0f / hkFloat32(MASK_Y), 1.0f / hkFloat32(MASK_Z), 1.0f };
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_offset = aabb.m_min;
			config.m_scale.mul(reinterpret_cast<const hkVector4f&>(invBitScalesBuffer));
		}

		static __forceinline void decode(const T& vertex, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& output)
		{
			decode(vertex, decoder.m_offset, decoder.m_scale, output);
		}
	};
};

typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getNumDataRuns() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
	enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpShapeType
{
	enum Enum { CONVEX };
};

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	enum Preset { INVALID_BODY_ID = 0x7fffffff };
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
	__forceinline hknpBodyId(Preset p) : hknpBodyIdBase(p) {}
	__forceinline explicit hknpBodyId(int v) : hknpBodyIdBase(v) {}
};
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	enum Preset { INVALID_MATERIAL_ID = 0xffff };
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
	__forceinline hknpMaterialId(Preset p) : hknpMaterialIdBase(p) {}
	__forceinline explicit hknpMaterialId(int v) : hknpMaterialIdBase(v) {}
};
typedef hkUint32 hknpShapeKey;

class hknpBody;
class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
public:
	virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
	virtual bool commitChanges() = 0;
	virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
	__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

	__forceinline hknpShapeKey getKey() const { return m_key; }

	__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
	{
		return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
	}

	__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
	{
		m_key = makeKey(subKey, subKeySize);
		m_size += subKeySize;
	}

	hknpShapeKey m_key;
	int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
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

class hknpCollisionFilter : public hkReferencedObject
{
public:
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		hkPadSpu<const hknpBody*> m_body;
		hkPadSpu<const hknpShape*> m_rootShape;
		hkPadSpu<const hknpShape*> m_parentShape;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<const hknpShape*> m_shape;
	};

	virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
		const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
	virtual void init();
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
		hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

class hknpBody
{
public:
	__forceinline hknpBodyId getId() const { return m_id; }
	hkUint8 m_reserved00[0x60];
	hknpBodyId m_id;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
	virtual bool hasHit() const = 0;
	virtual int getNumHits() const = 0;
	virtual const hknpCollisionResult* getHits() const = 0;

	__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
	struct LinearCastInput
	{
		__forceinline LinearCastInput(float convexRadiusA, float convexRadiusB = 0.0f, float eps = 1e-3f)
		{
			const float radiusAB = convexRadiusA + convexRadiusB;
			const float tol = radiusAB + eps;
			m_data.set(radiusAB, tol * tol, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	struct RayCastInput : public LinearCastInput
	{
		__forceinline RayCastInput(float convexRadiusA, float eps = 1e-3f)
		:	LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	struct RayCastOutput
	{
		__forceinline RayCastOutput() : m_fractionInOut(hkSimdFloat32::getConstant<HK_QUADREAL_1>()) {}

		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 1 << 0,
		IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
		IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
		IS_SPHERE_SHAPE = 1 << 8
	};

	enum ScaleMode
	{
		SCALE_SURFACE,
		SCALE_VERTICES
	};

	__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType)
	{
		m_properties = 0;
		m_flags.clear();
		m_numShapeKeyBits = 0;
		m_dispatchType = hkUint8(dispatchType);
		m_convexRadius = 0.0f;
		m_userData = 0;
	}

	virtual hknpShapeType::Enum getType() const;

	hkFlags<FlagsEnum, hkUint16> m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	const hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
	__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
	:	hknpShape(hknpCollisionDispatchType::CONVEX)
	{
		m_flags.orWith(IS_CONVEX_SHAPE);
		m_convexRadius = radius;
		m_vertices._setOffset(sizeOfBaseClass - 0x30);
		m_vertices._setSize(numVertices);
	}

	__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
	__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

	hkUint64 m_reserved28;
	hkRelArray<hkcdVertex> m_vertices;
	hkUint32 m_reserved34[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	struct Face
	{
		hkUint16 m_firstIndex;
		hkUint8 m_numIndices;
		hkUint8 m_minHalfAngle;
	};

	__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
	:	hknpConvexShape(numVertices, radius, sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
		const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
		const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
		const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
		const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
		m_planes._setSize(numPlanes);
		m_planes._setOffset(verticesEnd - 0x40);
		m_faces._setSize(numFaces);
		m_faces._setOffset(planesEnd - 0x44);
		m_indices._setSize(numIndices);
		m_indices._setOffset(facesEnd - 0x48);
	}

	__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

	hkRelArray<hkVector4f> m_planes;
	hkRelArray<Face> m_faces;
	hkRelArray<hkUint8> m_indices;
	hkUint32 m_reserved4c;
};

namespace hkcdTriangleUtil
{
	__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4f& normalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vAC; vAC.setSub(vC, vA);
		normalOut.setCross(vAB, vAC);
	}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
	__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
	{
		hkcdVertex* vertices = getVertices();
		hkVector4f* planes = getPlanes();
		hkVector4f plane;
		hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
		const hkSimdFloat32 invLength = plane.lengthInverse<3>();
		plane.setPlaneConstant(a);
		plane.mul(invLength);
		vertices[0] = static_cast<const hkcdVertex&>(a);
		vertices[1] = static_cast<const hkcdVertex&>(b);
		vertices[2] = static_cast<const hkcdVertex&>(c);
		vertices[3] = static_cast<const hkcdVertex&>(a);
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(1);
		vertices[2].setInt24W(2);
		vertices[3].setInt24W(0);
		planes[0] = plane;
		planes[1].setNeg<4>(plane);
		planes[2] = plane;
		planes[3] = plane;
	}
};

class hkBitField
{
public:
	__forceinline int getSize() const { return m_numBits; }
	__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

	hkArray<hkUint32> m_words;
	int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
public:
	hkUint8 m_compositeData[0x40];
	hkBitField m_quadIsFlat;
};

struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1 << 0,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 1 << 1,
		ENABLE_INSIDE_HITS = 1 << 2,
		CHECK_DEGENERATE_TRIANGLES = 1 << 3
	};

	static __forceinline void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

struct hkcdRayCastResult
{
	enum HitType
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	__forceinline hkcdRayCastResult() {}
	__forceinline hkcdRayCastResult(HitType value) : m_value(value) {}
	__forceinline hkcdRayCastResult(int value) : m_value(value) {}

	__forceinline hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE,
	HK_CD_RAY_CAPSULE_SPHERE0,
	HK_CD_RAY_CAPSULE_SPHERE1,
	HK_CD_RAY_CAPSULE_BODY
};

typedef hkFlags<hkcdRayQueryFlags::Enum, hkUint32> hkcdRayQueryFlagsStorage;

static __forceinline hkBool32 hkcdRayDirectionAabbIntersect(const hkVector4f& rayInvDirection, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
	hkVector4f dNear; dNear.setMul(aabb.m_min, rayInvDirection);
	hkVector4f dFar; dFar.setMul(aabb.m_max, rayInvDirection);
	hkVector4f tNearV; tNearV.setMin(dNear, dFar);
	hkVector4f tFarV; tFarV.setMax(dNear, dFar);
	hkSimdFloat32 maxFrac = *fractionInOut;
	hkSimdFloat32 nearVal = tNearV.horizontalMax<3>();
	hkSimdFloat32 farVal = tFarV.horizontalMin<3>();
	nearVal.setMax(nearVal, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	*fractionInOut = nearVal;
	farVal.setMin(farVal, maxFrac);
	return nearVal.isLessEqual(farVal);
}

static __forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
	hkAabb shifted;
	shifted.m_min.setSub(aabb.m_min, ray.m_origin);
	shifted.m_max.setSub(aabb.m_max, ray.m_origin);
	return hkcdRayDirectionAabbIntersect(ray.m_invDirection, shifted, fractionInOut);
}

namespace hkcdRayCastTriangle
{
static __forceinline hkcdRayCastResult safeUsingDynamicTolerance(const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
	hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
{
	hkVector4f edgeAB; edgeAB.setSub(vB, vA);
	hkVector4f edgeCA; edgeCA.setSub(vA, vC);
	hkVector4f normal; normal.setCross(edgeAB, edgeCA);
	hkVector4f fromA; fromA.setSub(ray.m_origin, vA);
	hkVector4f endFromA; endFromA.setAddMul(fromA, ray.m_direction, fractionInOut);
	const hkSimdFloat32 distOrigin = fromA.dot<3>(normal);
	const hkSimdFloat32 distEnd = endFromA.dot<3>(normal);
	if ((distOrigin * distEnd).isGreaterEqualZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distOrigin, distOrigin - distEnd);
	normalOut.setFlipSign(normal, distOrigin);
	hkVector4f edgeBC; edgeBC.setSub(vC, vB);
	hkVector4f crossAB; crossAB.setCross(edgeAB, ray.m_direction);
	hkVector4f crossBC; crossBC.setCross(edgeBC, ray.m_direction);
	hkVector4f crossCA; crossCA.setCross(edgeCA, ray.m_direction);
	const int side = distOrigin.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;
	fractionInOut = fractionInOut * fraction;
	hkVector4f lengthsSquared; hkVector4Util::dot3_4vs4(edgeAB, edgeAB, edgeBC, edgeBC, edgeCA, edgeCA, ray.m_direction, ray.m_direction, lengthsSquared);
	hkVector4f twoOrigin; twoOrigin.setAdd(ray.m_origin, ray.m_origin);
	hkVector4f sumAB; sumAB.setAdd(vB, vA);
	hkVector4f midAB; midAB.setSub(twoOrigin, sumAB);
	hkVector4f sumBC; sumBC.setAdd(vC, vB);
	hkVector4f midBC; midBC.setSub(twoOrigin, sumBC);
	hkVector4f sumCA; sumCA.setAdd(vC, vA);
	hkVector4f midCA; midCA.setSub(twoOrigin, sumCA);
	hkVector4f lengths; lengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(lengthsSquared);
	hkSimdFloat32 tolerance; tolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
	tolerance.add(tolerance);
	hkVector4f tolerances; tolerances.setMul(lengths.getW(), lengths);
	tolerances.mul(tolerance);
	hkVector4f volumes; hkVector4Util::dot3_3vs3(midAB, crossAB, midBC, crossBC, midCA, crossCA, volumes);
	hkVector4f negTolerances; negTolerances.setNeg<4>(tolerances);

	int hit = side >> volumes.less(negTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
	hit |= side >> volumes.greater(tolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>();
	hit = hit & (flags.get() ^ 3) & side;

	if (!flags.anyIsSet(hkcdRayQueryFlags::CHECK_DEGENERATE_TRIANGLES))
	{
		return hit;
	}
	{
		const hkSimdFloat32 maxLength = lengths.horizontalMax<3>();
		const hkSimdFloat32 area = normal.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
		if ((maxLength * maxLength) < (area * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>())))
		{
			return hit;
		}
		{
			hkVector4f invLengths; hkVector4Util::dot3_3vs3(crossAB, crossAB, crossBC, crossBC, crossCA, crossCA, invLengths);
			invLengths.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(invLengths);
			hkVector4f unitAB; unitAB.setMul(invLengths.getComponent<0>(), crossAB);
			hkVector4f unitBC; unitBC.setMul(invLengths.getComponent<1>(), crossBC);
			hkVector4f unitCA; unitCA.setMul(invLengths.getComponent<2>(), crossCA);
			hkVector4f planeA; planeA.setAdd(unitCA, unitAB);
			hkVector4f planeB; planeB.setAdd(unitBC, unitAB);
			hkVector4f planeC; planeC.setAdd(unitCA, unitBC);
			hkVector4f planeLengths; hkVector4Util::dot3_4vs4(planeA, planeA, planeB, planeB, planeC, planeC, ray.m_direction, ray.m_direction, planeLengths);
			hkVector4f originA; originA.setSub(ray.m_origin, vA);
			hkVector4f originB; originB.setSub(ray.m_origin, vB);
			hkVector4f originC; originC.setSub(ray.m_origin, vC);
			hkVector4f planeRoots; planeRoots.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(planeLengths);
			hkSimdFloat32 planeTolerance; planeTolerance.setAddMul(hkcdRayCastTriangle_g_tolerance, hkSimdFloat32::getConstant<HK_QUADREAL_2>() * hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), fromA.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>());
			hkVector4f distances; hkVector4Util::dot3_3vs3(originA, planeA, originB, planeB, originC, planeC, distances);
			hkVector4f planeTolerances; planeTolerances.setMul(planeTolerance, planeRoots);
			distances.setFlipSign(distances, distOrigin);
			if (distances.greater(planeTolerances).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>())
			{
				return hkcdRayCastResult::NO_HIT;
			}
		}
	}
	return hit;
}
} // namespace hkcdRayCastTriangle

static __forceinline hkcdRayCastResult hkcdRayCastSphere(
	const hkcdRay& ray,
	hkVector4fParameter spherePosAndRadius,
	hkSimdFloat32* __restrict hitFractionInOut,
	hkVector4f* __restrict normalOut,
	hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.m_direction;
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2 = r * r;

	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
	hkVector4f cr; cr.setAddMul(rayToSphere, dir, projFrac);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0 = -dsqrt + offset;
	hkSimdFloat32 t1 = dsqrt + offset;

	hkVector4fComparison isInsideHit; isInsideHit.setAnd(t0.lessZero(), insideHits);

	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	if (t.isLessZero() | t.isGreaterEqual(a * (*hitFractionInOut)))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(t, a);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, t);
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalize<3>();

	*hitFractionInOut = t;
	*normalOut = n;
	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHit.getMask() & hkcdRayCastResult::INSIDE_HIT));
}

static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(
	hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
	fraction.setClampedZeroOne(fraction);
	hkVector4f projection; projection.setMul(delta, fraction);
	projection.setSub(origin, projection);
	// Q14: these three values are never read and leave no instructions. They were chosen for the bytes;
	// the bytes do not show which values the original computed here.
	const hkVector4fComparison isStart = fraction.lessEqualZero();
	const hkVector4fComparison isInside = fraction.greaterZero();
	hkVector4f normal; normal.setNeg<4>(projection);
	return projection.lengthSquared<3>();
}

static __forceinline hkBool32 hkcdClosestPointLineLine(hkVector4fParameter A, hkVector4fParameter dA, hkVector4fParameter B, hkVector4fParameter dB, hkSimdFloat32& t, hkSimdFloat32& u)
{
	hkVector4f d12; d12.setSub(B, A);
	hkSimdFloat32 R = dA.dot<3>(dB);
	hkSimdFloat32 S1 = dA.dot<3>(d12);
	hkSimdFloat32 S2 = dB.dot<3>(d12);
	hkSimdFloat32 D1 = dA.dot<3>(dA);
	hkSimdFloat32 D2 = dB.dot<3>(dB);

	hkSimdFloat32 numer = (S1 * D2 - S2 * R);
	hkSimdFloat32 denom = D1 * D2 - R * R;
	hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>();
	hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;

	hkVector4fComparison mask = denom.greater(epsilon);
	t.setDiv(numer, denom);
	t.setSelect(mask, t, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	u = (t * R - S2) / D2;
	return mask.anyIsSet();
}

static __forceinline hkBool32 hkcdClosestPointsLineLine(hkVector4fParameter A, hkVector4fParameter dA, hkVector4fParameter B, hkVector4fParameter dB, hkSimdFloat32& t, hkSimdFloat32& u, hkVector4f& onA, hkVector4f& onB)
{
	const hkBool32 result = hkcdClosestPointLineLine(A, dA, B, dB, t, u);
	onA.setAddMul(A, dA, t);
	onB.setAddMul(B, dB, u);
	return result;
}

static __forceinline hkSimdFloat32 hkcdLineLineDistanceSquared(hkVector4fParameter A, hkVector4fParameter dA, hkVector4fParameter B, hkVector4fParameter dB, hkSimdFloat32& t, hkSimdFloat32& u)
{
	hkVector4f onA, onB;
	hkcdClosestPointsLineLine(A, dA, B, dB, t, u, onA, onB);
	hkVector4f between; between.setSub(onA, onB);
	return between.lengthSquared<3>();
}

static __forceinline hkcdRayCastResult hkcdRayCastCapsule(const hkcdRay& rayIn, const hkVector4f& v0, const hkVector4f& v1, const hkSimdFloat32& radius,
	hkSimdFloat32* __restrict fractionInOut, hkVector4f* __restrict normalOut, hkcdRayCastCapsuleHitType* __restrict hitTypeOut, hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; insideHits.set(hkVector4ComparisonMask::Mask(((0 - flags.anyIsSet(hkcdRayQueryFlags::ENABLE_INSIDE_HITS)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	hkcdRay ray = rayIn;
	const hkVector4f& dA = ray.m_direction;
	const hkVector4f& origin = ray.m_origin;
	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axis; axis.setSub(v1, v0);
	hkSimdFloat32 radiusSquared; radiusSquared.setMul(radius, radius);
	hkSimdFloat32 fractionMax = *fractionInOut;
	hkVector4fComparison isFlipped; isFlipped.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 tailFraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkcdRayCastResult result(hkcdRayCastResult::FRONT_FACE_HIT);

	if (hkcdPointSegmentDistanceSquared(origin, v0, v1).less(radiusSquared).allAreSet())
	{
		result = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
		if (!insideHits.allAreSet())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 rayFraction = *fractionInOut;
		hkVector4f end; end.setAddMul(ray.m_origin, dA, rayFraction);
		const hkSimdFloat32 endDistance = hkcdPointSegmentDistanceSquared(end, v0, v1);
		isFlipped.set<hkVector4ComparisonMask::MASK_XYZW>();
		const hkSimdFloat32 rayLength = ray.m_direction.length<3>();
		hkSimdFloat32 radius4; radius4.setMul(radius, hkSimdFloat32::getConstant<HK_QUADREAL_4>());
		hkSimdFloat32 capsuleLength; capsuleLength.setAdd(axis.length<3>(), radius4);
		const hkSimdFloat32 castLength = rayFraction * rayLength;
		hkSimdFloat32 tail; tail.setMin(capsuleLength, castLength);
		tailFraction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(tail, rayLength);
		ray.m_direction.setMul(tailFraction, rayIn.m_direction);
		ray.m_direction.setNeg<3>(dA);
		ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
		fractionMax = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		if (endDistance < radiusSquared)
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkSimdFloat32 rayParam, axisParam;
	const hkSimdFloat32 distanceSquared = hkcdLineLineDistanceSquared(ray.m_origin, dA, v0, axis, rayParam, axisParam);
	if (distanceSquared > (radius * radius))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axisDir; axisDir = axis;
	hkSimdFloat32 axisLength;
	const hkVector4fComparison hasLength = axisDir.lengthSquared<3>().greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	axisLength = axisDir.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
	axisLength.zeroIfFalse(hasLength);
	axisDir.zeroIfFalse(hasLength);

	hkSimdFloat32 component = axisDir.dot<3>(dA);
	hkVector4f perpendicular; perpendicular.setAddMul(dA, axisDir, -component);
	const hkSimdFloat32 perpendicularSquared = perpendicular.lengthSquared<3>();
	const hkVector4fComparison isParallel = perpendicularSquared.equalZero();
	hkSimdFloat32 halfChord = (radius * radius - distanceSquared) / perpendicularSquared;
	const hkSimdFloat32 nearest = rayParam - halfChord.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	hkSimdFloat32 fraction; fraction.setSelect(isParallel, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), nearest);
	if (fraction >= fractionMax)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	const hkSimdFloat32 v0Projection = v0.dot<3>(axisDir);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, fraction);
	hkSimdFloat32 height = axisDir.dot<3>(hitPoint) - v0Projection;
	if (fraction.isGreaterEqualZero() && height.isGreaterZero() && height.isLess(axisLength))
	{
		hkVector4f axisPoint; const hkSimdFloat32 axisFraction = height / axisLength; axisPoint.setInterpolate(v0, v1, axisFraction);
		hkVector4f normal; normal.setSub(hitPoint, axisPoint);
		normal.normalize<3>();
		*normalOut = normal;
		hkSimdFloat32 flipped; flipped.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), fraction); flipped.mul(tailFraction);
		fractionInOut->setSelect(isFlipped, flipped, fraction);
		*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
		return result;
	}

	{
		const hkSimdFloat32 originProjection = ray.m_origin.dot<3>(axisDir);
		hkSimdFloat32 originHeight; originHeight.setSub(originProjection, v0Projection);
		hkVector4f axisPoint; axisPoint.setInterpolate(v0, v1, originHeight / axisLength);
		hkVector4f toOrigin; toOrigin.setSub(ray.m_origin, axisPoint);
		hkSimdFloat32 maxDistanceSquared; maxDistanceSquared.setMul(radius, radius);
		if (fraction.isLessZero() && toOrigin.lengthSquared<3>().isGreater(maxDistanceSquared))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	const hkVector4fComparison isFirst = height.lessEqualZero();
	hkVector4f sphere; sphere.setSelect(isFirst, v0, v1);
	sphere.setW(radius);
	if (hkcdRayCastSphere(ray, sphere, &fractionMax, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
	{
		*hitTypeOut = isFirst.anyIsSet() ? HK_CD_RAY_CAPSULE_SPHERE0 : HK_CD_RAY_CAPSULE_SPHERE1;
		hkSimdFloat32 flipped; flipped.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), fractionMax); flipped.mul(tailFraction);
		fractionInOut->setSelect(isFlipped, flipped, fractionMax);
		return result;
	}
	return hkcdRayCastResult::NO_HIT;
}

namespace hknpCompressedMeshShapeInternals
{
struct BaseUnaryQuery
{
	typedef hkcdStaticMeshTreeBase::Primitive Primitive;
	typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

	enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

	__forceinline void getVertex(int index, hkVector4f& vertexOut) const
	{
		if (index >= m_firstSharedIndex)
		{
			hkcdSharedVertexCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedDecoder, vertexOut);
		}
		else
		{
			hkcdPackedVertexCodec::decode(m_packedVertices[index], m_decoder, vertexOut);
		}
	}

	__forceinline void getQuadVertices(int primitiveIndex, hkVector4f* verts) const
	{
		const Primitive& primitive = m_primitives[primitiveIndex];
		getVertex(primitive.m_indices[0], verts[0]);
		getVertex(primitive.m_indices[1], verts[1]);
		getVertex(primitive.m_indices[2], verts[2]);
		getVertex(primitive.m_indices[3], verts[3]);
	}

	__forceinline Primitive::Type getPrimitiveType(int primitiveIndex) const { return m_primitives[primitiveIndex].getType(); }

	__forceinline const hkUint16* getCustomPrimitive(int primitiveIndex) const
	{
		return m_sharedVerticesIndex + m_primitives[primitiveIndex].getIndex(0);
	}

	template <int N>
	static __forceinline int getSwappedIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

	typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5> Codec16;

	__forceinline int decodeCustomPrimitiveVertices(int primitiveIndex, const hkUint16* header, hkUint16 info, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
	{
		const int count = hkMath::min2(int(info >> 8), maxVertices);
		const hkUint16 dataOffset = header[1];
		switch ((info >> 4) & 3)
		{
			case 0:
			{
				const hkUint64* data = &m_sharedVertices[dataOffset];
				int i = 0;
				for (; i < count - 1; i += 2)
				{
					hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
					hkcdSharedVertexCodec::decode(data[i + 1], m_sharedDecoder, verticesOut[i + 1]);
				}
				for (; i < count; ++i)
				{
					hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
				}
			}
			break;

			case 1:
			{
				hkcdStaticMeshTreeBase::VertexDecoder decoder;
				hkcdPackedVertexCodec::setupParameters(aabb, decoder);
				const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
				int i = 0;
				for (; i < count - 1; i += 2)
				{
					hkcdPackedVertexCodec::decode(data32[getSwappedIndex<2>(i)], decoder.m_offset, decoder.m_scale, verticesOut[i]);
					hkcdPackedVertexCodec::decode(data32[getSwappedIndex<2>(i + 1)], decoder.m_offset, decoder.m_scale, verticesOut[i + 1]);
				}
				for (; i < count; ++i)
				{
					hkcdPackedVertexCodec::decode(data32[getSwappedIndex<2>(i)], decoder.m_offset, decoder.m_scale, verticesOut[i]);
				}
			}
			break;

			case 2:
			{
				hkcdStaticMeshTreeBase::VertexDecoder decoder;
				hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, decoder);
				const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
				int i = 0;
				for (; i < count - 1; i += 2)
				{
					Codec16::decode(data16[getSwappedIndex<4>(i)], decoder.m_offset, decoder.m_scale, verticesOut[i]);
					Codec16::decode(data16[getSwappedIndex<4>(i + 1)], decoder.m_offset, decoder.m_scale, verticesOut[i + 1]);
				}
				for (; i < count; ++i)
				{
					Codec16::decode(data16[getSwappedIndex<4>(i)], decoder.m_offset, decoder.m_scale, verticesOut[i]);
				}
			}
			break;

			default:
			{
				char assertBuf[512];
				hkErrStream ostr(assertBuf, sizeof(assertBuf));
				ostr << "Compression method #" << ((getCustomPrimitive(primitiveIndex)[0] >> 4) & 3) << " not implemented";
				if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499))
				{
					__debugbreak();
				}
			}
			break;
		}
		return count;
	}

	__forceinline const hknpCompressedMeshShapeTreeDataRun* findDataRun(int primitiveIndex) const
	{
		const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
		const hknpCompressedMeshShapeTreeDataRun* found = 0;
		int lo = 0;
		int hi = m_section->getNumDataRuns() - 1;
		int n = hi - lo + 1;
		while (n > 4)
		{
			const int mid = (lo + hi) >> 1;
			const int offset = primitiveIndex - runs[mid].m_index;
			if (offset >= 0)
			{
				if (offset < runs[mid].m_count)
				{
					return &runs[mid];
				}
				lo = mid + 1;
			}
			else
			{
				hi = mid;
			}
			n = hi - lo + 1;
		}
		const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
		for (int i = 0; i < n; ++i, ++run)
		{
			const int offset = primitiveIndex - run->m_index;
			if (offset >= 0 && offset < run->m_count)
			{
				found = run;
				break;
			}
		}
		return found;
	}

	hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
	hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
	const hknpCompressedMeshShapeTree* m_mesh;
	const hkcdStaticMeshTreeBase::Section* m_section;
	const Primitive* m_primitives;
	const hkUint32* m_packedVertices;
	const hkUint64* m_sharedVertices;
	const hkUint16* m_sharedVerticesIndex;
	const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
	int m_firstSharedIndex;
	int m_sectionIndex;
	int m_nodeSectionIndex;
	hkUint32 m_reserved84[3];
	int m_bitsShift;
	const void* m_mask;
};

struct RayCastQueryBase : public BaseUnaryQuery
{
	__forceinline hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }

	hknpCollisionQueryContext* m_queryContext;
	const hknpRayCastQuery* m_query;
	const hknpCompressedMeshShape* m_targetShape;
	const hknpShapeTagCodec* m_shapeTagCodec;
	const hknpShapeQueryInfo* m_targetShapeInfo;
	const hknpQueryFilterData* m_targetShapeFilterData;
	hknpCollisionQueryCollector* m_collector;
	hkcdRayQueryFlagsStorage m_queryFlags;
};

template <int VISIBILITY>
struct RayCastQuery : public RayCastQueryBase
{
	__forceinline hkUint32 processLeaf(const NodeContext& leaf, const hkcdRay& ray)
	{
		(void)ray;
		const int primitiveIndex = leaf.m_node->getData();

		const Primitive::Type type = getPrimitiveType(primitiveIndex);
		if (type == Primitive::INVALID)
		{
			return 1;
		}
		hkVector4f quadVertices[4];
		hkVector4f normal; normal.setZero();
		int numTriangles = 1;
		for (int i = 0; i < numTriangles; i++)
		{
			const hknpShape* shape = 0;
			hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
			hkSimdFloat32 fraction = getFraction();
			if (type != Primitive::CUSTOM)
			{
				if (i == 0)
				{
					numTriangles = type;
					getQuadVertices(primitiveIndex, quadVertices);
				}
				hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
				if (!hitResult.isHit())
				{
					continue;
				}
				shape = m_queryContext->m_targetTriangle;
			}

			const hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | i;
			const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
			if (mask && !mask->isShapeKeyEnabled(key << m_bitsShift))
			{
				continue;
			}

			const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_mesh->getBitsPerKey());
			hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
			if (m_queryContext->m_shapeTagCodec)
			{
				const hkUint16 shapeTag = findDataRun(primitiveIndex)->m_value;
				if (type != Primitive::CUSTOM)
				{
					hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
					triangle->setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
					triangle->m_convexRadius = m_targetShape->m_convexRadius;
				}
				m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
					m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, shape, &targetChildShapeFilterData);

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
					shapeFilterInputB.m_parentShape = m_targetShape;
					shapeFilterInputB.m_shapeKey = shapeKey;
					shapeFilterInputB.m_shape = shape;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
					{
						continue;
					}
				}
			}

			if (type == Primitive::CUSTOM)
			{
				hkcdVertex vertices[112];
				hkReal convexRadius;
				const hkUint16* header = getCustomPrimitive(primitiveIndex);
				const hkUint16 info = header[0];
				if (hkUint16(info & 0xc0) > 0)
				{
					convexRadius = reinterpret_cast<const hkHalf*>(&header[2])->getReal();
				}
				else
				{
					convexRadius = m_targetShape->m_convexRadius;
				}

				const int numVertices = decodeCustomPrimitiveVertices(primitiveIndex, header, info, leaf.m_aabb, 112, vertices);
				switch (getCustomPrimitive(primitiveIndex)[0] & 0xf)
				{
					case CUSTOM_SPHERE:
					{
						hkVector4f sphere = vertices[0]; sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
						hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
						if (!hitResult.isHit()) { return 1; }
					}
					break;

					case CUSTOM_CAPSULE:
					{
						hkcdRayCastCapsuleHitType hitType;
						hitResult = hkcdRayCastCapsule(m_query->m_ray, vertices[0], vertices[1], hkSimdFloat32::fromFloat(convexRadius), &fraction, &normal, &hitType, m_queryFlags);
						if (!hitResult.isHit()) { return 1; }
					}
					break;

					case CUSTOM_CONVEX:
					{
						for (int j = 0; j < numVertices; ++j)
						{
							vertices[j].setInt24W(j);
						}
						for (int j = numVertices; j & 3; ++j)
						{
							vertices[j] = vertices[j - 1];
						}
						hkcdGsk::RayCastInput input(convexRadius);
						input.m_from = m_query->m_ray.m_origin;
						input.m_direction.setMul(fraction, m_query->m_ray.m_direction);
						hkcdGsk::RayCastOutput output;
						if (hkcdGsk::rayCast(vertices, numVertices, input, output))
						{
							normal = output.m_normalOut;
							fraction.mul(output.m_fractionInOut);
							hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
						}
						else
						{
							return 1;
						}
					}
					break;
					default: return 1;
				}
			}

			if (fraction.isLessEqual(m_collector->getEarlyOutThreshold()))
			{
				normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
				const hknpRayCastQuery& query = *m_query;
				hkVector4f position; position.setMul(query.m_ray.m_direction, fraction); position.add(query.m_ray.m_origin);

				hknpCollisionResult result;
				result.m_queryType = hknpCollisionQueryType::RAY_CAST;
				result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
				result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
				result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
				result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
				result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
				result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->getId() : hknpBodyId::invalid();
				result.m_hitBodyInfo.m_shapeKey = shapeKey;
				result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
				result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
				result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
				result.m_hitResult = hitResult.m_value;
				fraction.store<1>(&result.m_fraction.ref());
				m_collector->addHit(result);
			}
		}
		return VISIBILITY ? (m_collector->getNumHits() == 0) : 1;
	}
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks
{
template <int Size, typename ElementType>
struct Dynamic
{
	hkLocalArray<ElementType> m_stack;

	__forceinline int getSize() const { return m_stack.getSize(); }
	__forceinline ElementType& push() { return m_stack.expandOne(); }
	__forceinline const ElementType& pop()
	{
		const ElementType& top = m_stack[m_stack.getSize() - 1];
		m_stack.popBack();
		return top;
	}
};
} // namespace hkcdTreeQueriesStacks

template <template <int, typename> class StackTemplate, int StackSize, int Flags>
struct hkcdTreeQueries
{
	template <typename QueryType>
	struct BaseWrapper
	{
		QueryType& m_query;
		__forceinline BaseWrapper(QueryType& q) : m_query(q) {}
		template <typename NodeContextType>
		__forceinline bool filterNode(const NodeContextType&) const { return true; }
	};

	template <typename QueryType>
	struct VisibilityWrapper : BaseWrapper<QueryType>
	{
		hkcdRay m_ray;
		bool m_visible;

		template <typename NodeContextType>
		__forceinline hkBool32 processNode(const NodeContextType& context) const
		{
			if (m_visible)
			{
				hkSimdFloat32 frac = this->m_query.getFraction();
				return hkcdIntersectRayAabb(m_ray, context.m_aabb, &frac);
			}
			return 0;
		}

		template <typename NodeContextType>
		__forceinline int processChildren(const NodeContextType* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}

		__forceinline int select() const { return 0; }

		template <typename NodeContextType>
		__forceinline void processLeaf(const NodeContextType& context)
		{
			if (m_visible)
			{
				m_visible = this->m_query.processLeaf(context, m_ray) && this->filterNode(context);
			}
		}
	};

	template <typename TreeType, typename StackType, typename QueryType>
	static void unary(const TreeType& tree, StackType& stackInstance, QueryType& query);
};

// Q14: in the inlined helpers above, accessor spellings, temporaries and statement order were chosen
// for the bytes; other equivalent spellings also match.
// src: PC_PDB_2019 0x1415c9920
template <> template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
	hkcdStaticMeshTreeBase::Section,
	hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
	hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1> >
>(
	const hkcdStaticMeshTreeBase::Section& tree,
	hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stackInstance,
	hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1> >& query)
{
	typedef hkcdStaticMeshTreeBase::Section TreeType;
	typedef hkcdTreeQueriesStacks::Dynamic<64, TreeType::Slot> LocalStackType;

	if (!tree.isEmpty())
	{
		LocalStackType& stack = reinterpret_cast<LocalStackType&>(stackInstance);
		const int stackBase = stack.getSize();
		TreeType::NodeContext context;

		for (int frontIndex = 0; frontIndex < 1; ++frontIndex)
		{
			tree.initializeRootContext(context, true);
			if (query.processNode(context))
			{
				for (;;)
				{
					if (tree.isInternal(context))
					{
						TreeType::NodeContext children[2];
						tree.fetchChildren(context, children, true);
						switch (query.processChildren(children))
						{
						case 0:
							goto pop_node;
						case 1:
							context = children[0];
							continue;
						case 2:
							context = children[1];
							continue;
						case 3:
							{
								const int first = query.select();
								tree.setSlotFromContext(children[1 - first], stack.push());
								context = children[first];
								continue;
							}
						default:
							break;
						}
					}
					else
					{
						tree.processLeaf(context, query);
					}

				pop_node:
					if (stack.getSize() > stackBase)
					{
						tree.setContextFromSlot(stack.pop(), context, true);
					}
					else
					{
						break;
					}
				}
			}
		}
	}
}
