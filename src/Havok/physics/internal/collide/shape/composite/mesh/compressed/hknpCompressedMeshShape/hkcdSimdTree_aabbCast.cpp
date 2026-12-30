// Q14: the game's Havok library was built with these switches, which leave the math classes without constructors; kept for the bytes.
// 7272 B with them (exact); without the first 7272 B with 141 bytes differing, without the second 7272 B with 127, without the third 7264 B with 2434.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkcdRay.h"
#include "types/hkRefCountedProperties.h"

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];       // shape key masks, by the number of bits in use
extern const signed char hkcdSimdTreeUtils_Tables_g_orderingTable[64][4]; // child order, by the outcome of the six comparisons

class hknpBody;
class hknpWorld;
class hknpCompressedMeshShapeData;
class hknpCollisionQueryDispatcherBase;
struct hknpBodyId;
struct hknpBodyIdPair;
struct hknpCollisionResult;

// src: PDB 1.10.155
struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED = 0,
		RAY_CAST = 1,
		SHAPE_CAST = 2,
		POINT_QUERY = 3,
		GET_CLOSEST_POINTS = 4,
		QUERY_AABB = 5
	};
};

// src: PDB 1.10.155
struct hknpShapeType
{
	enum Enum
	{
		CONVEX = 0,
		CONVEX_POLYTOPE = 1,
		SPHERE = 2,
		CAPSULE = 3,
		TRIANGLE = 4,
		COMPRESSED_MESH = 5,
		EXTERN_MESH = 6,
		STATIC_COMPOUND = 7,
		DYNAMIC_COMPOUND = 8,
		HEIGHT_FIELD = 9,
		COMPRESSED_HEIGHT_FIELD = 10,
		SCALED_CONVEX = 11,
		MASKED = 12,
		MASKED_COMPOUND = 13,
		LOD = 14,
		DUMMY = 15,
		USER_0 = 16,
		USER_1 = 17,
		USER_2 = 18,
		USER_3 = 19,
		NUM_SHAPE_TYPES = 20,
		INVALID = 21
	};
};

// src: PDB 1.10.155
struct hknpCollisionDispatchType
{
	enum Enum
	{
		NONE = 0,
		CONVEX = 1,
		COMPOSITE = 2,
		DISTANCE_FIELD = 3,
		USER = 4,
		NUM_TYPES = 5
	};
};

// src: PDB 1.10.155 (class and members)
template <typename T>
class hkRelArray
{
public:
	hkUint16 getSize() const { return m_size; }
	T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
	const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
	void _setSize(int size) { m_size = hkUint16(size); }
	void _setOffset(int offset) { m_offset = hkUint16(offset); }

	hkUint16 m_size;
	hkUint16 m_offset;
};

// src: PDB 1.10.155 (class and members)
class hkcdVertex : public hkVector4f
{
public:
	const hkcdVertex& operator=(const hkcdVertex& p) { assign(p); return *this; }
	void assign(const hkVector4f& p) { m_quad = p.m_quad; }
};

// src: PDB 1.10.155 (struct and members)
template <typename STORAGE>
struct hkBitFieldStorage
{
	int getSize() const { return m_numBits; }

	STORAGE m_words;
	int m_numBits;
};

// src: PDB 1.10.155 (class and members)
template <typename STORAGE>
class hkBitFieldBase
{
public:
	int getSize() const { return m_storage.getSize(); }
	int get(int index) const { return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1; }

	STORAGE m_storage;
};

// src: PDB 1.10.155 (class)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >
{
};

// src: PDB 1.10.155 (class and members)
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 1,
		IS_CONVEX_POLYTOPE_SHAPE = 2,
		IS_COMPOSITE_SHAPE = 4,
		IS_HEIGHT_FIELD_SHAPE = 8,
		USE_SINGLE_POINT_MANIFOLD = 0x10,
		IS_INTERIOR_TRIANGLE = 0x20,
		SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 0x40,
		USE_NORMAL_TO_FIND_SUPPORT_PLANE = 0x80,
		USE_SMALL_FACE_INDICES = 0x100,
		NO_GET_SHAPE_KEYS_ON_SPU = 0x200,
		SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
		IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
		IS_QUAD_SHAPE = 0x1000
	};

	enum ScaleMode
	{
		SCALE_SURFACE = 0,
		SCALE_VERTICES = 1
	};

	hknpShape(hknpCollisionDispatchType::Enum dispatchType) { init(dispatchType); }
	virtual ~hknpShape();
	virtual hknpShapeType::Enum getType() const;

	// Q14: the alignment of the shape stands on its first member, as in the shared header, kept for the bytes; 7272 B with it (exact), 7272 B without it with 268 bytes differing
	__declspec(align(16)) hkFlags<FlagsEnum, hkUint16> m_flags;

protected:
	void init(hknpCollisionDispatchType::Enum dispatchType)
	{
		m_properties = 0;
		m_dispatchType = dispatchType;
		m_numShapeKeyBits = 0;
		m_userData = 0;
		m_convexRadius = 0.0f;
		m_flags.clear();
	}

public:
	hkUint8 m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	hkRefCountedProperties* m_properties;
};

// src: PDB 1.10.155 (class and members)
class hknpConvexShape : public hknpShape
{
public:
	virtual ~hknpConvexShape();
	virtual hknpShapeType::Enum getType() const;

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6920 B with plain inline with 6612 bytes differing
	static __forceinline hknpConvexShape* createInPlace(int numVertices, hkReal radius, hkUint8* buffer, int bufferSize, int sizeOfBaseClass)
	{
		hknpConvexShape* convex = new (buffer) hknpConvexShape(numVertices, radius, sizeOfBaseClass);
		convex->setMemorySizeAndFlags(0);
		return convex;
	}

	const hkRelArray<hkcdVertex>& getVertices() const { return m_vertices; }
	hkRelArray<hkcdVertex>& accessVertices() { return m_vertices; }

protected:
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7144 B with plain inline with 6826 bytes differing
	__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		: hknpShape(hknpCollisionDispatchType::CONVEX)
	{
		init(numVertices, radius, sizeOfBaseClass);
	}

	void init(int numVertices, hkReal radius, int sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_SHAPE);
		m_convexRadius = radius;
		m_vertices._setOffset(HK_NEXT_MULTIPLE_OF(16, sizeOfBaseClass) - hkGetByteOffsetInt(this, &m_vertices));
		m_vertices._setSize(numVertices);
	}

public:
	hkRelArray<hkcdVertex> m_vertices;
};

// src: PDB 1.10.155 (class and members)
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	// src: PDB 1.10.155 (struct and members)
	struct Face
	{
		hkUint16 m_firstIndex;
		hkUint8 m_numIndices;
		hkUint8 m_minHalfAngle;
	};

	virtual ~hknpConvexPolytopeShape();
	virtual hknpShapeType::Enum getType() const;

protected:
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7224 B with plain inline with 2056 bytes differing
	__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		: hknpConvexShape(numVertices, radius, sizeOfBaseClass)
	{
		init(numVertices, numFaces, numIndices, sizeOfBaseClass);
	}

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7272 B with plain inline with 3298 bytes differing
	__forceinline void init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass)
	{
		m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE);
		if (numFaces < 256)
		{
			m_flags.orWith(USE_SMALL_FACE_INDICES);
		}

		const int numPaddedFaces = HK_NEXT_MULTIPLE_OF(4, numFaces);
		const hkUint16 verticesOffset = HK_NEXT_MULTIPLE_OF(16, sizeOfBaseClass);
		const hkUint16 planesOffset = hkUint16(HK_NEXT_MULTIPLE_OF(16, verticesOffset + numVertices * sizeof(hkcdVertex)));
		const hkUint16 facesOffset = hkUint16(HK_NEXT_MULTIPLE_OF(16, planesOffset + numPaddedFaces * sizeof(hkVector4f)));
		const hkUint16 indicesOffset = hkUint16(HK_NEXT_MULTIPLE_OF(16, facesOffset + numFaces * sizeof(Face)));

		m_planes._setOffset(planesOffset - hkGetByteOffsetInt(this, &m_planes));
		m_planes._setSize(numPaddedFaces);
		m_faces._setOffset(facesOffset - hkGetByteOffsetInt(this, &m_faces));
		m_faces._setSize(numFaces);
		m_indices._setOffset(indicesOffset - hkGetByteOffsetInt(this, &m_indices));
		m_indices._setSize(numIndices);
	}

public:
	hkRelArray<hkVector4f> m_planes;
	hkRelArray<Face> m_faces;
	hkRelArray<hkUint8> m_indices;
};

// src: PDB 1.10.155 (class and members)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6964 B with plain inline with 6510 bytes differing
	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
	{
		// Q14: no byte of aabbCast needs __restrict on these locals, but without it this helper is 315 bytes, not the 355 of the game's copy
		hkVector4f* __restrict verts = m_vertices.begin();
		hkVector4f* __restrict planes = m_planes.begin();
		hkVector4f normal;
		hkVector4UtilImpl<hkReal>::setNormalOfTriangle(normal, a, b, c);
		const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
		normal.setXYZ_W(normal, -a.dot<3>(normal));
		normal.mul(invNormalLen);
		verts[0] = a;
		verts[1] = b;
		verts[2] = c;
		verts[3] = d;
		verts[0].setInt24W(0);
		verts[1].setInt24W(1);
		verts[2].setInt24W(2);
		verts[3].setInt24W(3);
		planes[0] = normal;
		planes[1].setNeg<4>(normal);
		planes[2] = normal;
		planes[3] = normal;
	}

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6992 B with plain inline with 5147 bytes differing
	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
	{
		// Q14: no byte of aabbCast needs __restrict on these locals, but without it this helper is 310 bytes, not the 349 of the game's copy
		hkVector4f* __restrict verts = m_vertices.begin();
		hkVector4f* __restrict planes = m_planes.begin();
		hkVector4f normal;
		hkVector4UtilImpl<hkReal>::setNormalOfTriangle(normal, a, b, c);
		const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
		normal.setXYZ_W(normal, -a.dot<3>(normal));
		normal.mul(invNormalLen);
		verts[0] = a;
		verts[1] = b;
		verts[2] = c;
		verts[3] = a;
		verts[0].setInt24W(0);
		verts[1].setInt24W(1);
		verts[2].setInt24W(2);
		verts[3].setInt24W(0);
		planes[0] = normal;
		planes[1].setNeg<4>(normal);
		planes[2] = normal;
		planes[3] = normal;
	}

	void convertToSingleTriangle()
	{
		hkcdVertex* verts = m_vertices.begin();
		verts[3] = verts[0];
	}
};

// src: PDB 1.10.155 (class and members)
class hknpSphereShape : public hknpConvexShape
{
public:
	virtual ~hknpSphereShape();
	virtual hknpShapeType::Enum getType() const;

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7132 B with plain inline with 5565 bytes differing
	static __forceinline hknpSphereShape* createInPlace(hkVector4fParameter center, hkReal radius, hkUint8* buffer, int bufferSize)
	{
		hknpSphereShape* sphere = new (buffer) hknpSphereShape(center, radius);
		sphere->setMemorySizeAndFlags(0);
		return sphere;
	}

protected:
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7132 B with plain inline with 5566 bytes differing
	__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		: hknpConvexShape(4, radius, sizeof(hknpSphereShape))
	{
		init(center);
	}

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7208 B with plain inline with 4539 bytes differing
	__forceinline void init(hkVector4fParameter center)
	{
		m_flags = hkUint16(IS_CONVEX_SHAPE | USE_SINGLE_POINT_MANIFOLD | USE_SMALL_FACE_INDICES);
		// Q14: no byte of aabbCast needs __restrict on this local, but without it this helper is 76 bytes, not the 67 of the game's copy
		hkVector4f* __restrict vertices = m_vertices.begin();
		vertices[0] = center;
		vertices[1] = center;
		vertices[2] = center;
		vertices[3] = center;
		vertices[0].setInt24W(0);
		vertices[1].setInt24W(0);
		vertices[2].setInt24W(0);
		vertices[3].setInt24W(0);
	}
};

// src: PDB 1.10.155 (class and members)
class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
	virtual ~hknpCapsuleShape();
	virtual hknpShapeType::Enum getType() const;

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7176 B with plain inline with 2054 bytes differing
	static __forceinline hknpCapsuleShape* createInPlace(hkVector4fParameter posA, hkVector4fParameter posB, hkReal radius, hkUint8* buffer, int bufferSize)
	{
		hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(posA, posB, radius);
		capsule->setMemorySizeAndFlags(0);
		return capsule;
	}

protected:
	void init(const hkVector4f& a, const hkVector4f& b);

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7176 B with plain inline with 2046 bytes differing
	__forceinline hknpCapsuleShape(hkVector4fParameter posA, hkVector4fParameter posB, hkReal radius)
		: hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
	{
		init(posA, posB);
	}

public:
	hkVector4f m_a;
	hkVector4f m_b;
};

// src: PDB 1.10.155 (class and members)
template <typename T>
class hknpSparseCompactMap
{
public:
	hkUint32 m_secondaryKeyMask;
	hkUint32 m_sencondaryKeyBits;
	hkArray<hkUint16, hkContainerHeapAllocator> m_primaryKeyToIndex;
	hkArray<T, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

// src: PDB 1.10.155 (class and members)
class hknpCompositeShape : public hknpShape
{
public:
	hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
	hkUint32 m_shapeTagCodecInfo;
};

// src: PDB 1.10.155 (class and members)
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7240 B with plain inline with 4511 bytes differing
	__forceinline hkBool32 isTrianglePartOfQuad(hkUint32 primitiveKey) const
	{
		return m_quadIsFlat.getSize() && m_quadIsFlat.get(primitiveKey >> 1);
	}

	hknpCompressedMeshShapeData* m_data;
	hkBitField m_quadIsFlat;
	hkBitField m_triangleIsInterior;
	int m_numTriangles;
	int m_numConvexShapes;
};

// src: PDB 1.10.155 (struct and members)
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
	enum Preset { INVALID = 0xffff, PRESET_DEFAULT = 0 };
	hknpMaterialId(Preset preset) { m_value = (hkUint16)preset; }
	hknpMaterialId() {}
	hknpMaterialId(const hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(handle) {}
};

// src: PDB 1.10.155 (struct and members)
struct hknpQueryFilterData
{
	hknpQueryFilterData()
	{
		m_materialId = hknpMaterialId::invalid();
		m_collisionFilterInfo = 0;
		m_userData = 0;
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeKeyPath
{
	hknpShapeKeyPath() { reset(); }
	void reset() { m_key = 0xffffffff; m_size = 0; }
	void appendSubKey(hkUint32 subkey, int sizeInBits)
	{
		m_key = makeKey(subkey, sizeInBits);
		m_size += sizeInBits;
	}
	hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
	{
		const int size = m_size + sizeInBits;
		hkUint32 maskedOldKey = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
		hkUint32 shiftedSubkey = ((subkey + 1) << (8 * sizeof(hkUint32) - size)) - 1;
		return shiftedSubkey | maskedOldKey;
	}
	hkUint32 getKey() const { return m_key; }

	hkUint32 m_key;
	int m_size;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeKeyMask : public hkBaseObject
{
	virtual void setShapeKeyEnabled(hkUint32 key, bool enabled) = 0;
	virtual bool commitChanges() = 0;
	virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
	virtual int calcSize() const = 0;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeQueryInfo
{
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7168 B with plain inline with 6690 bytes differing
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo* source) { setFromInfo(*source); }

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7164 B with plain inline with 6549 bytes differing
	__forceinline void setFromInfo(const hknpShapeQueryInfo& source)
	{
		m_body = source.m_body;
		m_rootShape = source.m_rootShape;
		m_parentShape = source.m_parentShape;
		m_shapeKeyPath = source.m_shapeKeyPath;
		m_shapeToWorld = source.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = source.m_shapeIsScaled;
		m_shapeScaleMode = source.m_shapeScaleMode;
		m_shapeScale = source.m_shapeScale;
		m_shapeScaleOffset = source.m_shapeScaleOffset;
		m_shapeConvexRadius = source.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<hkReal> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

// src: PDB 1.10.155 (class and members)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
	enum Type { TYPE_NULL = 0, TYPE_MATERIAL_PALETTE = 1, TYPE_UFM = 2, TYPE_USER = 3 };

	virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* shape, hknpQueryFilterData* filterData) const;
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData) const = 0;

	hkEnum<Type, hkUint8> m_type;
};

// src: PDB 1.10.155 (class and members)
class hknpCollisionFilter : public hkReferencedObject
{
public:
	enum Type { TYPE_UNKNOWN = 0, TYPE_CONSTRAINT = 1, TYPE_GROUP = 2, TYPE_PAIR = 3, TYPE_USER = 4 };

	// src: PDB 1.10.155 (struct and members)
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		const hknpBody* m_body;
		const hknpShape* m_rootShape;
		const hknpShape* m_parentShape;
		hkUint32 m_shapeKey;
		const hknpShape* m_shape;
	};

	virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hkUint8 layer) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& filterData, const hknpBody& body) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;

	hkEnum<Type, hkUint8> m_type;
};

// src: PDB 1.10.155 (class and members)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual ~hknpCollisionQueryCollector();
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
	virtual bool hasHit() const = 0;
	virtual int getNumHits() const = 0;
	virtual const hknpCollisionResult* getHits() const = 0;

	const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (struct and members)
struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	hkUint32 m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (struct and members)
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkUint8 m_levelOfDetail;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkcdRay m_ray;
	hkPadSpu<hkReal> m_accuracy;
	hkPadSpu<hkReal> m_startTolerance;
	hkPadSpu<hkReal> m_hitTolerance;
	hkPadSpu<const hknpBody*> m_body;
};

// src: PDB 1.10.155 (class and member)
class hknpCollisionQueryDispatcherBase
{
public:
	void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeUtil
{
	// __restrict in the parameter lists here and below is part of the names of the game's copies of these helpers
	static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices, hknpShape::ScaleMode mode, hkVector4f* __restrict scale, hkReal* __restrict radius, hkVector4f* __restrict offset);

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7200 B with plain inline with 6817 bytes differing
	static __forceinline void calcScalingParameters(const hknpConvexShape& convexShape, hknpShape::ScaleMode mode, hkVector4f* __restrict scaleInOut, hkReal* __restrict radiusInOut, hkVector4f* __restrict offsetOut)
	{
		const hkRelArray<hkcdVertex>& vertices = convexShape.getVertices();
		calcScalingParameters(convexShape.getType(), vertices.begin(), vertices.getSize(), mode, scaleInOut, radiusInOut, offsetOut);
	}
};

namespace hkcdStaticTree
{
	// src: PDB 1.10.155 (struct and members)
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parentAabb, const Codec3Axis& codec, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	// src: PDB 1.10.155 (struct and members)
	struct Codec3Axis4 : public Codec3Axis
	{
		hkBool32 isInternal() const { return m_data & 1; }
		int getData() const { return m_data >> 1; }
		int getDelta() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// src: PDB 1.10.155 (struct and members)
	struct Codec3Axis5 : public Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename NODE>
	class DynamicStorage
	{
	public:
		const NODE* getNode(int index, bool) const { return &m_nodes[index]; }

		hkArray<NODE, hkContainerHeapAllocator> m_nodes;
	};

	// src: PDB 1.10.155 (class)
	class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};

	// src: PDB 1.10.155 (class)
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	// src: PDB 1.10.155 (class and members)
	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		int findLeafByValue(int value) const
		{
			for (int i = 0; i < this->m_nodes.getSize(); ++i)
			{
				if (!this->m_nodes[i].isInternal())
				{
					if (value == this->m_nodes[i].getData())
					{
						return i;
					}
				}
			}
			return -1;
		}
		void getDomain(hkAabb& aabb) const { aabb = m_domain; }

		void getNodeAabb(int node, hkAabb& aabb) const
		{
			hkAabb currentAabb;
			int currentNode = 0;
			getDomain(currentAabb);
			while (currentNode != node)
			{
				hkAabb childAabb;
				const int childrenIndex[2] = { currentNode + 1, currentNode + this->getNode(currentNode, true)->getDelta() };
				Codec3Axis::unpack(currentAabb, *this->getNode(childrenIndex[node >= childrenIndex[1]], true), childAabb);
				currentNode = childrenIndex[node >= childrenIndex[1]];
				currentAabb = childAabb;
			}
			aabb = currentAabb;
		}

		hkAabb m_domain;
	};
}

// src: PDB 1.10.155 (struct and members)
struct hknpCompressedMeshShapeTreeDataRunData
{
	operator hkUint16() const { return m_data; }

	hkUint16 m_data;
};

// The static invBitScalesBuffer of VertexCODEC<hkUint32, 11, 11>::setupParameters and of VertexCODEC<hkUint16, 5, 5>::setupParameters.
// The shared map has no name for them, so each stands under its address.
// Q14: the 16-byte alignment is kept for the bytes; 7272 B with it on both (exact), 7272 B without it with 186 bytes differing.
extern __declspec(align(16)) hkReal hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint[4];
extern __declspec(align(16)) hkReal hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort[4];

// src: PDB 1.10.155 (struct and members)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	enum CompressionMode
	{
		CM_GLOBAL = 0,
		CM_LOCAL_4 = 1,
		CM_LOCAL_2 = 2,
		CM_AUTO = 3
	};

	// src: PDB 1.10.155 (struct and members)
	struct CodecParameters
	{
		CodecParameters() { m_origin.setZero(); m_scale.setZero(); }
		void load(const hkReal data[6])
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(data);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(data + 3);
			m_scale.zeroComponent<3>();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	// src: PDB 1.10.155 (struct and members)
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum { BITS_Z = 8 * sizeof(T) - BITS_X - BITS_Y };

		static void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			const hkReal* invBitScalesBuffer = sizeof(T) == sizeof(hkUint16) ? hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort : hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;
			hkVector4f invBitScales = *(hkVector4f*)&invBitScalesBuffer[0];
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			config.m_scale.mul(invBitScales);
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6692 B with plain inline with 6257 bytes differing
		static __forceinline void decode(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			// Q14: the three masks are 16-byte aligned, kept for the bytes; 7272 B with it (exact), 7336 B without it with 2660 bytes differing
			static __declspec(align(16)) const hkUint32 maskX[4] = { (1 << BITS_X) - 1, 0, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, (1 << BITS_Y) - 1, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, (1 << BITS_Z) - 1, 0 };

			hkVector4f rv;
			if (sizeof(T) == sizeof(hkUint32))
			{
				hkIntVector a; a.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<22>(a); z.setBroadcast<0>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight32<11>(a); y.setBroadcast<0>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(a, reinterpret_cast<const hkIntVector&>(maskX));
				hkIntVector iv;
				iv.setOr(x, z); iv.setOr(iv, y);
				iv.convertS32ToF32(rv);
			}
			else if (sizeof(T) == sizeof(hkUint64))
			{
				hkIntVector a; a.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector y; y.setShiftRight128<2>(a); y.setShiftRight32<5>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector z; z.setShiftRight32<10>(a); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector x; x.setAnd(a, reinterpret_cast<const hkIntVector&>(maskX));
				hkIntVector iv;
				iv.setOr(x, z); iv.setOr(iv, y);
				iv.convertS32ToF32(rv);
			}
			else
			{
				hkIntVector iv;
				iv.set(int(vertex & ((1 << BITS_X) - 1)), int((vertex >> BITS_X) & ((1 << BITS_Y) - 1)), int(vertex >> (BITS_X + BITS_Y)), 0);
				iv.convertS32ToF32(rv);
			}
			output.setAddMul(config.m_origin, rv, config.m_scale);
		}
	};

	// src: PDB 1.10.155 (struct and members)
	template <typename VALUE_TYPE>
	struct PrimitiveDataRunBase
	{
		const VALUE_TYPE& getValue() const { return m_value; }
		int getIndex() const { return m_index; }
		int getCount() const { return m_count; }

		VALUE_TYPE m_value;
		hkUint8 m_index;
		hkUint8 m_count;
	};

	// src: PDB 1.10.155 (struct and members)
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		// src: PDB 1.10.155 (struct and members)
		struct SharedVertices
		{
			hkUint32 getFirstShared() const { return m_data >> 8; }
			hkUint32 getFirstLocal() const { return m_data & 0xff; }

			hkUint32 m_data;
		};

		// src: PDB 1.10.155 (struct and members)
		struct Primitives
		{
			hkUint32 getFirst() const { return m_data >> 8; }

			hkUint32 m_data;
		};

		// src: PDB 1.10.155 (struct and members)
		struct DataRuns
		{
			hkUint32 getFirst() const { return m_data >> 8; }
			hkUint32 getCount() const { return m_data & 0xff; }

			hkUint32 m_data;
		};

		hkReal m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	// src: PDB 1.10.155 (struct and members)
	struct Primitive
	{
		enum Type
		{
			INVALID = 0,
			TRIANGLE = 1,
			QUAD = 2,
			CUSTOM = 3,
			NUM_TYPES = 4
		};

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7228 B with plain inline with 5538 bytes differing
		static __forceinline Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}
		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7164 B with plain inline with 5477 bytes differing
		__forceinline Type getType() const { return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]); }

		hkUint8 m_indices[4];
	};

	// src: PDB 1.10.155 (struct and members)
	struct ExpandedPrimitiveKey
	{
		ExpandedPrimitiveKey(hkUint32 primitiveKey) { setPrimitiveKey(primitiveKey); }
		void setPrimitiveKey(hkUint32 primitiveKey)
		{
			m_section = primitiveKey >> 8;
			m_primitive = (primitiveKey >> 1) & 0x7f;
			m_triangle = primitiveKey & 1;
		}

		int m_section;
		int m_primitive;
		int m_triangle;
	};

	template <typename T, typename STORAGE>
	static int fetchIndex(int i)
	{
		const int count = sizeof(STORAGE) / sizeof(T);
		return (i & ~(count - 1)) + (count - 1) - (i & (count - 1));
	}

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

// src: PDB 1.10.155 (struct)
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};

// src: PDB 1.10.155 (struct)
template <typename PACKED, typename SHARED, int BITS_PACKED, int BITS_SHARED>
struct hkcdStaticMeshTreeCommonConfig
{
	typedef PACKED PackedVertex;
	typedef SHARED SharedVertex;
	typedef hkcdStaticMeshTreeBase::VertexCODEC<PACKED, BITS_PACKED, BITS_PACKED> PackedVertexCodec;
	typedef hkcdStaticMeshTreeBase::VertexCODEC<SHARED, BITS_SHARED, BITS_SHARED> SharedVertexCodec;
};

// src: PDB 1.10.155 (struct and members)
template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	typedef typename CONFIG::PackedVertex PackedVertex;
	typedef typename CONFIG::SharedVertex SharedVertex;

	// src: PDB 1.10.155 (struct and members)
	struct Decoder
	{
		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6992 B with plain inline with 5559 bytes differing
		__forceinline void setSection(int section, bool requireSectionTree)
		{
			if (section != m_sectionIndex || (requireSectionTree && m_nodeSectionIndex != section))
			{
				m_section = &m_mesh->m_sections[section];
				m_nodeSectionIndex = section;
				m_sectionIndex = section;
				m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
				m_sharedVertices = m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
				m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
				m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
				m_packedParms.load(m_section->m_codecParms);
				m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
			}
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6516 B with plain inline with 6121 bytes differing
		__forceinline void decodeVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				CONFIG::SharedVertexCodec::decode(m_sharedParms, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				CONFIG::PackedVertexCodec::decode(m_packedParms, m_packedVertices[localIndex], vertexOut);
			}
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6496 B with plain inline with 6121 bytes differing
		__forceinline int decodePrimitive(int localIndex, hkVector4f* __restrict verticesOut) const
		{
			const Primitive& primitive = m_primitives[localIndex];
			decodeVertex(primitive.m_indices[0], verticesOut[0]);
			decodeVertex(primitive.m_indices[1], verticesOut[1]);
			decodeVertex(primitive.m_indices[2], verticesOut[2]);
			decodeVertex(primitive.m_indices[3], verticesOut[3]);
			return primitive.m_indices[2] != primitive.m_indices[3] ? 2 : 1;
		}

		const Primitive* getPrimitive(int localIndex) const { return &m_primitives[localIndex]; }
		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7200 B with plain inline with 5573 bytes differing
		__forceinline typename Primitive::Type getPrimitiveType(int localIndex) const { return getPrimitive(localIndex)->getType(); }
		hkUint32 getPrimitiveKey(int localIndex, int triangle) const
		{
			return (hkUint32(m_sectionIndex) << 8) | (localIndex << 1) | triangle;
		}

		int getCustomPrimitiveType(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] & 0xf; }
		CompressionMode getCustomPrimitiveCompressionMode(int localIndex) const { return CompressionMode((m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 4) & 3); }
		int getCustomPrimitiveNumTags(int localIndex) const { return (m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 6) & 3; }
		int getCustomPrimitiveNumVertices(int localIndex) const { return m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0]] >> 8; }

		template <typename T>
		const T& getCustomPrimitiveTag(int localIndex, int tagIndex) const
		{
			return reinterpret_cast<const T&>(m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 2 + tagIndex]);
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6292 B with plain inline with 5955 bytes differing
		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkVector4f* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(parms, inputs[fetchIndex<T, SharedVertex>(i)], verticesOut[i]);
				CODEC::decode(parms, inputs[fetchIndex<T, SharedVertex>(i + 1)], verticesOut[i + 1]);
			}
			for (; i < numVertices; ++i)
			{
				CODEC::decode(parms, inputs[fetchIndex<T, SharedVertex>(i)], verticesOut[i]);
			}
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 5760 B with plain inline with 5421 bytes differing
		__forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int numVertices = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
			const hkUint16 firstShared = m_sharedVerticesIndex[m_primitives[localIndex].m_indices[0] + 1];
			switch (getCustomPrimitiveCompressionMode(localIndex))
			{
			case CM_GLOBAL:
				decompressCustomPrimitiveVertices<VertexCODEC<hkUint64, 21, 21>, hkUint64>(m_sharedParms, numVertices, m_sharedVertices + firstShared, verticesOut);
				break;
			case CM_LOCAL_4:
				{
					CodecParameters codecParameters;
					VertexCODEC<hkUint32, 11, 11>::setupParameters(aabb, codecParameters);
					decompressCustomPrimitiveVertices<VertexCODEC<hkUint32, 11, 11>, hkUint32>(codecParameters, numVertices, reinterpret_cast<const hkUint32*>(m_sharedVertices + firstShared), verticesOut);
				}
				break;
			case CM_LOCAL_2:
				{
					CodecParameters codecParameters;
					VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, codecParameters);
					decompressCustomPrimitiveVertices<VertexCODEC<hkUint16, 5, 5>, hkUint16>(codecParameters, numVertices, reinterpret_cast<const hkUint16*>(m_sharedVertices + firstShared), verticesOut);
				}
				break;
			default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 0x1f3))
					{
						__debugbreak();
					}
				}
			}
			return numVertices;
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7088 B with plain inline with 6545 bytes differing
		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const
		{
			const DATARUN* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRunData* data = 0;
			int searchBounds[2] = { 0, int(m_section->m_dataRuns.getCount()) - 1 };
			for (;;)
			{
				const int count = searchBounds[1] - searchBounds[0] + 1;
				if (count > 4)
				{
					const int midPoint = (searchBounds[0] + searchBounds[1]) >> 1;
					const int delta = localIndex - runs[midPoint].getIndex();
					if (delta >= 0)
					{
						if (delta < runs[midPoint].getCount())
						{
							data = &runs[midPoint].getValue();
							break;
						}
						searchBounds[0] = midPoint + 1;
					}
					else
					{
						searchBounds[1] = midPoint;
					}
				}
				else
				{
					runs += searchBounds[0];
					for (int i = 0; i < count; ++i, ++runs)
					{
						const int delta = localIndex - runs->getIndex();
						if (delta >= 0 && delta < runs->getCount())
						{
							data = &runs->getValue();
							break;
						}
					}
					break;
				}
			}
			return *data;
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7204 B with plain inline with 5878 bytes differing
		__forceinline void getPrimitiveAabb(int localIndex, hkAabb& aabbOut) const
		{
			if (getPrimitiveType(localIndex) == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[localIndex].m_indices[1], aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(localIndex), aabbOut);
			}
		}

		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const PackedVertex* m_packedVertices;
		const SharedVertex* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATARUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
	};

	// src: PDB 1.10.155 (struct and member)
	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<PackedVertex, hkContainerHeapAllocator> m_packedVertices;
	hkArray<SharedVertex, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DATARUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

// src: PDB 1.10.155 (struct)
struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

// src: PDB 1.10.155 (struct and members)
struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
	enum CustomPrimitiveType
	{
		CUSTOM_PRIMITIVE_SPHERE = 0,
		CUSTOM_PRIMITIVE_CAPSULE = 1,
		CUSTOM_PRIMITIVE_CONVEX = 2,
		NUM_CUSTOM_PRIMITIVE_TYPES = 3
	};

	// src: PDB 1.10.155 (union and members)
	union F32I32
	{
		hkReal m_f32;
		int m_i32;
	};

	static hkReal decode16(const hkInt16& valueI16)
	{
		F32I32 value;
		value.m_i32 = int(valueI16) << 16;
		return value.m_f32;
	}

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7240 B with plain inline with 4511 bytes differing
	static __forceinline hkBool32 isTrianglePartOfQuad(const hknpCompressedMeshShape* shape, hkUint32 primitiveKey)
	{
		return shape->isTrianglePartOfQuad(primitiveKey);
	}

	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 4656 B with plain inline with 4474 bytes differing
	__forceinline hknpConvexShape* decodeCustomPrimitive(hknpCompressedMeshShapeTree::Decoder& decoder, int primitiveIndex, hkVector4fParameter scale, hkUint8* buffer, int bufferSize) const
	{
		hkReal convexRadius;
		if (decoder.getCustomPrimitiveNumTags(primitiveIndex))
		{
			convexRadius = decode16(decoder.getCustomPrimitiveTag<hkInt16>(primitiveIndex, 0));
		}
		else
		{
			convexRadius = m_convexRadius;
		}

		hkAabb aabb;
		if (decoder.getCustomPrimitiveCompressionMode(primitiveIndex) == hkcdStaticMeshTreeBase::CM_GLOBAL)
		{
			aabb.setEmpty();
		}
		else
		{
			decoder.getPrimitiveAabb(primitiveIndex, aabb);
		}

		int numVertices = decoder.getCustomPrimitiveNumVertices(primitiveIndex);
		int numVerticesPadded = HK_NEXT_MULTIPLE_OF(4, numVertices);
		const int primitiveType = decoder.getCustomPrimitiveType(primitiveIndex);

		hknpConvexShape* convexShape;
		hkcdVertex vertexBuffer[2];
		hkcdVertex* vertices;
		if (primitiveType == CUSTOM_PRIMITIVE_CONVEX)
		{
			convexShape = hknpConvexShape::createInPlace(numVerticesPadded, convexRadius, buffer, bufferSize, sizeof(hknpConvexShape));
			vertices = convexShape->accessVertices().begin();
		}
		else
		{
			convexShape = 0;
			convexRadius *= scale(0);
			vertices = vertexBuffer;
		}

		decoder.getCustomPrimitiveVertices(primitiveIndex, aabb, vertices, numVertices);

		if (primitiveType == CUSTOM_PRIMITIVE_SPHERE)
		{
			convexShape = hknpSphereShape::createInPlace(vertices[0], convexRadius, buffer, bufferSize);
		}
		else if (primitiveType == CUSTOM_PRIMITIVE_CAPSULE)
		{
			convexShape = hknpCapsuleShape::createInPlace(vertices[0], vertices[1], convexRadius, buffer, bufferSize);
			numVertices = numVerticesPadded = 8;
		}

		vertices = convexShape->accessVertices().begin();
		for (int i = 0; i < numVertices; ++i)
		{
			vertices[i].mul(scale);
			vertices[i].setInt24W(i);
		}
		for (int i = numVertices; i < numVerticesPadded; ++i)
		{
			vertices[i] = vertices[numVertices - 1];
		}
		return convexShape;
	}

	// src: PDB 1.10.155 (struct and members)
	struct KeyMask : public hknpShapeKeyMask
	{
		const hknpCompressedMeshShape* m_shape;
		hkArray<hkUint32, hkContainerHeapAllocator> m_filter;
	};

	// src: PDB 1.10.155 (struct and members)
	struct BaseUnaryQuery : public hknpCompressedMeshShapeTree::BaseUnaryQuery
	{
		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 7248 B with plain inline with 1712 bytes differing
		__forceinline bool filterPrimitiveKey(const hknpShapeKeyMask* mask, hkUint32 key) const
		{
			return !mask || mask->isShapeKeyEnabled(key << m_bitsShift);
		}

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6964 B with plain inline with 5717 bytes differing
		__forceinline int prepareSimdTreeLeaf(hkUint32 key, hkAabb* leafAabb)
		{
			hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(key);
			m_decoder.setSection(expKey.m_section, true);
			if (leafAabb)
			{
				if (m_decoder.getPrimitiveType(expKey.m_primitive) == hkcdStaticMeshTreeBase::Primitive::CUSTOM)
				{
					m_decoder.getPrimitiveAabb(expKey.m_primitive, *leafAabb);
				}
				else
				{
					leafAabb->setEmpty();
				}
			}
			return expKey.m_primitive;
		}

		int m_bitsShift;
		const KeyMask* m_mask;
	};

	// src: PDB 1.10.155 (struct and members)
	struct ShapeCastQueryBase : public BaseUnaryQuery
	{
		hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }

		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 1788 B with plain inline with 1726 bytes differing
		__forceinline void processLeaf(const int primitiveIndex)
		{
			hkcdStaticMeshTreeBase::Primitive::Type pType = m_decoder.getPrimitiveType(primitiveIndex);
			if (pType == hkcdStaticMeshTreeBase::Primitive::INVALID)
			{
				return;
			}

			hkBool32 isTriangleOrQuad = (pType == hkcdStaticMeshTreeBase::Primitive::TRIANGLE || pType == hkcdStaticMeshTreeBase::Primitive::QUAD);

			hknpConvexShape* targetShape;
			hkVector4f vertices[4];
			int numKeys = 1;
			hkUint8 shapeBuffer[2048];

			if (isTriangleOrQuad)
			{
				m_decoder.decodePrimitive(primitiveIndex, vertices);

				hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
				targetTriangleShape->_setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
				targetTriangleShape->m_convexRadius = m_targetShape->m_convexRadius;
				targetShape = targetTriangleShape;

				if (pType == hkcdStaticMeshTreeBase::Primitive::QUAD)
				{
					hkUint32 primitiveKey = m_decoder.getPrimitiveKey(primitiveIndex, 0);
					const hknpCompressedMeshShape* cmpShape = static_cast<const hknpCompressedMeshShape*>(m_targetShape);
					if (!isTrianglePartOfQuad(cmpShape, primitiveKey))
					{
						targetTriangleShape->convertToSingleTriangle();
						numKeys = 2;
					}
				}
			}
			else
			{
				const hkVector4f& scale = hkVector4f::getConstant<HK_QUADREAL_1>();
				targetShape = static_cast<const hknpCompressedMeshShapeInternals*>(m_targetShape)->decodeCustomPrimitive(m_decoder, primitiveIndex, scale, shapeBuffer, sizeof(shapeBuffer));
			}

			const hkUint16 targetShapeTag = m_decoder.getPrimitiveData(primitiveIndex);
			for (int i = 0; i < numKeys; ++i)
			{
				hkUint32 primitiveKey = m_decoder.getPrimitiveKey(primitiveIndex, i);
				if (!filterPrimitiveKey(m_targetShapeInfo->m_shapeKeyMask, primitiveKey))
				{
					continue;
				}

				if (i > 0)
				{
					hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
					targetTriangleShape->_setVertices(vertices[0], vertices[2], vertices[3]);
					targetTriangleShape->m_convexRadius = m_targetShape->m_convexRadius;
				}

				hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

				hknpShapeQueryInfo targetChildShapeInfo(m_targetShapeInfo);
				targetChildShapeInfo.m_parentShape = m_targetShape;
				targetChildShapeInfo.m_shapeKeyPath.appendSubKey(primitiveKey, m_decoder.m_mesh->m_bitsPerKey);
				targetChildShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;

				if (m_queryContext->m_shapeTagCodec)
				{
					m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_targetShape, targetChildShapeInfo.m_shapeKeyPath.getKey(), targetShape, &targetChildShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput shapeFilterInputA;
						shapeFilterInputA.m_filterData = m_query->m_filterData;
						shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
						shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
						shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
						shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						shapeFilterInputA.m_shape = m_query->m_shape;

						hknpCollisionFilter::FilterInput shapeFilterInputB;
						shapeFilterInputB.m_filterData = targetChildShapeFilterData;
						shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
						shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
						shapeFilterInputB.m_parentShape = m_targetShape;
						shapeFilterInputB.m_shapeKey = targetChildShapeInfo.m_shapeKeyPath.getKey();
						shapeFilterInputB.m_shape = targetShape;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB))
						{
							continue;
						}
					}
				}

				if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
				{
					hknpShapeUtil::calcScalingParameters(*targetShape, hknpShape::ScaleMode(hkUint32(targetChildShapeInfo.m_shapeScaleMode)), &targetChildShapeInfo.m_shapeScale, &targetChildShapeInfo.m_shapeConvexRadius.ref(), &targetChildShapeInfo.m_shapeScaleOffset);
				}

				m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, targetShape, targetChildShapeFilterData, targetChildShapeInfo, m_queryToMesh, m_queryAndTargetSwapped, m_collector, m_startCollector);
			}
		}

		hkTransformf m_queryToMesh;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompositeShape* m_targetShape;
		bool m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startCollector;
	};

	// src: PDB 1.10.155 (struct and members)
	struct ShapeCastQueryUnscaled : public ShapeCastQueryBase
	{
		// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 1548 B with plain inline with 1485 bytes differing
		__forceinline bool processSimdTreeLeaf(hkUint32 key, const hkcdRay&, hkVector4fParameter halfExtents)
		{
			const int primitiveIndex = prepareSimdTreeLeaf(key, 0);
			processLeaf(primitiveIndex);
			return m_collector->hasHit();
		}
	};
};

// src: PDB 1.10.155 (struct and members)
struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;
};

// src: PDB 1.10.155 (struct and members)
struct hkcdSimdTree : public hkBaseObject
{
	// src: PDB 1.10.155 (struct and members)
	struct Node : public hkcdFourAabb
	{
		template <int INDEX>
		hkUint32 getChildData() const { return m_data[INDEX]; }
		hkUint32 getChildData(int index) const { return m_data[index]; }

		hkUint32 m_data[4];
	};

	// src: PDB 1.10.155 (struct and members)
	struct TransposedPoint
	{
		TransposedPoint(hkVector4fParameter point) { splat(point); }
		void splat(hkVector4fParameter point)
		{
			m_x.setBroadcast<0>(point);
			m_y.setBroadcast<1>(point);
			m_z.setBroadcast<2>(point);
		}

		hkVector4f m_x;
		hkVector4f m_y;
		hkVector4f m_z;
	};

	template <typename QUERY>
	void aabbCast(const hkcdRay& ray, const hkVector4f& halfExtents, QUERY& query, bool stopAtFirstHit, hkUint32 root) const;

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
	// src: PDB 1.10.155 (function and parameter names)
	inline int sortVector(hkVector4fParameter xyzw)
	{
		hkVector4f yzwx; yzwx.setPermutation<hkVectorPermutation::YZWX>(xyzw);
		hkVector4f zwxy; zwxy.setPermutation<hkVectorPermutation::ZWXY>(xyzw);
		hkVector4f wxyz; wxyz.setPermutation<hkVectorPermutation::WXYZ>(xyzw);
		const int m0 = xyzw.less(yzwx).getMask() & 7;
		const int m1 = xyzw.less(zwxy).getMask() & 3;
		const int m2 = xyzw.less(wxyz).getMask() & 1;
		return m0 | (m1 << 3) | (m2 << 5);
	}

	// src: PDB 1.10.155 (function and parameter names)
	template <int CHILD_A, int CHILD_B>
	inline hkUint32 sortPushTwo(hkVector4fParameter fractions, hkUint32*& stack, const hkcdSimdTree::Node* node)
	{
		if (fractions(CHILD_A) < fractions(CHILD_B))
		{
			*stack++ = node->getChildData<CHILD_B>();
			return node->getChildData<CHILD_A>();
		}
		else
		{
			*stack++ = node->getChildData<CHILD_A>();
			return node->getChildData<CHILD_B>();
		}
	}

	// src: PDB 1.10.155 (function and parameter names)
	// Q14: forced inline, kept for the carried copy of the sortPush below and not for aabbCast (7272 B, exact, either way); without it that copy is 540 B, the game's is 616 B
	template <int MASK>
	__forceinline hkUint32 sortPush(hkVector4fParameter fractions, hkUint32*& stack, const hkcdSimdTree::Node* node)
	{
		switch (MASK)
		{
		case 1: return node->getChildData<0>();
		case 2: return node->getChildData<1>();
		case 4: return node->getChildData<2>();
		case 8: return node->getChildData<3>();
		case 3: return sortPushTwo<0, 1>(fractions, stack, node);
		case 5: return sortPushTwo<0, 2>(fractions, stack, node);
		case 9: return sortPushTwo<0, 3>(fractions, stack, node);
		case 6: return sortPushTwo<1, 2>(fractions, stack, node);
		case 10: return sortPushTwo<1, 3>(fractions, stack, node);
		case 12: return sortPushTwo<2, 3>(fractions, stack, node);
		default:
			{
				const signed char* order = hkcdSimdTreeUtils_Tables_g_orderingTable[sortVector(fractions)];
				const int count = ((MASK & 1) ? 1 : 0) + ((MASK & 2) ? 1 : 0) + ((MASK & 4) ? 1 : 0) + ((MASK & 8) ? 1 : 0);
				if (count > 3) { *stack++ = node->getChildData(order[3]); }
				if (count > 2) { *stack++ = node->getChildData(order[2]); }
				if (count > 1) { *stack++ = node->getChildData(order[1]); }
				return node->getChildData(order[0]);
			}
		}
	}

	// src: PDB 1.10.155 (function and parameter names)
	// Q14: forced inline, kept for the bytes; 7272 B with it (exact), 6415 B with plain inline with 6195 bytes differing
	__forceinline hkUint32 sortPush(hkVector4fParameter fractions, int mask, hkUint32*& stack, const hkcdSimdTree::Node* node)
	{
		switch (mask)
		{
		case 1: return sortPush<1>(fractions, stack, node);
		case 2: return sortPush<2>(fractions, stack, node);
		case 3: return sortPush<3>(fractions, stack, node);
		case 4: return sortPush<4>(fractions, stack, node);
		case 5: return sortPush<5>(fractions, stack, node);
		case 6: return sortPush<6>(fractions, stack, node);
		case 7: return sortPush<7>(fractions, stack, node);
		case 8: return sortPush<8>(fractions, stack, node);
		case 9: return sortPush<9>(fractions, stack, node);
		case 10: return sortPush<10>(fractions, stack, node);
		case 11: return sortPush<11>(fractions, stack, node);
		case 12: return sortPush<12>(fractions, stack, node);
		case 13: return sortPush<13>(fractions, stack, node);
		case 14: return sortPush<14>(fractions, stack, node);
		default: return sortPush<15>(fractions, stack, node);
		}
	}

	// src: PDB 1.10.155 (function and parameter names)
	inline hkVector4fComparison rayCastFourAabbs(const hkcdRay& ray, const hkcdSimdTree::TransposedPoint& orgT, const hkcdSimdTree::TransposedPoint& invDirT, hkVector4fParameter fractionsIn, const hkcdFourAabb* node, hkVector4f* __restrict fractionsOut)
	{
		hkVector4f lx; lx.setSub(node->m_lx, orgT.m_x);
		hkVector4f hx; hx.setSub(node->m_hx, orgT.m_x);
		hkVector4f nearXt; nearXt.setMul(lx, invDirT.m_x);
		hkVector4f farXt; farXt.setMul(hx, invDirT.m_x);

		hkVector4f ly; ly.setSub(node->m_ly, orgT.m_y);
		hkVector4f hy; hy.setSub(node->m_hy, orgT.m_y);
		hkVector4f nearYt; nearYt.setMul(ly, invDirT.m_y);
		hkVector4f farYt; farYt.setMul(hy, invDirT.m_y);

		hkVector4f lz; lz.setSub(node->m_lz, orgT.m_z);
		hkVector4f hz; hz.setSub(node->m_hz, orgT.m_z);
		hkVector4f nearZt; nearZt.setMul(lz, invDirT.m_z);
		hkVector4f farZt; farZt.setMul(hz, invDirT.m_z);

		hkVector4f nearX; nearX.setMin(nearXt, farXt);
		hkVector4f farX; farX.setMax(nearXt, farXt);

		hkVector4f nearY; nearY.setMin(nearYt, farYt);
		hkVector4f farY; farY.setMax(nearYt, farYt);

		hkVector4f nearZ; nearZ.setMin(nearZt, farZt);
		hkVector4f farZ; farZ.setMax(nearZt, farZt);

		hkVector4f nearMax; nearMax.setMax(nearX, nearY); nearMax.setMax(nearMax, nearZ); nearMax.setMax(nearMax, hkVector4f::getZero());
		hkVector4f farMin; farMin.setMin(farX, farY); farMin.setMin(farMin, farZ); farMin.setMin(farMin, fractionsIn);

		hkVector4fComparison hit = nearMax.lessEqual(farMin);
		hkVector4fComparison valid = node->m_lx.lessEqual(node->m_hx);
		hit.setAnd(hit, valid);
		*fractionsOut = nearMax;
		return hit;
	}
}

// src: PC_PDB_2019 0x141583780
template <>
void hkcdSimdTree::aabbCast<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled>(
	const hkcdRay& ray, const hkVector4f& halfExtents, hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled& query, bool stopAtFirstHit, hkUint32 root) const
{
	const hkVector4f invalids = hkVector4f::getConstant<HK_QUADREAL_MAX>();
	TransposedPoint halfExtentsT(halfExtents);
	TransposedPoint orgT(ray.m_origin);
	TransposedPoint invDirT(ray.m_invDirection);

	hkUint32 buffer[256];
	buffer[255] = 0xcf213844;
	hkUint32* stack = buffer;
	*stack++ = root << 1;

	hkVector4f maxFractions;
	maxFractions.setAll(query.getFraction());

	do
	{
		hkUint32 nodeData = *--stack;
		for (;;)
		{
			if (0 == (nodeData & 1))
			{
				const Node* node = &m_nodes[nodeData >> 1];

				hkcdFourAabb sum;
				sum.m_lx.setSub(node->m_lx, halfExtentsT.m_x);
				sum.m_hx.setAdd(node->m_hx, halfExtentsT.m_x);
				sum.m_ly.setSub(node->m_ly, halfExtentsT.m_y);
				sum.m_hy.setAdd(node->m_hy, halfExtentsT.m_y);
				sum.m_lz.setSub(node->m_lz, halfExtentsT.m_z);
				sum.m_hz.setAdd(node->m_hz, halfExtentsT.m_z);

				hkVector4f hitFractions;
				hkVector4fComparison hit = hkcdSimdTreeUtils::rayCastFourAabbs(ray, orgT, invDirT, maxFractions, &sum, &hitFractions);
				if (hit.anyIsSet<hkVector4ComparisonMask::MASK_XYZW>())
				{
					hitFractions.setSelect(hit, hitFractions, invalids);
					nodeData = hkcdSimdTreeUtils::sortPush(hitFractions, hit.getMask(), stack, node);
					continue;
				}
				break;
			}
			else
			{
				query.processSimdTreeLeaf(nodeData >> 1, ray, halfExtents);
				hkVector4f newFractions;
				newFractions.setAll(query.getFraction());
				if (stopAtFirstHit && newFractions.less(maxFractions).anyIsSet())
				{
					return;
				}
				maxFractions = newFractions;
				break;
			}
		}
	}
	while (stack != buffer);

	if (buffer[255] != 0xcf213844)
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "Stack overflow";
		if (hkError::messageError(0xca3f6c0f, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl", 0x493))
		{
			__debugbreak();
		}
	}
}
