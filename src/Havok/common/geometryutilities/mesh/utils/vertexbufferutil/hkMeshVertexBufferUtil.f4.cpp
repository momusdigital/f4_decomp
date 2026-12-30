// Functions of Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x142001d10  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1597
namespace ns_hkMeshVertexBufferUtil_convert_Buffer {
extern const hkUint8 hkVertexFormat_s_dataTypeToSize[12];

struct hkVertexFormat
{
    enum ComponentType
    {
        TYPE_NONE,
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
        TYPE_VECTOR4
    };

    enum ComponentUsage
    {
        USAGE_COLOR = 3
    };

    enum HintFlags
    {
        HINT_NONE = 0
    };

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkEnum<ComponentUsage, hkUint8> m_usage;
        hkUint8 m_subUsage;
        hkFlags<HintFlags, hkUint8> m_hintFlags;

        int getSize() const
        {
            return m_dataType == TYPE_ARGB32 ? 4 : hkVertexFormat_s_dataTypeToSize[m_dataType] * m_numValues;
        }
    };
};

class hkMeshVertexBuffer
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
    };
};

class hkMeshVertexBufferUtil
{
public:
    typedef hkMeshVertexBuffer::LockedVertices::Buffer Buffer;

    static void stridedCopy(const void* src, int srcStride, void* dst, int dstStride, int size, int numVertices);
    static void convert(const Buffer& src, const Buffer& dst, int numVertices);

private:
    static void copy(const Buffer& src, const Buffer& dst, int numVertices)
    {
        stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, (src.m_element.getSize() + 3) & ~3,
                    numVertices);
    }
};

namespace
{
    typedef hkMeshVertexBuffer::LockedVertices::Buffer VertexBuffer;
}

void hkMeshVertexBufferUtil_convertUint8DwordToUint8(const VertexBuffer&, const VertexBuffer&, int); // Packed bytes to unsigned bytes.
void hkMeshVertexBufferUtil_convertUint8DwordToInt16(const VertexBuffer&, const VertexBuffer&, int); // Packed bytes to signed shorts.
void hkMeshVertexBufferUtil_convertInt16ToUint8Dword(const VertexBuffer&, const VertexBuffer&, int); // Signed shorts to packed bytes.
void hkMeshVertexBufferUtil_convertUint8DwordToArgb32(const VertexBuffer&, const VertexBuffer&, int); // Packed bytes to ARGB.
void hkMeshVertexBufferUtil_convertArgb32ToToFloat32(const VertexBuffer&, const VertexBuffer&, int); // ARGB to floats.
void hkMeshVertexBufferUtil_convertUint8DwordToFloat32(const VertexBuffer&, const VertexBuffer&, int); // Packed bytes to floats.
void hkMeshVertexBufferUtil_convertUint8ToUint8Dword(const VertexBuffer&, const VertexBuffer&, int); // Unsigned bytes to packed bytes.
void hkMeshVertexBufferUtil_convertUint8ToFloat32(const VertexBuffer&, const VertexBuffer&, int); // Unsigned bytes to floats.
void hkMeshVertexBufferUtil_convertUint8ToInt16(const VertexBuffer&, const VertexBuffer&, int); // Unsigned bytes to signed shorts.
void hkMeshVertexBufferUtil_convertUint8ToUint16(const VertexBuffer&, const VertexBuffer&, int); // Unsigned bytes to unsigned shorts.
void hkMeshVertexBufferUtil_convertFloat32ToUint8(const VertexBuffer&, const VertexBuffer&, int); // Floats to unsigned bytes.
void hkMeshVertexBufferUtil_convertInt16ToUint8(const VertexBuffer&, const VertexBuffer&, int); // Signed shorts to unsigned bytes.
void hkMeshVertexBufferUtil_convertFloat323FloatsToFloat324Floats(const VertexBuffer&, const VertexBuffer&, int); // Floats to a larger float element.
void hkMeshVertexBufferUtil_convertFloat32ToVector4(const VertexBuffer&, const VertexBuffer&, int); // Floats to a vector.
void hkMeshVertexBufferUtil_convertVector4ToFloat32Floats(const VertexBuffer&, const VertexBuffer&, int, int); // Vector to floats.
void hkMeshVertexBufferUtil_convertFloat32ToArgb32(const VertexBuffer&, const VertexBuffer&, int);
int hkError_messageWarning(int id, const char* description, const char* file, int line); // hkError warning.

// src: registered symbol
void hkMeshVertexBufferUtil::convert(const Buffer& srcBuffer, const Buffer& dstBuffer, int numVertices)
{
    const hkUint8 srcType = srcBuffer.m_element.m_dataType.val();
    const hkUint8 dstType = dstBuffer.m_element.m_dataType.val();

    if (srcType == dstType)
    {
        const hkUint8 numValues = srcBuffer.m_element.m_numValues;
        if (numValues == dstBuffer.m_element.m_numValues)
        {
            const int size = srcType == hkVertexFormat::TYPE_ARGB32 ? 4 : hkVertexFormat_s_dataTypeToSize[srcType] * numValues;
            return stridedCopy(srcBuffer.m_start, srcBuffer.m_stride, dstBuffer.m_start, dstBuffer.m_stride, (size + 3) & ~3,
                               numVertices);
        }
    }

    if ((srcType == hkVertexFormat::TYPE_INT16 || srcType == hkVertexFormat::TYPE_UINT16) &&
        (dstType == hkVertexFormat::TYPE_INT16 || dstType == hkVertexFormat::TYPE_UINT16))
    {
        copy(srcBuffer, dstBuffer, numVertices);
        return;
    }

    if (srcType == dstType)
    {
        const hkUint8 numValues = dstBuffer.m_element.m_numValues;
        if (srcBuffer.m_element.m_numValues >= numValues)
        {
            const int size = dstType == hkVertexFormat::TYPE_ARGB32 ? 4 : hkVertexFormat_s_dataTypeToSize[dstType] * numValues;
            return stridedCopy(srcBuffer.m_start, srcBuffer.m_stride, dstBuffer.m_start, dstBuffer.m_stride, (size + 3) & ~3,
                               numVertices);
        }
    }

    if (srcType == hkVertexFormat::TYPE_UINT8_DWORD)
    {
        switch (dstType)
        {
        case hkVertexFormat::TYPE_UINT8:
            return hkMeshVertexBufferUtil_convertUint8DwordToUint8(srcBuffer, dstBuffer, numVertices);
        case hkVertexFormat::TYPE_INT16:
            return hkMeshVertexBufferUtil_convertUint8DwordToInt16(srcBuffer, dstBuffer, numVertices);
        case hkVertexFormat::TYPE_ARGB32:
            return hkMeshVertexBufferUtil_convertUint8DwordToArgb32(srcBuffer, dstBuffer, numVertices);
        case hkVertexFormat::TYPE_FLOAT32:
            return hkMeshVertexBufferUtil_convertUint8DwordToFloat32(srcBuffer, dstBuffer, numVertices);
        }
    }
    else if (srcType == hkVertexFormat::TYPE_UINT8)
    {
        switch (dstBuffer.m_element.m_dataType)
        {
        case hkVertexFormat::TYPE_INT16:
            return hkMeshVertexBufferUtil_convertUint8ToInt16(srcBuffer, dstBuffer, numVertices);
        case hkVertexFormat::TYPE_UINT16:
            return hkMeshVertexBufferUtil_convertUint8ToUint16(srcBuffer, dstBuffer, numVertices);
        case hkVertexFormat::TYPE_UINT8_DWORD:
        case hkVertexFormat::TYPE_ARGB32:
            return hkMeshVertexBufferUtil_convertUint8ToUint8Dword(srcBuffer, dstBuffer, numVertices);
        case hkVertexFormat::TYPE_FLOAT32:
            return hkMeshVertexBufferUtil_convertUint8ToFloat32(srcBuffer, dstBuffer, numVertices);
        }
    }
    else if (srcType == hkVertexFormat::TYPE_INT16 || srcType == hkVertexFormat::TYPE_UINT16)
    {
        switch (dstBuffer.m_element.m_dataType)
        {
        case hkVertexFormat::TYPE_UINT8:
            hkMeshVertexBufferUtil_convertInt16ToUint8(srcBuffer, dstBuffer, numVertices);
            break;
        case hkVertexFormat::TYPE_UINT8_DWORD:
        case hkVertexFormat::TYPE_ARGB32:
            return hkMeshVertexBufferUtil_convertInt16ToUint8Dword(srcBuffer, dstBuffer, numVertices);
        }
    }
    else if (srcType == hkVertexFormat::TYPE_FLOAT32)
    {
        switch (dstType)
        {
        case hkVertexFormat::TYPE_UINT8:
            return hkMeshVertexBufferUtil_convertFloat32ToUint8(srcBuffer, dstBuffer, numVertices);
        case hkVertexFormat::TYPE_ARGB32:
            return hkMeshVertexBufferUtil_convertFloat32ToArgb32(srcBuffer, dstBuffer, numVertices);
        case hkVertexFormat::TYPE_FLOAT32:
            return hkMeshVertexBufferUtil_convertFloat323FloatsToFloat324Floats(srcBuffer, dstBuffer, numVertices);
        case hkVertexFormat::TYPE_VECTOR4:
            return hkMeshVertexBufferUtil_convertFloat32ToVector4(srcBuffer, dstBuffer, numVertices);
        }
    }
    else if (srcBuffer.m_element.m_dataType == hkVertexFormat::TYPE_VECTOR4 &&
             dstBuffer.m_element.m_dataType == hkVertexFormat::TYPE_FLOAT32 && srcBuffer.m_element.m_numValues == 1)
    {
        return hkMeshVertexBufferUtil_convertVector4ToFloat32Floats(srcBuffer, dstBuffer, dstBuffer.m_element.m_numValues, numVertices);
    }
    else
    {
        if (srcBuffer.m_element.m_dataType == hkVertexFormat::TYPE_UINT32)
        {
            if (srcBuffer.m_element.m_numValues == 1 && dstType == hkVertexFormat::TYPE_ARGB32)
            {
                return stridedCopy(srcBuffer.m_start, srcBuffer.m_stride, dstBuffer.m_start, dstBuffer.m_stride, 4, numVertices);
            }
            if (srcBuffer.m_element.m_numValues == 1 && srcBuffer.m_element.m_usage == hkVertexFormat::USAGE_COLOR &&
                dstType == hkVertexFormat::TYPE_FLOAT32)
            {
                Buffer color = srcBuffer;
                color.m_element.m_dataType = hkVertexFormat::TYPE_ARGB32;
                return hkMeshVertexBufferUtil_convertArgb32ToToFloat32(color, dstBuffer, numVertices);
            }
        }

        if (srcType == hkVertexFormat::TYPE_ARGB32 && srcBuffer.m_element.m_numValues == 1 &&
            dstType == hkVertexFormat::TYPE_UINT32)
        {
            return stridedCopy(srcBuffer.m_start, srcBuffer.m_stride, dstBuffer.m_start, dstBuffer.m_stride, 4, numVertices);
        }
        else if (srcType == hkVertexFormat::TYPE_ARGB32 && srcBuffer.m_element.m_numValues == 1 &&
                 dstType == hkVertexFormat::TYPE_FLOAT32)
        {
            return hkMeshVertexBufferUtil_convertArgb32ToToFloat32(srcBuffer, dstBuffer, numVertices);
        }
        else if (srcType == hkVertexFormat::TYPE_ARGB32 && srcBuffer.m_element.m_numValues == 4 &&
                 dstType == hkVertexFormat::TYPE_UINT8)
        {
            return hkMeshVertexBufferUtil_convertUint8DwordToUint8(srcBuffer, dstBuffer, numVertices);
        }
        else
        {
            char assertBuf[512];
            hkErrStream stream(assertBuf, sizeof(assertBuf));
            stream << "Cannot convert vertex format from " << int(srcBuffer.m_element.m_dataType) << " to "
                   << int(dstBuffer.m_element.m_dataType);
            hkError_messageWarning(0xabba4523, assertBuf, "Mesh\\Utils\\VertexBufferUtil\\hkMeshVertexBufferUtil.cpp", 1794);
        }
    }
}
}   // namespace ns_hkMeshVertexBufferUtil_convert_Buffer

// @f4 0x142002190  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1804
namespace ns_hkMeshVertexBufferUtil_isContiguous {
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  explicit __forceinline hkLocalArray(int count) : m_initialCapacity(count) {
    this->m_data = count ? hkAllocateStack<T>(count) : 0;
    this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
extern const unsigned char hkVertexFormat_s_dataTypeToSize[];
class hkVertexFormat {
public:
    struct Element {
        unsigned char m_dataType, m_numValues, m_usage, m_subUsage, m_flags, m_pad[3];
        int alignedSize() const {
            int size = m_dataType == 8 ? 4 : hkVertexFormat_s_dataTypeToSize[m_dataType]*m_numValues;
            return (size+3)&~3;
        }
    };
};
class hkMeshVertexBuffer {
public:
    struct LockedVertices {
        struct Buffer {
            void *m_start;
            int m_stride;
            hkVertexFormat::Element m_element;
        } m_buffers[32];
        int m_numBuffers, m_numVertices;
        hkBool m_isInterleaved;
    };
};
typedef hkMeshVertexBuffer::LockedVertices LockedVertices;
typedef LockedVertices::Buffer Buffer;
extern bool hkMeshVertexBufferUtil_orderBuffers(const Buffer &,const Buffer &);
extern void hkAlgorithm_quickSortRecursive_hkMeshVertexBuffer(Buffer *,int,int,bool (*)(const Buffer &,const Buffer &));
extern void hkString_memCpy(void *,const void *,int);
class hkMeshVertexBufferUtil {
public:
    static hkBool isContiguous(const LockedVertices &,void **,int &);
};
// src: PC_PDB_2019 0x142002190
hkBool hkMeshVertexBufferUtil::isContiguous(const LockedVertices &lockedVertices,void **startOut,int &dataSize) {
    const int count=lockedVertices.m_numBuffers;
    if (count<=0) return false;
    if (count==1) {
        *startOut=lockedVertices.m_buffers[0].m_start;
        dataSize=lockedVertices.m_buffers[0].m_element.alignedSize();
        return true;
    }
    hkLocalArray<Buffer> sorted(count);
    hkString_memCpy(sorted.begin(),lockedVertices.m_buffers,count*sizeof(Buffer));
    if (count>1) hkAlgorithm_quickSortRecursive_hkMeshVertexBuffer(sorted.begin(),0,count-1,hkMeshVertexBufferUtil_orderBuffers);
    char *start=static_cast<char *>(sorted[0].m_start);
    char *cursor=start;
    for (int i=0; i<count; ++i) {
        const Buffer &b=lockedVertices.m_buffers[i];
        if (b.m_start!=cursor) return false;
        cursor+=b.m_element.alignedSize();
    }
    dataSize=static_cast<int>(cursor-start);
    *startOut=start;
    return true;
}
}   // namespace ns_hkMeshVertexBufferUtil_isContiguous

// @f4 0x142002460  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1935
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkMeshVertexBufferUtil_getElementVectorArray_hkVertexFormat {
// src: rebuilt from the listing and PDB layouts; structure after Havok 2014 hkMeshVertexBuffer.h:215-290 and hkMeshVertexBufferUtil.h:105

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkMeshVertexBuffer;
class hkMeshVertexBufferUtil;
struct hkVertexFormat;
struct hkVertexFormat
{
    struct Element;
    enum ComponentType {};   // enumerators are not in the PDB facts
    enum ComponentUsage {};   // enumerators are not in the PDB facts
    enum HintFlags {};   // enumerators are not in the PDB facts
    // Havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h:111  (size 0x8)
    struct Element
    {
        hkEnum<hkVertexFormat::ComponentType,unsigned char> m_dataType;   // 0x0
        unsigned char m_numValues;   // 0x1
        hkEnum<hkVertexFormat::ComponentUsage,unsigned char> m_usage;   // 0x2
        unsigned char m_subUsage;   // 0x3
        hkFlags<hkVertexFormat::HintFlags,unsigned char> m_flags;   // 0x4
        unsigned char m_pad[3];   // 0x5
    };
    hkVertexFormat();   // callee 0x141ac79f0
    int findElementIndex(hkVertexFormat::ComponentUsage usage, int subUsage) const;   // callee 0x141ac7ba0
    hkVertexFormat::Element m_elements[32];   // 0x0
    int m_numElements;   // 0x100
};
class hkMeshVertexBufferUtil
{
public:
    static hkResult getElementVectorArray(hkMeshVertexBuffer * vertexBuffer, hkVertexFormat::ComponentUsage usage, int subUsage, hkArray<hkVector4f,hkContainerHeapAllocator> & vectorsOut);   // the target
};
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
	enum Flags { ACCESS_READ = 1, ACCESS_WRITE = 2, ACCESS_READ_WRITE = 3, ACCESS_WRITE_DISCARD = 4, ACCESS_ELEMENT_ARRAY = 8 };
	enum LockResult { RESULT_FAILURE = 0, RESULT_SUCCESS = 1, RESULT_IN_USE = 2 };
	struct LockInput
	{
		LockInput() : m_startVertex(0), m_numVertices(-1), m_noWait(false), m_contiguousAccess(false), m_lockFlags(ACCESS_READ_WRITE) {}
		int m_startVertex;
		int m_numVertices;
		hkBool m_noWait;
		hkBool m_contiguousAccess;
		int m_lockFlags;
	};
	struct PartialLockInput
	{
		PartialLockInput() {}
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
	virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData) = 0;
	virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData) = 0;
	virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData) = 0;
	virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData) = 0;
	virtual void unlock(const LockedVertices& lockedVertices) = 0;
};

hkResult hkMeshVertexBufferUtil::getElementVectorArray(hkMeshVertexBuffer* vertexBuffer, hkVertexFormat::ComponentUsage usage, int subUsage, hkArray<hkVector4f,hkContainerHeapAllocator>& vectorsOut)
{
	hkVertexFormat vertexFormat;
	vertexBuffer->getVertexFormat(vertexFormat);
	const int elementIndex = vertexFormat.findElementIndex(usage, subUsage);
	if (elementIndex < 0)
	{
		return HK_FAILURE;
	}
	hkMeshVertexBuffer::LockInput lockInput;
	hkMeshVertexBuffer::PartialLockInput partialLockInput;
	partialLockInput.m_numLockFlags = 1;
	partialLockInput.m_elementIndices[0] = elementIndex;
	partialLockInput.m_lockFlags[0] = hkMeshVertexBuffer::ACCESS_READ | hkMeshVertexBuffer::ACCESS_ELEMENT_ARRAY;
	hkMeshVertexBuffer::LockedVertices lockedVertices;
	if (vertexBuffer->partialLock(lockInput, partialLockInput, lockedVertices) != hkMeshVertexBuffer::RESULT_SUCCESS)
	{
		return HK_FAILURE;
	}
	vectorsOut.setSize(lockedVertices.m_numVertices);
	hkArray<hkFloat32, hkContainerTempAllocator> va;
	va.setSize(lockedVertices.m_numVertices * 4);
	vertexBuffer->getElementVectorArray(lockedVertices, 0, va.begin());
	for (int i = 0; i < lockedVertices.m_numVertices; i++)
	{
		vectorsOut[i].load<4, HK_IO_BYTE_ALIGNED>(&va[i * 4]);
	}
	vertexBuffer->unlock(lockedVertices);
	return HK_SUCCESS;
}

}   // namespace ns_hkMeshVertexBufferUtil_getElementVectorArray_hkVertexFormat
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x142005080  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkMeshVertexBuffer_LockedVertices_Buffer_dtor {



// hkMemoryRouter::s_memoryRouter (the TLS slot of the thread's router)
extern DWORD hkMemoryRouter_s_memoryRouter;


template<typename T>
__forceinline T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc(n * int(sizeof(T))));
}

template<typename T>
__forceinline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * int(sizeof(T)) + 127) & ~127);
}

struct hkVertexFormat
{
    struct Element
    {
        unsigned char m_dataType;
        unsigned char m_numValues;
        unsigned char m_usage;
        unsigned char m_subUsage;
        unsigned char m_flags;
    };
};

class hkMeshVertexBuffer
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
    };
};



template<typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    // Gives the lifo stack memory back (the elements too if they are still in it), then the heap buffer if it grew.
    // src: PC_PDB_2019 0x142005080
    ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

template hkLocalArray<hkMeshVertexBuffer::LockedVertices::Buffer>::~hkLocalArray();
}   // namespace ns_hkLocalArray_hkMeshVertexBuffer_LockedVertices_Buffer_dtor
