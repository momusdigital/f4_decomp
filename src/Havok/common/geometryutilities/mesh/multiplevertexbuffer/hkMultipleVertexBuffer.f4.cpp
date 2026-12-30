// Functions of Havok/common/geometryutilities/mesh/multiplevertexbuffer/hkMultipleVertexBuffer in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkClass.h"
#include "types/hkMeshVertexBuffer.h"

// @f4 0x141f5f610  Havok/common/geometryutilities/mesh/multiplevertexbuffer/hkMultipleVertexBuffer.cpp:40
namespace ns_hkMultipleVertexBuffer_ctor {
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator& get(const void*);
};
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return *reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
}




namespace hkTrait
{
    template<bool Value> struct TraitBool {};
}

template<class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template<> struct hkIsPodType<short>
{
    typedef hkTrait::TraitBool<true> type;
};
template<> struct hkIsPodType<hkMatrix4f>
{
    typedef hkTrait::TraitBool<true> type;
};



class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject();
    virtual const hkClass* getClassType() const;
protected:
    virtual void deleteThisReferencedObject() const;
public:
    union
    {
        mutable long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };

    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                unsigned int updated = (previous & 0xffff0000u) | ((previous + 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
        }
    }

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            unsigned int updated;
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                updated = (previous & 0xffff0000u) | ((previous - 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
            if ((updated & 0xffffu) == 0)
                deleteThisReferencedObject();
        }
    }

};






class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    virtual hkMeshVertexBuffer* clone();
};

struct hkVertexFormat
{
    struct Element
    {
        unsigned char m_usage;
        unsigned char m_subUsage;
        unsigned char m_dataType;
        unsigned char m_numValues;
        unsigned short m_flags;
        unsigned short m_alignment;
    };
    Element m_elements[32];
    int m_numElements;
    hkVertexFormat();
    void operator=(const hkVertexFormat&);
};

class hkMultipleVertexBuffer : public hkMeshVertexBuffer
{
public:
    struct LockedElement
    {
        unsigned char m_vertexBufferIndex;
        unsigned char m_elementIndex;
        unsigned char m_lockFlags;
        unsigned char m_dataType;
        unsigned char m_numValues;
        unsigned char m_stride;
        hkBool m_isLocked;
    };
    struct ElementInfo
    {
        unsigned char m_vertexBufferIndex;
        unsigned char m_elementIndex;
    };
    struct VertexBufferInfo
    {
        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;
        void* m_lockedVertices;
        hkBool m_isLocked;
        VertexBufferInfo& operator=(const VertexBufferInfo&);
    };
    hkVertexFormat m_vertexFormat;
    hkArray<LockedElement> m_lockedElements;
    hkRefPtr<hkMemoryMeshVertexBuffer> m_lockedBuffer;
    hkArray<ElementInfo> m_elementInfos;
    hkArray<VertexBufferInfo> m_vertexBufferInfos;
    int m_numVertices;
    hkBool m_isLocked;
    unsigned int m_updateCount;
    hkBool m_writeLock;
    hkBool m_isSharable;
    hkBool m_constructionComplete;

    hkMultipleVertexBuffer(const hkMultipleVertexBuffer& rhs);
    virtual ~hkMultipleVertexBuffer();
    virtual const hkClass* getClassType() const;
    virtual hkMeshVertexBuffer* clone();
};

// src: PC_PDB_2019 0x141f5f610
hkMultipleVertexBuffer::hkMultipleVertexBuffer(const hkMultipleVertexBuffer& rhs)
    : m_isLocked(0)
{
    m_numVertices = rhs.m_numVertices;
    m_vertexFormat = rhs.m_vertexFormat;
    m_elementInfos = rhs.m_elementInfos;
    m_vertexBufferInfos = rhs.m_vertexBufferInfos;
    const int vertexBufferCount = m_vertexBufferInfos.getSize();
    for (int index = 0; index < vertexBufferCount; ++index)
    {
        VertexBufferInfo& info = m_vertexBufferInfos[index];
        hkMeshVertexBuffer* buffer = info.m_vertexBuffer->clone();
        info.m_vertexBuffer = buffer;
        buffer->removeReference();
    }
    m_lockedElements.setSize(m_vertexFormat.m_numElements);
    m_constructionComplete = 0;
}
}   // namespace ns_hkMultipleVertexBuffer_ctor

// @f4 0x141f5fa20  Havok/common/geometryutilities/mesh/multiplevertexbuffer/hkMultipleVertexBuffer.cpp:63
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)





class hkMultipleVertexBuffer : public hkMeshVertexBuffer
{
public:
    hkMultipleVertexBuffer(const hkMultipleVertexBuffer& other);
    void completeConstruction();
    virtual hkMeshVertexBuffer* clone();

    static void* operator new(size_t size) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)size); }
    static void operator delete(void*) {}

    char pad[0x15d - 0x10];
    bool m_isSharable;                  // 0x15d
    char pad2[2];
};

// src: PC_PDB_2019 0x141f5fa20
hkMeshVertexBuffer* hkMultipleVertexBuffer::clone()
{
    if (!m_isSharable)
    {
        hkMultipleVertexBuffer* copy = new hkMultipleVertexBuffer(*this);
        copy->completeConstruction();
        return copy;
    }
    addReference();
    return this;
}

// @f4 0x141f60120  Havok/common/geometryutilities/mesh/multiplevertexbuffer/hkMultipleVertexBuffer.cpp:171
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSort")
namespace ns_hkMultipleVertexBuffer_lockElements {
// src: Havok 2013.2 Common/GeometryUtilities/Mesh/MultipleVertexBuffer/hkMultipleVertexBuffer.cpp:170-333, hkMultipleVertexBuffer.h:56-207, Common/GeometryUtilities/Mesh/hkMeshVertexBuffer.h:43-342, hkMeshVertexBuffer.inl:64-76, Common/GeometryUtilities/Mesh/Memory/hkMemoryMeshVertexBuffer.h:17-119, Common/GeometryUtilities/Mesh/Utils/VertexBufferUtil/hkMeshVertexBufferUtil.h:18-141, Common/Base/Algorithm/Sort/hkSort.h:178-195,394, hkSort.inl:141-150; PC_PDB_2019 0x141f60120

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkMemoryMeshVertexBuffer;
class hkMeshVertexBuffer;
class hkMeshVertexBufferUtil;
class hkMultipleVertexBuffer;
struct hkVertexFormat;

// src: Havok 2013.2 hkMeshVertexBuffer.h:43-206
struct hkVertexFormat
{
    enum { MAX_ELEMENTS = 32 };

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
        hkEnum<hkVertexFormat::ComponentType, hkUint8> m_dataType;   // 0x0
        hkUint8 m_numValues;                                         // 0x1
        hkEnum<hkVertexFormat::ComponentUsage, hkUint8> m_usage;     // 0x2
        hkUint8 m_subUsage;                                          // 0x3
        hkFlags<hkVertexFormat::HintFlags, hkUint8> m_flags;         // 0x4
        hkUint8 m_pad[3];                                            // 0x5
    };

    hkVertexFormat();   // callee 0x141ac79f0
    __forceinline ~hkVertexFormat() {}
    void addElement(const Element& element);   // callee 0x141ac7ca0
    void makeCanonicalOrder();   // callee 0x141ac7af0
    int findElementIndex(ComponentUsage dataUsage, int subUsage) const;   // callee 0x141ac7ba0

    struct Element m_elements[hkVertexFormat::MAX_ELEMENTS];   // 0x0
    int m_numElements;                                         // 0x100
};

// src: Havok 2013.2 hkMeshVertexBuffer.h:216-342, hkMeshVertexBuffer.inl:64-76
class hkMeshVertexBuffer : public hkReferencedObject
{
public:
    struct LockedVertices
    {
        __forceinline void* __cdecl operator new(hk_size_t nbytes)
        {
            void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(LockedVertices));
            return obj;
        }
        __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(LockedVertices));
            }
        }

        struct Buffer
        {
            void* m_start;                              // 0x0
            int m_stride;                               // 0x8
            struct hkVertexFormat::Element m_element;   // 0xc
        };

        struct Buffer m_buffers[hkVertexFormat::MAX_ELEMENTS];   // 0x0
        int m_numBuffers;                                        // 0x300
        int m_numVertices;                                       // 0x304
        hkBool m_isInterleaved;                                  // 0x308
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
        int m_startVertex;          // 0x0
        int m_numVertices;          // 0x4
        hkBool m_noWait;            // 0x8
        hkBool m_contiguousAccess;  // 0x9
        int m_lockFlags;            // 0xc
    };

    struct PartialLockInput
    {
        __forceinline PartialLockInput()
            : m_numLockFlags(0)
        {
        }

        int m_numLockFlags;                                  // 0x0
        int m_elementIndices[hkVertexFormat::MAX_ELEMENTS];  // 0x4
        hkUint8 m_lockFlags[hkVertexFormat::MAX_ELEMENTS];   // 0x84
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

// src: Havok 2013.2 hkMultipleVertexBuffer.h:56-207
class hkMultipleVertexBuffer : public hkMeshVertexBuffer
{
public:
    struct VertexBufferInfo
    {
        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;                   // 0x0
        struct hkMeshVertexBuffer::LockedVertices* m_lockedVertices;   // 0x8
        hkBool m_isLocked;                                             // 0x10
    };

    struct ElementInfo
    {
        hkUint8 m_vertexBufferIndex;   // 0x0
        hkUint8 m_elementIndex;        // 0x1
    };

    struct LockedElement
    {
        hkUint8 m_vertexBufferIndex;   // 0x0
        hkUint8 m_elementIndex;        // 0x1
        hkUint8 m_lockedBufferIndex;   // 0x2
        hkUint8 m_vertexFormatIndex;   // 0x3
        hkUint8 m_lockFlags;           // 0x4
        hkUint8 m_outputBufferIndex;   // 0x5
        hkInt8 m_emulatedIndex;        // 0x6
    };

protected:
    void _unlockVertexBuffers();   // callee 0x141f60060
    hkMeshVertexBuffer::LockResult _lockElements(const hkMeshVertexBuffer::LockInput& input, hkMeshVertexBuffer::LockedVertices& lockedOut);

protected:
    struct hkVertexFormat m_vertexFormat;                    // 0x10
    hkArray<struct LockedElement> m_lockedElements;          // 0x118
    hkRefPtr<hkMemoryMeshVertexBuffer> m_lockedBuffer;       // 0x128
    hkArray<struct ElementInfo> m_elementInfos;              // 0x130
    hkArray<struct VertexBufferInfo> m_vertexBufferInfos;    // 0x140
    int m_numVertices;                                       // 0x150
    hkBool m_isLocked;                                       // 0x154
    hkUint32 m_updateCount;                                  // 0x158
    hkBool m_writeLock;                                      // 0x15c
    hkBool m_isSharable;                                     // 0x15d
    hkBool m_constructionComplete;                           // 0x15e
};

bool __cdecl hkMultipleVertexBuffer_less(const hkMultipleVertexBuffer::LockedElement& a, const hkMultipleVertexBuffer::LockedElement& b);   // src: PC_PDB_2019 0x141f617d0 hkMultipleVertexBuffer::_less

// src: Havok 2013.2 hkMemoryMeshVertexBuffer.h:17-119
class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    hkMemoryMeshVertexBuffer(const hkVertexFormat& format, int numVertices);   // callee 0x141f5db20
    virtual ~hkMemoryMeshVertexBuffer();
    virtual void getVertexFormat(hkVertexFormat& formatOut);
    virtual int getNumVertices();
    virtual LockResult lock(const LockInput& input, LockedVertices& lockedVerticesOut);
    virtual LockResult partialLock(const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut);
    virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData);
    virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData);
    virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData);
    virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData);
    virtual void unlock(const LockedVertices& lockedVertices);
    virtual hkMeshVertexBuffer* clone();
    virtual bool isSharable();
    void getLockedVerticesBuffer(int elementIndex, LockedVertices::Buffer& buffer);   // callee 0x141f5de90

protected:
    struct hkVertexFormat m_format;                      // 0x10
    int m_elementOffsets[hkVertexFormat::MAX_ELEMENTS];  // 0x114
    hkArray<hkUint8> m_memory;                           // 0x198
    int m_vertexStride;                                  // 0x1a8
    hkBool m_locked;                                     // 0x1ac
    int m_numVertices;                                   // 0x1b0
    hkBool m_isBigEndian;                                // 0x1b4
    hkBool m_isSharable;                                 // 0x1b5
};

// src: Havok 2013.2 hkMeshVertexBufferUtil.h:18-141
class hkMeshVertexBufferUtil
{
public:
    static void __cdecl convert(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer, const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices);   // callee 0x142001d10
};

// src: Havok 2013.2 hkSort.h:178-195,394, hkSort.inl:141-150
namespace hkAlgorithm
{
    template<typename T, typename L>
    __forceinline void __cdecl quickSort(T* pArr, int iSize, L cmpLess);

    template<typename T, typename L>
    void __cdecl quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template<typename T, typename L>
    void __cdecl quickSort(T* pArr, int iSize, L cmpLess)
    {
        if (iSize > 1)
        {
            int low = 0;
            int high = iSize - 1;
            quickSortRecursive(pArr, low, high, cmpLess);
        }
    }
}
#define hkSort hkAlgorithm::quickSort

// src: Havok 2013.2 hkMultipleVertexBuffer.cpp:170-333
hkMeshVertexBuffer::LockResult hkMultipleVertexBuffer::_lockElements(const hkMeshVertexBuffer::LockInput& input, hkMeshVertexBuffer::LockedVertices& lockedOut)
{
    for (int i = 0; i < m_vertexBufferInfos.getSize(); ++i)
    {
        m_vertexBufferInfos[i].m_lockedVertices = new hkMeshVertexBuffer::LockedVertices();
    }

    const int numElements = m_lockedElements.getSize();
    const int numVertices = input.m_numVertices < 0 ? m_numVertices - input.m_startVertex : input.m_numVertices;

    hkSort(m_lockedElements.begin(), m_lockedElements.getSize(), hkMultipleVertexBuffer_less);

    {
        LockedElement* start = m_lockedElements.begin();
        LockedElement* end = m_lockedElements.end();

        while (start < end)
        {
            int vertexBufferIndex = start->m_vertexBufferIndex;

            LockedElement* cur = start + 1;
            while (cur < end && cur->m_vertexBufferIndex == vertexBufferIndex)
            {
                cur++;
            }

            VertexBufferInfo& bufferInfo = m_vertexBufferInfos[vertexBufferIndex];
            const int numLockElements = int(cur - start);

            {
                hkMeshVertexBuffer::PartialLockInput partialInput;

                partialInput.m_numLockFlags = numLockElements;
                for (int i = 0; i < numLockElements; i++)
                {
                    partialInput.m_elementIndices[i] = start[i].m_elementIndex;
                    partialInput.m_lockFlags[i] = start[i].m_lockFlags;
                    start[i].m_lockedBufferIndex = hkUint8(i);
                }

                if (bufferInfo.m_lockedVertices == 0)
                {
                    bufferInfo.m_lockedVertices = new hkMeshVertexBuffer::LockedVertices();
                }

                hkMeshVertexBuffer::LockResult res = bufferInfo.m_vertexBuffer->partialLock(input, partialInput, *bufferInfo.m_lockedVertices);

                if (res != hkMeshVertexBuffer::RESULT_SUCCESS)
                {
                    _unlockVertexBuffers();
                    return res;
                }
            }

            bufferInfo.m_isLocked = true;

            start = cur;
        }
    }

    lockedOut.m_numBuffers = numElements;
    lockedOut.m_numVertices = numVertices;
    lockedOut.m_isInterleaved = false;

    hkVertexFormat emulateFormat;
    for (int i = 0; i < numElements; i++)
    {
        LockedElement& lockedElement = m_lockedElements[i];
        VertexBufferInfo& bufferInfo = m_vertexBufferInfos[lockedElement.m_vertexBufferIndex];

        hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer = bufferInfo.m_lockedVertices->m_buffers[lockedElement.m_lockedBufferIndex];
        hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer = lockedOut.m_buffers[lockedElement.m_outputBufferIndex];

        const hkVertexFormat::Element& srcElement = srcBuffer.m_element;
        const hkVertexFormat::Element& dstElement = m_vertexFormat.m_elements[lockedElement.m_vertexFormatIndex];

        if (dstElement.m_dataType != srcElement.m_dataType || dstElement.m_numValues != srcElement.m_numValues)
        {
            if ((srcElement.m_dataType == hkVertexFormat::TYPE_VECTOR4 && srcElement.m_numValues == 1 &&
                 dstElement.m_dataType == hkVertexFormat::TYPE_FLOAT32 && dstElement.m_numValues <= 4))
            {
                dstBuffer = srcBuffer;

                hkVertexFormat::Element& ele = dstBuffer.m_element;
                ele.m_dataType = dstElement.m_dataType;
                ele.m_numValues = dstElement.m_numValues;

                lockedElement.m_emulatedIndex = -1;
            }
            else
            {
                emulateFormat.addElement(dstElement);
                lockedElement.m_emulatedIndex = 0;

                dstBuffer.m_element = dstElement;
            }
        }
        else
        {
            dstBuffer = srcBuffer;
            lockedElement.m_emulatedIndex = -1;
        }
    }
    if (emulateFormat.m_numElements <= 0)
    {
        m_isLocked = true;
        return RESULT_SUCCESS;
    }

    emulateFormat.makeCanonicalOrder();
    m_lockedBuffer = new hkMemoryMeshVertexBuffer(emulateFormat, numVertices);
    m_lockedBuffer->removeReference();

    for (int i = 0; i < numElements; i++)
    {
        LockedElement& lockedElement = m_lockedElements[i];

        if (lockedElement.m_emulatedIndex >= 0)
        {
            const hkVertexFormat::Element& dstElement = m_vertexFormat.m_elements[lockedElement.m_vertexFormatIndex];
            lockedElement.m_emulatedIndex = hkInt8(emulateFormat.findElementIndex(dstElement.m_usage, dstElement.m_subUsage));

            hkMeshVertexBuffer::LockedVertices::Buffer dstBuffer;
            m_lockedBuffer->getLockedVerticesBuffer(lockedElement.m_emulatedIndex, dstBuffer);

            if ((lockedElement.m_lockFlags & hkMeshVertexBuffer::ACCESS_WRITE_DISCARD) == 0)
            {
                VertexBufferInfo& bufferInfo = m_vertexBufferInfos[lockedElement.m_vertexBufferIndex];
                hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer = bufferInfo.m_lockedVertices->m_buffers[lockedElement.m_lockedBufferIndex];

                hkMeshVertexBufferUtil::convert(srcBuffer, dstBuffer, numVertices);
            }

            hkMeshVertexBuffer::LockedVertices::Buffer& lockedBuffer = lockedOut.m_buffers[lockedElement.m_outputBufferIndex];
            lockedBuffer.m_start = dstBuffer.m_start;
            lockedBuffer.m_stride = dstBuffer.m_stride;
        }
    }

    m_isLocked = true;
    return RESULT_SUCCESS;
}
}   // namespace ns_hkMultipleVertexBuffer_lockElements
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSort")

// @f4 0x141f60db0
namespace ns_hkMultipleVertexBuffer_dtor {
// src: PC_PDB_2019 0x141f60db0

// The vertex declaration occupies 0x108 bytes; only its size matters here,
// since it places m_lockedElements at 0x118.
struct hkVertexFormat
{
    unsigned char m_data[0x108];
};

// One lock record in m_lockedElements. The array frees 7 bytes per element.
struct LockedElement
{
    unsigned char m_stream;
    unsigned char m_element;
    unsigned char m_vertex0;
    unsigned char m_vertex1;
    unsigned char m_vertex2;
    unsigned char m_vertex3;
    unsigned char m_flags;
};

// Element of m_elementInfos: 2 bytes each, no destructor.
struct ElementInfo
{
    unsigned short m_offset;
};

// Element of m_vertexBufferInfos: 24 bytes, led by a reference-counted buffer.
struct VertexBufferInfo
{
    hkRefPtr<hkReferencedObject> m_buffer;   // 0x00
    unsigned int m_vertexCount;              // 0x08
    unsigned int m_firstVertex;              // 0x0c
    unsigned int m_unk10;                    // 0x10
    unsigned int m_unk14;                    // 0x14
};

class __declspec(novtable) hkMultipleVertexBuffer : public hkReferencedObject
{
public:
    virtual ~hkMultipleVertexBuffer();

private:
    hkVertexFormat m_vertexFormat;                                            // 0x10
    hkArray<LockedElement, hkContainerHeapAllocator> m_lockedElements;        // 0x118
    hkRefPtr<hkReferencedObject> m_lockedBuffer;                              // 0x128
    hkArray<ElementInfo, hkContainerHeapAllocator> m_elementInfos;            // 0x130
    hkArray<VertexBufferInfo, hkContainerHeapAllocator> m_vertexBufferInfos;  // 0x140
    int m_numVertices;                                                        // 0x150
    hkBool m_isLocked;                                                        // 0x154
    unsigned int m_updateCount;                                               // 0x158
    hkBool m_writeLock;                                                       // 0x15c
    hkBool m_isSharable;                                                      // 0x15d
    hkBool m_constructionComplete;                                            // 0x15e
};

hkMultipleVertexBuffer::~hkMultipleVertexBuffer()
{
}
}   // namespace ns_hkMultipleVertexBuffer_dtor
