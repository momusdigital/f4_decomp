// Functions of Havok/physics/physics/collide/shape/hknpShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "havok_base.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpShapeKeyMask.h"

// @f4 0x1414d88a0  Havok/physics/physics/collide/shape/hknpShape.cpp:65






// src: PC_PDB_2019 0x1414d88a0
void hknpShape::convertVertexIdsToVertices(unsigned char const* ids, int numIds, hkcdVertex* verticesOut) const
{
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Not implemented";
    if (hkError::messageError(0x43342a57, assertBuf, "Collide\\Shape\\hknpShape.cpp", 0x42)) {
        __debugbreak();
    }
}

// @f4 0x1414d8a60  Havok/physics/physics/collide/shape/hknpShape.cpp:89
namespace ns_hknpShape_getSupportingFace {




namespace hkcdGsk {
struct Cache
{
    uint8_t m_vertexIds[4];
    uint8_t m_dimAb;
};
}

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb();
    virtual void getMutationSignals();
    virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices();
    virtual void getSupportingVertex();
    virtual void convertVertexIdsToVertices();
    virtual void getNumberOfFaces();
    virtual void getFaceInfo();
    virtual void getFaceVertices();
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& surfacePoint, const hkcdGsk::Cache* gskCache, bool useB, unsigned int prevFaceId, hkVector4f& planeOut, int& minAngleOut) const;
};

// src: PC_PDB_2019 0x1414d8a60
int hknpShape::getSupportingFace(const hkVector4f& direction, const hkVector4f& surfacePoint, const hkcdGsk::Cache* gskCache, bool useB, unsigned int prevFaceId, hkVector4f& planeOut, int& minAngleOut) const
{
    char assertBuf[0x200];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Not implemented";
    if (hkError::messageError(0xa03840a, assertBuf, "Collide\\Shape\\hknpShape.cpp", 0x5a))
        __debugbreak();
    return 0;
}
}   // namespace ns_hknpShape_getSupportingFace

// @f4 0x1414d8bb0  Havok/physics/physics/collide/shape/hknpShape.cpp:108
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpShape_getSignedDistanceContacts {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 physics (hknpShape.cpp / hknpShapeUtil.inl): signed distance field contacts between this shape and a
// query body. A convex query body's support vertices are moved into SDF space and queried as spheres; a composite query
// body is walked leaf by leaf, recursing into this function for every leaf.

typedef hkUint32 hknpShapeKey;
typedef hkUint16 hknpShapeTag;

class hknpShape;
struct hknpShapeCollector;



class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline void reset() { m_key = 0xffffffff; m_size = 0; }

		hknpShapeKey m_key;
		int m_size;
};

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() { return reinterpret_cast<T*>(hkAddByteOffset(this, m_offset)); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

class hkBlockStreamBase
{
	public:

		class Stream;
		class hkThreadLocalBlockStreamAllocator;

		struct Block
		{
			enum { BLOCK_SIZE = 4096, BLOCK_HEADER_SIZE = 32, BLOCK_DATA_SIZE = BLOCK_SIZE - BLOCK_HEADER_SIZE };

			__forceinline void* begin() { return m_data; }

			hkUint32 m_numElementsAndBytes;
			hkUint32 m_blockIndexInStream;
			Block* m_next;
			Stream* m_blockStream;
			hkUint32 m_numElements;
			hkUint32 m_bytesUsed;
			hkUint8 m_data[BLOCK_DATA_SIZE];
		};

		class Writer
		{
			public:

				__forceinline void* reserveBytes(int numBytes)
				{
					if (m_currentByteLocation + numBytes <= Block::BLOCK_DATA_SIZE)
					{
						return hkAddByteOffset(m_currentBlock->begin(), m_currentByteLocation);
					}
					return allocateAndAccessNewBlock();
				}

				__forceinline void advance(int numBytes)
				{
					m_currentByteLocation += numBytes;
					m_currentBlockNumElems += 1;
				}

			protected:

				void* allocateAndAccessNewBlock();

			public:

				Stream* m_blockStream;
				Block* m_currentBlock;
				int m_currentByteLocation;
				int m_currentBlockNumElems;
				hkThreadLocalBlockStreamAllocator* m_tlAllocator;
				hkBool m_finalized;
		};
};

template <typename T>
class hkBlockStream : public hkBlockStreamBase
{
	public:

		class Writer : public hkBlockStreamBase::Writer
		{
			public:

				__forceinline T* reserve(int numBytes = sizeof(T)) { return static_cast<T*>(reserveBytes(numBytes)); }

				__forceinline void advance(int numBytes = sizeof(T)) { hkBlockStreamBase::Writer::advance(numBytes); }
		};
};

struct hknpCdBodyBase
{
	const hknpBody* m_body;
	const hknpShape* m_rootShape;
	const hknpMotion* m_motion;
	const hknpMaterial* m_material;
	const hknpBodyQuality* m_quality;
	hknpShapeKey m_shapeKey;
};

struct hknpCdBody : public hknpCdBodyBase
{
	const hknpShape* m_leafShape;
	const hkTransformf* m_transform;
};

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_COMPOSITE_SHAPE = 1 << 2,
			IS_HEIGHT_FIELD_SHAPE = 1 << 3,
			USE_SINGLE_POINT_MANIFOLD = 1 << 4,
			IS_INTERIOR_TRIANGLE = 1 << 5,
			SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 1 << 6,
			USE_NORMAL_TO_FIND_SUPPORT_PLANE = 1 << 7,
			USE_SMALL_FACE_INDICES = 1 << 8,
			NO_GET_ALL_SHAPE_KEYS_ON_SPU = 1 << 9,
			SHAPE_NOT_SUPPORTED_ON_SPU = 1 << 10,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 11,
			IS_QUAD_SHAPE = 1 << 12
		};

		struct SdfQuery
		{
			__forceinline SdfQuery() : m_maxDistance(3.40282e38f) {}

			const hkVector4* m_sphereCenters;
			int m_numSpheres;
			hkReal m_spheresRadius;
			hkReal m_maxDistance;
			int m_flags;
		};

		struct SdfContactPoint
		{
			hkVector4 m_position;
			hkVector4 m_normal;
			hkReal m_distance;
			hkUint16 m_vertexId;
			hknpShapeKey m_queryShapeKey;
			hknpShapeKey m_sdfShapeKey;
			hknpShapeTag m_sdfShapeTag;
		};

		struct GetShapeKeysConfig
		{
			__forceinline GetShapeKeysConfig() : m_shapeKeyMask(0), m_flags(0) {}

			hknpShapeKeyPath m_shapeKeyPath;
			const hknpShapeKeyMask* m_shapeKeyMask;
			int m_flags;
		};

		virtual int getType() const;
		virtual int calcSize() const;
		virtual void calcAabb(const hkTransform& transform, hkAabb& aabbOut) const;
		virtual void* getMutationSignals();
		virtual int getNumberOfSupportVertices() const;
		virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const;
		virtual void getSupportingVertex(hkVector4Parameter direction, hkcdVertex* vertexOut) const;
		virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, hkcdVertex* verticesOut) const;
		virtual int getNumberOfFaces() const;
		virtual void getFaceInfo(int faceId, hkVector4& planeOut, int& minAngleOut) const;
		virtual int getFaceVertices(int faceId, hkVector4& planeOut, hkcdVertex* vertexBufferOut) const;
		virtual int getSupportingFace(hkVector4Parameter direction, const void* gskCache, bool useB, hkVector4& planeOut,
			int& minAngleOut, hkUint32& prevFaceId) const;
		virtual hkReal calcMinAngleBetweenFaces() const;
		virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contactsOut) const;
		virtual int getSignedDistanceContacts(const hknpCdBody& queryBody, float maxDistance, int vertexIdOffset,
			hkBlockStream<SdfContactPoint>::Writer& contactPointsOut) const;
		virtual hknpShapeKeyMask* createShapeKeyMask() const;
		virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey,
			const GetShapeKeysConfig& config) const;
		virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, hknpShapeCollector* collector) const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		hkRelArray<hkVector4> m_planes;
		hkRelArray<hkUint32> m_faces;
		hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
};

class hknpInplaceTriangleShape
{
	public:

		hknpInplaceTriangleShape(hkReal radius = 0.01f);

		__forceinline hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_buffer); }

		__declspec(align(16)) hkUint8 m_buffer[0xf0];
};

template <int N>
class hknpShapeKeyIterator
{
	public:

		__forceinline hknpShapeKeyIterator(const hknpShape& shape, const hknpShape::GetShapeKeysConfig& config)
			: m_shape(&shape), m_config(config)
		{
			m_keys[0] = 0xffffffff;
			m_numKeys = m_shape->getShapeKeys(m_keys, N, 0xffffffff, m_config);
			m_index = 0;
		}

		__forceinline bool isValid() const { return m_index < m_numKeys; }

		__forceinline const hknpShapeKey& getKey() const { return m_keys[m_index]; }

		__forceinline void next()
		{
			m_index++;
			if (m_numKeys == N && m_index >= N)
			{
				const hknpShapeKey lastKey = m_keys[N - 1];
				m_keys[0] = 0xffffffff;
				m_numKeys = m_shape->getShapeKeys(m_keys, N, lastKey, m_config);
				m_index = 0;
			}
		}

		const hknpShape* m_shape;
		hknpShape::GetShapeKeysConfig m_config;
		hknpShapeKey m_keys[N];
		int m_numKeys;
		int m_index;
};

struct hknpShapeCollector
{
	enum { MAX_NUM_SHAPES = 10, MAX_NUM_PARENTS = 8 };

	enum TransformModificationFlags
	{
		IDENTITY_TRANSLATION = 1 << 0,
		TRANSFORM_MODIFIED = 1 << 1,
		IDENTITY_ROTATION = 1 << 2,
		IDENTITY_SCALE = 1 << 3,
		TRIANGLES_OUT = 1 << 4
	};

	struct Parent
	{
		hknpShapeTag m_shapeTag;
		const hknpShape* m_shape;
		hknpShapeKey m_shapeKey;
		const hknpShape* m_childShape;
	};

	__forceinline hknpShapeCollector(hknpTriangleShape* triangleShapePrototype)
	{
		m_triangleShapePrototype = triangleShapePrototype;
	}

	__forceinline void reset(const hkTransform& transform, int numShapes = MAX_NUM_SHAPES)
	{
		m_shapeOut = 0;
		m_parentShape = 0;
		m_shapeKeyPath.reset();
		m_transformOut = transform;
		m_scaleOut = hkVector4::getConstant<HK_QUADREAL_1>();
		m_parents.m_size = 0;
		m_transformModifiedFlags = IDENTITY_SCALE;
		if (transform.getRotation().isApproximatelyEqualSimd(hkMatrix3::getIdentity(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
		{
			m_transformModifiedFlags |= IDENTITY_ROTATION;
			if (transform.getTranslation().allEqual<3>(hkVector4::getZero(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
			{
				m_transformModifiedFlags |= IDENTITY_TRANSLATION;
			}
		}
		for (int i = 0; i < numShapes; i++)
		{
			m_shapeTagsOut[i] = 0xffff;
		}
	}

	__forceinline void prepareShape(int index)
	{
		if (m_transformModifiedFlags & TRIANGLES_OUT)
		{
			hknpTriangleShape* triangle = m_triangleShapePrototype;
			const hkUint16 flags = m_shapeFlagsOut[index];
			const hkcdVertex& a = m_verticesOut[index * 4 + 0];
			const hkcdVertex& b = m_verticesOut[index * 4 + 1];
			const hkcdVertex& c = m_verticesOut[index * 4 + 2];

			hkcdVertex* vertices = triangle->m_vertices.begin();
			hkVector4* planes = triangle->m_planes.begin();

			hkVector4 ab; ab.setSub(b, a);
			hkVector4 ac; ac.setSub(c, a);
			hkVector4 plane; plane.setCross(ab, ac);
			const hkSimdReal invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);

			vertices[0] = a;
			vertices[1] = b;
			vertices[2] = c;
			vertices[3] = m_verticesOut[index * 4 + 3];
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);

			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;

			triangle->m_flags = flags;
			triangle->m_convexRadius = m_convexRadiusOut;
			triangle->m_userData = m_parentShape->m_userData;
			if (!(flags & hknpShape::IS_QUAD_SHAPE))
			{
				triangle->m_vertices.begin()[3] = triangle->m_vertices.begin()[0];
			}
			m_shapeOut = triangle;
		}
		m_shapeTagOut = m_shapeTagsOut[index];
	}

	hkTransform m_transformOut;
	hkVector4 m_scaleOut;
	int m_transformModifiedFlags;
	const hknpShape* m_shapeOut;
	hknpShapeTag m_shapeTagOut;
	hknpTriangleShape* m_triangleShapePrototype;
	const hknpShape* m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	struct ParentStack
	{
		__forceinline ParentStack() : m_size(0) {}

		Parent m_entries[MAX_NUM_PARENTS];
		int m_size;
	};

	ParentStack m_parents;
	hkcdVertex m_verticesOut[MAX_NUM_SHAPES * 4];
	hknpShapeTag m_shapeTagsOut[MAX_NUM_SHAPES];
	hkUint16 m_shapeFlagsOut[MAX_NUM_SHAPES];
	hkReal m_convexRadiusOut;
	__declspec(align(16)) hkUint8 m_scaledConvexShapeBuffer[0x810];
};

struct hknpShapeCollectorWithInplaceTriangle : public hknpShapeCollector
{
	__forceinline hknpShapeCollectorWithInplaceTriangle() : hknpShapeCollector(m_inplaceTriangle.getTriangleShape()) {}

	hknpInplaceTriangleShape m_inplaceTriangle;
};

// "Unhandled query shape dispatch type" and the hknpShapeUtil.inl source path.
extern const char str_Unhandled_query_shape_dispatch_type[];
extern const char str_E_Projects_Institute_Havok_Source_Physic[];

class hknpShapeUtil
{
	public:

		static int getSignedDistanceContactsImpl(const hknpShape* sdfShape, const hknpCdBody& queryBody,
			hkReal maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer& contactPointsOut);

	protected:

		friend class hknpShape;

		static __forceinline int _getSignedDistanceContactsImpl(const hknpShape* sdfShape, const hknpCdBody& queryBody,
			hkReal maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer& contactPointsOut);
};

__forceinline int hknpShapeUtil::_getSignedDistanceContactsImpl(const hknpShape* sdfShape, const hknpCdBody& queryBody,
	hkReal maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer& contactPointsOut)
{
	const hknpShape* queryShape = queryBody.m_leafShape;
	if (queryShape->m_dispatchType == hknpCollisionDispatchType::CONVEX)
	{
		const int numVertices = queryShape->getNumberOfSupportVertices();
		hkcdVertex* vertices = hkAllocateStack<hkcdVertex>(numVertices);
		hknpShape::SdfContactPoint* contacts = hkAllocateStack<hknpShape::SdfContactPoint>(numVertices);
		const hkcdVertex* shapeVertices = queryShape->getSupportVertices(vertices, numVertices);
		hkVector4Util::transformPoints(*queryBody.m_transform, shapeVertices, numVertices, vertices);

		hknpShape::SdfQuery query;
		query.m_sphereCenters = vertices;
		query.m_spheresRadius = queryShape->m_convexRadius;
		query.m_numSpheres = numVertices;
		query.m_flags = 0;
		sdfShape->getSignedDistances(query, contacts);

		for (int i = 0; i < numVertices; i++)
		{
			const hknpShape::SdfContactPoint& contact = contacts[i];
			if (contact.m_distance <= maxDistance)
			{
				hknpShape::SdfContactPoint* __restrict cp = contactPointsOut.reserve();
				hkString::memCpy16<sizeof(hknpShape::SdfContactPoint)>(cp, &contact);
				const hkSimdReal distance = hkSimdReal::fromFloat(contact.m_distance);
				cp->m_vertexId = hkUint16(contact.m_vertexId + vertexIdOffset);
				cp->m_queryShapeKey = queryBody.m_shapeKey;
				distance.store<1>(&cp->m_distance);
				contactPointsOut.advance();
			}
		}
		hkDeallocateStack(contacts, numVertices);
		hkDeallocateStack(vertices, numVertices);
		return numVertices;
	}
	else if (queryShape->m_dispatchType == hknpCollisionDispatchType::COMPOSITE)
	{
		hknpShape::GetShapeKeysConfig config;
		hknpShapeCollectorWithInplaceTriangle leafShapeCollector;
		hknpCdBody leafBody = queryBody;
		int vertexId = vertexIdOffset;
		for (hknpShapeKeyIterator<256> it(*queryShape, config); it.isValid(); it.next())
		{
			leafShapeCollector.reset(*queryBody.m_transform);
			queryShape->getLeafShapes(&it.getKey(), 1, &leafShapeCollector);
			leafShapeCollector.prepareShape(0);
			leafBody.m_leafShape = leafShapeCollector.m_shapeOut;
			leafBody.m_shapeKey = it.getKey();
			leafBody.m_transform = &leafShapeCollector.m_transformOut;
			vertexId += sdfShape->getSignedDistanceContacts(leafBody, maxDistance, vertexId, contactPointsOut);
		}
		return vertexId - vertexIdOffset;
	}
	else
	{
		if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << str_Unhandled_query_shape_dispatch_type; if ( hkError::messageError(0xf034cdff, assertBuf, str_E_Projects_Institute_Havok_Source_Physic, 111) ) { __debugbreak();; } } else;
		return 0;
	}
}

// src: PC_PDB_2019 0x1414d8bb0
int hknpShape::getSignedDistanceContacts(const hknpCdBody& queryBody, float maxDistance, int vertexIdOffset,
	hkBlockStream<SdfContactPoint>::Writer& contactPointsOut) const
{
	return hknpShapeUtil::_getSignedDistanceContactsImpl(this, queryBody, maxDistance, vertexIdOffset, contactPointsOut);
}
}   // namespace ns_hknpShape_getSignedDistanceContacts
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414d93f0  Havok/physics/physics/collide/shape/hknpShape.cpp:121
namespace ns_hknpShape_getShapeKeys {
extern int hkError_messageError(int id, const char* description, const char* file, int line);
extern void hkErrStream_ctor(void* stream, void* buf, int bufSize);
extern void hkErrStream_dtor(void* stream);
extern void* hkOstream_operator_shl_char_2(void* stream, const char* text);


struct hknpShape {
    struct GetShapeKeysConfig {};
    // src: PC_PDB_2019 0x1414d93f0
    virtual int getShapeKeys(
        unsigned int* shapeKeysOut,
        int capacity,
        unsigned int previousKey,
        const GetShapeKeysConfig& config) const;
};

int hknpShape::getShapeKeys(
    unsigned int* shapeKeysOut,
    int capacity,
    unsigned int previousKey,
    const GetShapeKeysConfig& config) const {
    (void)shapeKeysOut;
    (void)previousKey;
    (void)config;
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Not implemented";
    if (hkError_messageError(static_cast<int>(0xafb26dedu), assertBuf, "Collide\\Shape\\hknpShape.cpp", 0x7a)) {
        __debugbreak();
    }
    return capacity;
}
}   // namespace ns_hknpShape_getShapeKeys

// @f4 0x1414d9460  Havok/physics/physics/collide/shape/hknpShape.cpp:127
namespace ns_hknpShape_getLeafShapes {
// src: PC_PDB_2019 0x1414d9460

struct hknpShapeCollector;




class hknpShape
{
public:
	virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;
};

int hknpShape::getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const
{
	char assertBuf[512];
	hkErrStream ostr(assertBuf, 512);
	ostr << "Not implemented";
	if (hkError::messageError(0x1d729a31, assertBuf, "Collide\\Shape\\hknpShape.cpp", 128))
	{
		__debugbreak();
	}
	return 0;
}
}   // namespace ns_hknpShape_getLeafShapes

// @f4 0x1414d9990  Havok/physics/physics/collide/shape/hknpShapeUtil.inl:18
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpShapeUtil_getSignedDistanceContactsImpl {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 physics (hknpShape.cpp / hknpShapeUtil.inl): signed distance field contacts between this shape and a
// query body. A convex query body's support vertices are moved into SDF space and queried as spheres; a composite query
// body is walked leaf by leaf, recursing into this function for every leaf.

typedef hkUint32 hknpShapeKey;
typedef hkUint16 hknpShapeTag;

class hknpShape;
struct hknpShapeCollector;



class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline void reset() { m_key = 0xffffffff; m_size = 0; }

		hknpShapeKey m_key;
		int m_size;
};

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() { return reinterpret_cast<T*>(hkAddByteOffset(this, m_offset)); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

class hkBlockStreamBase
{
	public:

		class Stream;
		class hkThreadLocalBlockStreamAllocator;

		struct Block
		{
			enum { BLOCK_SIZE = 4096, BLOCK_HEADER_SIZE = 32, BLOCK_DATA_SIZE = BLOCK_SIZE - BLOCK_HEADER_SIZE };

			__forceinline void* begin() { return m_data; }

			hkUint32 m_numElementsAndBytes;
			hkUint32 m_blockIndexInStream;
			Block* m_next;
			Stream* m_blockStream;
			hkUint32 m_numElements;
			hkUint32 m_bytesUsed;
			hkUint8 m_data[BLOCK_DATA_SIZE];
		};

		class Writer
		{
			public:

				__forceinline void* reserveBytes(int numBytes)
				{
					if (m_currentByteLocation + numBytes <= Block::BLOCK_DATA_SIZE)
					{
						return hkAddByteOffset(m_currentBlock->begin(), m_currentByteLocation);
					}
					return allocateAndAccessNewBlock();
				}

				__forceinline void advance(int numBytes)
				{
					m_currentByteLocation += numBytes;
					m_currentBlockNumElems += 1;
				}

			protected:

				void* allocateAndAccessNewBlock();

			public:

				Stream* m_blockStream;
				Block* m_currentBlock;
				int m_currentByteLocation;
				int m_currentBlockNumElems;
				hkThreadLocalBlockStreamAllocator* m_tlAllocator;
				hkBool m_finalized;
		};
};

template <typename T>
class hkBlockStream : public hkBlockStreamBase
{
	public:

		class Writer : public hkBlockStreamBase::Writer
		{
			public:

				__forceinline T* reserve(int numBytes = sizeof(T)) { return static_cast<T*>(reserveBytes(numBytes)); }

				__forceinline void advance(int numBytes = sizeof(T)) { hkBlockStreamBase::Writer::advance(numBytes); }
		};
};

struct hknpCdBodyBase
{
	const hknpBody* m_body;
	const hknpShape* m_rootShape;
	const hknpMotion* m_motion;
	const hknpMaterial* m_material;
	const hknpBodyQuality* m_quality;
	hknpShapeKey m_shapeKey;
};

struct hknpCdBody : public hknpCdBodyBase
{
	const hknpShape* m_leafShape;
	const hkTransformf* m_transform;
};

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_COMPOSITE_SHAPE = 1 << 2,
			IS_HEIGHT_FIELD_SHAPE = 1 << 3,
			USE_SINGLE_POINT_MANIFOLD = 1 << 4,
			IS_INTERIOR_TRIANGLE = 1 << 5,
			SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 1 << 6,
			USE_NORMAL_TO_FIND_SUPPORT_PLANE = 1 << 7,
			USE_SMALL_FACE_INDICES = 1 << 8,
			NO_GET_ALL_SHAPE_KEYS_ON_SPU = 1 << 9,
			SHAPE_NOT_SUPPORTED_ON_SPU = 1 << 10,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 11,
			IS_QUAD_SHAPE = 1 << 12
		};

		struct SdfQuery
		{
			__forceinline SdfQuery() : m_maxDistance(3.40282e38f) {}

			const hkVector4* m_sphereCenters;
			int m_numSpheres;
			hkReal m_spheresRadius;
			hkReal m_maxDistance;
			int m_flags;
		};

		struct SdfContactPoint
		{
			hkVector4 m_position;
			hkVector4 m_normal;
			hkReal m_distance;
			hkUint16 m_vertexId;
			hknpShapeKey m_queryShapeKey;
			hknpShapeKey m_sdfShapeKey;
			hknpShapeTag m_sdfShapeTag;
		};

		struct GetShapeKeysConfig
		{
			__forceinline GetShapeKeysConfig() : m_shapeKeyMask(0), m_flags(0) {}

			hknpShapeKeyPath m_shapeKeyPath;
			const hknpShapeKeyMask* m_shapeKeyMask;
			int m_flags;
		};

		virtual int getType() const;
		virtual int calcSize() const;
		virtual void calcAabb(const hkTransform& transform, hkAabb& aabbOut) const;
		virtual void* getMutationSignals();
		virtual int getNumberOfSupportVertices() const;
		virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const;
		virtual void getSupportingVertex(hkVector4Parameter direction, hkcdVertex* vertexOut) const;
		virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, hkcdVertex* verticesOut) const;
		virtual int getNumberOfFaces() const;
		virtual void getFaceInfo(int faceId, hkVector4& planeOut, int& minAngleOut) const;
		virtual int getFaceVertices(int faceId, hkVector4& planeOut, hkcdVertex* vertexBufferOut) const;
		virtual int getSupportingFace(hkVector4Parameter direction, const void* gskCache, bool useB, hkVector4& planeOut,
			int& minAngleOut, hkUint32& prevFaceId) const;
		virtual hkReal calcMinAngleBetweenFaces() const;
		virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contactsOut) const;
		virtual int getSignedDistanceContacts(const hknpCdBody& queryBody, float maxDistance, int vertexIdOffset,
			hkBlockStream<SdfContactPoint>::Writer& contactPointsOut) const;
		virtual hknpShapeKeyMask* createShapeKeyMask() const;
		virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey,
			const GetShapeKeysConfig& config) const;
		virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, hknpShapeCollector* collector) const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		hkRelArray<hkVector4> m_planes;
		hkRelArray<hkUint32> m_faces;
		hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
};

class hknpInplaceTriangleShape
{
	public:

		hknpInplaceTriangleShape(hkReal radius = 0.01f);

		__forceinline hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_buffer); }

		__declspec(align(16)) hkUint8 m_buffer[0xf0];
};

template <int N>
class hknpShapeKeyIterator
{
	public:

		__forceinline hknpShapeKeyIterator(const hknpShape& shape, const hknpShape::GetShapeKeysConfig& config)
			: m_shape(&shape), m_config(config)
		{
			m_keys[0] = 0xffffffff;
			m_numKeys = m_shape->getShapeKeys(m_keys, N, 0xffffffff, m_config);
			m_index = 0;
		}

		__forceinline bool isValid() const { return m_index < m_numKeys; }

		__forceinline const hknpShapeKey& getKey() const { return m_keys[m_index]; }

		__forceinline void next()
		{
			m_index++;
			if (m_numKeys == N && m_index >= N)
			{
				const hknpShapeKey lastKey = m_keys[N - 1];
				m_keys[0] = 0xffffffff;
				m_numKeys = m_shape->getShapeKeys(m_keys, N, lastKey, m_config);
				m_index = 0;
			}
		}

		const hknpShape* m_shape;
		hknpShape::GetShapeKeysConfig m_config;
		hknpShapeKey m_keys[N];
		int m_numKeys;
		int m_index;
};

struct hknpShapeCollector
{
	enum { MAX_NUM_SHAPES = 10, MAX_NUM_PARENTS = 8 };

	enum TransformModificationFlags
	{
		IDENTITY_TRANSLATION = 1 << 0,
		TRANSFORM_MODIFIED = 1 << 1,
		IDENTITY_ROTATION = 1 << 2,
		IDENTITY_SCALE = 1 << 3,
		TRIANGLES_OUT = 1 << 4
	};

	struct Parent
	{
		hknpShapeTag m_shapeTag;
		const hknpShape* m_shape;
		hknpShapeKey m_shapeKey;
		const hknpShape* m_childShape;
	};

	__forceinline hknpShapeCollector(hknpTriangleShape* triangleShapePrototype)
	{
		m_triangleShapePrototype = triangleShapePrototype;
	}

	__forceinline void reset(const hkTransform& transform, int numShapes = MAX_NUM_SHAPES)
	{
		m_shapeOut = 0;
		m_parentShape = 0;
		m_shapeKeyPath.reset();
		m_transformOut = transform;
		m_scaleOut = hkVector4::getConstant<HK_QUADREAL_1>();
		m_parents.m_size = 0;
		m_transformModifiedFlags = IDENTITY_SCALE;
		if (transform.getRotation().isApproximatelyEqualSimd(hkMatrix3::getIdentity(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
		{
			m_transformModifiedFlags |= IDENTITY_ROTATION;
			if (transform.getTranslation().allEqual<3>(hkVector4::getZero(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
			{
				m_transformModifiedFlags |= IDENTITY_TRANSLATION;
			}
		}
		for (int i = 0; i < numShapes; i++)
		{
			m_shapeTagsOut[i] = 0xffff;
		}
	}

	__forceinline void prepareShape(int index)
	{
		if (m_transformModifiedFlags & TRIANGLES_OUT)
		{
			hknpTriangleShape* triangle = m_triangleShapePrototype;
			const hkUint16 flags = m_shapeFlagsOut[index];
			const hkcdVertex& a = m_verticesOut[index * 4 + 0];
			const hkcdVertex& b = m_verticesOut[index * 4 + 1];
			const hkcdVertex& c = m_verticesOut[index * 4 + 2];

			hkcdVertex* vertices = triangle->m_vertices.begin();
			hkVector4* planes = triangle->m_planes.begin();

			hkVector4 ab; ab.setSub(b, a);
			hkVector4 ac; ac.setSub(c, a);
			hkVector4 plane; plane.setCross(ab, ac);
			const hkSimdReal invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);

			vertices[0] = a;
			vertices[1] = b;
			vertices[2] = c;
			vertices[3] = m_verticesOut[index * 4 + 3];
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);

			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;

			triangle->m_flags = flags;
			triangle->m_convexRadius = m_convexRadiusOut;
			triangle->m_userData = m_parentShape->m_userData;
			if (!(flags & hknpShape::IS_QUAD_SHAPE))
			{
				triangle->m_vertices.begin()[3] = triangle->m_vertices.begin()[0];
			}
			m_shapeOut = triangle;
		}
		m_shapeTagOut = m_shapeTagsOut[index];
	}

	hkTransform m_transformOut;
	hkVector4 m_scaleOut;
	int m_transformModifiedFlags;
	const hknpShape* m_shapeOut;
	hknpShapeTag m_shapeTagOut;
	hknpTriangleShape* m_triangleShapePrototype;
	const hknpShape* m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	struct ParentStack
	{
		__forceinline ParentStack() : m_size(0) {}

		Parent m_entries[MAX_NUM_PARENTS];
		int m_size;
	};

	ParentStack m_parents;
	hkcdVertex m_verticesOut[MAX_NUM_SHAPES * 4];
	hknpShapeTag m_shapeTagsOut[MAX_NUM_SHAPES];
	hkUint16 m_shapeFlagsOut[MAX_NUM_SHAPES];
	hkReal m_convexRadiusOut;
	__declspec(align(16)) hkUint8 m_scaledConvexShapeBuffer[0x810];
};

struct hknpShapeCollectorWithInplaceTriangle : public hknpShapeCollector
{
	__forceinline hknpShapeCollectorWithInplaceTriangle() : hknpShapeCollector(m_inplaceTriangle.getTriangleShape()) {}

	hknpInplaceTriangleShape m_inplaceTriangle;
};

// "Unhandled query shape dispatch type" and the hknpShapeUtil.inl source path.
extern const char str_Unhandled_query_shape_dispatch_type[];
extern const char str_E_Projects_Institute_Havok_Source_Physic[];

class hknpShapeUtil
{
	public:

		static int getSignedDistanceContactsImpl(const hknpShape* sdfShape, const hknpCdBody& queryBody,
			hkReal maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer& contactPointsOut);

	protected:


		static int _getSignedDistanceContactsImpl(const hknpShape* sdfShape, const hknpCdBody& queryBody,
			hkReal maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer& contactPointsOut);
};

// src: PC_PDB_2019 0x1414d9990
int hknpShapeUtil::_getSignedDistanceContactsImpl(const hknpShape* sdfShape, const hknpCdBody& queryBody,
	hkReal maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer& contactPointsOut)
{
	const hknpShape* queryShape = queryBody.m_leafShape;
	if (queryShape->m_dispatchType == hknpCollisionDispatchType::CONVEX)
	{
		const int numVertices = queryShape->getNumberOfSupportVertices();
		hkcdVertex* vertices = hkAllocateStack<hkcdVertex>(numVertices);
		hknpShape::SdfContactPoint* contacts = hkAllocateStack<hknpShape::SdfContactPoint>(numVertices);
		const hkcdVertex* shapeVertices = queryShape->getSupportVertices(vertices, numVertices);
		hkVector4Util::transformPoints(*queryBody.m_transform, shapeVertices, numVertices, vertices);

		hknpShape::SdfQuery query;
		query.m_sphereCenters = vertices;
		query.m_spheresRadius = queryShape->m_convexRadius;
		query.m_numSpheres = numVertices;
		query.m_flags = 0;
		sdfShape->getSignedDistances(query, contacts);

		for (int i = 0; i < numVertices; i++)
		{
			const hknpShape::SdfContactPoint& contact = contacts[i];
			if (contact.m_distance <= maxDistance)
			{
				hknpShape::SdfContactPoint* __restrict cp = contactPointsOut.reserve();
				hkString::memCpy16<sizeof(hknpShape::SdfContactPoint)>(cp, &contact);
				const hkSimdReal distance = hkSimdReal::fromFloat(contact.m_distance);
				cp->m_vertexId = hkUint16(contact.m_vertexId + vertexIdOffset);
				cp->m_queryShapeKey = queryBody.m_shapeKey;
				distance.store<1>(&cp->m_distance);
				contactPointsOut.advance();
			}
		}
		hkDeallocateStack(contacts, numVertices);
		hkDeallocateStack(vertices, numVertices);
		return numVertices;
	}
	else if (queryShape->m_dispatchType == hknpCollisionDispatchType::COMPOSITE)
	{
		hknpShape::GetShapeKeysConfig getShapeKeysConfig;
		hknpShapeCollectorWithInplaceTriangle leafShapeCollector;
		hknpCdBody leafCdBody = queryBody;
		int vertexId = vertexIdOffset;
		for (hknpShapeKeyIterator<256> it(*queryShape, getShapeKeysConfig); it.isValid(); it.next())
		{
			leafShapeCollector.reset(*queryBody.m_transform);
			queryShape->getLeafShapes(&it.getKey(), 1, &leafShapeCollector);
			leafShapeCollector.prepareShape(0);
			leafCdBody.m_leafShape = leafShapeCollector.m_shapeOut;
			leafCdBody.m_shapeKey = it.getKey();
			leafCdBody.m_transform = &leafShapeCollector.m_transformOut;
			vertexId += sdfShape->getSignedDistanceContacts(leafCdBody, maxDistance, vertexId, contactPointsOut);
		}
		return vertexId - vertexIdOffset;
	}
	else
	{
		if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << str_Unhandled_query_shape_dispatch_type; if ( hkError::messageError(0xf034cdff, assertBuf, str_E_Projects_Institute_Havok_Source_Physic, 111) ) { __debugbreak();; } } else;
		return 0;
	}
}
}   // namespace ns_hknpShapeUtil_getSignedDistanceContactsImpl
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414da1a0  Havok/physics/physics/collide/shape/hknpShapeUtil.h:104
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpShapeUtil_getSignedDistanceContactsImpl_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok 2014.1 physics (hknpShape.cpp / hknpShapeUtil.inl): signed distance field contacts between this shape and a
// query body. A convex query body's support vertices are moved into SDF space and queried as spheres; a composite query
// body is walked leaf by leaf, recursing into this function for every leaf.

typedef hkUint32 hknpShapeKey;
typedef hkUint16 hknpShapeTag;

class hknpShape;
struct hknpShapeCollector;



class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline void reset() { m_key = 0xffffffff; m_size = 0; }

		hknpShapeKey m_key;
		int m_size;
};

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() { return reinterpret_cast<T*>(hkAddByteOffset(this, m_offset)); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

class hkBlockStreamBase
{
	public:

		class Stream;
		class hkThreadLocalBlockStreamAllocator;

		struct Block
		{
			enum { BLOCK_SIZE = 4096, BLOCK_HEADER_SIZE = 32, BLOCK_DATA_SIZE = BLOCK_SIZE - BLOCK_HEADER_SIZE };

			__forceinline void* begin() { return m_data; }

			hkUint32 m_numElementsAndBytes;
			hkUint32 m_blockIndexInStream;
			Block* m_next;
			Stream* m_blockStream;
			hkUint32 m_numElements;
			hkUint32 m_bytesUsed;
			hkUint8 m_data[BLOCK_DATA_SIZE];
		};

		class Writer
		{
			public:

				__forceinline void* reserveBytes(int numBytes)
				{
					if (m_currentByteLocation + numBytes <= Block::BLOCK_DATA_SIZE)
					{
						return hkAddByteOffset(m_currentBlock->begin(), m_currentByteLocation);
					}
					return allocateAndAccessNewBlock();
				}

				__forceinline void advance(int numBytes)
				{
					m_currentByteLocation += numBytes;
					m_currentBlockNumElems += 1;
				}

			protected:

				void* allocateAndAccessNewBlock();

			public:

				Stream* m_blockStream;
				Block* m_currentBlock;
				int m_currentByteLocation;
				int m_currentBlockNumElems;
				hkThreadLocalBlockStreamAllocator* m_tlAllocator;
				hkBool m_finalized;
		};
};

template <typename T>
class hkBlockStream : public hkBlockStreamBase
{
	public:

		class Writer : public hkBlockStreamBase::Writer
		{
			public:

				__forceinline T* reserve(int numBytes = sizeof(T)) { return static_cast<T*>(reserveBytes(numBytes)); }

				__forceinline void advance(int numBytes = sizeof(T)) { hkBlockStreamBase::Writer::advance(numBytes); }
		};
};

struct hknpCdBodyBase
{
	const hknpBody* m_body;
	const hknpShape* m_rootShape;
	const hknpMotion* m_motion;
	const hknpMaterial* m_material;
	const hknpBodyQuality* m_quality;
	hknpShapeKey m_shapeKey;
};

struct hknpCdBody : public hknpCdBodyBase
{
	const hknpShape* m_leafShape;
	const hkTransformf* m_transform;
};

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_COMPOSITE_SHAPE = 1 << 2,
			IS_HEIGHT_FIELD_SHAPE = 1 << 3,
			USE_SINGLE_POINT_MANIFOLD = 1 << 4,
			IS_INTERIOR_TRIANGLE = 1 << 5,
			SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 1 << 6,
			USE_NORMAL_TO_FIND_SUPPORT_PLANE = 1 << 7,
			USE_SMALL_FACE_INDICES = 1 << 8,
			NO_GET_ALL_SHAPE_KEYS_ON_SPU = 1 << 9,
			SHAPE_NOT_SUPPORTED_ON_SPU = 1 << 10,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 11,
			IS_QUAD_SHAPE = 1 << 12
		};

		struct SdfQuery
		{
			__forceinline SdfQuery() : m_maxDistance(3.40282e38f) {}

			const hkVector4* m_sphereCenters;
			int m_numSpheres;
			hkReal m_spheresRadius;
			hkReal m_maxDistance;
			int m_flags;
		};

		struct SdfContactPoint
		{
			hkVector4 m_position;
			hkVector4 m_normal;
			hkReal m_distance;
			hkUint16 m_vertexId;
			hknpShapeKey m_queryShapeKey;
			hknpShapeKey m_sdfShapeKey;
			hknpShapeTag m_sdfShapeTag;
		};

		struct GetShapeKeysConfig
		{
			__forceinline GetShapeKeysConfig() : m_shapeKeyMask(0), m_flags(0) {}

			hknpShapeKeyPath m_shapeKeyPath;
			const hknpShapeKeyMask* m_shapeKeyMask;
			int m_flags;
		};

		virtual int getType() const;
		virtual int calcSize() const;
		virtual void calcAabb(const hkTransform& transform, hkAabb& aabbOut) const;
		virtual void* getMutationSignals();
		virtual int getNumberOfSupportVertices() const;
		virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const;
		virtual void getSupportingVertex(hkVector4Parameter direction, hkcdVertex* vertexOut) const;
		virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, hkcdVertex* verticesOut) const;
		virtual int getNumberOfFaces() const;
		virtual void getFaceInfo(int faceId, hkVector4& planeOut, int& minAngleOut) const;
		virtual int getFaceVertices(int faceId, hkVector4& planeOut, hkcdVertex* vertexBufferOut) const;
		virtual int getSupportingFace(hkVector4Parameter direction, const void* gskCache, bool useB, hkVector4& planeOut,
			int& minAngleOut, hkUint32& prevFaceId) const;
		virtual hkReal calcMinAngleBetweenFaces() const;
		virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contactsOut) const;
		virtual int getSignedDistanceContacts(const hknpCdBody& queryBody, float maxDistance, int vertexIdOffset,
			hkBlockStream<SdfContactPoint>::Writer& contactPointsOut) const;
		virtual hknpShapeKeyMask* createShapeKeyMask() const;
		virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey,
			const GetShapeKeysConfig& config) const;
		virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, hknpShapeCollector* collector) const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		hkRelArray<hkVector4> m_planes;
		hkRelArray<hkUint32> m_faces;
		hkRelArray<hkUint8> m_indices;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
};

class hknpInplaceTriangleShape
{
	public:

		hknpInplaceTriangleShape(hkReal radius = 0.01f);

		__forceinline hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_buffer); }

		__declspec(align(16)) hkUint8 m_buffer[0xf0];
};

template <int N>
class hknpShapeKeyIterator
{
	public:

		__forceinline hknpShapeKeyIterator(const hknpShape& shape, const hknpShape::GetShapeKeysConfig& config)
			: m_shape(&shape), m_config(config)
		{
			m_keys[0] = 0xffffffff;
			m_numKeys = m_shape->getShapeKeys(m_keys, N, 0xffffffff, m_config);
			m_index = 0;
		}

		__forceinline bool isValid() const { return m_index < m_numKeys; }

		__forceinline const hknpShapeKey& getKey() const { return m_keys[m_index]; }

		__forceinline void next()
		{
			m_index++;
			if (m_numKeys == N && m_index >= N)
			{
				const hknpShapeKey lastKey = m_keys[N - 1];
				m_keys[0] = 0xffffffff;
				m_numKeys = m_shape->getShapeKeys(m_keys, N, lastKey, m_config);
				m_index = 0;
			}
		}

		const hknpShape* m_shape;
		hknpShape::GetShapeKeysConfig m_config;
		hknpShapeKey m_keys[N];
		int m_numKeys;
		int m_index;
};

struct hknpShapeCollector
{
	enum { MAX_NUM_SHAPES = 10, MAX_NUM_PARENTS = 8 };

	enum TransformModificationFlags
	{
		IDENTITY_TRANSLATION = 1 << 0,
		TRANSFORM_MODIFIED = 1 << 1,
		IDENTITY_ROTATION = 1 << 2,
		IDENTITY_SCALE = 1 << 3,
		TRIANGLES_OUT = 1 << 4
	};

	struct Parent
	{
		hknpShapeTag m_shapeTag;
		const hknpShape* m_shape;
		hknpShapeKey m_shapeKey;
		const hknpShape* m_childShape;
	};

	__forceinline hknpShapeCollector(hknpTriangleShape* triangleShapePrototype)
	{
		m_triangleShapePrototype = triangleShapePrototype;
	}

	__forceinline void reset(const hkTransform& transform, int numShapes = MAX_NUM_SHAPES)
	{
		m_shapeOut = 0;
		m_parentShape = 0;
		m_shapeKeyPath.reset();
		m_transformOut = transform;
		m_scaleOut = hkVector4::getConstant<HK_QUADREAL_1>();
		m_parents.m_size = 0;
		m_transformModifiedFlags = IDENTITY_SCALE;
		if (transform.getRotation().isApproximatelyEqualSimd(hkMatrix3::getIdentity(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
		{
			m_transformModifiedFlags |= IDENTITY_ROTATION;
			if (transform.getTranslation().allEqual<3>(hkVector4::getZero(), hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
			{
				m_transformModifiedFlags |= IDENTITY_TRANSLATION;
			}
		}
		for (int i = 0; i < numShapes; i++)
		{
			m_shapeTagsOut[i] = 0xffff;
		}
	}

	__forceinline void prepareShape(int index)
	{
		if (m_transformModifiedFlags & TRIANGLES_OUT)
		{
			hknpTriangleShape* triangle = m_triangleShapePrototype;
			const hkUint16 flags = m_shapeFlagsOut[index];
			const hkcdVertex& a = m_verticesOut[index * 4 + 0];
			const hkcdVertex& b = m_verticesOut[index * 4 + 1];
			const hkcdVertex& c = m_verticesOut[index * 4 + 2];

			hkcdVertex* vertices = triangle->m_vertices.begin();
			hkVector4* planes = triangle->m_planes.begin();

			hkVector4 ab; ab.setSub(b, a);
			hkVector4 ac; ac.setSub(c, a);
			hkVector4 plane; plane.setCross(ab, ac);
			const hkSimdReal invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);

			vertices[0] = a;
			vertices[1] = b;
			vertices[2] = c;
			vertices[3] = m_verticesOut[index * 4 + 3];
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);

			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;

			triangle->m_flags = flags;
			triangle->m_convexRadius = m_convexRadiusOut;
			triangle->m_userData = m_parentShape->m_userData;
			if (!(flags & hknpShape::IS_QUAD_SHAPE))
			{
				triangle->m_vertices.begin()[3] = triangle->m_vertices.begin()[0];
			}
			m_shapeOut = triangle;
		}
		m_shapeTagOut = m_shapeTagsOut[index];
	}

	hkTransform m_transformOut;
	hkVector4 m_scaleOut;
	int m_transformModifiedFlags;
	const hknpShape* m_shapeOut;
	hknpShapeTag m_shapeTagOut;
	hknpTriangleShape* m_triangleShapePrototype;
	const hknpShape* m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	struct ParentStack
	{
		__forceinline ParentStack() : m_size(0) {}

		Parent m_entries[MAX_NUM_PARENTS];
		int m_size;
	};

	ParentStack m_parents;
	hkcdVertex m_verticesOut[MAX_NUM_SHAPES * 4];
	hknpShapeTag m_shapeTagsOut[MAX_NUM_SHAPES];
	hkUint16 m_shapeFlagsOut[MAX_NUM_SHAPES];
	hkReal m_convexRadiusOut;
	__declspec(align(16)) hkUint8 m_scaledConvexShapeBuffer[0x810];
};

struct hknpShapeCollectorWithInplaceTriangle : public hknpShapeCollector
{
	__forceinline hknpShapeCollectorWithInplaceTriangle() : hknpShapeCollector(m_inplaceTriangle.getTriangleShape()) {}

	hknpInplaceTriangleShape m_inplaceTriangle;
};

// "Unhandled query shape dispatch type" and the hknpShapeUtil.inl source path.
extern const char str_Unhandled_query_shape_dispatch_type[];
extern const char str_E_Projects_Institute_Havok_Source_Physic[];

class hknpShapeUtil
{
	public:

		static int getSignedDistanceContactsImpl(const hknpShape* sdfShape, const hknpCdBody& queryBody,
			hkReal maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer& contactPointsOut);

	protected:


		static __forceinline int _getSignedDistanceContactsImpl(const hknpShape* sdfShape, const hknpCdBody& queryBody,
			hkReal maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer& contactPointsOut);
};

__forceinline int hknpShapeUtil::_getSignedDistanceContactsImpl(const hknpShape* sdfShape, const hknpCdBody& queryBody,
	hkReal maxDistance, int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer& contactPointsOut)
{
	const hknpShape* queryShape = queryBody.m_leafShape;
	if (queryShape->m_dispatchType == hknpCollisionDispatchType::CONVEX)
	{
		const int numVertices = queryShape->getNumberOfSupportVertices();
		hkcdVertex* vertices = hkAllocateStack<hkcdVertex>(numVertices);
		hknpShape::SdfContactPoint* contacts = hkAllocateStack<hknpShape::SdfContactPoint>(numVertices);
		const hkcdVertex* shapeVertices = queryShape->getSupportVertices(vertices, numVertices);
		hkVector4Util::transformPoints(*queryBody.m_transform, shapeVertices, numVertices, vertices);

		hknpShape::SdfQuery query;
		query.m_sphereCenters = vertices;
		query.m_spheresRadius = queryShape->m_convexRadius;
		query.m_numSpheres = numVertices;
		query.m_flags = 0;
		sdfShape->getSignedDistances(query, contacts);

		for (int i = 0; i < numVertices; i++)
		{
			const hknpShape::SdfContactPoint& contact = contacts[i];
			if (contact.m_distance <= maxDistance)
			{
				hknpShape::SdfContactPoint* __restrict cp = contactPointsOut.reserve();
				hkString::memCpy16<sizeof(hknpShape::SdfContactPoint)>(cp, &contact);
				const hkSimdReal distance = hkSimdReal::fromFloat(contact.m_distance);
				cp->m_vertexId = hkUint16(contact.m_vertexId + vertexIdOffset);
				cp->m_queryShapeKey = queryBody.m_shapeKey;
				distance.store<1>(&cp->m_distance);
				contactPointsOut.advance();
			}
		}
		hkDeallocateStack(contacts, numVertices);
		hkDeallocateStack(vertices, numVertices);
		return numVertices;
	}
	else if (queryShape->m_dispatchType == hknpCollisionDispatchType::COMPOSITE)
	{
		hknpShape::GetShapeKeysConfig config;
		hknpShapeCollectorWithInplaceTriangle leafShapeCollector;
		hknpCdBody leafBody = queryBody;
		int vertexId = vertexIdOffset;
		for (hknpShapeKeyIterator<256> it(*queryShape, config); it.isValid(); it.next())
		{
			leafShapeCollector.reset(*queryBody.m_transform);
			queryShape->getLeafShapes(&it.getKey(), 1, &leafShapeCollector);
			leafShapeCollector.prepareShape(0);
			leafBody.m_leafShape = leafShapeCollector.m_shapeOut;
			leafBody.m_shapeKey = it.getKey();
			leafBody.m_transform = &leafShapeCollector.m_transformOut;
			vertexId += sdfShape->getSignedDistanceContacts(leafBody, maxDistance, vertexId, contactPointsOut);
		}
		return vertexId - vertexIdOffset;
	}
	else
	{
		if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << str_Unhandled_query_shape_dispatch_type; if ( hkError::messageError(0xf034cdff, assertBuf, str_E_Projects_Institute_Havok_Source_Physic, 111) ) { __debugbreak();; } } else;
		return 0;
	}
}

// src: PC_PDB_2019 0x1414da1a0
int hknpShapeUtil::getSignedDistanceContactsImpl(const hknpShape* sdfShape, const hknpCdBody& queryBody, hkReal maxDistance,
	int vertexIdOffset, hkBlockStream<hknpShape::SdfContactPoint>::Writer& contactPointsOut)
{
	return _getSignedDistanceContactsImpl(sdfShape, queryBody, maxDistance, vertexIdOffset, contactPointsOut);
}
}   // namespace ns_hknpShapeUtil_getSignedDistanceContactsImpl_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
