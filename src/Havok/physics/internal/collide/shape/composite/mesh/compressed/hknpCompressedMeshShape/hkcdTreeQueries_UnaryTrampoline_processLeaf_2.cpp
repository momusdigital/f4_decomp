#include "types/hkRefCountedProperties.h"
// Q14: original assertion source text bound by its pack data address.
extern "C" const char str_P_P4_Other_DevRel_Clients_Bethesda_Insti[];
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCompressedMeshShape
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkcdRay.h"

// Compressed mesh shape raycast leaf processor: tests each leaf primitive (triangle, quad, or custom
// sphere/capsule/convex) against the query ray, applies shape key mask, shape tag codec, and collision
// filter, and reports hits to the collector.

static __forceinline hkQuadFloat32 broadcastX(const hkQuadFloat32& v)
{
	return _mm_shuffle_ps(v, v, _MM_SHUFFLE(0,0,0,0));
}

static __forceinline const hkSimdFloat32 axialDot(hkVector4fParameter a, hkVector4fParameter b)
{
	const hkQuadFloat32 p = _mm_mul_ps(a.m_quad, b.m_quad);
	const hkQuadFloat32 xy = _mm_add_ps(broadcastX(_mm_load_ps(p.m128_f32)), _mm_shuffle_ps(p, p, _MM_SHUFFLE(1,1,1,1)));
	const hkQuadFloat32 z = _mm_shuffle_ps(p, p, _MM_SHUFFLE(2,2,2,2));
	return hkSimdFloat32::convert(_mm_add_ps(z, xy));
}

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// Shape key path used-bits mask table.
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

// Aligned lane masks shared between the regular and initial vertex decoders.
extern __declspec(align(16)) const hkUint32 hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX[4]; // Shared X
extern __declspec(align(16)) const hkUint32 hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY[4]; // Shared Y
extern __declspec(align(16)) const hkUint32 hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ[4]; // Shared Z
extern __declspec(align(16)) const hkUint32 hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX[4]; // Packed X
extern __declspec(align(16)) const hkUint32 hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY[4]; // Packed Y
extern __declspec(align(16)) const hkUint32 hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ[4]; // Packed Z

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
			const unsigned int b = m_indices[1];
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

		hkUint8 m_indices[4];
	};

	struct CodecParameters
	{
		__forceinline CodecParameters()
		{
			m_origin.setZero();
			m_scale.setZero();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			config.m_scale.mul(reinterpret_cast<const hkVector4f&>(invBitScalesBuffer));
		}

		static __forceinline void decode(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			hkIntVector mZ, mY, mX;
			hkVector4f v;
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				hkIntVector value;
				value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX);
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, mZ);
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, mY);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8 && BITS_X == 21 && BITS_Y == 21)
			{
				hkIntVector value;
				value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX);
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, mY);
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, mZ);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz;
				xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(config.m_origin, v, config.m_scale);
		}

		// The first shared vertex loads the X mask before the packed value.
		// Keep the operand order local to this path. Other vertices load the value first.
		static __forceinline void decodeInitial(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			hkIntVector mZ, mY, mX;
			hkVector4f v;
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				hkIntVector value;
				value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX);
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, mZ);
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, mY);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8 && BITS_X == 21 && BITS_Y == 21)
			{
				hkIntVector value;
				mX.m_quad = *reinterpret_cast<const hkQuadUint*>(hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX);
				value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				mZ.m_quad = *reinterpret_cast<const hkQuadUint*>(hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ);
				mY.m_quad = *reinterpret_cast<const hkQuadUint*>(hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY);
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, mY);
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, mZ);
				hkIntVector x; x.setAnd(value, mX);
				z.setOr(z, x);
				z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz;
				xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(config.m_origin, v, config.m_scale);
		}
	};

	template <typename T, typename STORAGE>
	static __forceinline int fetchIndex(int index)
	{
		enum { N = sizeof(STORAGE) / sizeof(T) };
		return (N == 1) ? index : int((hkUint32(index) & ~hkUint32(N - 1)) - (hkUint32(index) & (N - 1)) + (N - 1));
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }
		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			typedef Codec3Axis4 Node;
			hkArray<Codec3Axis4> m_nodes;
	};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		hkAabb m_domain;
		struct Slot { hkAabb m_aabb; hkUint8 m_pad20[0x10]; };
		struct NodeContext : public Slot { const typename STORAGE::Node* m_node; };
		template <typename QUERY>
		void processLeaf(QUERY& q, const NodeContext& leaf) const
		{
			if (q.isActive())
			{
				q.processLeaf(leaf);
			}
		}
	};
}

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
};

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
	enum Enum
	{
		UNDEFINED,
		RAY_CAST,
		SHAPE_CAST,
		POINT,
		GET_CLOSEST_POINTS,
		QUERY_AABB
	};
};

struct hknpShapeType
{
	enum Enum
	{
		CONVEX
	};
};

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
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
	__forceinline hknpQueryFilterData()
	:	m_materialId(hknpMaterialId::invalid()),
		m_collisionFilterInfo(0),
		m_userData(0)
	{
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		hknpShapeKey m_key;
		int m_size;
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

// src: PC_PDB_2019 hknpClosestHitCollector and hknpAllHitsCollector virtual methods
class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset();
		virtual void addHit(const hknpCollisionResult& hit) = 0;
		virtual bool hasHit() const;
		virtual int getNumHits() const;
		virtual const hknpCollisionResult* getHits() const;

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
			const float tol2 = tol * tol;
			m_data.set(radiusAB, tol2, 0.0f);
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
		__forceinline RayCastOutput()
		:	m_fractionInOut(hkSimdFloat32::getConstant<HK_QUADREAL_1>())
		{
		}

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

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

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

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the three triangle vertices (d == a) and the face planes.
		__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkVector4Util::setNormalOfTriangle(plane, a, b, c);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setXYZ_W(plane, -plane.dot<3>(a));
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

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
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

	inline hkcdRayCastResult() {}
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

extern const hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;

// Project the displacement from the first vertex onto the triangle normal.
// Commuting the Y product retains the broadcast order with one packed multiply.
static __forceinline const hkSimdFloat32 projectOrigin(hkVector4fParameter offset, hkVector4fParameter normal)
{
	const hkQuadFloat32 p = _mm_mul_ps(offset.m_quad, normal.m_quad);
	const hkQuadFloat32 yProduct = _mm_mul_ps(normal.m_quad, offset.m_quad);
	const hkQuadFloat32 xy = _mm_add_ps(
		_mm_shuffle_ps(p, p, _MM_SHUFFLE(0,0,0,0)),
		_mm_shuffle_ps(yProduct, yProduct, _MM_SHUFFLE(1,1,1,1)));
	const hkQuadFloat32 z = _mm_shuffle_ps(p, p, _MM_SHUFFLE(2,2,2,2));
	return hkSimdFloat32::convert(_mm_add_ps(z, xy));
}

namespace hkcdRayCastTriangle
{
	static __forceinline hkcdRayCastResult safeUsingDynamicTolerance(
		const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkcdRayQueryFlagsStorage flags, hkSimdFloat32& fractionInOut, hkVector4f& normalOut)
	{
		hkVector4f edgeAB; edgeAB.setSub(vB, vA);
		hkVector4f edgeCA; edgeCA.setSub(vA, vC);
		hkVector4f normal; normal.setCross(edgeAB, edgeCA);
		hkVector4f fromA; fromA.setSub(ray.m_origin, vA);
		hkVector4f endFromA; endFromA.setAddMul(fromA, ray.m_direction, fractionInOut);
		const hkSimdFloat32 distOrigin = projectOrigin(fromA, normal);
		const hkSimdFloat32 distEnd = endFromA.dot<3>(normal);
		if ((distOrigin * distEnd).isGreaterEqualZero())
		{
			return hkcdRayCastResult::NO_HIT;
		}

		const hkSimdFloat32 denominator = distOrigin - distEnd;
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distOrigin, denominator);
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
				if (distances.greater(planeTolerances).getMask<hkVector4ComparisonMask::MASK_XYZ>())
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
		return hit;
	}
}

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
	hkSimdFloat32 r2; r2.setMul(r, r);

	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_23_BIT, HK_DIV_SET_MAX>(offset, a);
	hkVector4f projectedVector; projectedVector.setMul(dir, projFrac);

	hkVector4f cr; cr.setAdd(projectedVector, rayToSphere);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0 = -dsqrt + offset;
	hkSimdFloat32 t1 = dsqrt + offset;

	hkVector4fComparison isInside = t0.lessZero();
	hkVector4fComparison isInsideHit; isInsideHit.setAnd(isInside, insideHits);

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
	int isInsideHitMask = isInsideHit.getMask();

	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(
	hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	const hkSimdFloat32 lengthSquared = delta.lengthSquared<3>();
	hkSimdFloat32 fraction = delta.dot<3>(origin) / lengthSquared;
	fraction.setClampedZeroOne(fraction);
	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	return projection.dot<3>(projection);
}

static __forceinline const hkSimdFloat32 projectionDot(hkVector4fParameter a, hkVector4fParameter b)
{
	const hkQuadFloat32 p = _mm_mul_ps(_mm_load_ps(a.m_quad.m128_f32), b.m_quad);
	const hkQuadFloat32 xy = _mm_add_ps(_mm_shuffle_ps(p, p, _MM_SHUFFLE(1,1,1,1)),
		_mm_shuffle_ps(p, p, _MM_SHUFFLE(0,0,0,0)));
	const hkQuadFloat32 z = _mm_shuffle_ps(p, p, _MM_SHUFFLE(2,2,2,2));
	return hkSimdFloat32::convert(_mm_add_ps(z, xy));
}

static __forceinline hkcdRayCastResult hkcdRayCastCapsule(
	const hkcdRay& rayIn, const hkVector4f& v0, const hkVector4f& v1, const hkSimdFloat32& radius,
	hkSimdFloat32* __restrict fractionInOut, hkVector4f* __restrict normalOut,
	hkcdRayCastCapsuleHitType* __restrict hitTypeOut, hkcdRayQueryFlagsStorage flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);
	// Preserve the incoming ray while processing inside hits.
	const hkVector4f& directionIn = rayIn.m_direction;
	hkcdRay ray;
	ray.m_origin.m_quad = _mm_load_ps(rayIn.m_origin.m_quad.m128_f32);
	ray.m_direction.m_quad = _mm_load_ps(directionIn.m_quad.m128_f32);
	ray.m_invDirection.m_quad = rayIn.m_invDirection.m_quad;
	const hkVector4f& origin = ray.m_origin;
	const hkVector4f& dA = ray.m_direction;
	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axis; axis.setSub(v1, v0);
	hkSimdFloat32 radiusSquared = radius * radius;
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

		hkVector4f end; end.setAddMul(origin, dA, fractionMax);
		const hkSimdFloat32 endDistance = hkcdPointSegmentDistanceSquared(end, v0, v1);
		isFlipped.set<hkVector4ComparisonMask::MASK_XYZW>();
		hkSimdFloat32 rayLength; rayLength = ray.m_direction.length<3>();
		const hkSimdFloat32 capsuleLength = axis.length<3>() + radius * hkSimdFloat32::getConstant<HK_QUADREAL_4>();
		hkSimdFloat32 tail; tail.setMin(capsuleLength, fractionMax * rayLength);
		tailFraction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(tail, rayLength);
		ray.m_direction.m_quad = _mm_mul_ps(_mm_load_ps(directionIn.m_quad.m128_f32), tailFraction.m_real);
		ray.m_direction.setNeg<3>(dA);
		ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);
		fractionMax = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		if (endDistance < radiusSquared)
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkVector4f d12; d12.setSub(v0, ray.m_origin);
	// Solve for the closest points on the ray and the capsule axis.
	hkSimdFloat32 R;
	R = projectionDot(dA, axis);
	hkSimdFloat32 S1 = dA.dot<3>(d12);
	hkSimdFloat32 S2 = axis.dot<3>(d12);
	hkSimdFloat32 D1 = dA.dot<3>(dA);
	hkSimdFloat32 D2 = axis.dot<3>(axis);
	hkSimdFloat32 numer = (S1 * D2 - hkSimdFloat32::convert(_mm_mul_ps(S2.m_real, R.m_real)));
	hkSimdFloat32 denom = D1 * D2 - R * R;
	hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>();
	hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;
	hkVector4fComparison cllMask = denom.greater(epsilon);
	hkSimdFloat32 rayParam; rayParam.setDiv(numer, denom);
	rayParam.setSelect(cllMask, rayParam, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	hkSimdFloat32 axisParam = (hkSimdFloat32::convert(_mm_mul_ps(_mm_load_ps(rayParam.m_real.m128_f32), R.m_real)) - S2) / D2;
	hkVector4f onRay; onRay.setAddMul(ray.m_origin, dA, rayParam);
	hkVector4f onAxis; onAxis.setAddMul(v0, axis, axisParam);
	hkVector4f between; between.setSub(onRay, onAxis);
	const hkSimdFloat32 distanceSquared = between.lengthSquared<3>();
	if (distanceSquared > radiusSquared)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f axisDir = axis;
	const hkVector4fComparison hasLength = axisDir.lengthSquared<3>().greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	hkSimdFloat32 axisLength = axisDir.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
	axisLength.zeroIfFalse(hasLength);
	axisDir.zeroIfFalse(hasLength);

	hkSimdFloat32 component = dA.dot<3>(axisDir);
	hkVector4f perpendicular; perpendicular.setAddMul(dA, axisDir, -component);
	const hkSimdFloat32 perpendicularSquared = axialDot(perpendicular, perpendicular);
	const hkVector4fComparison isParallel = perpendicularSquared.equalZero();
	const hkSimdFloat32& halfChord = (radiusSquared - distanceSquared) / perpendicularSquared;
	const hkSimdFloat32 nearest = rayParam - halfChord.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	hkSimdFloat32 fraction; fraction.setSelect(isParallel, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), nearest);
	if (fraction >= fractionMax)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	const hkSimdFloat32 v0Projection = projectionDot(v0, axisDir);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.m_direction, fraction);
	hkSimdFloat32 height = axisDir.dot<3>(hitPoint) - v0Projection;
	if (fraction.isGreaterEqualZero() && height.isGreaterZero() && height.isLess(axisLength))
	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, height / axisLength);
		hkVector4f normal; normal.setSub(hitPoint, axisPoint);
		normal.normalize<3>();
		*normalOut = normal;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fraction) * tailFraction, fraction);
		*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
		return result;
	}

	{
		hkVector4f axisPoint; axisPoint.setAddMul(v0, axis, (ray.m_origin.dot<3>(axisDir) - v0Projection) / axisLength);
		hkVector4f toOrigin; toOrigin.setSub(ray.m_origin, axisPoint);
		if (fraction.isLessZero() && toOrigin.lengthSquared<3>().isGreater(radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	const hkVector4fComparison isFirst = height.lessEqualZero();
	// Select the endpoint on the same side of the capsule as the hit.
	hkVector4f sphere;
	sphere.m_quad = _mm_or_ps(_mm_and_ps(v0.m_quad, isFirst.m_mask), _mm_andnot_ps(isFirst.m_mask, v1.m_quad));
	sphere.setW(radius);
	if (hkcdRayCastSphere(ray, sphere, &fractionMax, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
	{
		*hitTypeOut = isFirst.anyIsSet() ? HK_CD_RAY_CAPSULE_SPHERE0 : HK_CD_RAY_CAPSULE_SPHERE1;
		fractionInOut->setSelect(isFlipped, (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - fractionMax) * tailFraction, fractionMax);
		return result;
	}
	return hkcdRayCastResult::NO_HIT;
}

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticMeshTreeBase::CodecParameters CodecParameters;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;

		CodecParameters m_sharedCodec;
		CodecParameters m_packedCodec;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];

		__forceinline const Primitive& getPrimitive(int localIndex) const { return m_primitives[localIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int localIndex) const { return getPrimitive(localIndex).getType(); }

		__forceinline void decodeVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedCodec, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedCodec, m_packedVertices[localIndex], vertexOut);
			}
		}

		__forceinline void decodeFirstVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				SharedCodec::decodeInitial(m_sharedCodec, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedCodec, m_packedVertices[localIndex], vertexOut);
			}
		}

		__forceinline void decodePrimitive(int localIndex, hkVector4f* __restrict verticesOut) const
		{
			const Primitive& p = getPrimitive(localIndex);
			decodeFirstVertex(p.m_indices[0], verticesOut[0]);
			decodeVertex(p.m_indices[1], verticesOut[1]);
			decodeVertex(p.m_indices[2], verticesOut[2]);
			decodeVertex(p.m_indices[3], verticesOut[3]);
		}

		__forceinline hknpShapeKey getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 4) & 3; }
		__forceinline int getCustomPrimitiveNumTags(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 6) & 3; }
		__forceinline int getCustomPrimitiveNumVertices(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 8; }
		__forceinline int getCustomPrimitiveType(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] & 0xf; }
		__forceinline const hkUint16* getCustomPrimitiveTags(int localIndex) const { return &m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 2]; }

		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkVector4f* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i)], verticesOut[i]);
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i + 1)], verticesOut[i + 1]);
			}
			for (int j = i; j < numVertices; ++j)
			{
				CODEC::decode(parms, inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(j)], verticesOut[j]);
			}
		}

		__forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int count = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 1];
			switch (getCustomPrimitiveCompressionMode(localIndex))
			{
				case 0:
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedCodec, count, &m_sharedVertices[dataOffset], verticesOut);
					break;
				case 1:
				{
					CodecParameters parms;
					PackedCodec::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(parms, count, reinterpret_cast<const hkUint32*>(&*(m_sharedVertices + dataOffset)), verticesOut);
				}
				break;
				case 2:
				{
					CodecParameters parms;
					hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, parms);
					decompressCustomPrimitiveVertices<hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>, hkUint16>(parms, count, reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;
				default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, str_P_P4_Other_DevRel_Clients_Bethesda_Insti, 499))
					{
						__debugbreak();
					}
				}
				break;
			}
			return count;
		}

		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int lo = 0;
			int hi = m_section->getNumDataRuns() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = localIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						found = &runs[mid];
						goto done;
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			{
				const DataRunType* run = &runs[lo];
				for (int i = 0; i < n; ++i, ++run)
				{
					const int offset = localIndex - run->m_index;
					if (0 <= offset && offset < run->m_count)
					{
						found = run;
						break;
					}
				}
			}
		done:
			hknpCompressedMeshShapeTreeDataRunData r;
			r.m_value = found->m_value;
			return r;
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};
};

namespace hknpCompressedMeshShapeInternals
{
	typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> TreeType;

	struct BaseUnaryQuery : public TreeType::BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;

		enum
		{
			CUSTOM_SPHERE = 0,
			CUSTOM_CAPSULE = 1,
			CUSTOM_CONVEX = 2
		};

		int m_bitsShift;
		const void* m_mask;
	};

	struct RayCastQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkcdRayQueryFlagsStorage m_queryFlags;
	};

	template <int MODE>
	struct RayCastQuery : public RayCastQueryBase
	{
		__forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray);
	};
}

// src: PC_PDB_2019 0x1415ed1f0, 0x1415eac50
template <int MODE>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::RayCastQuery<MODE>::processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray)
{
	const int primitiveIndex = leaf.m_node->getData();

	const Primitive::Type type = m_decoder.getPrimitiveType(primitiveIndex);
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

		hkSimdFloat32 fraction = m_collector->getEarlyOutThreshold();
		hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
		if (type != Primitive::CUSTOM)
		{
			if (i == 0)
			{
				numTriangles = type;
				m_decoder.decodePrimitive(primitiveIndex, quadVertices);
			}
			hitResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(
				m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
			if (!hitResult.isHit())
			{
				continue;
			}
			shape = m_queryContext->m_targetTriangle;
		}

		const hknpShapeKey key = m_decoder.getPrimitiveKey(primitiveIndex, i);
		const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
		if (mask && !mask->isShapeKeyEnabled(key << m_bitsShift))
		{
			continue;
		}

		const hknpShapeKey shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(key, m_decoder.m_mesh->getBitsPerKey());
		hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
		if (m_queryContext->m_shapeTagCodec)
		{
			const hkUint16 shapeTag = m_decoder.getPrimitiveData(primitiveIndex).m_value;
			if (type != Primitive::CUSTOM)
			{
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->_setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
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
			if (m_decoder.getCustomPrimitiveNumTags(primitiveIndex) > 0)
			{
				convexRadius = reinterpret_cast<const hkHalf*>(m_decoder.getCustomPrimitiveTags(primitiveIndex))->getReal();
			}
			else
			{
				convexRadius = m_targetShape->m_convexRadius;
			}

			const int numVertices = m_decoder.getCustomPrimitiveVertices(primitiveIndex, leaf.m_aabb, vertices, 112);
			switch (m_decoder.getCustomPrimitiveType(primitiveIndex))
			{
				case CUSTOM_SPHERE:
				{
					hkVector4f sphere = vertices[0];
					sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
					hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
				}
				break;

				case CUSTOM_CAPSULE:
				{
					hkSimdFloat32 simdRadius = hkSimdFloat32::fromFloat(convexRadius);
					hkcdRayCastCapsuleHitType hitType;
					hitResult = hkcdRayCastCapsule(m_query->m_ray, vertices[0], vertices[1], simdRadius, &fraction, &normal, &hitType, m_queryFlags);
					if (!hitResult.isHit())
					{
						return 1;
					}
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

				default:
					return 1;
			}
		}

		if (fraction.isLessEqual(m_collector->getEarlyOutThreshold()))
		{
			normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
			const hkcdRay& queryRay2 = m_query->m_ray;
			hkVector4f position;
			position.setMul(queryRay2.m_direction, fraction);
			position.add(queryRay2.m_origin);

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

	if (MODE)
	{
		return m_collector->getNumHits() == 0;
	}
	return 1;
}

namespace hkcdTreeQueriesStacks
{
	template <int N, typename SLOT>
	struct Dynamic {};
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
	template<class TRAVERSAL, int MODE>
    struct UnaryTrampoline {
        template <class SECTION, class STACK_TYPE, class QUERY>
        static void processLeaf(const SECTION& section, STACK_TYPE&, QUERY& query, const typename SECTION::NodeContext& leaf)
        {
            if (query.isActive())
                query.processLeaf(leaf);
        }
    };

    template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	template <typename QUERY>
	struct VisibilityWrapper : public BaseWrapper<QUERY>
	{
		__forceinline bool isActive() const { return m_visible; }

		template <typename NODE>
		__forceinline void processLeaf(const NODE& leaf)
		{
			// Once a leaf blocks the ray, the query stays occluded.
			m_visible = m_visible && (this->m_query->processLeaf(leaf, m_ray) != 0);
		}

		hkcdRay m_ray;
		bool m_visible;
	};
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> hkcdTree4;
typedef hkcdTreeQueriesDynamic64::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1> > MeshVisibility;
static_assert(sizeof(hkcdTree4) == 48, "Tree storage and domain");
static_assert(sizeof(hkcdTree4::NodeContext) == 64, "Bounds and leaf node");
static_assert(sizeof(MeshVisibility) == 80, "Query, ray and visibility");

// src: PC_PDB_2019 0x1415b18c0
typedef hkcdTreeQueriesDynamic64::UnaryTrampoline<hkcdTreeQueriesDynamic64, 0> MeshLeafTrampoline;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdTree4::Slot> MeshStack;
template void MeshLeafTrampoline::processLeaf<hkcdStaticMeshTreeBase::Section, MeshStack, MeshVisibility>(
    const hkcdStaticMeshTreeBase::Section&, MeshStack&, MeshVisibility&, const hkcdTree4::NodeContext&);
