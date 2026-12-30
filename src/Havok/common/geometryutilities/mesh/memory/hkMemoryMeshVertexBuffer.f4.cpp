// Functions of Havok/common/geometryutilities/mesh/memory/hkMemoryMeshVertexBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkMeshVertexBuffer.h"

// @f4 0x141f5db20  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshVertexBuffer.cpp:16
namespace ns_hkMemoryMeshVertexBuffer_ctor_hkVertexFormat {



struct hkVertexFormat
{
public:
    hkVertexFormat() throw();
    char data[0x104];
};



class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    hkMemoryMeshVertexBuffer(const hkVertexFormat& format, int numVertices);
    void setVertexFormat(const hkVertexFormat& format);
    void setNumVerticesAndZero(int numVertices);

    hkVertexFormat m_format;                // 0x10
    int m_elementOffsets[32];               // 0x114
    hkArray<unsigned char> m_memory;        // 0x198
    int m_vertexStride;                     // 0x1a8
    hkBool m_locked;                          // 0x1ac
    int m_numVertices;                      // 0x1b0
    hkBool m_isBigEndian;                     // 0x1b4
    hkBool m_isSharable;                      // 0x1b5
};

// src: PC_PDB_2019 0x141f5db20
hkMemoryMeshVertexBuffer::hkMemoryMeshVertexBuffer(const hkVertexFormat& format, int numVertices)
    : m_locked(false)
{
    setVertexFormat(format);
    setNumVerticesAndZero(numVertices);
    m_isBigEndian = false;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_ctor_hkVertexFormat

// @f4 0x141f5ddc0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshVertexBuffer.cpp:237
namespace ns_hkMemoryMeshVertexBuffer_clone {
// Havok 2014.1: hkMeshVertexBuffer.h

struct hkVertexFormat
{
	enum { MAX_ELEMENTS = 32 };

	struct Element
	{
		hkUint8 m_dataType;
		hkUint8 m_numValues;
		hkUint8 m_usage;
		hkUint8 m_subUsage;
		hkUint8 m_flags;
		hkUint8 m_pad[3];
	};

	hkVertexFormat();
	hkVertexFormat(const hkVertexFormat& rhs);

	struct Element m_elements[hkVertexFormat::MAX_ELEMENTS];
	int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
	public:
		struct LockedVertices;
		struct LockInput;
		struct PartialLockInput;
		enum LockResult { RESULT_FAILURE = 0, RESULT_SUCCESS = 1, RESULT_IN_USE = 2 };

		hkMeshVertexBuffer() {}

		virtual hkMeshVertexBuffer* clone() = 0;
		virtual bool isSharable() = 0;
		virtual void getVertexFormat( hkVertexFormat& formatOut ) = 0;
		virtual int getNumVertices() = 0;
		virtual LockResult lock( const LockInput& input, LockedVertices& lockedVerticesOut ) = 0;
		virtual LockResult partialLock( const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut) = 0;
		virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData) = 0;
		virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData) = 0;
		virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData) = 0;
		virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData) = 0;
		virtual void unlock( const LockedVertices& lockedVertices ) = 0;
};

// Havok 2014.1: hkMemoryMeshVertexBuffer.h
class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
	public:
		hkMemoryMeshVertexBuffer(const hkVertexFormat& format, int numVertices);
		virtual ~hkMemoryMeshVertexBuffer();

		virtual void getVertexFormat( hkVertexFormat& formatOut );
		virtual int getNumVertices() { return m_numVertices; }
		virtual LockResult lock( const LockInput& input, LockedVertices& lockedVerticesOut );
		virtual LockResult partialLock( const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut);
		virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData);
		virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData);
		virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData);
		virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData);
		virtual void unlock( const LockedVertices& lockedVertices );
		virtual hkMeshVertexBuffer* clone();
		virtual bool isSharable() { return m_isSharable; }

	protected:
		struct hkVertexFormat m_format;
		int m_elementOffsets[hkVertexFormat::MAX_ELEMENTS];
		hkArray<hkUint8> m_memory;
		int m_vertexStride;
		hkBool m_locked;
		int m_numVertices;
		hkBool m_isBigEndian;
		hkBool m_isSharable;
};

// src: PC_PDB_2019 0x141f5ddc0
hkMeshVertexBuffer* hkMemoryMeshVertexBuffer::clone()
{
	if (m_isSharable)
	{
		addReference();
		return this;
	}

	hkMemoryMeshVertexBuffer* buffer = new hkMemoryMeshVertexBuffer(m_format, m_numVertices);
	const int size = m_numVertices * m_vertexStride;
	hkString::memCpy16(buffer->m_memory.begin(), m_memory.begin(), (size + 15) >> 4);
	buffer->m_memory.setSizeUnchecked(size);
	return buffer;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_clone
