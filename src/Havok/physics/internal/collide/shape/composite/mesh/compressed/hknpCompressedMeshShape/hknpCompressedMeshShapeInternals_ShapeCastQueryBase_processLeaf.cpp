#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKVOLATILE_SPECIAL_MEMBERS
#include "hkcdRay.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "types/hkRefCountedProperties.h"

// Havok 2014.1 compressed mesh shape cast (hknpCompressedMeshShape.cpp): a leaf of the mesh tree is one primitive,
// decoded into the context's target triangle (triangles and quads) or into a convex shape built on the stack
// (custom primitives), then cast against with the collision query dispatcher.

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

// The vertex codecs' component masks and the inverse quantization scales of the custom primitive vertex formats.
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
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
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == b)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// Vertex quantized in an integer: X and Y bits from the bottom, Z in the remaining top bits.
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
	};
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
	static __forceinline void decode(const hkUint32& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<1>(&packed);
		hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
		hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
		hkIntVector x; x.setAnd(hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX, value);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		v.mul(scale);
		vertexOut.setAdd(offset, v);
	}

	static __forceinline void decode(const hkUint32& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ);
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY);
		hkIntVector x; x.setAnd(value, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setAddMul(offset, v, scale);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);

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

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		struct Slot
		{
			hkAabb m_aabb;
			int m_index;
		};

		struct NodeContext : public Slot
		{
			const Codec3Axis4* m_node;
		};

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
		{
			q.processLeaf(leaf);
		}

		int findLeafByValue(int value) const;
		void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
	};
}

// Defined in this unit and, under /Ob1, called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_findLeafByValue): the index of the leaf holding a value.
template <typename STORAGE>
int hkcdStaticTree::Tree<STORAGE>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec3Axis4& node = this->m_nodes[i];
		if (!(node.m_data & 1) && value == (node.m_data >> 1))
		{
			return i;
		}
	}
	return -1;
}

// Defined in this unit and called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_getNodeAabb): decodes the AABB of a node by walking down from the root.
template <typename STORAGE>
void hkcdStaticTree::Tree<STORAGE>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec3Axis4& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + (node.m_data & 0xfe) };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}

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

	__forceinline int getCount() const { return m_dataRuns & 0xff; }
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

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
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

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkVector4f m_origin;
	hkVector4f m_direction;
};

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

class hknpSphereShape : public hknpConvexShape
{
	public:

		__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		:	hknpConvexShape(4, radius, sizeof(hknpSphereShape))
		{
			m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
			hkcdVertex* vertices = getVertices();
			vertices[0] = static_cast<const hkcdVertex&>(center);
			vertices[1] = static_cast<const hkcdVertex&>(center);
			vertices[2] = static_cast<const hkcdVertex&>(center);
			vertices[3] = static_cast<const hkcdVertex&>(center);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(0);
			vertices[2].setInt24W(0);
			vertices[3].setInt24W(0);
		}

		virtual hknpShapeType::Enum getType() const;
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

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		:	hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
		{
			init(a, b);
		}

		virtual hknpShapeType::Enum getType() const;

	protected:

		void init(hkVector4fParameter a, hkVector4fParameter b);

	public:

		hkVector4f m_a;
		hkVector4f m_b;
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

		// Sets the four vertices (d == a for a triangle) and the two face planes.
		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(d);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}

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

class hknpCollisionQueryDispatcherBase
{
	public:

		void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
			const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
			const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
			const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
			hknpCollisionQueryCollector* startPointCollector) const;
};

class hknpShapeUtil
{
	public:

		static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
			hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
			hkVector4f* __restrict offsetOut);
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

namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryBase
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				goto shared;
			}
			hkcdPackedVertexCodec::decode(m_packedVertices[index], m_decoder, vertexOut);
			return;

		shared:
			hkcdSharedVertexCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedDecoder.m_offset, m_sharedDecoder.m_scale, vertexOut);
		}

		__forceinline const hkUint16* getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]];
		}

		// Index of the i-th N-bit word of a stream of big-endian 64-bit words.
		template <int N>
		static __forceinline int fetchIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

		static __forceinline void decodeVertex16(hkUint32 packed, hkVector4fParameter offset, hkVector4fParameter scale, hkcdVertex& vertexOut)
		{
			hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
			hkVector4f v; xyz.convertS32ToF32(v);
			vertexOut.setAddMul(offset, v, scale);
		}

		// Decodes up to maxVertices vertices of a custom primitive; a quantized format is relative to the primitive's AABB.
		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
		{
			const int customIndex = m_primitives[primitiveIndex].m_indices[0];
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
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
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				case 2:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
						decodeVertex16(data16[fetchIndex<4>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				default:
				{
					if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << "Compression method #" << ((getCustomPrimitiveNumTags(primitiveIndex)[0] >> 4) & 3) << " not implemented"; if ( hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499) ) { __debugbreak();; } } else;
				}
				break;
			}
			return count;
		}

		// The AABB the quantized vertices of a primitive are relative to: its leaf in the section tree.
		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (m_primitives[primitiveIndex].getType() == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		// Builds the convex shape of a custom primitive in the buffer.
		__forceinline const hknpShape* decodeCustomPrimitive(int primitiveIndex, hkUint8* buffer, hkcdVertex* vertexBuffer) const
		{
			const hkUint16* header = getCustomPrimitiveNumTags(primitiveIndex);
			hkReal radius;
			if ((header[0] >> 6) & 3)
			{
				radius = reinterpret_cast<const hkHalf*>(&header[2])->getReal();
			}
			else
			{
				radius = m_shape->m_convexRadius;
			}

			hkAabb aabb;
			if (((header[0] >> 4) & 3) == 0)
			{
				aabb.setEmpty();
			}
			else
			{
				getPrimitiveAabb(primitiveIndex, aabb);
			}

			const hkUint16 info = getCustomPrimitiveNumTags(primitiveIndex)[0];
			int numVertices = info >> 8;
			const int shapeType = info & 0xf;
			int numAllocatedVertices = HK_NEXT_MULTIPLE_OF(4, numVertices);
			const hkVector4f& scale = hkVector4f::getConstant<HK_QUADREAL_1>();

			hknpConvexShape* shape;
			hkcdVertex* vertices;
			if (shapeType == CUSTOM_CONVEX)
			{
				hknpConvexShape* convex = new (buffer) hknpConvexShape(numAllocatedVertices, radius, sizeof(hknpConvexShape));
				convex->setMemorySizeAndFlags(0);
				vertices = convex->getVertices();
				shape = convex;
			}
			else
			{
				radius = radius * scale(0);
				shape = 0;
				vertices = vertexBuffer;
			}

			getCustomPrimitiveVertices(primitiveIndex, aabb, numVertices, vertices);

			if (shapeType == CUSTOM_SPHERE)
			{
				hknpSphereShape* sphere = new (buffer) hknpSphereShape(vertices[0], radius);
				sphere->setMemorySizeAndFlags(0);
				shape = sphere;
			}
			else if (shapeType == CUSTOM_CAPSULE)
			{
				hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(vertices[0], vertices[1], radius);
				capsule->setMemorySizeAndFlags(0);
				numVertices = 8;
				numAllocatedVertices = numVertices;
				shape = capsule;
			}

			hkcdVertex* shapeVertices = shape->getVertices();
			for (int i = 0; i < numVertices; ++i)
			{
				shapeVertices[i].mul(scale);
				shapeVertices[i].setInt24W(i);
			}
if (numVertices < numAllocatedVertices)
			{
				const hkLong numUsed = numVertices;
				for (int i = numVertices; i < numAllocatedVertices; ++i)
				{
					shapeVertices[i] = shapeVertices[numUsed - 1];
				}
			}
			return shape;
		}

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* getPrimitiveData(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int lo = 0;
			int hi = m_section->getCount() - 1;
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

		__forceinline void processLeaf(int primitiveIndex)
		{
			const Primitive& primitive = m_primitives[primitiveIndex];
			int numShapes = 1;
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return;
			}

			const hkBool32 isTriangleOrQuad = (type == Primitive::TRIANGLE || type == Primitive::QUAD);
			__declspec(align(16)) hkUint8 shapeBuffer[2048];
			hkcdVertex customVertices[2];
			hkcdVertex vertices[4];
			const hknpShape* shape;
			if (isTriangleOrQuad)
			{
				decodeVertex(primitive.m_indices[0], vertices[0]);
				decodeVertex(primitive.m_indices[1], vertices[1]);
				decodeVertex(primitive.m_indices[2], vertices[2]);
				decodeVertex(primitive.m_indices[3], vertices[3]);
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
				triangle->m_convexRadius = m_shape->m_convexRadius;
				shape = triangle;
				if (type == Primitive::QUAD)
				{
					const hknpShapeKey quadKey = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
					if (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(quadKey >> 1))
					{
						numShapes = 2;
						hkcdVertex* triangleVertices = triangle->getVertices();
						triangleVertices[3] = triangleVertices[0];
					}
				}
			}
			else
			{
				shape = decodeCustomPrimitive(primitiveIndex, shapeBuffer, customVertices);
			}

			const hkUint16 shapeTag = getPrimitiveData(primitiveIndex)->m_value;
			for (int i = 0; i < numShapes; ++i)
			{
				const hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | i;
				const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
				if (mask && !mask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				if (i > 0)
				{
					hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
					triangle->setVertices(vertices[0], vertices[2], vertices[3]);
					triangle->m_convexRadius = m_shape->m_convexRadius;
				}

				hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
				hknpShapeQueryInfo targetShapeInfo(*m_targetShapeInfo);
				targetShapeInfo.m_parentShape = m_shape;
				targetShapeInfo.m_shapeKeyPath.appendSubKey(key, m_mesh->getBitsPerKey());
				targetShapeInfo.m_shapeConvexRadius = shape->m_convexRadius;

				if (m_queryContext->m_shapeTagCodec)
				{
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, targetShapeInfo.m_shapeKeyPath.getKey(), shape, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = m_query->m_shape;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = targetShapeInfo.m_shapeKeyPath.getKey();
						targetInput.m_shape = shape;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, queryInput, targetInput))
						{
							continue;
						}
					}
				}

				if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
				{
					const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(shape);
					hknpShapeUtil::calcScalingParameters(shape->getType(), convex->getVertices(), convex->getNumberOfVertices(),
						hknpShape::ScaleMode(targetShapeInfo.m_shapeScaleMode.val()), &targetShapeInfo.m_shapeScale,
						&targetShapeInfo.m_shapeConvexRadius.ref(), &targetShapeInfo.m_shapeScaleOffset);
				}

				m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, shape, targetShapeFilterData,
					targetShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector, m_startPointCollector);
			}
		}

		void processLeaf(const NodeContext& leaf);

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
		int m_keyShift;
		const void* m_reserved98;
		hkTransformf m_queryToTarget;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		bool m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startPointCollector;
	};
}

// src: PC_PDB_2019 0x1415f6390
void hknpCompressedMeshShapeInternals::ShapeCastQueryBase::processLeaf(const NodeContext& leaf)
{
	processLeaf(leaf.m_node->getData());
}
