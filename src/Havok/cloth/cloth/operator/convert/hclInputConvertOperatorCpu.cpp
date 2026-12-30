// Functions of Havok/cloth/cloth/operator/convert/hclInputConvertOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <emmintrin.h>
#include "shared/hclOperator.h"
#include "types/hclVectorBuffer.h"

// @f4 0x141ec07a0  Havok/cloth/cloth/operator/convert/hclInputConvertOperatorCpu.cpp:17
namespace ns_hclInputConvertOperator_ctor_hclInputConvertOperatorCpu {
extern const void* hclOperator_vftable;
extern const void* hclInputConvertOperator_vftable;
void hkStringPtr_ctor_char(void* base, uint32_t arg);
void hkStringPtr_operator_assign_char(void* base, const char* name);

struct hclOperator
{
    const void** vtable;
    uint32_t m_memSizeAndRefCount;
    uint32_t m_pad0c;
    const char* m_name;
    uint32_t m_type;
    uint32_t m_pad1c;
    uint32_t m_userBufferIndex;
    uint32_t m_shadowBufferIndex;
};

// src: PC_PDB_2019 0x141ec07a0 (??0hclInputConvertOperator@@QEAA@XZ bound to 0x141dfbea0)
hclOperator* hclInputConvertOperator_ctor(hclOperator* self)
{
    self->m_memSizeAndRefCount = 0xffff0001u;
    self->vtable = &hclOperator_vftable;
    hkStringPtr_ctor_char(&self->m_name, 0);

    self->m_type = 14;
    self->vtable = &hclInputConvertOperator_vftable;
    memset(&self->m_userBufferIndex, 0, sizeof(uint64_t));
    hkStringPtr_operator_assign_char(&self->m_name, "Convert Input Operator");

    return self;
}
}   // namespace ns_hclInputConvertOperator_ctor_hclInputConvertOperatorCpu

// @f4 0x141ec0810  Havok/cloth/cloth/operator/convert/hclInputConvertOperatorCpu.cpp:22
namespace ns_hclInputConvertOperator_dtor {
struct hkStringPtr
{
	char data[0x8];
};

struct hclInputConvertOperator
{
	void** pVtable;
	char pad08[0x8];
	hkStringPtr m_name;
};
extern void* hclOperator_vftable[];
void hkStringPtr_dtor(void* apThis);
extern void* hkBaseObject_vftable[];

void hclInputConvertOperator_dtor(hclInputConvertOperator* apThis)
{
	apThis->pVtable = hclOperator_vftable;
	hkStringPtr_dtor(&apThis->m_name);
	apThis->pVtable = hkBaseObject_vftable;
}
}   // namespace ns_hclInputConvertOperator_dtor

// @f4 0x141ec0850  Havok/cloth/cloth/operator/convert/hclInputConvertOperatorCpu.cpp:27
class hclInputConvertOperator;

unsigned int hclInputConvertOperator_spuElfsSupported(const hclInputConvertOperator*)
{
    return 0x1u;
}

// @f4 0x141ec0860  Havok/cloth/cloth/operator/convert/hclInputConvertOperatorCpu.cpp:32
namespace ns_hclInputConvertOperator_spuSupported {

// Conversion entry: type code and two buffer indices.
struct ConvertEntry {
    uint8_t type;
    uint8_t unk01;
    uint8_t unk02;
};

// Cloth operator converting input buffers.  src: RTTI
class hclInputConvertOperator {
public:
    hkBool spuSupported() const;

    uint8_t EntryCount() const { return *reinterpret_cast<const uint8_t*>(reinterpret_cast<uintptr_t>(this) + 0x51); }
    const ConvertEntry* Entries() const { return reinterpret_cast<const ConvertEntry*>(reinterpret_cast<uintptr_t>(this) + 0x46); }
};

// True when every entry uses a known conversion type (0 to 4).
hkBool hclInputConvertOperator::spuSupported() const {
    int count = EntryCount();
    for (int i = 0; i < count; ++i) {
        switch (Entries()[i].type) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            break;
        case 3:
            break;
        case 4:
            break;
        default:
            return false;
        }
    }
    return true;
}
}   // namespace ns_hclInputConvertOperator_spuSupported

// @f4 0x141ec08b0  Havok/cloth/cloth/operator/convert/hclInputConvertOperatorCpu.cpp:147
class hclInputConvertOperator;

// src: RTTI (slot 7 of hclInputConvertOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclInputConvertOperator_getBufferUsage(hclInputConvertOperator* object)
{
}

// @f4 0x141ec08c0  Havok/cloth/cloth/operator/convert/hclInputConvertOperatorCpu.cpp:152
class hclInputConvertOperator;

// src: RTTI (slot 8 of hclInputConvertOperator's vtable); the function's name is not known. It does nothing (an empty virtual function).
void hclInputConvertOperator_getTransformSetUsage(hclInputConvertOperator* object)
{
}

// @f4 0x141ec08d0  Havok/cloth/cloth/operator/convert/hclInputConvertOperatorCpu.cpp:97
namespace ns_hclInputConvertOperator_executeCpu {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
    struct TimerCommand {
        const char *m_command;
        unsigned m_time0, m_time1;
    };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;

  public:
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
    void timer(const char *label) {
        if (m_end.val() < m_capacityMinus16.val()) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end.val());
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};

extern const __m128 hclConverterByte4_s_q1over127p5;


struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    hkUint8 m_stride;
    hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals, m_tangents, m_biTangents;
};

struct hclRuntimeConversionInfo {
    enum VectorConversion { FLOAT4, FLOAT3, UNORM8X4, SNORM16X3, HALF3 };
    struct SlotConversion {
        hkUint8 m_elements[4], m_numElements, m_index;
        hkBool m_partialWrite;
    };
    struct ElementConversion {
        hkUint8 m_index, m_offset;
        hkEnum<VectorConversion, hkUint8> m_conversion;
    };
    SlotConversion m_slotConversions[4];
    ElementConversion m_elementConversions[4];
    hkUint8 m_numSlotsConverted, m_numElementsConverted;
};


class hclInputConvertOperator : public hclOperator {
    unsigned m_userBufferIndex, m_shadowBufferIndex;
    hclRuntimeConversionInfo m_conversionInfo;

  public:
    void executeCpu(const hclBuffer &userBuffer, const hclBuffer &shadowBuffer) const;
};

// src: PC_PDB_2019 0x141ec08d0
void hclInputConvertOperator::executeCpu(const hclBuffer &userBuffer, const hclBuffer &shadowBuffer) const {
    const hclVectorBuffer *userVBuffers[] = {&userBuffer.m_positions, &userBuffer.m_normals,
                                             &userBuffer.m_tangents, &userBuffer.m_biTangents};
    const hclVectorBuffer *shadowVBuffers[] = {&shadowBuffer.m_positions, &shadowBuffer.m_normals,
                                               &shadowBuffer.m_tangents, &shadowBuffer.m_biTangents};
    hkMonitorStream::getInstance().timer("TtInput Conversion");
    for (int i = 0; i < m_conversionInfo.m_numElementsConverted; ++i) {
        const hclRuntimeConversionInfo::ElementConversion &element =
            m_conversionInfo.m_elementConversions[i];
        int index = element.m_index;
        const hclVectorBuffer &user = *userVBuffers[index];
        const hkUint8 *src = static_cast<const hkUint8 *>(user.m_bufferStart);
        hkUint8 srcStride = user.m_stride;
        const hclVectorBuffer &shadow = *shadowVBuffers[index];
        unsigned count = user.m_numElements;
        hkUint8 *dst = static_cast<hkUint8 *>(shadow.m_bufferStart);
        hkUint8 dstStride = shadow.m_stride;
        switch (element.m_conversion) {
        case hclRuntimeConversionInfo::FLOAT4:
            for (unsigned j = 0; j < count; ++j) {
                *reinterpret_cast<hkVector4f *>(dst) = *reinterpret_cast<const hkVector4f *>(src);
                dst += dstStride;
                src += srcStride;
            }
            break;
        case hclRuntimeConversionInfo::FLOAT3:
            for (unsigned j = 0; j < count; ++j) {
                hkVector4f v;
                v.load<3, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const float *>(src));
                *reinterpret_cast<hkVector4f *>(dst) = v;
                dst += dstStride;
                src += srcStride;
            }
            break;
        case hclRuntimeConversionInfo::UNORM8X4:
            for (unsigned j = 0; j < count; ++j) {
                hkIntVector components;
                components.setZero();
                for (int channel = 0; channel < 4; ++channel)
                    components.m_quad.m128i_u8[channel * 4] = src[channel];
                hkVector4f v;
                components.convertS32ToF32(v);
                hkVector4f scale;
                scale.m_quad = hclConverterByte4_s_q1over127p5;
                v.mul(scale);
                v.add(hkVector4f::getConstant<HK_QUADREAL_MINUS1>());
                *reinterpret_cast<hkVector4f *>(dst) = v;
                dst += dstStride;
                src += srcStride;
            }
            break;
        case hclRuntimeConversionInfo::SNORM16X3:
            for (unsigned j = 0; j < count; ++j) {
                const hkInt16 *data = reinterpret_cast<const hkInt16 *>(src);
                hkVector4f xyz;
                xyz.set(float(data[0]), float(data[1]), float(data[2]), 0.0f);
                reinterpret_cast<hkVector4f *>(dst)->m_quad =
                    _mm_mul_ps(xyz.m_quad, _mm_set1_ps(1.0f / 32767.0f));
                dst += dstStride;
                src += srcStride;
            }
            break;
        case hclRuntimeConversionInfo::HALF3:
            for (unsigned j = 0; j < count; ++j) {
                hkUint32 *out = reinterpret_cast<hkUint32 *>(dst);
                const hkFloat16 *in = reinterpret_cast<const hkFloat16 *>(src);
                for (int k = 0; k < 3; ++k) {
                    unsigned bits = in[k].getBits();
                    unsigned sign = (bits >> 15) & 1;
                    int exponent = (bits >> 10) & 31;
                    unsigned mantissa = bits & 1023;
                    // Preserve signed zero and normalize subnormal components.
                    if (exponent == 0) {
                        if (mantissa == 0) {
                            out[k] = sign << 31;
                            continue;
                        }
                        while (!(mantissa & 1024)) {
                            mantissa <<= 1;
                            --exponent;
                        }
                        ++exponent;
                        mantissa &= ~1024u;
                    }
                    out[k] = (sign << 31) | ((exponent + 112) << 23) | (mantissa << 13);
                }
                dst += dstStride;
                src += srcStride;
            }
            break;
        }
    }
    hkMonitorStream::getInstance().timer(str_Et);
}
}   // namespace ns_hclInputConvertOperator_executeCpu

// @f4 0x141ec0c70  Havok/cloth/cloth/operator/convert/hclInputConvertOperatorCpu.cpp:80
namespace ns_convertVerts_hclConverterByte4_hclInputConvertOperatorCpu {
extern __m128 hclConverterByte4_s_q1over127p5;
extern __m128 g_vectorfConstants_1_m128_f32_0;

struct ByteLanes
{
    uint8_t lane0;
    uint8_t pad00;
    uint8_t pad01;
    uint8_t pad02;
    uint8_t lane1;
    uint8_t pad10;
    uint8_t pad11;
    uint8_t pad12;
    uint8_t lane2;
    uint8_t pad20;
    uint8_t pad21;
    uint8_t pad22;
    uint8_t lane3;
    uint8_t pad30;
    uint8_t pad31;
    uint8_t pad32;
};

union PackedVector
{
    __m128i vec;
    ByteLanes bytes;
};

void convertVerts_hclConverterByte4(const uint8_t* userPointer, uint8_t userStride, uint8_t* shadowPointer, uint8_t shadowStride,
                   uint32_t numVerts)
{
    for (uint32_t i = 0; i < numVerts; ++i)
    {
        PackedVector packed;
        packed.vec = _mm_castps_si128(_mm_setzero_ps());
        packed.bytes.lane0 = userPointer[0];
        packed.bytes.lane1 = userPointer[1];
        packed.bytes.lane2 = userPointer[2];
        packed.bytes.lane3 = userPointer[3];

        __m128 result = _mm_cvtepi32_ps(packed.vec);
        result = _mm_mul_ps(result, hclConverterByte4_s_q1over127p5);
        result = _mm_add_ps(result, g_vectorfConstants_1_m128_f32_0);
        _mm_store_ps((float*)shadowPointer, result);

        userPointer += userStride;
        shadowPointer += shadowStride;
    }
}
}   // namespace ns_convertVerts_hclConverterByte4_hclInputConvertOperatorCpu

// @f4 0x141ec0d50  Havok/cloth/cloth/operator/convert/hclInputConvertOperatorCpu.cpp:80
// src: PC_PDB_2019 0x141ec0d50
void convertVerts_hclConverterHalfFloat3_hclInputConvertOperatorCpu(uint8_t* userPointer, uint8_t userStride, uint8_t* shadowPointer, uint8_t shadowStride, uint32_t numVerts)
{
    if (numVerts == 0)
        return;

    uint64_t shadowAdvance = shadowStride;
    uint64_t userAdvance = userStride;
    uint64_t remaining = numVerts;

    do
    {
        for (int64_t i = 0; i < 3; ++i)
        {
            uint32_t half = ((const uint16_t*)userPointer)[i];
            uint32_t sign = (half >> 15) & 1;
            int exponent = (int)((half >> 10) & 0x1f);
            uint32_t mantissa = half & 0x3ff;
            uint32_t result;
            uint32_t signShift;
            uint32_t expShift;
            uint32_t lowPart;
            uint32_t expBits;
            if (exponent != 0)
                goto pack;
            if (mantissa == 0)
            {
                result = sign << 31;
                goto store;
            }
            while ((mantissa & 0x400) == 0)
            {
                mantissa <<= 1;
                --exponent;
            }
            ++exponent;
            mantissa &= ~0x400;
        pack:
            signShift = sign << 18;
            expShift = (uint32_t)(exponent << 23);
            lowPart = signShift | mantissa;
            expBits = (uint32_t)((int)expShift + 0x38000000);
            result = (lowPart << 13) | expBits;
        store:
            ((uint32_t*)shadowPointer)[i] = result;
        }
        shadowPointer += shadowAdvance;
        userPointer += userAdvance;
        --remaining;
    } while (remaining != 0);
}

// @f4 0x141ec0e40  Havok/cloth/cloth/operator/convert/hclvectorconversions.inl:62
namespace ns_hclConverterByte4_read {
extern const __m128 hclConverterByte4_s_q1over127p5;
extern const __m128 g_vectorfConstants_1_m128_f32_0;


class hclConverterByte4
{
public:
    static void read(const void* input, hkVector4f& output);
};

// src: PC_PDB_2019 0x141ec0e40
void hclConverterByte4::read(const void* input, hkVector4f& output)
{
    const unsigned char* bytes = (const unsigned char*)input;
    union
    {
        __m128i i32Input;
        unsigned char b[16];
    } u;
    u.i32Input = _mm_setzero_si128();
    u.b[0] = bytes[0];
    u.b[4] = bytes[1];
    u.b[8] = bytes[2];
    u.b[12] = bytes[3];
    output.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(u.i32Input), hclConverterByte4_s_q1over127p5), g_vectorfConstants_1_m128_f32_0);
}
}   // namespace ns_hclConverterByte4_read
