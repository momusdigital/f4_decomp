// Functions of Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142002a00  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:2298
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok mesh types this file uses (layouts from the PC_PDB_2019 records), private stand-ins until the
// shared headers have them. hkReferencedObject, hkEnum, hkFlags and hkBool come from hkPlanarPrelude.h.

class hkMeshMaterialRegistry;
class hkMeshShape;
class hkMeshSectionCinfo;
class hkMeshBody;
class hkIndexedTransformSetCinfo;
class hkMeshMaterial;
class hkMeshTexture;

struct hkVertexFormat
{
	enum ComponentType
	{
		TYPE_NONE = 0,
		TYPE_INT8,
		TYPE_UINT8,
		TYPE_INT16,
		TYPE_UINT16,
		TYPE_INT32,
		TYPE_UINT32,
		TYPE_UINT8_DWORD,
		TYPE_ARGB32,
		TYPE_FLOAT16,
		TYPE_FLOAT32,
		TYPE_VECTOR4,
		TYPE_LAST
	};

	enum ComponentUsage
	{
		USAGE_NONE = 0,
		USAGE_POSITION = 1,
		USAGE_NORMAL,
		USAGE_COLOR,
		USAGE_TANGENT,
		USAGE_BINORMAL,
		USAGE_BLEND_MATRIX_INDEX,
		USAGE_BLEND_WEIGHTS,
		USAGE_BLEND_WEIGHTS_LAST_IMPLIED,
		USAGE_TEX_COORD,
		USAGE_POINT_SIZE,
		USAGE_USER,
		USAGE_LAST
	};

	enum HintFlags
	{
		FLAG_READ = 0x1,
		FLAG_WRITE = 0x2,
		FLAG_DYNAMIC = 0x4,
		FLAG_NOT_SHARED = 0x8
	};

	struct Element
	{
		hkEnum<ComponentType, hkUint8> m_dataType;
		hkUint8 m_numValues;
		hkEnum<ComponentUsage, hkUint8> m_usage;
		hkUint8 m_subUsage;
		hkFlags<HintFlags, hkUint8> m_flags;
		hkUint8 m_pad[3];

		__forceinline int calculateSize() const;
		__forceinline int calculateAlignedSize() const;
	};

	hkVertexFormat();
	hkVertexFormat(const hkVertexFormat& rhs);
	__forceinline ~hkVertexFormat() {}
	void operator=(const hkVertexFormat& rhs);
	bool operator==(const hkVertexFormat& rhs) const;
	__forceinline bool operator!=(const hkVertexFormat& rhs) const;

	Element m_elements[32];
	int m_numElements;
};

__forceinline bool hkVertexFormat::operator!=(const hkVertexFormat& rhs) const { return !(*this == rhs); }

// Bytes per component of each ComponentType (the SDK's size table).
extern const hkUint8 hkVertexFormat_s_dataTypeToSize[];

__forceinline int hkVertexFormat::Element::calculateSize() const
{
	if (m_dataType == TYPE_ARGB32)
	{
		return 4;
	}
	return hkVertexFormat_s_dataTypeToSize[m_dataType] * m_numValues;
}

__forceinline int hkVertexFormat::Element::calculateAlignedSize() const
{
	return HK_NEXT_MULTIPLE_OF(4, calculateSize());
}

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
	struct LockedVertices
	{
		struct Buffer
		{
			void* m_start;
			int m_stride;
			hkVertexFormat::Element m_element;
		};

		Buffer m_buffers[32];
		int m_numBuffers;
		int m_numVertices;
		hkBool m_isInterleaved;
	};

	enum Flags
	{
		ACCESS_READ = 1,
		ACCESS_WRITE = 2,
		ACCESS_READ_WRITE = 3,
		ACCESS_WRITE_DISCARD = 4,
		ACCESS_ELEMENT_ARRAY = 8
	};

	enum LockResult
	{
		RESULT_FAILURE = 0,
		RESULT_SUCCESS = 1,
		RESULT_IN_USE = 2
	};

	struct LockInput
	{
		__forceinline LockInput();

		int m_startVertex;
		int m_numVertices;
		hkBool m_noWait;
		hkBool m_contiguousAccess;
		int m_lockFlags;
	};

	struct PartialLockInput
	{
		int m_numLockFlags;
		int m_elementIndices[32];
		hkUint8 m_lockFlags[32];
	};

	virtual hkMeshVertexBuffer* clone() = 0;
	virtual bool isSharable() = 0;
	virtual void getVertexFormat(hkVertexFormat& formatOut) = 0;
	virtual int getNumVertices() = 0;
	virtual LockResult lock(const LockInput& input, LockedVertices& lockedVerticesOut) = 0;
	virtual LockResult partialLock(const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut) = 0;
	virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, float* compData) = 0;
	virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const float* compData) = 0;
	virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData) = 0;
	virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData) = 0;
	virtual void unlock(const LockedVertices& lockedVertices) = 0;
};

__forceinline hkMeshVertexBuffer::LockInput::LockInput()
	: m_startVertex(0)
	, m_numVertices(-1)
	, m_noWait(false)
	, m_contiguousAccess(false)
	, m_lockFlags(ACCESS_READ_WRITE)
{
}

class hkMeshSystem : public hkReferencedObject
{
public:
	virtual hkMeshMaterialRegistry* getMaterialRegistry() const = 0;
	virtual hkMeshShape* createShape(const hkMeshSectionCinfo* sections, int numSections) = 0;
	virtual hkMeshShape* createCompoundShape(const hkMeshShape* const* shapes, const hkMatrix4f* transforms, int numShapes) = 0;
	virtual hkMeshShape* createCompoundShape(const hkMeshShape* const* shapes, const hkQTransformf* transforms, int numShapes);
	virtual hkMeshBody* createBody(const hkMeshShape* shape, const hkMatrix4f& mat, hkIndexedTransformSetCinfo* transformSet) = 0;
	virtual hkMeshVertexBuffer* createVertexBuffer(const hkVertexFormat& vertexFormat, int numVertices) = 0;
	virtual hkMeshVertexBuffer* createVertexBuffer(const hkMeshVertexBuffer* templateVertexBuffer, int numVertices);
	virtual void findSuitableVertexFormat(const hkVertexFormat& format, hkVertexFormat& formatOut) = 0;
	virtual hkMeshMaterial* createMaterial() = 0;
	virtual hkMeshMaterial* cloneMaterial(const hkMeshMaterial* source) = 0;
	virtual hkMeshTexture* createTexture() = 0;
	virtual void addBody(hkMeshBody* body) = 0;
	virtual void removeBody(hkMeshBody* body) = 0;
	virtual void update() = 0;
	virtual void freeResources() = 0;
};

class hkMeshVertexBufferUtil
{
public:
	static void stridedCopy(const void* srcIn, int srcStride, void* dstIn, int dstStride, int eleSize, int numVertices);
	static void copy(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer, const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices);
	static void copy(const hkMeshVertexBuffer::LockedVertices& srcVertices, const hkMeshVertexBuffer::LockedVertices& dstVertices);
	static hkMeshVertexBuffer* concatVertexBuffers(hkMeshSystem* system, hkMeshVertexBuffer** buffers, int numBuffers);
};

// The two copy functions, defined before concatVertexBuffers as in the original unit. Seeing their
// bodies tells the compiler that copying does not change the destination's buffer count.

// @f4-second-body 0x142001a50
void hkMeshVertexBufferUtil::copy(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer, const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices)
{
	const int eleSize = srcBuffer.m_element.calculateAlignedSize();
	stridedCopy(srcBuffer.m_start, srcBuffer.m_stride, dstBuffer.m_start, dstBuffer.m_stride, eleSize, numVertices);
}

// @f4-second-body 0x1420019d0
void hkMeshVertexBufferUtil::copy(const hkMeshVertexBuffer::LockedVertices& srcVertices, const hkMeshVertexBuffer::LockedVertices& dstVertices)
{
	const int numVertices = srcVertices.m_numVertices;
	const int numBuffers = srcVertices.m_numBuffers;
	if (dstVertices.m_numVertices != numVertices && numBuffers == dstVertices.m_numBuffers)
	{
		return;
	}
	for (int i = 0; i < numBuffers; i++)
	{
		copy(srcVertices.m_buffers[i], dstVertices.m_buffers[i], numVertices);
	}
}

// src: PC_PDB_2019 0x142002a00
hkMeshVertexBuffer* hkMeshVertexBufferUtil::concatVertexBuffers(hkMeshSystem* system, hkMeshVertexBuffer** buffers, int numBuffers)
{
	if (numBuffers == 0)
	{
		return nullptr;
	}

	if (numBuffers == 1)
	{
		buffers[0]->addReference();
		return buffers[0];
	}

	hkVertexFormat vertexFormat;
	buffers[0]->getVertexFormat(vertexFormat);

	int vertexTotal = 0;
	for (int bufferIndex = 0; bufferIndex < numBuffers; bufferIndex++)
	{
		hkMeshVertexBuffer* sourceBuffer = buffers[bufferIndex];

		hkVertexFormat bufferVertexFormat;
		sourceBuffer->getVertexFormat(bufferVertexFormat);

		if (bufferVertexFormat != vertexFormat)
		{
			return nullptr;
		}
		vertexTotal += sourceBuffer->getNumVertices();
	}

	hkMeshVertexBuffer* outputBuffer = system->createVertexBuffer(vertexFormat, vertexTotal);
	if (!outputBuffer)
	{
		return nullptr;
	}

	hkMeshVertexBuffer::LockedVertices dstAllLocked;
	{
		hkMeshVertexBuffer::LockInput input;
		input.m_lockFlags = hkMeshVertexBuffer::ACCESS_WRITE | hkMeshVertexBuffer::ACCESS_WRITE_DISCARD;
		hkMeshVertexBuffer::LockResult lockOutcome = outputBuffer->lock(input, dstAllLocked);
		if (lockOutcome != hkMeshVertexBuffer::RESULT_SUCCESS)
		{
			outputBuffer->removeReference();
			return nullptr;
		}
	}

	{
		hkMeshVertexBuffer::LockedVertices dstLocked = dstAllLocked;

		for (int bufferIndex = 0; bufferIndex < numBuffers; bufferIndex++)
		{
			hkMeshVertexBuffer* sourceBuffer = buffers[bufferIndex];

			hkMeshVertexBuffer::LockInput input;
			input.m_lockFlags = hkMeshVertexBuffer::ACCESS_READ;
			hkMeshVertexBuffer::LockedVertices srcLocked;

			hkMeshVertexBuffer::LockResult lockOutcome = sourceBuffer->lock(input, srcLocked);
			if (lockOutcome != hkMeshVertexBuffer::RESULT_SUCCESS)
			{
				outputBuffer->removeReference();
				return nullptr;
			}

			dstLocked.m_numVertices = srcLocked.m_numVertices;

			hkMeshVertexBufferUtil::copy(srcLocked, dstLocked);

			sourceBuffer->unlock(srcLocked);

			const int sourceVertexCount = sourceBuffer->getNumVertices();
			for (int elementIndex = 0; elementIndex < dstLocked.m_numBuffers; elementIndex++)
			{
				hkMeshVertexBuffer::LockedVertices::Buffer& elementBuffer = dstLocked.m_buffers[elementIndex];
				elementBuffer.m_start = ((char*)elementBuffer.m_start) + (elementBuffer.m_stride * sourceVertexCount);
			}
		}
	}

	outputBuffer->unlock(dstAllLocked);
	return outputBuffer;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
