// Functions of Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include "havok_base.h"
#include <windows.h>

// @f4 0x142000110  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:144
namespace ns_hkMeshVertexBufferUtil_getElementVectorArray_Buffer {
extern __m128 g_vectorfConstants_2_m128_f32_0;
extern __m128 g_vectorfConstants_3_m128_f32_0;
extern __m128 g_vectorfConstants_28_m128_f32_0;

struct hkVertexFormat {
    enum DataType {
        TYPE_NONE = 0,
        TYPE_ARGB32 = 8,
        TYPE_FLOAT32 = 10
    };
    struct Element {
        hkEnum<DataType, hkUint8> m_dataType;
        uint8_t m_numValues;
        uint8_t m_usage;
        uint8_t m_subUsage;
        uint8_t m_flags;
        uint8_t m_hint;
        uint8_t m_shared;
        uint8_t m_unused;
    };
};

class hkMeshVertexBuffer {
public:
    struct LockedVertices {
        struct Buffer {
            void* m_start;
            int m_stride;
            hkVertexFormat::Element m_element;
        };
    };
};

class hkMeshVertexBufferUtil {
public:
    static void stridedCopy(const void* src, int srcStride, void* dst, int dstStride, int elemSize, int numElems);
    static hkResult getElementVectorArray(const hkMeshVertexBuffer::LockedVertices::Buffer& buffer, float* out, int numVertices);
};

// src: PC_PDB_2019 0x142000110
hkResult hkMeshVertexBufferUtil::getElementVectorArray(const hkMeshVertexBuffer::LockedVertices::Buffer& buffer, float* out, int numVertices) {
    switch (buffer.m_element.m_dataType) {
        case hkVertexFormat::TYPE_FLOAT32: {
            const int numValues = buffer.m_element.m_numValues;
            if (numValues < 4) {
                hkVector4f fill;
                fill.m_quad = g_vectorfConstants_2_m128_f32_0;
                hkVector4f* dst = reinterpret_cast<hkVector4f*>(out);
                for (int i = numVertices - 1; i >= 0; --i) {
                    *dst++ = fill;
                }
            }
            int count = numValues;
            if (count > 4) {
                count = 4;
            }
            stridedCopy(buffer.m_start, buffer.m_stride, out, 16, count * 4, numVertices);
            break;
        }
        case hkVertexFormat::TYPE_ARGB32: {
            const uint8_t* src = static_cast<const uint8_t*>(buffer.m_start);
            if (numVertices > 0) {
                const int stride = buffer.m_stride;
                float* dst = out;
                for (int i = 0; i < numVertices; ++i) {
                    const uint32_t packed = *reinterpret_cast<const uint32_t*>(src);
                    src += stride;
                    const int b0 = static_cast<int>(packed & 0xff);
                    const int b1 = static_cast<int>((packed >> 8) & 0xff);
                    const int b2 = static_cast<int>((packed >> 16) & 0xff);
                    const int b3 = static_cast<int>(packed >> 24);
                    const __m128i v = _mm_setr_epi32(b0, b1, b2, b3);
                    const __m128 f = _mm_mul_ps(_mm_cvtepi32_ps(v), g_vectorfConstants_28_m128_f32_0);
                    _mm_storeu_ps(dst, f);
                    dst += 4;
                }
            }
            break;
        }
        default:
            return HK_FAILURE;
    }

    if (buffer.m_element.m_usage == 8) {
        for (int i = numVertices - 1; i >= 0; --i) {
            hkVector4f v;
            v.load<3>(out + (i << 2));
            hkSimdFloat32 sum = v.horizontalAdd<3>();
            hkSimdFloat32 one;
            one.m_real = g_vectorfConstants_3_m128_f32_0;
            hkSimdFloat32 w;
            w.setSub(one, sum);
            hkSimdFloat32 zero;
            zero.setZero();
            w.setMax(w, zero);
            v.setComponent<3>(w);
            v.store<4, HK_IO_NATIVE_ALIGNED>(out + (i << 2));
        }
    }

    return HK_SUCCESS;
}
}   // namespace ns_hkMeshVertexBufferUtil_getElementVectorArray_Buffer

// @f4 0x1420002c0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:48
namespace ns_hkMeshVertexBufferUtil_getIndexedElementVectorArray {
struct hkVertexFormat
{
    enum ComponentType
    {
        TYPE_UINT8 = 2,
        TYPE_ARGB32 = 8,
        TYPE_FLOAT32 = 10
    };

    enum ComponentUsage
    {
        USAGE_COLOR = 3
    };

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkEnum<ComponentUsage, hkUint8> m_usage;
        hkUint8 m_formatDetails[5];
    };
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices
    {
        struct Buffer
        {
            const hkUint8* m_start;
            int m_stride;
            hkVertexFormat::Element m_element;
        };
    };
};

class hkMeshVertexBufferUtil
{
public:
    static hkResult getIndexedElementVectorArray(const hkMeshVertexBuffer::LockedVertices::Buffer& buffer,
                                                 const int* vertexIndices, float* vectors, int numVertices);
};

extern const hkVector4f g_vectorfConstants_28_m128_f32_0;

// src: PC_PDB_2019 0x1420002c0
hkResult hkMeshVertexBufferUtil::getIndexedElementVectorArray(
    const hkMeshVertexBuffer::LockedVertices::Buffer& buffer, const int* indices, float* out, int numVertices)
{
    hkVertexFormat::Element element = buffer.m_element;
    if (element.m_usage == hkVertexFormat::USAGE_COLOR && element.m_numValues == 4 &&
        element.m_dataType == hkVertexFormat::TYPE_UINT8)
    {
        element.m_dataType = hkVertexFormat::TYPE_ARGB32;
    }

    switch (element.m_dataType)
    {
        case hkVertexFormat::TYPE_FLOAT32:
        {
            const int numComponents = hkMath::min2(4, int(element.m_numValues));
            switch (numComponents)
            {
                case 1:
                    for (int i = 0; i < numVertices; ++i)
                    {
                        const float* src = reinterpret_cast<const float*>(
                            buffer.m_start + hkLong(indices[i]) * buffer.m_stride);
                        out[4 * i] = src[0];
                        out[4 * i + 1] = 0.0f;
                        out[4 * i + 2] = 0.0f;
                        out[4 * i + 3] = 0.0f;
                    }
                    break;
                case 2:
                    for (int i = 0; i < numVertices; ++i)
                    {
                        const float* src = reinterpret_cast<const float*>(
                            buffer.m_start + indices[i] * buffer.m_stride);
                        out[4 * i] = src[0];
                        out[4 * i + 1] = src[1];
                        out[4 * i + 2] = 0.0f;
                        out[4 * i + 3] = 0.0f;
                    }
                    break;
                case 3:
                    for (int i = 0; i < numVertices; ++i)
                    {
                        const float* src = reinterpret_cast<const float*>(
                            buffer.m_start + indices[i] * buffer.m_stride);
                        out[4 * i] = src[0];
                        out[4 * i + 1] = src[1];
                        out[4 * i + 2] = src[2];
                        out[4 * i + 3] = 0.0f;
                    }
                    break;
                case 4:
                    for (int i = 0; i < numVertices; ++i)
                    {
                        const float* src = reinterpret_cast<const float*>(
                            buffer.m_start + indices[i] * buffer.m_stride);
                        out[4 * i] = src[0];
                        out[4 * i + 1] = src[1];
                        out[4 * i + 2] = src[2];
                        out[4 * i + 3] = src[3];
                    }
                    break;
            }
            break;
        }
        case hkVertexFormat::TYPE_ARGB32:
            for (int i = 0; i < numVertices; ++i)
            {
                const int rgba = *reinterpret_cast<const int*>(
                    buffer.m_start + hkLong(indices[i]) * buffer.m_stride);
                hkIntVector channels;
                channels.set(hkUint8(rgba), hkUint8(rgba >> 8), hkUint8(rgba >> 16), hkUint8(rgba >> 24));
                hkVector4f color;
                channels.convertS32ToF32(color);
                color.mul(g_vectorfConstants_28_m128_f32_0);
                color.store<4, HK_IO_BYTE_ALIGNED>(out + i * 4);
            }
            break;
        default:
            return HK_FAILURE;
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkMeshVertexBufferUtil_getIndexedElementVectorArray

// @f4 0x142000820  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:17
extern void hkMeshVertexBufferUtil_getElementVectorArray_Buffer(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t hkMeshVertexBufferUtil_getElementVectorArray(uint64_t argument1,int64_t argument2,int argument3,uint64_t argument4)
{
  hkMeshVertexBufferUtil_getElementVectorArray_Buffer((uint64_t)(argument1), (uint64_t)(argument2 + (int64_t)argument3 * 0x18), (uint64_t)(argument4), (uint32_t)(*(uint32_t *)(argument2 + 0x304)))
  ;
  return argument1;
}

// @f4 0x142000860  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:23
namespace ns_hkMeshVertexBufferUtil_getElementVectorArray_hkBitField {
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

	struct Element m_elements[hkVertexFormat::MAX_ELEMENTS];
	int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
	public:
		struct LockedVertices
		{
			struct Buffer
			{
				void* m_start;
				int   m_stride;
				struct hkVertexFormat::Element m_element;
			};

			struct Buffer m_buffers[ hkVertexFormat::MAX_ELEMENTS ];
			int m_numBuffers;
			int m_numVertices;
			hkBool m_isInterleaved;
		};
};

// Havok 2014.1: hkBitField.h (hkBitFieldBase< hkBitFieldStorage< hkArray<hkUint32> > >)
class hkBitField
{
	public:
		__forceinline int getSize() const { return m_storage.m_numBits; }

		__forceinline int get(int index) const
		{
			const int wordIdx = (index >> 5);
			return ((m_storage.m_words[wordIdx] >> (index & 31)) & 1);
		}

	protected:
		struct Storage
		{
			hkArray<hkUint32> m_words;
			int m_numBits;
		};
		Storage m_storage;
};

// Havok 2014.1: hkMeshVertexBufferUtil.h
class hkMeshVertexBufferUtil
{
	public:
		typedef hkMeshVertexBuffer::LockedVertices LockedVertices;
		typedef hkMeshVertexBuffer::LockedVertices::Buffer Buffer;

		static hkResult __cdecl getElementVectorArray(const Buffer& buffer, hkFloat32* out, int numVertices);
		static hkResult __cdecl getElementVectorArray(const LockedVertices& lockedVertices, int bufferIndex, const hkBitField& verticesToRetrieve, hkFloat32* dst);
};

// src: PC_PDB_2019 0x142000860
hkResult __cdecl hkMeshVertexBufferUtil::getElementVectorArray(const LockedVertices& lockedVertices, int bufferIndex, const hkBitField& verticesToRetrieve, hkFloat32* dst)
{
	Buffer lBuffer = lockedVertices.m_buffers[bufferIndex];
	hkUint8* start = (hkUint8*)lBuffer.m_start;

	int numSet = 0;
	for (int i = 0; i < verticesToRetrieve.getSize(); i++)
	{
		if (verticesToRetrieve.get(i))
		{
			lBuffer.m_start = start + lBuffer.m_stride * i;
			if (getElementVectorArray(lBuffer, dst + (numSet << 2), 1) != HK_SUCCESS)
			{
				return HK_FAILURE;
			}
			numSet++;
		}
	}
	return HK_SUCCESS;
}
}   // namespace ns_hkMeshVertexBufferUtil_getElementVectorArray_hkBitField

// @f4 0x142000950  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:220
void hkMeshVertexBufferUtil_stridedZero(void*, int, int, int);
void hkMeshVertexBufferUtil_stridedCopy(void const*, int, void*, int, int, int);

extern __m128 g_vectorfConstants_13_m128_f32_0;
extern __m128 hkIntVector_setConvertF32toS32_two31;

__int64 hkMeshVertexBufferUtil_setElementVectorArray_Buffer(__int64 obj, __int64 obj2, __int64 obj3, int value)
{
    unsigned int value2 = *(unsigned char*)(obj2 + 0xc);
    __int64 cursor = obj3;
    if (value2 != 8) {
        if (value2 != 10) {
            *(int*)obj = 1;
            return obj;
        }
        unsigned int value3 = *(unsigned char*)(obj2 + 0xd);
        unsigned int value4 = value3 << 2;
        if ((int)value3 > 4) {
            hkMeshVertexBufferUtil_stridedZero((void*)(*(__int64*)obj2 + 16), *(int*)(obj2 + 8), (int)(value4 + -16), value);
        }
        hkMeshVertexBufferUtil_stridedCopy((void const*)cursor, 16, (void*)*(__int64*)obj2, *(int*)(obj2 + 8), (int)value4, value);
    } else {
        __int64 ptr = *(__int64*)obj2;
        __m128 scale = g_vectorfConstants_13_m128_f32_0;
        __m128 zero = _mm_setzero_ps();
        if (value > 0) {
            __int64 stride = *(int*)(obj2 + 8);
            __int64 count = (unsigned int)value;
            do {
                __m128 v = _mm_mul_ps(_mm_loadu_ps((float*)cursor), scale);
                cursor += 16;
                __m128 mask = _mm_cmplt_ps(v, scale);
                __m128 clamped = _mm_or_ps(_mm_and_ps(mask, v), _mm_andnot_ps(mask, scale));
                __m128 m = _mm_max_ps(zero, clamped);
                __m128i r = _mm_xor_si128(
                    _mm_castps_si128(_mm_cmple_ps(hkIntVector_setConvertF32toS32_two31, m)),
                    _mm_cvttps_epi32(m));
                *(int*)ptr = ((((((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(r, 255)) << 8) | (unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(r, 170))) << 8) | (unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(r, 85))) << 8) | (unsigned int)_mm_cvtsi128_si32(r);
                ptr += stride;
                --count;
            } while (count != 0);
        }
    }
    *(int*)obj = 0;
    return obj;
}

// @f4 0x142000aa0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:205
extern void hkMeshVertexBufferUtil_setElementVectorArray_Buffer(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t hkMeshVertexBufferUtil_setElementVectorArray(uint64_t argument1,int64_t argument2,int argument3,uint64_t argument4)
{
  hkMeshVertexBufferUtil_setElementVectorArray_Buffer((uint64_t)(argument1), (uint64_t)(argument2 + (int64_t)argument3 * 0x18), (uint64_t)(argument4), (uint32_t)(*(uint32_t *)(argument2 + 0x304)))
  ;
  return argument1;
}

// @f4 0x142000ae0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:211
namespace ns_hkMeshVertexBufferUtil_setElementVectorArray_2 {


class hkMeshVertexBuffer
{
public:
    struct LockedVertices
    {
        struct Buffer
        {
            void* m_start;
            int m_stride;
            uint64_t m_element;
        };

        Buffer m_buffers[32];
        int m_numBuffers;
        int m_numVertices;
        bool m_isInterleaved;
    };
};

class hkMeshVertexBufferUtil
{
public:
    static hkResult setElementVectorArray(const hkMeshVertexBuffer::LockedVertices::Buffer& buffer, const float* src, int numVertices);
    static hkResult setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& srcLockedVertices, int bufferIndex, int dstStartVertex, const float* src, int numVertices);
};

// src: PC_PDB_2019 0x142000ae0
hkResult hkMeshVertexBufferUtil::setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& srcLockedVertices, int bufferIndex, int dstStartVertex, const float* src, int numVertices)
{
    // Point a copy of the buffer description at the first destination vertex.
    hkMeshVertexBuffer::LockedVertices::Buffer buffer = srcLockedVertices.m_buffers[bufferIndex];
    buffer.m_start = static_cast<char*>(buffer.m_start) + buffer.m_stride * dstStartVertex;
    return setElementVectorArray(buffer, src, numVertices);
}
}   // namespace ns_hkMeshVertexBufferUtil_setElementVectorArray_2

// @f4 0x142000b40  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:268
namespace ns_hkMeshVertexBufferUtil_getElementIntArray {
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
        TYPE_FLOAT32
    };

    enum ComponentUsage : hkUint8;
    enum HintFlags : hkUint8;

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkEnum<ComponentUsage, hkUint8> m_usage;
        hkUint8 m_subUsage;
        hkFlags<HintFlags, hkUint8> m_flags;
        hkUint8 m_padding[3];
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

        Buffer m_buffers[32];
        int m_numBuffers;
        int m_numVertices;
        hkBool m_isInterleaved;
    };
};

class hkMeshVertexBufferUtil
{
public:
    static hkResult getElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex,
                                       int* dst);
};

template <typename T>
static inline void copyElementInts(int numVertices, int numValues, const void* src, int stride, int* dst)
{
    for (int vertex = 0; vertex < numVertices; ++vertex) {
        const T* values = static_cast<const T*>(src);
        for (int component = 0; component < numValues; ++component) {
            *dst++ = static_cast<int>(values[component]);
        }
        src = hkAddByteOffsetConst(src, stride);
    }
}

// src: PC_PDB_2019 0x142000b40
hkResult hkMeshVertexBufferUtil::getElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                                  int bufferIndex, int* dst)
{
    const int numVertices = lockedVertices.m_numVertices;
    const hkMeshVertexBuffer::LockedVertices::Buffer& buffer = lockedVertices.m_buffers[bufferIndex];
    const hkVertexFormat::ComponentType type = buffer.m_element.m_dataType;
    const int numValues = buffer.m_element.m_numValues;
    const void* src = buffer.m_start;
    const int stride = buffer.m_stride;

    switch (type) {
    case hkVertexFormat::TYPE_INT8:
        copyElementInts<hkInt8>(numVertices, numValues, src, stride, dst);
        break;
    case hkVertexFormat::TYPE_UINT8:
        copyElementInts<hkUint8>(numVertices, numValues, src, stride, dst);
        break;
    case hkVertexFormat::TYPE_INT16:
        copyElementInts<hkInt16>(numVertices, numValues, src, stride, dst);
        break;
    case hkVertexFormat::TYPE_UINT16:
        copyElementInts<hkUint16>(numVertices, numValues, src, stride, dst);
        break;
    case hkVertexFormat::TYPE_INT32:
        copyElementInts<hkInt32>(numVertices, numValues, src, stride, dst);
        break;
    case hkVertexFormat::TYPE_FLOAT32:
        for (int vertex = 0; vertex < numVertices; ++vertex) {
            const hkFloat32* values = static_cast<const hkFloat32*>(src);
            for (int component = 0; component < numValues; ++component) {
                *dst++ = static_cast<int>(values[component]);
            }
            src = hkAddByteOffsetConst(src, stride);
        }
        break;
    case hkVertexFormat::TYPE_UINT32:
        copyElementInts<hkUint32>(numVertices, numValues, src, stride, dst);
        break;
    case hkVertexFormat::TYPE_UINT8_DWORD:
        for (int vertex = 0; vertex < numVertices; ++vertex) {
            const hkUint32 value = *static_cast<const hkUint32*>(src);
            *dst++ = value & 0xff;
            *dst++ = (value >> 8) & 0xff;
            *dst++ = (value >> 16) & 0xff;
            *dst++ = value >> 24;
            src = hkAddByteOffsetConst(src, stride);
        }
        break;
    case hkVertexFormat::TYPE_ARGB32:
        for (int vertex = 0; vertex < numVertices; ++vertex) {
            const hkUint8* channels = static_cast<const hkUint8*>(src);
            *dst++ = channels[0];
            *dst++ = channels[1];
            *dst++ = channels[2];
            *dst++ = channels[3];
            src = hkAddByteOffsetConst(src, stride);
        }
        break;
    default:
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkMeshVertexBufferUtil_getElementIntArray

// @f4 0x142000f80  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:413
namespace ns_hkMeshVertexBufferUtil_getElementIntArray_hkBitField {
struct Element
{
    void* ptr;
    int32_t multiplier;
    uint8_t unk0c;
    uint8_t byteValue;
    uint16_t unk0e;
    uint64_t unk10;
};

struct Object
{
    Element elements[32];
    uint32_t unk300;
    uint32_t initialized;
    uint64_t unk308;
};

struct Bitmap
{
    uint32_t* bits;
    uint8_t unk08[8];
    int32_t count;
};

struct Status
{
    int32_t code;
};

Status* hkMeshVertexBufferUtil_getElementIntArray(Status* statusOut, Object* buffer, int32_t index, int32_t* output);

int32_t* hkMeshVertexBufferUtil_getElementIntArray_hkBitField(int32_t* result, const Object* lockedVertices, int32_t index,
                       const Bitmap* verticesToRetrieve, int32_t* dst)
{
    Object lVerts;
    memcpy(&lVerts, lockedVertices, sizeof(lVerts));
    lVerts.initialized = 1;

    void* base = lockedVertices->elements[index].ptr;
    Element* element = &lVerts.elements[index];
    int32_t accumulated = 0;

    for (int32_t i = 0; i < verticesToRetrieve->count; ++i)
    {
        if (((verticesToRetrieve->bits[i >> 5] >> (i & 0x1f)) & 1) != 0)
        {
            element->ptr = static_cast<char*>(base) + (element->multiplier * i);
            Status statusLocal;
            Status* status = hkMeshVertexBufferUtil_getElementIntArray(&statusLocal, &lVerts, index, &dst[accumulated]);
            if (status->code != 0)
            {
                *result = 1;
                return result;
            }
            accumulated += element->byteValue;
        }
    }
    *result = 0;
    return result;
}
}   // namespace ns_hkMeshVertexBufferUtil_getElementIntArray_hkBitField

// @f4 0x142001120  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:441
namespace ns_hkMeshVertexBufferUtil_setElementIntArray {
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
        TYPE_VECTOR4,
        TYPE_LAST
    };

    enum ComponentUsage : int;
    enum HintFlags : int;

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkEnum<ComponentUsage, hkUint8> m_usage;
        hkUint8 m_subUsage;
        hkFlags<HintFlags, hkUint8> m_flags;
        hkUint8 m_pad[3];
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

        Buffer m_buffers[32];
        int m_numBuffers;
        int m_numVertices;
        hkBool m_isInterleaved;
    };
};

class hkMeshVertexBufferUtil
{
public:
    static hkResult setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices, int bufferIndex,
                                      const int* src);
};

namespace
{
template <typename T>
__forceinline void setComponents(void* dst, int stride, int numVertices, int numValues, const int* src)
{
    for (int vertex = 0; vertex < numVertices; ++vertex)
    {
        T* components = static_cast<T*>(dst);
        for (int component = 0; component < numValues; ++component)
        {
            components[component] = static_cast<T>(*src++);
        }
        dst = hkAddByteOffset(dst, stride);
    }
}
}

// src: PC_PDB_2019 0x142001120
hkResult hkMeshVertexBufferUtil::setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                                   int bufferIndex, const int* src)
{
    const int numVertices = lockedVertices.m_numVertices;
    const hkMeshVertexBuffer::LockedVertices::Buffer& buffer = lockedVertices.m_buffers[bufferIndex];
    const hkVertexFormat::ComponentType dataType = buffer.m_element.m_dataType;
    const int numValues = buffer.m_element.m_numValues;
    void* dst = buffer.m_start;
    const int stride = buffer.m_stride;

    switch (dataType)
    {
        case hkVertexFormat::TYPE_INT8:
            setComponents<hkInt8>(dst, stride, numVertices, numValues, src);
            break;
        case hkVertexFormat::TYPE_UINT8:
            setComponents<hkUint8>(dst, stride, numVertices, numValues, src);
            break;
        case hkVertexFormat::TYPE_INT16:
            setComponents<hkInt16>(dst, stride, numVertices, numValues, src);
            break;
        case hkVertexFormat::TYPE_UINT16:
            setComponents<hkUint16>(dst, stride, numVertices, numValues, src);
            break;
        case hkVertexFormat::TYPE_INT32:
            setComponents<hkInt32>(dst, stride, numVertices, numValues, src);
            break;
        case hkVertexFormat::TYPE_FLOAT32:
            setComponents<hkFloat32>(dst, stride, numVertices, numValues, src);
            break;
        case hkVertexFormat::TYPE_UINT32:
            setComponents<hkUint32>(dst, stride, numVertices, numValues, src);
            break;
        case hkVertexFormat::TYPE_UINT8_DWORD:
            for (int vertex = 0; vertex < numVertices; ++vertex)
            {
                hkUint32 packed = static_cast<hkUint32>(*src++) & 0xff;
                packed = (packed << 8) | (static_cast<hkUint32>(*src++) & 0xff);
                packed = (packed << 8) | (static_cast<hkUint32>(*src++) & 0xff);
                packed = (packed << 8) | (static_cast<hkUint32>(*src++) & 0xff);
                *static_cast<hkUint32*>(dst) = packed;
                dst = hkAddByteOffset(dst, stride);
            }
            break;
        case hkVertexFormat::TYPE_ARGB32:
            for (int vertex = 0; vertex < numVertices; ++vertex)
            {
                hkUint8* components = static_cast<hkUint8*>(dst);
                components[0] = static_cast<hkUint8>(src[0]);
                components[1] = static_cast<hkUint8>(src[1]);
                components[2] = static_cast<hkUint8>(src[2]);
                components[3] = static_cast<hkUint8>(src[3]);
                src += 4;
                dst = hkAddByteOffset(dst, stride);
            }
            break;
        default:
            return HK_FAILURE;
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkMeshVertexBufferUtil_setElementIntArray

// @f4 0x142001590  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:584
struct ArgumentSlot
{
    int64_t value;
    int32_t size;
    uint8_t unk0c[0x0c];
};

struct CallFrame
{
    ArgumentSlot slots[32];
    uint32_t unk300;
    uint32_t finalArg;
    uint64_t unk308;
};

void hkMeshVertexBufferUtil_setElementIntArray(void* object, CallFrame* frame, int index, uint64_t arg);

void* hkMeshVertexBufferUtil_setElementIntArray_2(void* object, const CallFrame* source, int index, int scale, uint64_t arg6, uint32_t arg7)
{
    CallFrame frame = *source;
    frame.finalArg = arg7;
    frame.slots[index].value += (int64_t)(frame.slots[index].size * scale);
    hkMeshVertexBufferUtil_setElementIntArray(object, &frame, index, arg6);
    return object;
}

// @f4 0x1420016a0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:669
namespace ns_hkMeshVertexBufferUtil_stridedCopy {
typedef uint8_t hkUint8;
typedef uint32_t hkUint32;

class hkString
{
public:
    // hkString::memCpy (identical-code folded; the symbol map names it memSet)
    static void memCpy(void* dst, const void* src, int n);
};

class hkMeshVertexBufferUtil
{
public:
    static void stridedCopy(const void* srcIn, int srcStride, void* dstIn, int dstStride, int elementSize, int numVertices);
};

// Copies numVertices elements between strided buffers: one block copy when both are packed, dword copies for
// elements of 4/8/12/16 bytes, otherwise element by element.
// src: PC_PDB_2019 0x1420016a0
void hkMeshVertexBufferUtil::stridedCopy(const void* srcIn, int srcStride, void* dstIn, int dstStride, int elementSize, int numVertices)
{
    if (elementSize == 0)
        return;

    if (srcStride == dstStride && srcStride == elementSize)
    {
        hkString::memCpy(dstIn, srcIn, elementSize * numVertices);
        return;
    }

    const hkUint8* src = static_cast<const hkUint8*>(srcIn);
    hkUint8* dst = static_cast<hkUint8*>(dstIn);

    if ((elementSize & 3) == 0)
    {
        const hkUint8* end = src + srcStride * numVertices;
        switch (elementSize >> 2)
        {
        case 1:
            while (src != end)
            {
                reinterpret_cast<hkUint32*>(dst)[0] = reinterpret_cast<const hkUint32*>(src)[0];
                src += srcStride;
                dst += dstStride;
            }
            return;
        case 2:
            while (src != end)
            {
                reinterpret_cast<hkUint32*>(dst)[0] = reinterpret_cast<const hkUint32*>(src)[0];
                reinterpret_cast<hkUint32*>(dst)[1] = reinterpret_cast<const hkUint32*>(src)[1];
                src += srcStride;
                dst += dstStride;
            }
            return;
        case 3:
            while (src != end)
            {
                reinterpret_cast<hkUint32*>(dst)[0] = reinterpret_cast<const hkUint32*>(src)[0];
                reinterpret_cast<hkUint32*>(dst)[1] = reinterpret_cast<const hkUint32*>(src)[1];
                reinterpret_cast<hkUint32*>(dst)[2] = reinterpret_cast<const hkUint32*>(src)[2];
                src += srcStride;
                dst += dstStride;
            }
            return;
        case 4:
            while (src != end)
            {
                reinterpret_cast<hkUint32*>(dst)[0] = reinterpret_cast<const hkUint32*>(src)[0];
                reinterpret_cast<hkUint32*>(dst)[1] = reinterpret_cast<const hkUint32*>(src)[1];
                reinterpret_cast<hkUint32*>(dst)[2] = reinterpret_cast<const hkUint32*>(src)[2];
                reinterpret_cast<hkUint32*>(dst)[3] = reinterpret_cast<const hkUint32*>(src)[3];
                src += srcStride;
                dst += dstStride;
            }
            return;
        default:
            break;
        }
    }

    const hkUint8* end = src + srcStride * numVertices;
    while (src != end)
    {
        hkString::memCpy(dst, src, elementSize);
        src += srcStride;
        dst += dstStride;
    }
}
}   // namespace ns_hkMeshVertexBufferUtil_stridedCopy

// @f4 0x142001860  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:597
namespace ns_hkMeshVertexBufferUtil_stridedZero {
typedef uint8_t hkUint8;
typedef uint32_t hkUint32;

class hkString
{
public:
    // hkString::memSet
    static void memSet(void* dst, int c, int n);
};

class hkMeshVertexBufferUtil
{
public:
    static void stridedZero(void* dstIn, int dstStride, int elementSize, int numVertices);
};

// Zeroes numVertices elements of a strided buffer: one block clear when packed, dword stores for elements of
// 4/8/12/16 bytes, otherwise element by element. (The end pointer is computed from the element size, as in the game.)
// src: PC_PDB_2019 0x142001860
void hkMeshVertexBufferUtil::stridedZero(void* dstIn, int dstStride, int elementSize, int numVertices)
{
    if (elementSize == 0)
        return;

    if (dstStride == elementSize)
    {
        hkString::memSet(dstIn, 0, elementSize * numVertices);
        return;
    }

    hkUint8* dst = static_cast<hkUint8*>(dstIn);
    hkUint8* end = dst + elementSize * numVertices;

    if ((elementSize & 3) == 0)
    {
        switch (elementSize >> 2)
        {
        case 1:
            while (dst != end)
            {
                reinterpret_cast<hkUint32*>(dst)[0] = 0;
                dst += dstStride;
            }
            return;
        case 2:
            while (dst != end)
            {
                reinterpret_cast<hkUint32*>(dst)[0] = 0;
                reinterpret_cast<hkUint32*>(dst)[1] = 0;
                dst += dstStride;
            }
            return;
        case 3:
            while (dst != end)
            {
                reinterpret_cast<hkUint32*>(dst)[0] = 0;
                reinterpret_cast<hkUint32*>(dst)[1] = 0;
                reinterpret_cast<hkUint32*>(dst)[2] = 0;
                dst += dstStride;
            }
            return;
        case 4:
            while (dst != end)
            {
                reinterpret_cast<hkUint32*>(dst)[0] = 0;
                reinterpret_cast<hkUint32*>(dst)[1] = 0;
                reinterpret_cast<hkUint32*>(dst)[2] = 0;
                reinterpret_cast<hkUint32*>(dst)[3] = 0;
                dst += dstStride;
            }
            return;
        default:
            break;
        }
    }

    while (dst != end)
    {
        hkString::memSet(dst, 0, elementSize);
        dst += dstStride;
    }
}
}   // namespace ns_hkMeshVertexBufferUtil_stridedZero

// @f4 0x1420019d0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:748
namespace ns_hkMeshVertexBufferUtil_copy {
class hkMeshVertexBuffer {
public:
    struct LockedVertices {
        struct Buffer {
            void* m_start;
            int m_stride;
            char pad[12];
        };
        Buffer m_buffers[32];
        int m_numBuffers;
        int m_numVertices;
        bool m_isInterleaved;
        char pad[7];
    };
};

class hkMeshVertexBufferUtil {
public:
    static void copy(
        hkMeshVertexBuffer::LockedVertices::Buffer const& srcBuffer,
        hkMeshVertexBuffer::LockedVertices::Buffer const& dstBuffer,
        int numVertices);

    // src: PC_PDB_2019 0x1420019d0
    static void copy(
        hkMeshVertexBuffer::LockedVertices const& srcVertices,
        hkMeshVertexBuffer::LockedVertices const& dstVertices);
};

void hkMeshVertexBufferUtil::copy(
    hkMeshVertexBuffer::LockedVertices const& srcVertices,
    hkMeshVertexBuffer::LockedVertices const& dstVertices)
{
    int numVertices = srcVertices.m_numVertices;
    int numBuffers = srcVertices.m_numBuffers;

    if (dstVertices.m_numVertices == numVertices || numBuffers != dstVertices.m_numBuffers)
    {
        hkMeshVertexBuffer::LockedVertices::Buffer const* src = srcVertices.m_buffers;
        hkMeshVertexBuffer::LockedVertices::Buffer const* dst = dstVertices.m_buffers;
        for (int i = 0; i < numBuffers; ++i)
        {
            copy(*src++, *dst++, numVertices);
        }
    }
}
}   // namespace ns_hkMeshVertexBufferUtil_copy

// @f4 0x142001a50  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:764
namespace ns_hkMeshVertexBufferUtil_copy_Buffer {
extern uint8_t hkVertexFormat_s_dataTypeToSize[];

struct FormatDesc {
    void* data;
    uint32_t unk08;
    uint8_t format;
    uint8_t count;
};

struct Buffer {
    void* data;
    uint32_t size;
};

void hkMeshVertexBufferUtil_stridedCopy(void* src, uint32_t srcSize, void* dst, uint32_t dstSize, uint32_t elemSize, uint32_t count);

void hkMeshVertexBufferUtil_copy(FormatDesc* srcBuffer, Buffer* dstBuffer, int numVertices)
{
    uint32_t elemSize;
    if (srcBuffer->format == 8) {
        elemSize = 4;
    } else {
        elemSize = hkVertexFormat_s_dataTypeToSize[srcBuffer->format] * srcBuffer->count;
    }

    uint32_t alignedSize = (elemSize + 3) & 0xfffffffc;

    hkMeshVertexBufferUtil_stridedCopy(srcBuffer->data, srcBuffer->unk08, dstBuffer->data, dstBuffer->size, alignedSize, numVertices);
}
}   // namespace ns_hkMeshVertexBufferUtil_copy_Buffer

// @f4 0x142001ab0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:774
// src: PC_PDB_2019 0x142001ab0

struct hkMeshVertexBuffer {
    struct LockedVertices {
        struct Buffer {
            char pad[0x18];
        };
        Buffer m_buffers[32];
        int m_numBuffers;
        int m_numVertices;
        bool m_isInterleaved;
        char pad[7];
    };
};

class hkMeshVertexBufferUtil {
public:
    static void convert(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer, const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices);
    static void convert(const hkMeshVertexBuffer::LockedVertices& srcVertices, const hkMeshVertexBuffer::LockedVertices& dstVertices);
};

void hkMeshVertexBufferUtil::convert(const hkMeshVertexBuffer::LockedVertices& srcVertices, const hkMeshVertexBuffer::LockedVertices& dstVertices)
{
    const int numVertices = srcVertices.m_numVertices;
    const int numBuffers = srcVertices.m_numBuffers;

    if (dstVertices.m_numVertices != numVertices && numBuffers == dstVertices.m_numBuffers)
    {
        return;
    }

    const hkMeshVertexBuffer::LockedVertices::Buffer* src = srcVertices.m_buffers;
    const hkMeshVertexBuffer::LockedVertices::Buffer* dst = dstVertices.m_buffers;
    for (int i = 0; i < numBuffers; ++i)
    {
        convert(src[i], dst[i], numVertices);
    }
}

// @f4 0x142001b30  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1873
namespace ns_hkMeshVertexBufferUtil_convert {
// src: PC_PDB_2019 0x142001b30
// static void hkMeshVertexBufferUtil::convert(hkMeshVertexBuffer* src, hkMeshVertexBuffer* dst)
// (Havok/Common/GeometryUtilities/Mesh/Utils/VertexBufferUtil/hkMeshVertexBufferUtil.cpp): copies every vertex element
// of src into the matching element of dst (tangents and binormals stand in for each other), converting formats.

// src: Havok SDK (hkVertexFormat)
struct hkVertexFormat
{
    enum ComponentType { TYPE_NONE = 0 };
    enum ComponentUsage
    {
        USAGE_NONE = 0,
        USAGE_TANGENT = 7,
        USAGE_BINORMAL = 8
    };

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;    // 00
        hkUint8 m_numValues;                          // 01
        hkEnum<ComponentUsage, hkUint8> m_usage;      // 02
        hkUint8 m_subUsage;                           // 03
        hkFlags<hkUint8, hkUint8> m_flags;            // 04
        hkUint8 m_pad[3];                             // 05
    };

    hkVertexFormat();
    bool operator==(const hkVertexFormat& rhs) const;
    int findElementIndex(ComponentUsage usage, int subUsage) const;

    Element m_elements[32];      // 000
    int m_numElements;           // 100
};

// src: Havok SDK (hkMeshVertexBuffer)
class hkMeshVertexBuffer : public hkReferencedObject
{
public:
    enum LockResult
    {
        RESULT_FAILURE = 0,
        RESULT_SUCCESS = 1,
        RESULT_IN_USE = 2
    };

    enum LockFlags
    {
        ACCESS_READ = 1,
        ACCESS_WRITE = 2
    };

    struct LockInput
    {
        LockInput() : m_startVertex(0), m_numVertices(-1), m_noLoad(false), m_noStore(false),
                      m_lockFlags(ACCESS_READ | ACCESS_WRITE) {}

        int m_startVertex;       // 00
        int m_numVertices;       // 04
        hkBool m_noLoad;         // 08
        hkBool m_noStore;        // 09
        int m_lockFlags;         // 0c
    };

    struct PartialLockInput;

    struct LockedVertices
    {
        struct Buffer
        {
            void* m_start;                        // 00
            hkVertexFormat::Element m_element;    // 08
            int m_stride;                         // 10
        };

        Buffer m_buffers[32];    // 000
        int m_numBuffers;        // 300
        int m_numVertices;       // 304
        hkBool m_isInterleaved;    // 308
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

// src: Havok SDK (hkMeshVertexBufferUtil)
class hkMeshVertexBufferUtil
{
public:
    static void copy(const hkMeshVertexBuffer::LockedVertices& srcVertices, const hkMeshVertexBuffer::LockedVertices& dstVertices);
    static void convert(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer, const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices);
    static void convert(hkMeshVertexBuffer* src, hkMeshVertexBuffer* dst);
};

void hkMeshVertexBufferUtil::convert(hkMeshVertexBuffer* src, hkMeshVertexBuffer* dst)
{
    hkMeshVertexBuffer::LockInput lockInput;

    if (src->getNumVertices() != dst->getNumVertices())
        return;

    hkMeshVertexBuffer::LockedVertices srcLocked;
    if (src->lock(lockInput, srcLocked) != hkMeshVertexBuffer::RESULT_SUCCESS)
        return;

    hkMeshVertexBuffer::LockedVertices dstLocked;
    if (dst->lock(lockInput, dstLocked) != hkMeshVertexBuffer::RESULT_SUCCESS)
    {
        src->unlock(srcLocked);
        return;
    }

    hkVertexFormat srcFormat;
    hkVertexFormat dstFormat;
    src->getVertexFormat(srcFormat);
    dst->getVertexFormat(dstFormat);

    if (srcFormat == dstFormat)
    {
        copy(srcLocked, dstLocked);
    }
    else
    {
        for (int i = 0; i < srcFormat.m_numElements; i++)
        {
            const hkVertexFormat::Element& srcElement = srcFormat.m_elements[i];
            int dstIndex = dstFormat.findElementIndex(srcElement.m_usage, srcElement.m_subUsage);
            if (dstIndex < 0)
            {
                if (srcElement.m_usage == hkVertexFormat::USAGE_TANGENT || srcElement.m_usage == hkVertexFormat::USAGE_BINORMAL)
                {
                    const hkBool isTangent = srcElement.m_usage == hkVertexFormat::USAGE_TANGENT;
                    dstIndex = dstFormat.findElementIndex(isTangent ? hkVertexFormat::USAGE_BINORMAL : hkVertexFormat::USAGE_TANGENT, srcElement.m_subUsage);
                }
            }
            if (dstIndex >= 0)
                convert(srcLocked.m_buffers[i], dstLocked.m_buffers[dstIndex], srcLocked.m_numVertices);
        }
    }

    src->unlock(srcLocked);
    dst->unlock(dstLocked);
}
}   // namespace ns_hkMeshVertexBufferUtil_convert

// @f4 0x1420023e0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1851
namespace ns_hkMeshVertexBufferUtil_partitionVertexFormat {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVertexFormat
{
    struct Element
    {
        uint8_t unknown000[4];
        uint8_t flags;
        uint8_t unknown005[3];
    };

    Element elements[0x20];
    int32_t numElements;

    void addElement(const Element& element);
};

void hkMeshVertexBufferUtil_partitionVertexFormat(const hkVertexFormat& format, hkVertexFormat& sharedFormat, hkVertexFormat& instanceFormat)
{
    sharedFormat.numElements = 0;
    instanceFormat.numElements = 0;

    int64_t count = format.numElements;
    if (count <= 0)
        return;

    const hkVertexFormat::Element* current = format.elements;
    do
    {
        if (current->flags & 8)
            instanceFormat.addElement(*current);
        else
            sharedFormat.addElement(*current);
        ++current;
    } while (--count);
}
}   // namespace ns_hkMeshVertexBufferUtil_partitionVertexFormat

// @f4 0x142002910  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:2274
namespace ns_hkMeshVertexBufferUtil_transform {
// src: PC_PDB_2019 (class name). Lock/unlock as in the Havok 2014.1 SDK.
class hkMeshVertexBuffer {
public:
    enum LockResult {
        RESULT_FAILURE = 0,
        RESULT_SUCCESS = 1,
        RESULT_IN_USE = 2
    };

    enum {
        ACCESS_READ = 1,
        ACCESS_WRITE = 2,
        ACCESS_READ_WRITE = 3
    };

    struct LockInput {
        LockInput() : m_startVertex(0), m_numVertices(-1), m_noWait(false), m_contiguousAccess(false), m_lockFlags(ACCESS_READ_WRITE) {}

        int m_startVertex;
        int m_numVertices;
        hkBool m_noWait;
        hkBool m_contiguousAccess;
        int m_lockFlags;
    };

    struct LockedVertices {
        struct Buffer {
            void* m_start;
            int m_stride;
            uint8_t m_element[0x18 - 0x0c];
        };

        enum {
            MAX_BUFFERS = 32
        };

        Buffer m_buffers[MAX_BUFFERS];
        int m_numBuffers;
        int m_numVertices;
        hkBool m_isInterleaved;
    };

    virtual ~hkMeshVertexBuffer();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual LockResult lock(const LockInput& input, LockedVertices& lockedVerticesOut);   // slot 8
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void unlock(const LockedVertices& lockedVertices);   // slot 14
};

// src: PC_PDB_2019 (class name)
class hkMeshVertexBufferUtil {
public:
    static hkResult transform(hkMeshVertexBuffer* buffer, const hkMatrix4f& transformIn, int transformFlags);
    static void transform(const hkMeshVertexBuffer::LockedVertices::Buffer& buffer, const hkMatrix4f& transform,
                          int transformFlags, int numVertices);
};

// src: PC_PDB_2019 0x142002910
hkResult hkMeshVertexBufferUtil::transform(hkMeshVertexBuffer* buffer, const hkMatrix4f& transformIn, int transformFlags)
{
    hkMeshVertexBuffer::LockInput lockInput;
    hkMeshVertexBuffer::LockedVertices lockedVertices;
    hkMeshVertexBuffer::LockResult res = buffer->lock(lockInput, lockedVertices);
    if (res != hkMeshVertexBuffer::RESULT_SUCCESS) {
        return HK_FAILURE;
    }
    const int numBuffers = lockedVertices.m_numBuffers;
    for (int i = 0; i < numBuffers; i++) {
        transform(lockedVertices.m_buffers[i], transformIn, transformFlags, lockedVertices.m_numVertices);
    }
    buffer->unlock(lockedVertices);
    return HK_SUCCESS;
}
}   // namespace ns_hkMeshVertexBufferUtil_transform

// @f4 0x142002d60  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:2421
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkMeshVertexBufferUtil_isBufferDataEqual_hkSimdFloat32 {
// src: hkMeshVertexBufferUtil::isBufferDataEqual(Buffer, Buffer, hkSimdRealParameter): shape per Havok 2014.1 SDK Common/GeometryUtilities/Mesh/hkMeshVertexBuffer.h (enums) and PDB layouts (PC_PDB_2019 0x142002d60)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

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
    enum ComponentUsage { USAGE_NONE = 0 };
    enum HintFlags { FLAG_READ = 1 };
    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;   // 0x0
        hkUint8 m_numValues;                         // 0x1
        hkEnum<ComponentUsage, hkUint8> m_usage;     // 0x2
        hkUint8 m_subUsage;                          // 0x3
        hkFlags<HintFlags, hkUint8> m_flags;         // 0x4
        hkUint8 m_pad[3];                            // 0x5
    };
};

struct hkMeshVertexBuffer
{
    struct LockedVertices
    {
        struct Buffer
        {
            void* m_start;                           // 0x0
            int m_stride;                            // 0x8
            hkVertexFormat::Element m_element;       // 0xc
        };
    };
};

typedef hkMeshVertexBuffer::LockedVertices::Buffer Buffer;

extern const hkSimdFloat32 g_vectorfConstants_13_m128_f32_0;   // hkSimdReal_255

hkBool32 hkMeshVertexBufferUtil_isBufferDataEqual(const Buffer& bufferA, const Buffer& bufferB, const hkSimdFloat32& threshold)
{
    const hkVertexFormat::Element& eleA = bufferA.m_element;
    const hkVertexFormat::Element& eleB = bufferB.m_element;

    if (eleA.m_dataType != eleB.m_dataType ||
        eleA.m_numValues != eleB.m_numValues)
    {
        return hkFalse32;
    }

    const int numValues = eleA.m_numValues;
    switch (eleA.m_dataType)
    {
        case hkVertexFormat::TYPE_FLOAT32:
        {
            const hkFloat32* va = (const hkFloat32*)(bufferA.m_start);
            const hkFloat32* vb = (const hkFloat32*)(bufferB.m_start);
            for (int j = 0; j < numValues; j++)
            {
                hkSimdReal vas; vas.load<1>(&va[j]);
                hkSimdReal vbs; vbs.load<1>(&vb[j]);
                hkSimdReal err; err.setAbs(vas - vbs);
                if (err.isGreaterEqual(threshold))
                {
                    return hkFalse32;
                }
            }
            break;
        }
        case hkVertexFormat::TYPE_ARGB32:
        {
            const hkUint32* va = (const hkUint32*)(bufferA.m_start);
            const hkUint32* vb = (const hkUint32*)(bufferB.m_start);
            hkInt32 intThreshold; (threshold * g_vectorfConstants_13_m128_f32_0).storeSaturateInt32(&intThreshold);

            for (int j = 0; j < numValues; j++)
            {
                hkUint32 a = va[j];
                hkUint32 b = vb[j];

                if (a != b)
                {
                    if (threshold.isEqualZero())
                    {
                        return hkFalse32;
                    }

                    for (int i = 0; i < 4; i++)
                    {
                        hkInt32 diff = hkInt32(a & 0xff) - hkInt32(b & 0xff);
                        const hkInt32 mask = diff >> 31;
                        diff = (diff + mask) ^ mask;
                        if (diff > intThreshold)
                        {
                            return hkFalse32;
                        }
                        a = a >> 8;
                        b = b >> 8;
                    }
                }
            }
            break;
        }
        case hkVertexFormat::TYPE_INT32:
        case hkVertexFormat::TYPE_UINT32:
        case hkVertexFormat::TYPE_UINT8_DWORD:
        {
            const hkUint32* va = (const hkUint32*)(bufferA.m_start);
            const hkUint32* vb = (const hkUint32*)(bufferB.m_start);
            for (int j = 0; j < numValues; j++)
            {
                if (va[j] != vb[j])
                {
                    return hkFalse32;
                }
            }
            break;
        }
        case hkVertexFormat::TYPE_INT8:
        case hkVertexFormat::TYPE_UINT8:
        {
            const hkUint8* va = (const hkUint8*)(bufferA.m_start);
            const hkUint8* vb = (const hkUint8*)(bufferB.m_start);
            for (int j = 0; j < numValues; j++)
            {
                if (va[j] != vb[j])
                {
                    return hkFalse32;
                }
            }
            break;
        }
        case hkVertexFormat::TYPE_INT16:
        case hkVertexFormat::TYPE_UINT16:
        {
            const hkUint16* va = (const hkUint16*)(bufferA.m_start);
            const hkUint16* vb = (const hkUint16*)(bufferB.m_start);
            for (int j = 0; j < numValues; j++)
            {
                if (va[j] != vb[j])
                {
                    return hkFalse32;
                }
            }
            break;
        }
        case hkVertexFormat::TYPE_FLOAT16:
        {
            return hkFalse32;
        }
        default:
        {
            return hkFalse32;
        }
    }

    return 1;
}
}   // namespace ns_hkMeshVertexBufferUtil_isBufferDataEqual_hkSimdFloat32
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x142002f90  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:2395
namespace ns_hkMeshVertexBufferUtil_isBufferNormalDataEqual {
struct hkVertexFormat {
    struct Element {
        unsigned char m_dataType;
        unsigned char m_numValues;
        unsigned char m_usage;
        unsigned char m_subUsage;
        unsigned char m_flags;
        unsigned char m_padding[3];
    };
};
class hkMeshVertexBuffer {
public:
    struct LockedVertices {
        struct Buffer {
            void* m_start;
            int m_stride;
            hkVertexFormat::Element m_element;
        };
    };
};
class hkMeshVertexBufferUtil {
public:
    static unsigned int isBufferDataEqual(const hkMeshVertexBuffer::LockedVertices::Buffer& bufferA,
        const hkMeshVertexBuffer::LockedVertices::Buffer& bufferB, const hkSimdFloat32& threshold);
    static unsigned int isBufferNormalDataEqual(const hkMeshVertexBuffer::LockedVertices::Buffer& bufferA,
        const hkMeshVertexBuffer::LockedVertices::Buffer& bufferB, const hkSimdFloat32& threshold);
};

// src: PC_PDB_2019 0x142002f90
unsigned int hkMeshVertexBufferUtil::isBufferNormalDataEqual(
    const hkMeshVertexBuffer::LockedVertices::Buffer& bufferA,
    const hkMeshVertexBuffer::LockedVertices::Buffer& bufferB, const hkSimdFloat32& threshold)
{
    if (bufferA.m_element.m_dataType != bufferB.m_element.m_dataType ||
        bufferA.m_element.m_numValues != bufferB.m_element.m_numValues) {
        return 0;
    }
    const unsigned char floatDataType = 10;
    if (bufferA.m_element.m_dataType != floatDataType && bufferA.m_element.m_numValues != 3) {
        return isBufferDataEqual(bufferA, bufferB, threshold);
    }
    hkVector4f normalA;
    hkVector4f normalB;
    normalA.load<3, HK_IO_NATIVE_ALIGNED>(static_cast<const float*>(bufferA.m_start));
    normalB.load<3, HK_IO_NATIVE_ALIGNED>(static_cast<const float*>(bufferB.m_start));
    const hkSimdFloat32 dot = normalA.dot<3>(normalB);
    hkSimdFloat32 error;
    error.setAbs(hkSimdFloat32::getConstant<HK_QUADREAL_1>() - dot);
    return error.isLess(threshold);
}

}   // namespace ns_hkMeshVertexBufferUtil_isBufferNormalDataEqual

// @f4 0x142003020  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:2550
namespace ns_hkMeshVertexBufferUtil_isBufferDataEqual_int {
class hkVertexFormat
{
public:
    enum ComponentType
    {
        TYPE_NONE = 0
    };

    enum ComponentUsage
    {
        USAGE_NONE = 0,
        USAGE_POSITION = 1,
        USAGE_NORMAL = 2,
        USAGE_COLOR = 3,
        USAGE_TANGENT = 4,
        USAGE_BINORMAL = 5,
        USAGE_BLEND_MATRIX_INDEX = 6,
        USAGE_BLEND_WEIGHTS = 7,
        USAGE_BLEND_WEIGHTS_LAST_IMPLIED = 8,
        USAGE_TEX_COORD = 9,
        USAGE_POINT_SIZE = 10,
        USAGE_USER = 11
    };

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkEnum<ComponentUsage, hkUint8> m_usage;
        hkUint8 m_subUsage;
        hkUint32 m_flags;
        hkUint8 m_pad[4];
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

    struct Thresholds
    {
        hkReal m_positionThreshold;
        hkReal m_normalThreshold;
        hkReal m_colorThreshold;
        hkReal m_otherThreshold;
        hkReal m_texCoordThreshold;
    };

    static hkBool32 isBufferDataEqual(const Buffer& bufferA, const Buffer& bufferB, hkSimdRealParameter threshold);
    static hkBool32 isBufferNormalDataEqual(const Buffer& bufferA, const Buffer& bufferB, hkSimdRealParameter threshold);
    static hkBool32 isBufferDataEqual(const Buffer* buffersA, const Buffer* buffersB, int numBuffers, const Thresholds& thresholds);
};

// src: PC_PDB_2019 0x142003020
hkBool32 hkMeshVertexBufferUtil::isBufferDataEqual(const Buffer* buffersA, const Buffer* buffersB, int numBuffers, const Thresholds& thresholds)
{
    for (int i = 0; i < numBuffers; i++)
    {
        const Buffer& bufferA = buffersA[i];
        const Buffer& bufferB = buffersB[i];

        const hkVertexFormat::Element& elementA = bufferA.m_element;
        const hkVertexFormat::Element& elementB = bufferB.m_element;
        if (elementA.m_usage != elementB.m_usage)
        {
            return false;
        }

        switch (elementA.m_usage)
        {
            case hkVertexFormat::USAGE_POSITION:
            case hkVertexFormat::USAGE_POINT_SIZE:
            {
                hkSimdReal threshold;
                threshold.setFromFloat(thresholds.m_positionThreshold);
                if (!isBufferDataEqual(bufferA, bufferB, threshold))
                {
                    return false;
                }
                break;
            }
            case hkVertexFormat::USAGE_NORMAL:
            case hkVertexFormat::USAGE_TANGENT:
            case hkVertexFormat::USAGE_BINORMAL:
            {
                hkSimdReal threshold;
                threshold.setFromFloat(thresholds.m_normalThreshold);
                if (!isBufferNormalDataEqual(bufferA, bufferB, threshold))
                {
                    return false;
                }
                break;
            }
            case hkVertexFormat::USAGE_COLOR:
            {
                hkSimdReal threshold;
                threshold.setFromFloat(thresholds.m_colorThreshold);
                if (!isBufferDataEqual(bufferA, bufferB, threshold))
                {
                    return false;
                }
                break;
            }
            case hkVertexFormat::USAGE_TEX_COORD:
            {
                hkSimdReal threshold;
                threshold.setFromFloat(thresholds.m_texCoordThreshold);
                if (!isBufferDataEqual(bufferA, bufferB, threshold))
                {
                    return false;
                }
                break;
            }
            default:
            {
                hkSimdReal threshold;
                threshold.setFromFloat(thresholds.m_otherThreshold);
                if (!isBufferDataEqual(bufferA, bufferB, threshold))
                {
                    return false;
                }
                break;
            }
        }
    }
    return true;
}
}   // namespace ns_hkMeshVertexBufferUtil_isBufferDataEqual_int

// @f4 0x1420031f0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:2608
namespace ns_hkMeshVertexBufferUtil_bufferIsSkinnable {
// src: PC_PDB_2019 0x1420031f0
extern "C" void hkVertexFormat_ctor_hkMeshVertexBuffer(void* self);
extern "C" int hkVertexFormat_findElementIndex(void* self, int usage, int start);
struct hkMeshVertexBuffer { void* vtable; };
bool hkMeshVertexBufferUtil_bufferIsSkinnable(hkMeshVertexBuffer* vertexBuffer)
{
    uint8_t vertexFmt[0x110];
    hkVertexFormat_ctor_hkMeshVertexBuffer(vertexFmt);
    void** vt = *(void***)(void*)vertexBuffer;
    ((void(__cdecl*)(void*, void*))vt[6])(vertexBuffer, vertexFmt);
    if (hkVertexFormat_findElementIndex(vertexFmt, 1, 0) >= 0) goto yes;
    if (hkVertexFormat_findElementIndex(vertexFmt, 2, 0) >= 0) goto yes;
    if (hkVertexFormat_findElementIndex(vertexFmt, 4, 0) >= 0) goto yes;
    if (hkVertexFormat_findElementIndex(vertexFmt, 5, 0) >= 0) goto yes;
    return false;
yes:
    return true;
}
}   // namespace ns_hkMeshVertexBufferUtil_bufferIsSkinnable

// @f4 0x142003290  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:2622
namespace ns_hkMeshVertexBufferUtil_bufferHasWeights {
struct hkMeshVertexBuffer {
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void clone();
    virtual void isSharable();
    virtual void getVertexFormat(void* state);
};

struct State {
    uint8_t data[0x110];
};

void hkVertexFormat_ctor_hkMeshVertexBuffer(State* state);
int hkVertexFormat_findElementIndex(State* state, int index, int unused);

bool hkMeshVertexBufferUtil_bufferHasWeights(hkMeshVertexBuffer* vertexBuffer)
{
    State vertexFmt;
    hkVertexFormat_ctor_hkMeshVertexBuffer(&vertexFmt);
    vertexBuffer->getVertexFormat(&vertexFmt);
    int a = hkVertexFormat_findElementIndex(&vertexFmt, 7, 0);
    int b = hkVertexFormat_findElementIndex(&vertexFmt, 6, 0);
    if (b < 0)
        b = hkVertexFormat_findElementIndex(&vertexFmt, 8, 0);
    return a >= 0 && b >= 0;
}
}   // namespace ns_hkMeshVertexBufferUtil_bufferHasWeights

// @f4 0x142003320  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:2649
namespace ns_hkMeshVertexBufferUtil_mergeVertexFormat {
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

    enum { MAX_ELEMENTS = 32 };

    struct Element
    {
        uint8_t m_dataType;
        uint8_t m_numValues;
        uint8_t m_usage;
        uint8_t m_subUsage;
        uint8_t m_flags;
        uint8_t m_pad[3];
    };

    Element m_elements[32];
    int m_numElements;

    int findElementIndex(ComponentUsage dataUsage, int subUsage) const;
};

class hkMeshVertexBufferUtil
{
public:
    static void mergeVertexFormat(hkVertexFormat& dstFmt, const hkVertexFormat& srcFmt);
};

// src: PC_PDB_2019 0x142003320
void hkMeshVertexBufferUtil::mergeVertexFormat(hkVertexFormat& dstFmt, const hkVertexFormat& srcFmt)
{
    __int64 numElements = srcFmt.m_numElements;
    if (numElements <= 0)
        return;

    const uint8_t* p_m_subUsage = &srcFmt.m_elements[0].m_subUsage;
    do
    {
        hkVertexFormat::ComponentUsage usage = (hkVertexFormat::ComponentUsage)*(p_m_subUsage - 1);
        int elemIndex = dstFmt.findElementIndex(usage, *p_m_subUsage);
        if (elemIndex < 0)
        {
            hkVertexFormat::Element* newElem = &dstFmt.m_elements[dstFmt.m_numElements];
            dstFmt.m_numElements++;
            *newElem = *(const hkVertexFormat::Element*)(p_m_subUsage - 3);
        }
        else
        {
            uint8_t srcValues = *(p_m_subUsage - 2);
            hkVertexFormat::Element* v7 = &dstFmt.m_elements[elemIndex];
            uint8_t dstValues = v7->m_numValues;
            if (dstValues > srcValues)
                srcValues = dstValues;
            v7->m_numValues = srcValues;

            uint8_t srcType = *(p_m_subUsage - 3);
            const uint8_t* p_srcFmta;
            uint8_t srcFmta;
            uint8_t v12;
            if (v7->m_dataType > srcType)
            {
                srcFmta = v7->m_dataType;
                p_srcFmta = &srcFmta;
            }
            else
            {
                v12 = srcType;
                p_srcFmta = &v12;
            }
            v7->m_dataType = *p_srcFmta;
        }
        p_m_subUsage += 8;
        --numElements;
    } while (numElements != 0);
}
}   // namespace ns_hkMeshVertexBufferUtil_mergeVertexFormat

// @f4 0x1420033f0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:2679
extern void hkMeshVertexBufferUtil_mergeVertexFormat(uint64_t, uint64_t);

void hkMeshVertexBufferUtil_computeMostFittingVertexFormat(int64_t dstFormat,int64_t srcFormats,uint32_t numSourceFormats)
{
  uint64_t value1;

  *(uint32_t *)(dstFormat + 0x100) = 0;
  if (0 < (int)numSourceFormats) {
    value1 = (uint64_t)numSourceFormats;
    do {
      hkMeshVertexBufferUtil_mergeVertexFormat((uint64_t)(dstFormat), (uint64_t)(srcFormats));
      srcFormats = srcFormats + 0x104;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}

// @f4 0x142003450  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:2691
namespace ns_hkMeshVertexBufferUtil_cloneBuffer {
typedef uint64_t (*Callback1R)(uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern void hkVertexFormat_ctor_hkMeshVertexBuffer(uint64_t);
extern void hkMeshVertexBufferUtil_convert(uint64_t, uint64_t);

uint64_t hkMeshVertexBufferUtil_cloneBuffer(int64_t *meshSystem,int64_t *srcVb)
{
  uint32_t value1;
  uint64_t value2;
  uint8_t vFmt [272];

  hkVertexFormat_ctor_hkMeshVertexBuffer((uint64_t)(vFmt));
  ((Callback2V)(*(uint64_t *)(*srcVb + 0x30)))((uint64_t)(srcVb), (uint64_t)(vFmt));
  value1 = (uint32_t)(((Callback1R)(*(uint64_t *)(*srcVb + 0x38)))((uint64_t)(srcVb)));
  value2 = ((Callback3R)(*(uint64_t *)(*meshSystem + 0x50)))((uint64_t)(meshSystem), (uint64_t)(vFmt), (uint64_t)(value1));
  hkMeshVertexBufferUtil_convert((uint64_t)(srcVb), (uint64_t)(value2));
  return value2;
}
}   // namespace ns_hkMeshVertexBufferUtil_cloneBuffer

// @f4 0x1420034c0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:790
struct ChannelLayout
{
    uint8_t* data;
    int32_t stride;
    int8_t format;
    uint8_t bytes;
};

void hkMeshVertexBufferUtil_convertUint8DwordToUint8(const ChannelLayout* source,
                   ChannelLayout* dest,
                   int32_t count)
{
    uint8_t bytes = source->bytes;
    if (bytes != dest->bytes)
        return;
    if ((uint8_t)(source->format - 7) > 1)
        return;
    if (dest->format != 2)
        return;

    uint8_t* src = source->data;
    int32_t dstStride = dest->stride;

    int32_t srcStride = source->stride;
    uint8_t* dst = dest->data;
    switch (bytes)
    {
    case 1:
        for (int32_t i = 0; i < count; ++i)
        {
            uint32_t value = *src;
            src += srcStride;
            *dst = (uint8_t)value;
            dst += dstStride;
        }
        break;
    case 2:
        for (int32_t i = 0; i < count; ++i)
        {
            uint32_t value = *(const uint32_t*)src;
            src += srcStride;
            dst[0] = (uint8_t)value;
            dst[1] = (uint8_t)(value >> 8);
            dst += dstStride;
        }
        break;
    case 3:
        for (int32_t i = 0; i < count; ++i)
        {
            uint32_t value = *(const uint32_t*)src;
            dst[0] = (uint8_t)value;
            src += srcStride;
            dst[1] = (uint8_t)(value >> 8);
            dst[2] = (uint8_t)(value >> 16);
            dst += dstStride;
        }
        break;
    case 4:
        for (int32_t i = 0; i < count; ++i)
        {
            uint32_t value = *(const uint32_t*)src;
            src += srcStride;
            dst[0] = (uint8_t)value;
            dst[1] = (uint8_t)(value >> 8);
            dst[2] = (uint8_t)(value >> 16);
            dst[3] = (uint8_t)(value >> 24);
            dst += dstStride;
        }
        break;
    default:
    {
        int32_t dwords = bytes >> 2;
        int32_t remainder = bytes & 3;
        for (int32_t i = 0; i < count; ++i)
        {
            uint8_t* s = src;
            uint8_t* d = dst;
            for (int32_t j = 0; j < dwords; ++j)
            {
                uint32_t value = *(const uint32_t*)s;
                d += 4;
                s += 4;
                d[-4] = (uint8_t)value;
                d[-3] = (uint8_t)(value >> 8);
                d[-2] = (uint8_t)(value >> 16);
                d[-1] = (uint8_t)(value >> 24);
            }
            switch (remainder)
            {
            case 1:
            {
                uint32_t value = *s;
                *d = (uint8_t)value;
                break;
            }
            case 2:
            {
                uint32_t value = *(const uint32_t*)s;
                d[0] = (uint8_t)value;
                d[1] = (uint8_t)(value >> 8);
                break;
            }
            case 3:
            {
                uint32_t value = *(const uint32_t*)s;
                d[0] = (uint8_t)value;
                d[1] = (uint8_t)(value >> 8);
                d[2] = (uint8_t)(value >> 16);
                break;
            }
            }
        }
        break;
    }
    }
}

// @f4 0x1420036b0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:915
struct hkMeshVertexBufferBuffer
{
    char* m_start;
    int m_stride;
    unsigned char m_element;
    unsigned char m_numElements;
    char pad[10];
};

// src: PC_PDB_2019 0x1420036b0
void hkMeshVertexBufferUtil_convertUint8DwordToInt16(const hkMeshVertexBufferBuffer& srcBuffer, const hkMeshVertexBufferBuffer& dstBuffer, int numVertices)
{
    if (srcBuffer.m_numElements == 4 && dstBuffer.m_numElements == 4 && srcBuffer.m_element == 7 && dstBuffer.m_element == 3)
    {
        const char* src = srcBuffer.m_start;
        int srcStride = srcBuffer.m_stride;
        short* dst = (short*)dstBuffer.m_start;
        int dstStride = dstBuffer.m_stride / sizeof(short);
        for (int i = 0; i < numVertices; i++)
        {
            unsigned int v = *(const unsigned int*)src;
            dst[0] = (unsigned char)(v);
            dst[1] = (unsigned char)(v >> 8);
            dst[2] = (unsigned char)(v >> 16);
            dst[3] = (unsigned char)(v >> 24);
            src += srcStride;
            dst += dstStride;
        }
    }
}

// @f4 0x142003730  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:947
struct VertexBuf {
    void* pData;           // +0x00
    int Stride;            // +0x08
    unsigned char Format;  // +0x0C
    unsigned char Count;   // +0x0D
};

void ConvertVertex(const VertexBuf* src, VertexBuf* dst, int count) {
    if (src->Count == 4 && dst->Count == 4 && src->Format == 3 &&
        (dst->Format == 7 || dst->Format == 8)) {
        const short* s = static_cast<const short*>(src->pData);
        unsigned char* d = static_cast<unsigned char*>(dst->pData);
        int dstStride = static_cast<int>(static_cast<unsigned __int64>(dst->Stride) / sizeof(short));
        int srcStride = src->Stride;
        for (int i = 0; i < count; ++i) {
            int r = s[0];
            int g = s[1];
            int b = s[2];
            int a = s[3];
            unsigned int v = ((b & 0xFF) << 16) | ((g & 0xFF) << 8) | (r & 0xFF) | ((a & 0xFF) << 24);
            *reinterpret_cast<unsigned int*>(d) = v;
            s += srcStride;
            d += dstStride;
        }
    }
}

// @f4 0x1420037d0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:982
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkMeshVertexBufferUtil_convertUint8DwordToArgb32 {
// hkMeshVertexBufferUtil_convertUint8DwordToArgb32: hkMeshVertexBufferUtil_convertUint8DwordToArgb32  // src: Havok 2014.1.0 SDK, hkGeometryUtilities.lib
// (hkMeshVertexBufferUtil.obj; its symbol and variable records). File-static in the original unit; the shared map does
// not name it, so it goes under its placeholder with external linkage.
// Written after the Havok 2014.1.0 SDK (Common/GeometryUtilities/Mesh/hkMeshVertexBuffer.h).
// Copies four-byte TYPE_UINT8_DWORD elements into TYPE_ARGB32 elements, vertex by vertex.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/GeometryUtilities/Mesh/hkMeshVertexBuffer.h (the members this file uses); private
// stand-ins until include/ has the types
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

	struct Element
	{
		hkEnum<ComponentType, hkUint8> m_dataType;
		hkUint8 m_numValues;
		hkUint8 unknown002[6];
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
			struct hkVertexFormat::Element m_element;
		};
	};
};

// src: Havok 2014.1.0 SDK, hkGeometryUtilities.lib (hkMeshVertexBufferUtil.obj): hkMeshVertexBufferUtil.cpp is not
// shipped; the body follows its debug build (statement order, calls and variable names)
void hkMeshVertexBufferUtil_convertUint8DwordToArgb32( const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer, const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices )
{
	const hkVertexFormat::Element& srcElement = srcBuffer.m_element;
	const hkVertexFormat::Element& dstElement = dstBuffer.m_element;

	if ( srcElement.m_numValues != dstElement.m_numValues || srcElement.m_dataType != hkVertexFormat::TYPE_UINT8_DWORD || dstElement.m_dataType != hkVertexFormat::TYPE_ARGB32 )
	{
		return;
	}

	hkUint8* dstV = (hkUint8*)dstBuffer.m_start;
	const hkUint8* srcV = (const hkUint8*)srcBuffer.m_start;
	int srcStride = srcBuffer.m_stride;
	int dstStride = dstBuffer.m_stride;

	switch ( srcElement.m_numValues )
	{
		case 4:
		{
			for ( int i = 0; i < numVertices; i++ )
			{
				dstV[0] = srcV[0];
				dstV[1] = srcV[1];
				dstV[2] = srcV[2];
				dstV[3] = srcV[3];

				srcV += srcStride;
				dstV += dstStride;
			}
			break;
		}
	}
}
}   // namespace ns_hkMeshVertexBufferUtil_convertUint8DwordToArgb32
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x142003840  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1021
namespace ns_hkMeshVertexBufferUtil_convertArgb32ToToFloat32 {
// hkMeshVertexBufferUtil_convertArgb32ToToFloat32
struct Buffer
{
    void* m_start;            // +0x00
    int m_stride;             // +0x08
    unsigned char m_type;     // +0x0c
    unsigned char m_usage;    // +0x0d
};

extern const __m128 g_vectorfConstants_28_m128_f32_0; // 1/255 in every lane

void hkMeshVertexBufferUtil_convertArgb32ToToFloat32(const Buffer& srcBuffer, const Buffer& dstBuffer, int numVertices)
{
    if ((srcBuffer.m_usage == 1 || dstBuffer.m_usage == 4) && srcBuffer.m_type == 8 && dstBuffer.m_type == 10)
    {
        const unsigned int* s = (const unsigned int*)srcBuffer.m_start;
        int srcStride = int((unsigned __int64)(__int64)srcBuffer.m_stride / sizeof(unsigned int));
        float* d = (float*)dstBuffer.m_start;
        int dstStride = int((unsigned __int64)(__int64)dstBuffer.m_stride / sizeof(float));
        for (int i = 0; i < numVertices; i++)
        {
            unsigned int v = *s;
            s += srcStride;
            __m128i iv = _mm_setr_epi32((unsigned char)v, (unsigned char)(v >> 8), (unsigned char)(v >> 16), v >> 24);
            _mm_storeu_ps(d, _mm_mul_ps(_mm_cvtepi32_ps(iv), g_vectorfConstants_28_m128_f32_0));
            d += dstStride;
        }
    }
}
}   // namespace ns_hkMeshVertexBufferUtil_convertArgb32ToToFloat32

// @f4 0x142003920  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1056
namespace ns_hkMeshVertexBufferUtil_convertUint8DwordToFloat32 {
// src: PDB 1.10.155
struct Element
{
    uint8_t m_dataType;
    uint8_t m_numValues;
    uint8_t m_flags;
};

// src: PDB 1.10.155
struct Buffer
{
    void* m_start;
    int m_stride;
    Element m_element_m_flags;
};

// src: PC_PDB_2019 0x142003920
void hkMeshVertexBufferUtil_convertUint8DwordToFloat32(const Buffer* srcBuffer,
                                                       const Buffer* dstBuffer,
                                                       unsigned int numVertices)
{
    const unsigned char numValues = srcBuffer->m_element_m_flags.m_numValues;
    if (numValues == dstBuffer->m_element_m_flags.m_numValues
        && srcBuffer->m_element_m_flags.m_dataType == 7
        && dstBuffer->m_element_m_flags.m_dataType == 10)
    {
        float* dst = (float*)dstBuffer->m_start;
        const uint8_t* src = (const uint8_t*)srcBuffer->m_start;
        const int dstStride = (int)((unsigned __int64)dstBuffer->m_stride >> 2);

        if (numValues == 4 && (int)numVertices > 0)
        {
            const __int64 srcStride = srcBuffer->m_stride;
            __int64 count = numVertices;

            do
            {
                hkIntVector ints;
                ints.set(src[0], src[1], src[2], src[3]);
                hkVector4f v;
                ints.convertS32ToF32(v);
                _mm_storeu_ps(dst, v.m_quad);
                src += srcStride;
                dst += dstStride;
            } while (--count);
        }
    }
}
}   // namespace ns_hkMeshVertexBufferUtil_convertUint8DwordToFloat32

// @f4 0x1420039e0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1095
namespace ns_hkMeshVertexBufferUtil_convertUint8ToUint8Dword {
namespace hkMeshVertexBuffer {

struct LockedElement {
    uint8_t* m_buffer;
    int m_stride;
    uint8_t m_dataType;
    uint8_t m_numValues;
};

}  // namespace hkMeshVertexBuffer

// src: PC_PDB_2019 0x1420039e0
void hkMeshVertexBufferUtil_convertUint8ToUint8Dword(
    const hkMeshVertexBuffer::LockedElement& srcBuffer,
    const hkMeshVertexBuffer::LockedElement& dstBuffer,
    int numVertices) {
    if (srcBuffer.m_numValues != dstBuffer.m_numValues) {
        return;
    }
    if (srcBuffer.m_dataType != 2) {
        return;
    }
    if (dstBuffer.m_dataType != 7 && dstBuffer.m_dataType != 8) {
        return;
    }

    const uint8_t* src = srcBuffer.m_buffer;
    uint8_t* dst = dstBuffer.m_buffer;
    const int srcStride = srcBuffer.m_stride;
    const int dstStride = dstBuffer.m_stride;
    const int numValues = srcBuffer.m_numValues;

    switch (numValues) {
        case 1: {
            for (int i = 0; i < numVertices; ++i) {
                *reinterpret_cast<uint32_t*>(dst) = src[0];
                src += srcStride;
                dst += dstStride;
            }
            break;
        }
        case 2: {
            for (int i = 0; i < numVertices; ++i) {
                uint32_t val = (static_cast<uint32_t>(src[1]) << 8) | src[0];
                *reinterpret_cast<uint32_t*>(dst) = val;
                src += srcStride;
                dst += dstStride;
            }
            break;
        }
        case 3: {
            for (int i = 0; i < numVertices; ++i) {
                uint32_t val = (((static_cast<uint32_t>(src[2]) << 8) | src[1]) << 8) | src[0];
                *reinterpret_cast<uint32_t*>(dst) = val;
                src += srcStride;
                dst += dstStride;
            }
            break;
        }
        case 4: {
            for (int i = 0; i < numVertices; ++i) {
                uint32_t val = (((((static_cast<uint32_t>(src[3]) << 8) | src[2]) << 8) | src[1]) << 8) | src[0];
                *reinterpret_cast<uint32_t*>(dst) = val;
                src += srcStride;
                dst += dstStride;
            }
            break;
        }
        default: {
            const int numDwords = static_cast<uint32_t>(numValues) >> 2;
            const int rem = numValues & 3;
            for (int i = 0; i < numVertices; ++i) {
                const uint8_t* s = src;
                uint32_t* d = reinterpret_cast<uint32_t*>(dst);
                for (int j = 0; j < numDwords; ++j) {
                    *d = (((((static_cast<uint32_t>(s[3]) << 8) | s[2]) << 8) | s[1]) << 8) | s[0];
                    s += 4;
                    ++d;
                }
                switch (rem) {
                    case 1:
                        *d = s[0];
                        break;
                    case 2:
                        *d = (static_cast<uint32_t>(s[1]) << 8) | s[0];
                        break;
                    case 3:
                        *d = (((static_cast<uint32_t>(s[2]) << 8) | s[1]) << 8) | s[0];
                        break;
                    default:
                        break;
                }
            }
            break;
        }
    }
}
}   // namespace ns_hkMeshVertexBufferUtil_convertUint8ToUint8Dword

// @f4 0x142003c10  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1197
namespace ns_hkMeshVertexBufferUtil_convertUint8ToFloat32 {
// src: Element type from the vertex format symbols, with fields inferred from the buffer layout.
struct hkVertexFormat
{
    enum ComponentUsage
    {
        USAGE_BLEND_WEIGHTS = 7,
        USAGE_BLEND_WEIGHTS_LAST_IMPLIED = 8
    };

    struct Element
    {
        hkUint8 m_dataType;
        hkUint8 m_numValues;
        hkEnum<ComponentUsage, hkUint8> m_usage;
        hkUint8 m_subUsage;
    };
};

// src: Locked vertex buffer type from the vertex buffer utility symbols.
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

// src: PC_PDB_2019 0x142003c10
void hkMeshVertexBufferUtil_convertUint8ToFloat32(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer,
                                                const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer,
                                                int numVertices)
{
    const hkUint8 srcCount = srcBuffer.m_element.m_numValues;
    const hkUint8 dstCount = dstBuffer.m_element.m_numValues;
    const int srcStride = srcBuffer.m_stride;
    const int dstStride = dstBuffer.m_stride;
    const hkUint8* src = static_cast<const hkUint8*>(srcBuffer.m_start);
    hkUint8* dst = static_cast<hkUint8*>(dstBuffer.m_start);

    if (srcCount == dstCount)
    {
        const int numValues = srcCount;
        for (int vertex = 0; vertex < numVertices; ++vertex)
        {
            float* values = reinterpret_cast<float*>(dst);
            for (int component = 0; component < numValues; ++component)
            {
                const hkSimdFloat32 value = hkSimdFloat32::fromUint8(src[component]);
                const hkSimdFloat32 inv255 = hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>();
                (value * inv255).store<1>(&values[component]);
            }
            dst += dstStride;
            src += srcStride;
        }
    }
    else if (srcBuffer.m_element.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS &&
             dstBuffer.m_element.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS_LAST_IMPLIED)
    {
        if (srcCount != dstCount - 1)
            return;

        const int numValues = dstCount;
        for (int vertex = 0; vertex < numVertices; ++vertex)
        {
            float* values = reinterpret_cast<float*>(dst);
            for (int component = 0; component < numValues; ++component)
            {
                const hkSimdFloat32 value = hkSimdFloat32::fromUint8(src[component]);
                const hkSimdFloat32 inv255 = hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>();
                (value * inv255).store<1>(&values[component]);
            }
            dst += dstStride;
            src += srcStride;
        }
    }
    else if (srcBuffer.m_element.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS_LAST_IMPLIED ||
             dstBuffer.m_element.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS)
    {
        if (dstCount != srcCount - 1)
            return;

        const int numValues = dstCount;
        for (int vertex = 0; vertex < numVertices; ++vertex)
        {
            float* values = reinterpret_cast<float*>(dst);
            hkSimdFloat32 sum;
            sum.setZero();
            for (int component = 0; component < numValues; ++component)
            {
                const hkSimdFloat32 value = hkSimdFloat32::fromUint8(src[component]);
                sum.add(value);
                const hkSimdFloat32 inv255 = hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>();
                (value * inv255).store<1>(&values[component]);
            }
            const hkSimdFloat32 fullWeight = hkSimdFloat32::getConstant<HK_QUADREAL_255>();
            const hkSimdFloat32 inv255 = hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>();
            ((fullWeight - sum) * inv255).store<1>(&values[numValues]);
            dst += dstStride;
            src += srcStride;
        }
    }
}
}   // namespace ns_hkMeshVertexBufferUtil_convertUint8ToFloat32

// @f4 0x142003de0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1276
namespace ns_hkMeshVertexBufferUtil_convertUint8ToInt16 {
typedef struct {
    uint8_t m_dataType;
    uint8_t m_numValues;
} hkVertexFormat_Element;

typedef struct {
    void* m_start;
    int m_stride;
    hkVertexFormat_Element m_element;
} Buffer;

// src: PC_PDB_2019 0x142003de0
void hkMeshVertexBufferUtil_convertUint8ToInt16(
    const Buffer& srcBuffer,
    const Buffer& dstBuffer,
    int numVertices)
{
    int dstStride = dstBuffer.m_stride;
    const uint8_t* src = (const uint8_t*)srcBuffer.m_start;
    int16_t* dst = (int16_t*)dstBuffer.m_start;

    if (srcBuffer.m_element.m_numValues != dstBuffer.m_element.m_numValues) {
        return;
    }

    int numValues = srcBuffer.m_element.m_numValues;

    if (numVertices <= 0) {
        return;
    }

    int srcStride = srcBuffer.m_stride;

    for (int v = 0; v < numVertices; ++v) {
        for (int i = 0; i < numValues; ++i) {
            dst[i] = src[i];
        }
        dst = (int16_t*)((char*)dst + dstStride);
        src = (const uint8_t*)(src + srcStride);
    }
}
}   // namespace ns_hkMeshVertexBufferUtil_convertUint8ToInt16

// @f4 0x142003e50  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1304
struct StringRow
{
    uint8_t* data;
    int32_t stride;
    uint8_t unk0c;
    uint8_t count;
};

void hkMeshVertexBufferUtil_convertUint8ToUint16(StringRow* source, StringRow* dest, int32_t rowCount)
{
    int sourceCount = source->count;
    int32_t sourceStride = source->stride;
    uint8_t* sourceData = source->data;
    int destCount = dest->count;
    int32_t destStride = dest->stride;
    uint16_t* destData = (uint16_t*)dest->data;

    if (sourceCount > destCount)
        return;

    int64_t n = (uint32_t)sourceCount;
    int64_t m = (uint32_t)destCount;

    if (rowCount <= 0)
        return;

    uint64_t row = (uint32_t)rowCount;
    do
    {
        int64_t i = 0;
        while (i < n)
        {
            destData[i] = sourceData[i];
            ++i;
        }

        int64_t j = n;
        while (j < m)
        {
            destData[j] = sourceData[n - 1];
            ++j;
        }

        destData = (uint16_t*)((uint8_t*)destData + destStride);
        sourceData += sourceStride;
    } while (--row != 0);
}

// @f4 0x142003ee0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1340
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkMeshVertexBufferUtil_convertFloat32ToUint8 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, Common/GeometryUtilities/Mesh/hkMeshVertexBuffer.h (the members this file uses); private
// stand-ins until include/ has the types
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
		USAGE_POSITION,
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
		FLAG_READ = 1,
		FLAG_WRITE = 2,
		FLAG_DYNAMIC = 4,
		FLAG_NOT_SHARED = 8
	};

	struct Element
	{
		hkEnum<ComponentType, hkUint8> m_dataType;
		hkUint8 m_numValues;
		hkEnum<ComponentUsage, hkUint8> m_usage;
		hkUint8 m_subUsage;
		hkFlags<HintFlags, hkUint8> m_flags;
		hkUint8 m_pad[3];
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
			struct hkVertexFormat::Element m_element;
		};
	};
};

// src: Havok 2013.2.0 SDK, hkMeshVertexBufferUtil.cpp
// src: PDB 1.10.155 0x142003ee0 (the function's name and its parameters)
void hkMeshVertexBufferUtil_convertFloat32ToUint8(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer, const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices)
{
	const hkVertexFormat::Element& srcElement = srcBuffer.m_element;
	const hkVertexFormat::Element& dstElement = dstBuffer.m_element;

	const int srcStride = srcBuffer.m_stride;
	const int dstStride = dstBuffer.m_stride;

	const hkUint8* srcV = (const hkUint8*)srcBuffer.m_start;
	hkUint8* dstV = (hkUint8*)dstBuffer.m_start;

	if (srcElement.m_numValues == dstElement.m_numValues)
	{
		const int numValues = srcElement.m_numValues;
		for (int i = 0; i < numVertices; i++, dstV += dstStride, srcV += srcStride)
		{
			const hkFloat32* src = (const hkFloat32*)srcV;
			for (int j = 0; j < numValues; j++)
			{
				hkSimdReal v;
				v.load<1>(&src[j]);
				v.mul(hkSimdReal::getConstant<HK_QUADREAL_255>());
				hkInt32 dstI32;
				v.storeSaturateInt32(&dstI32);
				dstV[j] = hkUint8(dstI32);
			}
		}
		return;
	}

	if (srcElement.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS && dstElement.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS_LAST_IMPLIED)
	{
		if (srcElement.m_numValues != dstElement.m_numValues - 1)
		{
			return;
		}
		const int numValues = dstElement.m_numValues;
		for (int i = 0; i < numVertices; i++, dstV += dstStride, srcV += srcStride)
		{
			const hkFloat32* src = (const hkFloat32*)srcV;
			for (int j = 0; j < numValues; j++)
			{
				hkSimdReal v;
				v.load<1>(&src[j]);
				v.mul(hkSimdReal::getConstant<HK_QUADREAL_255>());
				hkInt32 dstI32;
				v.storeSaturateInt32(&dstI32);
				dstV[j] = hkUint8(dstI32);
			}
		}
		return;
	}

	if (srcElement.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS_LAST_IMPLIED || dstElement.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS)
	{
		if (dstElement.m_numValues != srcElement.m_numValues - 1)
		{
			return;
		}
		const int numValues = dstElement.m_numValues;
		for (int i = 0; i < numVertices; i++, dstV += dstStride, srcV += srcStride)
		{
			hkSimdReal sum;
			sum.setZero();
			const hkFloat32* src = (const hkFloat32*)srcV;
			hkInt32 dstI32;
			for (int j = 0; j < numValues; j++)
			{
				hkSimdReal v;
				v.load<1>(&src[j]);
				v.mul(hkSimdReal::getConstant<HK_QUADREAL_255>());
				sum.add(v);
				v.storeSaturateInt32(&dstI32);
				dstV[j] = hkUint8(dstI32);
			}
			(hkSimdReal::getConstant<HK_QUADREAL_255>() - sum).storeSaturateInt32(&dstI32);
			dstV[numValues] = hkUint8(dstI32);
		}
		return;
	}
}
}   // namespace ns_hkMeshVertexBufferUtil_convertFloat32ToUint8
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x142004090  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1422
namespace ns_hkMeshVertexBufferUtil_convertInt16ToUint8 {
struct Element
{
    uint8_t m_dataType;
    uint8_t m_numValues;
    uint8_t m_usage;
    uint8_t m_subUsage;
};

struct Buffer
{
    void* m_start;
    int32_t m_stride;
    Element m_element_m_flags;
};

// src: PC_PDB_2019 0x142004090
void hkMeshVertexBufferUtil_convertInt16ToUint8(const Buffer& srcBuffer, const Buffer& dstBuffer, int numVertices)
{
    const int srcStride = srcBuffer.m_stride;
    const int dstStride = dstBuffer.m_stride;
    const char* src = static_cast<const char*>(srcBuffer.m_start);
    char* dst = static_cast<char*>(dstBuffer.m_start);

    if (srcBuffer.m_element_m_flags.m_numValues != dstBuffer.m_element_m_flags.m_numValues)
    {
        return;
    }
    const int numValues = srcBuffer.m_element_m_flags.m_numValues;

    for (int i = 0; i < numVertices; i++)
    {
        const int16_t* srcValues = reinterpret_cast<const int16_t*>(src);
        uint8_t* dstValues = reinterpret_cast<uint8_t*>(dst);
        for (int j = 0; j < numValues; j++)
        {
            dstValues[j] = static_cast<uint8_t>(srcValues[j]);
        }
        dst += dstStride;
        src += srcStride;
    }
}
}   // namespace ns_hkMeshVertexBufferUtil_convertInt16ToUint8

// @f4 0x142004100  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1450
struct FloatBuffer
{
    float* data;
    int32_t stride;
    uint8_t channelType;
    uint8_t componentCount;
};

// src: PC_PDB_2019 0x142004100
void hkMeshVertexBufferUtil_convertFloat323FloatsToFloat324Floats(FloatBuffer* srcBuffer, FloatBuffer* dstBuffer, int32_t numVertices)
{
    int32_t srcCount = srcBuffer->componentCount;
    int32_t dstCount = dstBuffer->componentCount;
    if (srcCount > dstCount)
        return;
    if (srcBuffer->channelType != 0xa || dstBuffer->channelType != 0xa)
        return;

    float* srcData = srcBuffer->data;
    float* dstData = dstBuffer->data;
    int32_t srcStep = (int32_t)((size_t)srcBuffer->stride / 4);
    int32_t dstStep = (int32_t)((size_t)dstBuffer->stride / 4);
    int64_t srcComponents = srcCount;
    int64_t dstComponents = dstCount;

    for (int32_t vertex = 0; vertex < numVertices; ++vertex)
    {
        for (int64_t component = 0; component < srcComponents; ++component)
            dstData[component] = srcData[component];
        for (int64_t component = srcComponents; component < dstComponents; ++component)
            dstData[component] = 0.0f;
        srcData += srcStep;
        dstData += dstStep;
    }
}

// @f4 0x142004230  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1488
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkMeshVertexBufferUtil_convertFloat32ToVector4 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, Common/GeometryUtilities/Mesh/hkMeshVertexBuffer.h (the members this file uses); private
// stand-ins until include/ has the types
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
		USAGE_POSITION,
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
		FLAG_READ = 1,
		FLAG_WRITE = 2,
		FLAG_DYNAMIC = 4,
		FLAG_NOT_SHARED = 8
	};

	struct Element
	{
		hkEnum<ComponentType, hkUint8> m_dataType;
		hkUint8 m_numValues;
		hkEnum<ComponentUsage, hkUint8> m_usage;
		hkUint8 m_subUsage;
		hkFlags<HintFlags, hkUint8> m_flags;
		hkUint8 m_pad[3];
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
			struct hkVertexFormat::Element m_element;
		};
	};
};

// src: Havok 2013.2.0 SDK, hkMeshVertexBufferUtil.cpp
// src: PDB 1.10.155 0x142004230 (the function's name and its parameters)
void hkMeshVertexBufferUtil_convertFloat32ToVector4(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer, const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices)
{
	const hkVertexFormat::Element& srcElement = srcBuffer.m_element;
	const hkVertexFormat::Element& dstElement = dstBuffer.m_element;

	if (srcElement.m_numValues != 3 ||
		dstElement.m_numValues != 1 ||
		srcElement.m_dataType != hkVertexFormat::TYPE_FLOAT32 ||
		dstElement.m_dataType != hkVertexFormat::TYPE_VECTOR4)
	{
		return;
	}

	hkFloat32* dstV = (hkFloat32*)dstBuffer.m_start;
	const hkFloat32* srcV = (const hkFloat32*)srcBuffer.m_start;

	const int srcStride = srcBuffer.m_stride / sizeof(hkFloat32);
	const int dstStride = dstBuffer.m_stride / sizeof(hkFloat32);

	for (int i = 0; i < numVertices; i++)
	{
		dstV[0] = srcV[0];
		dstV[1] = srcV[1];
		dstV[2] = srcV[2];
		dstV[3] = 0;

		srcV += srcStride;
		dstV += dstStride;
	}
}
}   // namespace ns_hkMeshVertexBufferUtil_convertFloat32ToVector4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x142004380  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1520
namespace ns_hkMeshVertexBufferUtil_convertVector4ToFloat32Floats {
// src: PC_PDB_2019 0x142004380

struct VertexDesc {
    void* data;
    int32_t stride;
    uint8_t dataType;
    uint8_t subType;
};

void target(const VertexDesc* srcBuffer, VertexDesc* dstBuffer, int numDstValues, int numVertices) {
    if (srcBuffer->subType != 1 || dstBuffer->subType != numDstValues || srcBuffer->dataType != 11 || dstBuffer->dataType != 10) {
        return;
    }
    const float* s = static_cast<const float*>(srcBuffer->data);
    float* d = static_cast<float*>(dstBuffer->data);
    int srcStride = srcBuffer->stride / sizeof(float);
    int dstStride = dstBuffer->stride / sizeof(float);
    for (int v = 0; v < numVertices; ++v) {
        for (int i = 0; i < numDstValues; ++i) {
            d[i] = s[i];
        }
        s += srcStride;
        d += dstStride;
    }
}
}   // namespace ns_hkMeshVertexBufferUtil_convertVector4ToFloat32Floats

// @f4 0x1420044a0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1550
namespace ns_hkMeshVertexBufferUtil_convertFloat32ToArgb32 {
// src: PC_PDB_2019 0x1420044a0

// src: Havok (hkVertexFormat)
struct hkVertexFormat
{
    enum ComponentType
    {
        TYPE_ARGB32 = 8,
        TYPE_FLOAT32 = 10,
    };

    struct Element
    {
        uint8_t m_dataType;     // 00 (hkEnum<ComponentType, hkUint8>)
        uint8_t m_numValues;    // 01
    };
};

// src: Havok (hkMeshVertexBuffer)
class hkMeshVertexBuffer
{
public:
    struct LockedVertices
    {
        struct Buffer
        {
            void* m_start;                      // 00
            int m_stride;                       // 08
            hkVertexFormat::Element m_element;  // 0c
        };
    };
};

extern const __m128 xmm_4b0000004b0000004b0000004b000000;   // 8388608.0f in each lane (float to int bits)
extern __m128 g_vectorfConstants_13_m128_f32_0;         // 255.0f in each lane

void hkMeshVertexBufferUtil_convertFloat32ToArgb32(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer,
    const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices)
{
    if (srcBuffer.m_element.m_numValues != 4 || dstBuffer.m_element.m_numValues != 1 ||
        srcBuffer.m_element.m_dataType != hkVertexFormat::TYPE_FLOAT32 ||
        dstBuffer.m_element.m_dataType != hkVertexFormat::TYPE_ARGB32) {
        return;
    }

    uint32_t* dst = (uint32_t*)dstBuffer.m_start;
    const float* src = (const float*)srcBuffer.m_start;
    const int srcStride = srcBuffer.m_stride / sizeof(float);
    const int dstStride = dstBuffer.m_stride / sizeof(uint32_t);

    const __m128 zero = _mm_setzero_ps();
    const __m128 magic = xmm_4b0000004b0000004b0000004b000000;
    const __m128 scale = g_vectorfConstants_13_m128_f32_0;

    for (int i = 0; i < numVertices; i++) {
        __m128 v = _mm_loadu_ps(src);
        v = _mm_mul_ps(v, scale);
        v = _mm_max_ps(zero, v);
        v = _mm_min_ps(scale, v);
        v = _mm_add_ps(v, magic);

        const __m128i iv = _mm_castps_si128(v);
        const int r = _mm_cvtsi128_si32(iv);
        const int g = _mm_cvtsi128_si32(_mm_shuffle_epi32(iv, 0x55));
        const int b = _mm_cvtsi128_si32(_mm_shuffle_epi32(iv, 0xaa));
        const int a = _mm_cvtsi128_si32(_mm_shuffle_epi32(iv, 0xff));

        *dst = (((((a << 8) | (b & 0xff)) << 8) | (g & 0xff)) << 8) | (r & 0xff);

        src += srcStride;
        dst += dstStride;
    }
}
}   // namespace ns_hkMeshVertexBufferUtil_convertFloat32ToArgb32

// @f4 0x142004580  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:2049
namespace ns_hkMeshVertexBufferUtil_interpolateCopy {
struct Element
{
    unsigned char m_type;
    unsigned char m_numValues;
};

struct hkSimdFloat32
{
    __m128 m_quad;
};

extern const unsigned char hkVertexFormat_s_dataTypeToSize[];
extern const __m128 g_vectorfConstants_18_m128_f32_0;    // g_vectorConstants[HK_QUADREAL_INV_2]
void hkString_memCpy(void* dst, const void* src, int numBytes);

// src: PC_PDB_2019 0x142004580
void hkMeshVertexBufferUtil_interpolateCopy(const Element* element, const char* a, const char* b,
                                            const hkSimdFloat32& interp, char* dst)
{
    int elementSize;
    if (element->m_type == 8)
        elementSize = 4;
    else
        elementSize = hkVertexFormat_s_dataTypeToSize[element->m_type] * element->m_numValues;
    __m128 t = interp.m_quad;
    int aligned = (elementSize + 3) & ~3;
    if (_mm_ucomilt_ss(t, g_vectorfConstants_18_m128_f32_0)) {
        const int* src = (const int*)a;
        int* out = (int*)dst;
        for (int i = 0; i < aligned / 4; i++)
            *out++ = *src++;
    } else {
        hkString_memCpy(dst, b, aligned / 4);
    }
}
}   // namespace ns_hkMeshVertexBufferUtil_interpolateCopy

// @f4 0x142004610  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:2064
namespace ns_hkMeshVertexBufferUtil_interpolate {
struct Element
{
    uint8_t m_dataType;
    uint8_t m_numValues;
};

enum
{
    TYPE_ARGB32 = 8,
    TYPE_FLOAT32 = 10,
    TYPE_VECTOR4 = 11
};

extern const __m128 xmm_4b0000004b0000004b0000004b000000;

// hkMeshVertexBufferUtil_interpolateCopy (the map binds it with the 1.10.155 struct hkVector4 parameter)
void hkMeshVertexBufferUtil_interpolateCopy_2(const Element* element, const char* aIn, const char* bIn, const hkVector4& interp, char* dstIn);

// src: PC_PDB_2019 0x142004610
void hkMeshVertexBufferUtil_interpolate(const Element* element, const char* aIn, const char* bIn,
                                        const hkVector4& interp, char* dstIn)
{
    const int numValues = element->m_numValues;
    switch (element->m_dataType)
    {
        case TYPE_ARGB32:
        {
            const __m128 magic = xmm_4b0000004b0000004b0000004b000000;
            const uint32_t* a = (const uint32_t*)aIn;
            const uint32_t* b = (const uint32_t*)bIn;
            uint32_t* dst = (uint32_t*)dstIn;
            for (int i = 0; i < numValues; i++)
            {
                const uint32_t va = a[i];
                const uint32_t vb = b[i];
                const __m128 fa = _mm_cvtepi32_ps(_mm_setr_epi32(va >> 24, (va >> 16) & 0xff, (va >> 8) & 0xff, va & 0xff));
                const __m128 fb = _mm_cvtepi32_ps(_mm_setr_epi32(vb >> 24, (vb >> 16) & 0xff, (vb >> 8) & 0xff, vb & 0xff));
                const __m128 r = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_sub_ps(fb, fa), interp.m_quad), fa), magic);
                const __m128i ri = _mm_castps_si128(r);
                const uint32_t x = _mm_cvtsi128_si32(ri);
                const uint32_t y = _mm_cvtsi128_si32(_mm_shuffle_epi32(ri, 0x55));
                const uint32_t z = _mm_cvtsi128_si32(_mm_shuffle_epi32(ri, 0xaa));
                const uint32_t w = _mm_cvtsi128_si32(_mm_shuffle_epi32(ri, 0xff));
                dst[i] = (x << 24) | ((y & 0xff) << 16) | ((z & 0xff) << 8) | (w & 0xff);
            }
            break;
        }
        case TYPE_FLOAT32:
        {
            for (int i = 0; i < numValues; i++)
            {
                const __m128 fa = _mm_set1_ps(*(const float*)aIn);
                const __m128 fb = _mm_set1_ps(*(const float*)bIn);
                _mm_store_ss((float*)dstIn, _mm_add_ps(_mm_mul_ps(_mm_sub_ps(fb, fa), interp.m_quad), fa));
                aIn += sizeof(float);
                bIn += sizeof(float);
                dstIn += sizeof(float);
            }
            break;
        }
        case TYPE_VECTOR4:
        {
            for (int i = 0; i < numValues; i++)
            {
                hkVector4 a;
                a.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)aIn);
                hkVector4 b;
                b.load<4, HK_IO_NATIVE_ALIGNED>((const hkFloat32*)bIn);
                hkVector4 d;
                d.setSub(b, a);
                d.mul(interp);
                d.add(a);
                d.store<4, HK_IO_NATIVE_ALIGNED>((hkFloat32*)dstIn);
                aIn += sizeof(hkVector4);
                bIn += sizeof(hkVector4);
                dstIn += sizeof(hkVector4);
            }
            break;
        }
        default:
            hkMeshVertexBufferUtil_interpolateCopy_2(element, aIn, bIn, interp, dstIn);
            break;
    }
}
}   // namespace ns_hkMeshVertexBufferUtil_interpolate

// @f4 0x142004820  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:2138
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkMeshVertexBufferUtil_interpolateNormalize {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
class hkVertexFormat {
public:
  struct Element {
    unsigned char m_dataType, m_numValues, m_usage, m_subUsage, m_flags,
        m_pad[3];
  };
};
extern void hkMeshVertexBufferUtil_interpolate_2(const hkVertexFormat::Element &, const void *,
                          const void *, const hkSimdFloat32 &, void *);
extern const hkQuadReal xmm_4b0000004b0000004b0000004b000000;
static inline hkVector4f unpackColor(unsigned value) {
  hkIntVector v;
  v.set(value & 255, (value >> 8) & 255, (value >> 16) & 255, value >> 24);
  hkVector4f result;
  v.convertS32ToF32(result);
  return result;
}
static inline unsigned packColor(hkVector4f v, const hkQuadReal &bias) {
  v.m_quad = _mm_add_ps(v.m_quad, bias);
  hkIntVector bits;
  bits.loadAsFloat32BitRepresentation(v);
  return (bits.getComponent<3>() << 24) |
         ((bits.getComponent<2>() & 255) << 16) |
         ((bits.getComponent<1>() & 255) << 8) | (bits.getComponent<0>() & 255);
}
// src: PC_PDB_2019 0x142004820
void hkMeshVertexBufferUtil_interpolateNormalize(
    const hkVertexFormat::Element &element, const void *aIn, const void *bIn,
    const hkSimdFloat32 &interp, void *dstIn) {
  const int n = element.m_numValues;
  const float *a = static_cast<const float *>(aIn),
              *b = static_cast<const float *>(bIn);
  float *dst = static_cast<float *>(dstIn);
  switch (element.m_dataType) {
  case 8: {
    const unsigned *left = static_cast<const unsigned *>(aIn),
                   *right = static_cast<const unsigned *>(bIn);
    unsigned *out = static_cast<unsigned *>(dstIn);
    const hkQuadReal bias = xmm_4b0000004b0000004b0000004b000000;
    for (int i = 0; i < n; i++) {
      hkVector4f v;
      const unsigned leftValue = left[i], rightValue = right[i];
      v.setInterpolate(unpackColor(leftValue), unpackColor(rightValue), interp);
      hkIntVector packed;
      packed.loadAsFloat32BitRepresentation(v);
      hkSimdFloat32 len = v.lengthSquared<3>();
      if (len.isGreater(hkSimdFloat32::fromFloat(1.0e-12f))) {
        hkSimdFloat32 scale;
        scale = len.sqrtInverse();
        scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_255>());
        hkVector4f normalized;
        normalized.setMul(scale, v);
        packed.loadAsFloat32BitRepresentation(normalized);
      }
      hkVector4f result;
      packed.storeAsFloat32BitRepresentation(result);
      result.setW(v);
      out[i] = packColor(result, bias);
    }
    break;
  }
  case 10: {
    hkVector4f va, vb, v;
    switch (n) {
    case 3: {
      va.load<3, HK_IO_NATIVE_ALIGNED>(a);
      vb.load<3, HK_IO_NATIVE_ALIGNED>(b);
      v.setInterpolate(va, vb, interp);
      v.normalize<3>();
      v.store<3, HK_IO_NATIVE_ALIGNED>(dst);
      return;
    }
    case 4: {
      va.load<4, HK_IO_NATIVE_ALIGNED>(a);
      vb.load<4, HK_IO_NATIVE_ALIGNED>(b);
      v.setInterpolate(va, vb, interp);
      v.normalize<4>();
      v.store<4, HK_IO_NATIVE_ALIGNED>(dst);
    }
    }
    hkMeshVertexBufferUtil_interpolate_2(element, aIn, bIn, interp, dstIn);
    break;
  }
  default:
    hkMeshVertexBufferUtil_interpolate_2(element, aIn, bIn, interp, dstIn);
    break;
  case 11:
    for (int i = 0; i < n; i++) {
      hkVector4f va, vb, v;
      va.load<4, HK_IO_NATIVE_ALIGNED>(a + i * 4);
      vb.load<4, HK_IO_NATIVE_ALIGNED>(b + i * 4);
      v.setInterpolate(va, vb, interp);
      v.normalizeIfNotZero<3>();
      v.store<4, HK_IO_NATIVE_ALIGNED>(dst + i * 4);
    }
    break;
  }
}
}   // namespace ns_hkMeshVertexBufferUtil_interpolateNormalize
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x142004c50  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkMeshVertexBuffer_LockedVertices_Buffer {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_hkMeshVertexBuffer_LockedVertices_Buffer(int n)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(n * 24);
}
}   // namespace ns_hkAllocateStack_hkMeshVertexBuffer_LockedVertices_Buffer

// @f4 0x142004ca0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkMeshVertexBuffer_LockedVertices_Buffer {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
template <class T>
void hkDeallocateStack(T* ptr, int n) {
    hkMemoryRouter::getInstance().stack().fastBlockFree(ptr, (n * static_cast<int>(sizeof(T)) + 127) & ~127);
}
class hkMeshVertexBuffer { public: struct LockedVertices { struct Buffer { void* m_start; int m_stride; int m_pad; uint64_t m_element; }; }; };

// src: PC_PDB_2019 0x142004ca0
template void hkDeallocateStack<hkMeshVertexBuffer::LockedVertices::Buffer>(hkMeshVertexBuffer::LockedVertices::Buffer* ptr, int n);
}   // namespace ns_hkDeallocateStack_hkMeshVertexBuffer_LockedVertices_Buffer

// @f4 0x142004d30  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkMeshVertexBuffer {
// src: PDB 1.10.155

struct Buf { uint64_t a; uint64_t b; uint64_t c; };

template <class T>
static __forceinline void hkSwapB(T& a, T& b) {
    __declspec(align(16)) T t = b;
    b = a;
    a = t;
}

void quickSortRecursive(
    Buf* pArr,
    int d,
    int h,
    bool (*cmpLess)(const Buf&, const Buf&))
{
    int i, j;
    __declspec(align(16)) Buf str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Buf& a = pArr[i];
                Buf& b = pArr[j];
                __declspec(align(16)) Buf t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkMeshVertexBuffer

// @f4 0x142004f80  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkMeshVertexBuffer_LockedVertices_Buffer_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
template <typename T>
T* hkAllocateStack(int n, const char* what = 0) {
    (void)what;
    hkLifoAllocator& a = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(a.fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
template <class T>
class hkLocalArray : public hkArrayBase<T> {
public:
    hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    T* m_localMemory;        // 10
    int m_initialCapacity;   // 18
};

// src: PC_PDB_2019 0x142004f80
class hkMeshVertexBuffer { public: struct LockedVertices { struct Buffer { void* m_start; int m_stride; int m_pad; uint64_t m_element; }; }; };
template hkLocalArray<hkMeshVertexBuffer::LockedVertices::Buffer>::hkLocalArray(int capacity);
}   // namespace ns_hkLocalArray_hkMeshVertexBuffer_LockedVertices_Buffer_ctor

// @f4 0x142005010  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkMeshVertexBuffer {
// src: PC_PDB_2019 0x1400653a0 (twin 0x142005010)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkMeshVertexBuffer

// @f4 0x142005150  Havok/common/geometryutilities/mesh/hkMeshVertexBuffer.inl:50
unsigned char hkVertexFormat_operator_eq();

bool hkVertexFormat_operator_ne()
{
    return (hkVertexFormat_operator_eq() == 0);
}

// @f4 0x142005180  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkMeshVertexBuffer_LockedVertices_Buffer_clearAndDeallocate {
// src: PC_PDB_2019 0x142005180

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkMeshVertexBuffer_LockedVertices_Buffer_clearAndDeallocate

// @f4 0x142005240  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkMeshVertexBuffer {
// src: PC_PDB_2019 0x1400653a0 (twin 0x142005240)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkMeshVertexBuffer

// @f4 0x1420052b0  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1799
bool hkMeshVertexBufferUtil_orderBuffers(const uint64_t* left, const uint64_t* right)
{
    return *left < *right;
}
