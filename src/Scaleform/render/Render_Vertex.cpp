// Functions of Scaleform/render/Render_Vertex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14233e5d0  Scaleform/render/Render_Vertex.cpp:35
namespace ns_Scaleform_Render_ConvertVertexData_XY16i_XY32f {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Vertex.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14233e5d0

namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
}
namespace Scaleform {
struct MemAddressStub { };
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
}
namespace Scaleform { namespace Render {
struct AttributeType
{
};
struct VertexElement
{
};
}}
namespace Scaleform { namespace Render {
void    ConvertVertexData_XY16i_XY32f(const VertexElement* psourceElement, const VertexElement* pdestElement,
                                      UByte* psource, unsigned sourceSize, unsigned sourceOffset,
                                      UByte* pdest, unsigned destSize, unsigned destOffset,
                                      unsigned count, const void*)
{
    (psourceElement);(pdestElement);
    UByte* psourceEnd = psource + sourceSize * count;
    while(psource < psourceEnd)
    {
        SInt16* ps = (SInt16*)(psource + sourceOffset);
        float*  pd = (float*)(pdest + destOffset);
        pd[0] = (float)ps[0];
        pd[1] = (float)ps[1];
        pdest   += destSize;
        psource += sourceSize;
    }
}
}}
}   // namespace ns_Scaleform_Render_ConvertVertexData_XY16i_XY32f

// @f4 0x14233e650  Scaleform/render/Render_Vertex.cpp:55
// src: reasoned name (Scaleform vertex conversion helper shape: element descriptors, source/destination buffers with
// stride and offset, vertex count). Copies a two-component 16-bit attribute into a three-component one, third
// component zero.

void ConvertVertexU16x2ToU16x3(const void* srcFormat, const void* dstFormat, const uint8_t* src, unsigned srcStride,
                               unsigned srcOffset, uint8_t* dst, unsigned dstStride, unsigned dstOffset, unsigned count)
{
    const uint8_t* end = src + srcStride * count;
    for (; src < end; dst += dstStride, src += srcStride) {
        const uint16_t* s = (const uint16_t*)(src + srcOffset);
        uint16_t* d = (uint16_t*)(dst + dstOffset);
        d[0] = s[0];
        d[1] = s[1];
        d[2] = 0;
    }
}

// @f4 0x14233e6c0  Scaleform/render/Render_Vertex.cpp:76
// src: PC_PDB_2019 0x14233e6c0

struct VertexElement;

void Scaleform_Render_ConvertVertexData_ARGB_RGBA(const VertexElement* psourceElement, const VertexElement* pdestElement, unsigned char* psource,
                   unsigned int sourceSize, unsigned int sourceOffset, unsigned char* pdest, unsigned int destSize,
                   unsigned int destOffset, unsigned int count, const void*)
{
    unsigned char* psourceEnd = psource + sourceSize * count;
    for (; psource < psourceEnd; pdest += destSize, psource += sourceSize)
    {
        unsigned char* psrc = psource + sourceOffset;
        uint32_t color = *psrc;
        *reinterpret_cast<uint32_t*>(pdest + destOffset) =
            ((*reinterpret_cast<uint32_t*>(psrc) & 0xFF) << 16) | psrc[2] | (*reinterpret_cast<uint32_t*>(psrc) & 0xFF00FF00);
    }
}

// @f4 0x14233e740  Scaleform/render/Render_Vertex.cpp:100
// Writes one byte at offset within each of count records of the given stride.
void Scaleform_Render_InitVertexData_U8(void* a, void* b, void* c, void* d, void* e, uint8_t* base, uint32_t stride, uint32_t offset, uint32_t count, const uint8_t* value)
{
    uint8_t* end = base + stride * count;
    uint8_t v = *value;
    for (uint8_t* p = base; p < end; p += stride)
    {
        p[offset] = v;
    }
}

// @f4 0x14233e780  Scaleform/render/Render_Vertex.cpp:431
struct Obj {
    void* m_value;
};

extern "C" char Scaleform_Render_SystemVertexFormat_vftable;
extern "C" void Scaleform_RefCountImplCore_dtor(Obj*);
void Scaleform_Render_SystemVertexFormat_dtor(Obj* self) { self->m_value = &Scaleform_Render_SystemVertexFormat_vftable; Scaleform_RefCountImplCore_dtor(self); }

// @f4 0x14233e790  Scaleform/kernel/sf_simd_sse.h:185
// src: reasoned - adds corresponding packed 16-bit integer lanes.
__m128i AddPackedWords(const __m128i* left, const __m128i* right)
{
    return _mm_add_epi16(*left, *right);
}

// @f4 0x14233e7a0  Scaleform/render/Render_Vertex.cpp:417
extern int Scaleform_SIMD_SSE_InstructionSet_SupportsIntegerIntrinsics_local_static_guard;
extern uint8_t Scaleform_SIMD_SSE_InstructionSet_SupportsIntegerIntrinsics_HasSSE2;

void Scaleform_Render_ConvertIndices_SIMD(unsigned short* pdest, unsigned short* psource, unsigned int count, unsigned short delta);
void Scaleform_Render_ConvertIndices_NonOpt(unsigned short* pdest, unsigned short* psource, unsigned int count, unsigned short delta);

void Scaleform_Render_ConvertIndices(unsigned short* pdest, unsigned short* psource, unsigned int count, unsigned short delta)
{
    if ((Scaleform_SIMD_SSE_InstructionSet_SupportsIntegerIntrinsics_local_static_guard & 1) == 0)
    {
        Scaleform_SIMD_SSE_InstructionSet_SupportsIntegerIntrinsics_local_static_guard = Scaleform_SIMD_SSE_InstructionSet_SupportsIntegerIntrinsics_local_static_guard | 1;
        Scaleform_SIMD_SSE_InstructionSet_SupportsIntegerIntrinsics_HasSSE2 = 1;
    }

    if (Scaleform_SIMD_SSE_InstructionSet_SupportsIntegerIntrinsics_HasSSE2 != 0)
    {
        Scaleform_Render_ConvertIndices_SIMD(pdest, psource, count, delta);
    }
    else
    {
        Scaleform_Render_ConvertIndices_NonOpt(pdest, psource, count, delta);
    }
}

// @f4 0x14233e7e0  Scaleform/render/Render_Vertex.cpp:398
void Scaleform_Render_ConvertIndices_NonOpt(uint16_t* dst, const uint16_t* src, uint32_t count, uint16_t add)
{
    switch (count & 3)
    {
    case 3:
        *dst++ = *src++ + add;
    case 2:
        *dst++ = *src++ + add;
    case 1:
        *dst++ = *src++ + add;
    }
    const uint16_t* end = src + (count & ~3u);
    while (src < end)
    {
        dst[0] = src[0] + add;
        dst[1] = src[1] + add;
        dst[2] = src[2] + add;
        dst[3] = src[3] + add;
        dst += 4;
        src += 4;
    }
}

// @f4 0x14233e8a0  Scaleform/render/Render_Vertex.cpp:357
// Scaleform_Render_ConvertIndices_SIMD: adds a 16-bit value element-wise to a 16-bit buffer.
// src: reasoned name (vectorised element-wise add).
void Scaleform_Render_ConvertIndices_NonOpt(unsigned short* dst, const unsigned short* src, uint32_t count, unsigned short addend);

void Scaleform_Render_ConvertIndices_SIMD(unsigned short* dst, const unsigned short* src, uint32_t count, unsigned short addend)
{
    if ((((uintptr_t)dst ^ (uintptr_t)src) & 15) != 0)
    {
        Scaleform_Render_ConvertIndices_NonOpt(dst, src, count, addend);
        return;
    }

    const unsigned short* send = src + count;
    unsigned short* astart = (unsigned short*)(((uintptr_t)dst + 15) & ~(uintptr_t)15);
    unsigned short* aend = (unsigned short*)(((uintptr_t)(dst + count)) & ~(uintptr_t)15);

    if (astart < aend)
    {
        while (dst < astart)
            *dst++ = (unsigned short)(*src++ + addend);

        __m128i va = _mm_set1_epi16((short)addend);
        do
        {
            __m128i v = _mm_loadu_si128((const __m128i*)src);
            _mm_stream_si128((__m128i*)dst, _mm_add_epi16(v, va));
            dst += 8;
            src += 8;
        } while (dst < aend);
    }

    while (src < send)
        *dst++ = (unsigned short)(*src++ + addend);
}

// @f4 0x14233e950  Scaleform/render/Render_Vertex.cpp:214
namespace ns_Scaleform_Render_ConvertVertices {
// src: PC_PDB_2019 0x14233e950 (function name, parameter names)
// src: PDB 1.10.155 (type, struct, enum and member names of the stand-in types; layouts)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enum: the packed vertex element attribute bits)
        enum VertexElementType
        {
            VET_Argument_Flag = 0x10000,
            VET_Type_Mask = 0xffff,
            VET_Components_Mask = 0xf,
            VET_CompType_Mask = 0xf0,
            VET_CompType_Shift = 4,
            VET_Usage_Mask = 0xf00,
            VET_Usage_Shift = 8,
            VET_Index_Mask = 0xf000,
            VET_U8N = 0x10,
            VET_U8 = 0x20,
            VET_S16 = 0x30,
            VET_U16 = 0x40,
            VET_U32 = 0x50,
            VET_F32 = 0x60,
            VET_I8 = 0x70,
            VET_I16 = 0x80,
            VET_None = 0,
            VET_Pos = 0x100,
            VET_Color = 0x200,
            VET_TexCoord = 0x300,
            VET_Instance = 0x400,
            VET_XY16i = VET_Pos | VET_S16 | 2,
            VET_XYZ16i = VET_Pos | VET_S16 | 3,
            VET_XY32f = VET_Pos | VET_F32 | 2,
            VET_ColorRGBA8 = VET_Color | VET_U8N | 4,
            VET_ColorARGB8 = VET_Color | VET_U32 | 1,
            VET_Instance8 = VET_Instance | VET_U8 | 1 | VET_Argument_Flag
        };

        // src: PDB 1.10.155 (the component sizes by data type; a file-static array in the library header)
        extern unsigned VertexTypeSizes_Render_Vertex[6];

        // src: PDB 1.10.155 (struct)
        struct VertexElement
        {
            unsigned Offset;
            unsigned Attribute;

            unsigned CompSize() const
            {
                return VertexTypeSizes_Render_Vertex[((Attribute & VET_CompType_Mask) >> VET_CompType_Shift) - 1];
            }

            unsigned Size() const
            {
                return (Attribute & VET_Components_Mask) * CompSize();
            }
        };

        // src: PDB 1.10.155 (class, the vertex format's shared system object; not used here)
        class SystemVertexFormat;

        // src: PDB 1.10.155 (struct)
        struct VertexFormat
        {
            unsigned Size;
            VertexElement* pElements;
            SystemVertexFormat* pSysFormat;
        };

        // src: PC_PDB_2019 (function, copies one element of each vertex)
        void CopyVertexElements(unsigned char* source, unsigned __int64 sourceFormatSize, unsigned char* dest,
                                unsigned __int64 destFormatSize, unsigned __int64 elementSize, unsigned __int64 count);

        typedef void (*ConvertVertexDataFunc)(const VertexElement* psourceElement, const VertexElement* pdestElement,
                                              unsigned char* psource, unsigned sourceSize, unsigned sourceOffset,
                                              unsigned char* pdest, unsigned destSize, unsigned destOffset,
                                              unsigned count, const void* parg);

        // src: PDB 1.10.155 (struct)
        struct ConvertTarget
        {
            VertexElementType SourceType;
            VertexElementType TargetType;
            unsigned TargetMask;
            ConvertVertexDataFunc pConvertFunc;
        };

        extern ConvertTarget* VertexConvertTable[6];

        void ConvertVertices(const VertexFormat& sourceFormat, void* psource, const VertexFormat& destFormat,
                             void* pdest, unsigned count, void** pargs)
        {
            for (const VertexElement* pdestElement = destFormat.pElements; pdestElement->Attribute != VET_None; pdestElement++)
            {
                unsigned destUsage = pdestElement->Attribute & (VET_Usage_Mask | VET_Index_Mask);
                unsigned destType = pdestElement->Attribute & VET_CompType_Mask;

                if (destType == VET_I8 || destType == VET_I16)
                {
                    continue;
                }

                ConvertTarget* pconvert = VertexConvertTable[(pdestElement->Attribute & VET_Usage_Mask) >> VET_Usage_Shift];

                const VertexElement* psourceElement;
                for (psourceElement = sourceFormat.pElements; psourceElement->Attribute != VET_None; psourceElement++)
                {
                    if ((psourceElement->Attribute & (VET_Usage_Mask | VET_Index_Mask)) == destUsage)
                    {
                        break;
                    }
                }

                bool converted = false;
                while (pconvert->TargetType != VET_None)
                {
                    VertexElementType sourceAttribute = (VertexElementType)psourceElement->Attribute;
                    if (((pdestElement->Attribute & VET_Argument_Flag) || sourceAttribute == pconvert->SourceType)
                        && (pdestElement->Attribute & pconvert->TargetMask) == (unsigned)pconvert->TargetType)
                    {
                        pconvert->pConvertFunc(psourceElement, pdestElement, (unsigned char*)psource, sourceFormat.Size,
                                               psourceElement->Offset, (unsigned char*)pdest, destFormat.Size,
                                               pdestElement->Offset, count, pargs ? *pargs : 0);
                        converted = true;
                        break;
                    }
                    pconvert++;
                }

                if (!converted)
                {
                    CopyVertexElements((unsigned char*)psource + psourceElement->Offset, sourceFormat.Size,
                                       (unsigned char*)pdest + pdestElement->Offset, destFormat.Size,
                                       psourceElement->Size(), count);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ConvertVertices

// @f4 0x14233ed50  Scaleform/render/Render_Vertex.cpp:308
// Scaleform_Render_ConvertVertices_Buffered_uchar: 125 bytes.
extern "C" void Scaleform_Render_ConvertVertices(void* a, uint64_t b, void* c, void* d, uint32_t e, void* f);

uint32_t Scaleform_Render_ConvertVertices_Buffered_uchar(uint32_t* sourceFormat, uint64_t* psource, uint32_t* destFormat, void* pdest, uint64_t stack1, uint32_t* count, void* pargumentData)
{
    uint32_t ebp = *destFormat;
    uint32_t quotient = (uint32_t)(stack1 / ebp);
    uint32_t esi = quotient;
    if (esi > *count)
        esi = *count;
    Scaleform_Render_ConvertVertices(sourceFormat, *psource, destFormat, pdest, esi, pargumentData);
    uint32_t eax = *sourceFormat;
    eax *= esi;
    *psource += eax;
    *count -= esi;
    esi *= ebp;
    return esi;
}

// @f4 0x14233edd0  Scaleform/render/Render_Vertex.cpp:169
void Scaleform_Render_CopyVertexElements(uint8_t* src, uint64_t srcStride, uint8_t* dest, uint64_t destStride, uint64_t count, uint64_t copySize)
{
    uint8_t* srcCur = src;
    uint8_t* destCur = dest;
    uint8_t* srcEnd = src + srcStride * copySize;

    switch (count) {
    case 1:
        if (src < srcEnd) {
            do {
                uint8_t value = *srcCur;
                srcCur += srcStride;
                *destCur = value;
                destCur += destStride;
            } while (srcCur < srcEnd);
        }
        break;
    case 2:
        if (src < srcEnd) {
            do {
                uint16_t value = *(uint16_t*)srcCur;
                srcCur += srcStride;
                *(uint16_t*)destCur = value;
                destCur += destStride;
            } while (srcCur < srcEnd);
        }
        break;
    case 4:
        if (src < srcEnd) {
            do {
                uint32_t value = *(uint32_t*)srcCur;
                srcCur += srcStride;
                *(uint32_t*)destCur = value;
                destCur += destStride;
            } while (srcCur < srcEnd);
        }
        break;
    default:
        if (src < srcEnd) {
            do {
                memcpy(destCur, srcCur, count);
                srcCur += srcStride;
                destCur += destStride;
            } while (srcCur < srcEnd);
        }
        break;
    }
}

// @f4 0x14233eec0  Scaleform/render/Render_Vertex.cpp:324
namespace ns_Scaleform_Render_InitializeVertices {
namespace Scaleform
{
namespace Render
{

struct VertexElement
{
    unsigned int Offset;        // 0x00
    unsigned int Attribute;     // 0x04
};

struct VertexFormat
{
    unsigned int Size;              // 0x00
    VertexElement* pElements;       // 0x08
    void* pSysFormat;               // 0x10 (Ptr<SystemVertexFormat>)
};

typedef void (*VertexConvertFunc)(void* psource, const VertexElement* pelement, int a, int b, int c, void* pvertices,
                                  unsigned int size, unsigned int offset, unsigned int count, void* parg);

struct VertexConvertEntry
{
    unsigned int Used;              // 0x00
    unsigned int Value;             // 0x04
    unsigned int Mask;              // 0x08
    VertexConvertFunc Func;         // 0x10
};

void InitializeVertices(const VertexFormat& format, void* pvertices, unsigned int count, void** pargs);

} // namespace Render
} // namespace Scaleform

// VertexConvertTable  // src: PC_PDB_2019 data name
extern Scaleform::Render::VertexConvertEntry* VertexConvertTable[];

// src: PC_PDB_2019 0x14233eec0
void Scaleform::Render::InitializeVertices(const VertexFormat& format, void* pvertices, unsigned int count, void** pargs)
{
    for (const VertexElement* pelement = format.pElements; pelement->Attribute != 0; ++pelement)
    {
        unsigned int attribute = pelement->Attribute;
        if (attribute & 0x10000)
        {
            for (VertexConvertEntry* pentry = VertexConvertTable[(pelement->Attribute & 0xf00) >> 8]; pentry->Used != 0; ++pentry)
            {
                if ((pentry->Mask & attribute) == pentry->Value)
                {
                    pentry->Func(0, pelement, 0, 0, 0, pvertices, format.Size, pelement->Offset, count, *pargs);
                    break;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_InitializeVertices

// @f4 0x142b24ad0  Scaleform/render/Render_Vertex.cpp:453
void atexit_Scaleform_Render_VertexXY16f_Format();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_VertexXY16f_Format()
{
    atexit_atonexit(atexit_Scaleform_Render_VertexXY16f_Format);
}

// @f4 0x142b24ae0  Scaleform/render/Render_Vertex.cpp:463
void atexit_Scaleform_Render_VertexXY16fAlpha_Format();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_VertexXY16fAlpha_Format()
{
    atexit_atonexit(atexit_Scaleform_Render_VertexXY16fAlpha_Format);
}

// @f4 0x142b24af0  Scaleform/render/Render_Vertex.cpp:442
void atexit_Scaleform_Render_VertexXY16i_Format();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_VertexXY16i_Format()
{
    atexit_atonexit(atexit_Scaleform_Render_VertexXY16i_Format);
}

// @f4 0x142b24b00  Scaleform/render/Render_Vertex.cpp:482
void atexit_Scaleform_Render_VertexXY16iAlpha_Format();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_VertexXY16iAlpha_Format()
{
    atexit_atonexit(atexit_Scaleform_Render_VertexXY16iAlpha_Format);
}

// @f4 0x142b24b10  Scaleform/render/Render_Vertex.cpp:472
void atexit_Scaleform_Render_VertexXY16iC32_Format();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_VertexXY16iC32_Format()
{
    atexit_atonexit(atexit_Scaleform_Render_VertexXY16iC32_Format);
}

// @f4 0x142b24b20  Scaleform/render/Render_Vertex.cpp:494
void atexit_Scaleform_Render_VertexXY16iCF32_Format();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_VertexXY16iCF32_Format()
{
    atexit_atonexit(atexit_Scaleform_Render_VertexXY16iCF32_Format);
}

// @f4 0x142b24b30  Scaleform/render/Render_Vertex.cpp:504
void atexit_Scaleform_Render_VertexXY16iInstance_Format();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_VertexXY16iInstance_Format()
{
    atexit_atonexit(atexit_Scaleform_Render_VertexXY16iInstance_Format);
}

// @f4 0x142b24b40  Scaleform/render/Render_Vertex.cpp:513
void atexit_Scaleform_Render_VertexXY16iUV_Format();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_Scaleform_Render_VertexXY16iUV_Format()
{
    atexit_atonexit(atexit_Scaleform_Render_VertexXY16iUV_Format);
}

// @f4 0x142c01930
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* Scaleform_Render_VertexXY16f_Format_pSysFormat_pObject;

void Scaleform_RefCountImpl_Release(void* instance);

void atexit_Scaleform_Render_VertexXY16f_Format()
{
    if (Scaleform_Render_VertexXY16f_Format_pSysFormat_pObject) {
        Scaleform_RefCountImpl_Release(Scaleform_Render_VertexXY16f_Format_pSysFormat_pObject);
    }
}

// @f4 0x142c01950
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* Scaleform_Render_VertexXY16fAlpha_Format_pSysFormat_pObject;

void Scaleform_RefCountImpl_Release(void* instance);

void atexit_Scaleform_Render_VertexXY16fAlpha_Format()
{
    if (Scaleform_Render_VertexXY16fAlpha_Format_pSysFormat_pObject) {
        Scaleform_RefCountImpl_Release(Scaleform_Render_VertexXY16fAlpha_Format_pSysFormat_pObject);
    }
}

// @f4 0x142c01970
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* Scaleform_Render_VertexXY16i_Format_pSysFormat_pObject;

void Scaleform_RefCountImpl_Release(void* instance);

void atexit_Scaleform_Render_VertexXY16i_Format()
{
    if (Scaleform_Render_VertexXY16i_Format_pSysFormat_pObject) {
        Scaleform_RefCountImpl_Release(Scaleform_Render_VertexXY16i_Format_pSysFormat_pObject);
    }
}

// @f4 0x142c01990
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* Scaleform_Render_VertexXY16iAlpha_Format_pSysFormat_pObject;

void Scaleform_RefCountImpl_Release(void* instance);

void atexit_Scaleform_Render_VertexXY16iAlpha_Format()
{
    if (Scaleform_Render_VertexXY16iAlpha_Format_pSysFormat_pObject) {
        Scaleform_RefCountImpl_Release(Scaleform_Render_VertexXY16iAlpha_Format_pSysFormat_pObject);
    }
}

// @f4 0x142c019b0
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* Scaleform_Render_VertexXY16iC32_Format_pSysFormat_pObject;

void Scaleform_RefCountImpl_Release(void* instance);

void atexit_Scaleform_Render_VertexXY16iC32_Format()
{
    if (Scaleform_Render_VertexXY16iC32_Format_pSysFormat_pObject) {
        Scaleform_RefCountImpl_Release(Scaleform_Render_VertexXY16iC32_Format_pSysFormat_pObject);
    }
}

// @f4 0x142c019d0
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* Scaleform_Render_VertexXY16iCF32_Format_pSysFormat_pObject;

void Scaleform_RefCountImpl_Release(void* instance);

void atexit_Scaleform_Render_VertexXY16iCF32_Format()
{
    if (Scaleform_Render_VertexXY16iCF32_Format_pSysFormat_pObject) {
        Scaleform_RefCountImpl_Release(Scaleform_Render_VertexXY16iCF32_Format_pSysFormat_pObject);
    }
}

// @f4 0x142c019f0
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* Scaleform_Render_VertexXY16iInstance_Format_pSysFormat_pObject;

void Scaleform_RefCountImpl_Release(void* instance);

void atexit_Scaleform_Render_VertexXY16iInstance_Format()
{
    if (Scaleform_Render_VertexXY16iInstance_Format_pSysFormat_pObject) {
        Scaleform_RefCountImpl_Release(Scaleform_Render_VertexXY16iInstance_Format_pSysFormat_pObject);
    }
}

// @f4 0x142c01a10
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* Scaleform_Render_VertexXY16iUV_Format_pSysFormat_pObject;

void Scaleform_RefCountImpl_Release(void* instance);

void atexit_Scaleform_Render_VertexXY16iUV_Format()
{
    if (Scaleform_Render_VertexXY16iUV_Format_pSysFormat_pObject) {
        Scaleform_RefCountImpl_Release(Scaleform_Render_VertexXY16iUV_Format_pSysFormat_pObject);
    }
}
