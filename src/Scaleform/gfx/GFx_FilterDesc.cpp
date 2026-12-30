// Functions of Scaleform/gfx/GFx_FilterDesc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "shared/ObjectSlot.h"

// @f4 0x14242a670  Scaleform/kernel/SF_RefCount.h:438
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_Filter_operator_assign_ColorMatrixFilter(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = source->object;
    return destination;
}

// @f4 0x14242b510  Scaleform/gfx/GFx_FilterDesc.cpp:125
namespace ns_Scaleform_GFx_ReadBlurFilter_Scaleform_GFx_StreamContext {
// src: PC_PDB_2019 0x14242b510
// Scaleform::GFx::ReadBlurFilter<Scaleform::GFx::StreamContext>,
// from Scaleform/GFx/GFx_FilterDesc.cpp.

namespace Scaleform {

typedef unsigned char      UByte;
typedef unsigned short     UInt16;
typedef unsigned int       UInt32;
typedef unsigned long long UPInt;

namespace Render {

struct PointF
{
    float x, y;
};

// 32-bit RGBA color, channel order is blue, green, red, alpha.
struct Color
{
    UByte Blue, Green, Red, Alpha;

    void SetRed  (UByte r) { Red   = r; }
    void SetGreen(UByte g) { Green = g; }
    void SetBlue (UByte b) { Blue  = b; }
    void SetAlpha(UByte a) { Alpha = a; }
};

enum FilterType
{
    Filter_Blur            = 0,
    Filter_Shadow          = 1,
    Filter_Glow            = 2,
    Filter_Bevel           = 3,
    Filter_GradientGlow    = 4,
    Filter_GradientBevel   = 5,
    Filter_Blur_End        = Filter_GradientBevel,
    Filter_ColorMatrix     = 8,
    Filter_Convolution     = 9,
    Filter_DisplacementMap = 10,
    Filter_CacheAsBitmap
};

// Filter arguments shared by the blur family; no gradient member in this build.
struct BlurFilterParams
{
    enum ModeConstants
    {
        Mode_FilterMask = 0x07,
        Mode_Knockout   = 0x10,
        Mode_Inner      = 0x20,
        Mode_HideObject = 0x40,
        Mode_Highlight  = 0x80,
        Mode_FlagsMask  = 0xF0
    };

    unsigned Mode;
    unsigned Passes;
    float    BlurX;
    float    BlurY;
    PointF   Offset;
    float    Strength;
    Color    Colors[2];
};

} // namespace Render

namespace GFx {

// Byte-oriented view of a tag stream.
struct StreamContext
{
    const UByte* pData;
    UPInt        DataSize;
    UPInt        CurByteIndex;
    unsigned     CurBitIndex;

    __forceinline void Align()
    {
        if (CurBitIndex != 0)
            ++CurByteIndex;
        CurBitIndex = 0;
    }

    __forceinline UInt32 ReadU32()
    {
        Align();
        UInt32 v = (UInt32(pData[CurByteIndex]))       | (UInt32(pData[CurByteIndex+1])<<8) |
                   (UInt32(pData[CurByteIndex+2])<<16) | (UInt32(pData[CurByteIndex+3])<<24);
        CurByteIndex += sizeof(UInt32);
        return v;
    }

    __forceinline UInt16 ReadU16()
    {
        Align();
        UInt16 v = (UInt16((pData[CurByteIndex]) | (UInt32(pData[CurByteIndex+1])<<8)));
        CurByteIndex += sizeof(UInt16);
        return v;
    }

    __forceinline UByte ReadU8()
    {
        Align();
        return pData[CurByteIndex++];
    }

    __forceinline void ReadRgb(Render::Color* pc)
    {
        pc->SetRed(ReadU8());
        pc->SetGreen(ReadU8());
        pc->SetBlue(ReadU8());
        pc->SetAlpha(0xFF);
    }

    __forceinline void ReadRgba(Render::Color* pc)
    {
        ReadRgb(pc);
        pc->SetAlpha(ReadU8());
    }
};

enum BlurFilterReaderConstants
{
    BFR_Color0        = 0x01,
    BFR_Color1        = 0x02,
    BFR_AngleDistance = 0x04,
    BFR_Strength      = 0x08
};

__forceinline float GFx_Fixed1616toFloat(UInt32 v)
{
    return (float(v) / 65536.0f);
}

__forceinline float GFx_Fixed88toFloat(UInt16 v)
{
    return (float(v) / 256.0f);
}

__forceinline float PixelsToTwips(float v)
{
    return (v * 20.0f);
}

//------------------------------------------------------------------------
template <class T>
void ReadBlurFilter(T* ps, Render::BlurFilterParams* params,
                    float* angle, float* distance,
                    unsigned readConstants, Render::FilterType type,
                    unsigned passesMask)
{
    if (readConstants & BFR_Color0)
    {
        ps->ReadRgba(&params->Colors[0]);
        if (readConstants & BFR_Color1)
            ps->ReadRgba(&params->Colors[1]);
    }
    // The renderer's blur and distance arguments use the source text field
    // coordinate system, which is in twips for SWF.
    params->BlurX = PixelsToTwips(GFx_Fixed1616toFloat(ps->ReadU32()));
    params->BlurY = PixelsToTwips(GFx_Fixed1616toFloat(ps->ReadU32()));

    if (readConstants & BFR_AngleDistance)
    {
        *angle    = GFx_Fixed1616toFloat(ps->ReadU32());
        *distance = GFx_Fixed1616toFloat(ps->ReadU32());
    }
    if (readConstants & BFR_Strength)
        params->Strength = GFx_Fixed88toFloat(ps->ReadU16());

    unsigned f = ps->ReadU8();
    unsigned mode = 0;

    // Decode filter flags and pass count; the layout depends on the filter,
    // which is selected here through passesMask.
    if (passesMask == 0xF8)
    {
        params->Passes = f >> 3;
    }
    else
    {
        if (f & 0x80)          mode |= Render::BlurFilterParams::Mode_Inner;
        if (f & 0x40)          mode |= Render::BlurFilterParams::Mode_Knockout;
        if ((f & 0x20) == 0)   mode |= Render::BlurFilterParams::Mode_HideObject;

        if (passesMask <= 0xF)
        {
            if (f & 0x10)
                mode |= Render::BlurFilterParams::Mode_Highlight;
        }
        params->Passes = f & passesMask;
    }

    params->Mode = type | mode;
}

template void ReadBlurFilter<StreamContext>(
    StreamContext* ps, Render::BlurFilterParams* params,
    float* angle, float* distance, unsigned readConstants,
    Render::FilterType type, unsigned passesMask);

}} // Scaleform::GFx
}   // namespace ns_Scaleform_GFx_ReadBlurFilter_Scaleform_GFx_StreamContext

// @f4 0x14242b8b0  Scaleform/gfx/GFx_FilterDesc.cpp:125
namespace ns_Scaleform_GFx_ReadBlurFilter_Scaleform_GFx_Stream {
// src: PC_PDB_2019 0x14242b8b0
// Scaleform::GFx::ReadBlurFilter<Scaleform::GFx::Stream>,
// from Scaleform/GFx/GFx_FilterDesc.cpp.

namespace Scaleform {

typedef unsigned char      UByte;
typedef unsigned short     UInt16;
typedef unsigned int       UInt32;
typedef unsigned long long UPInt;

namespace Render {

struct PointF
{
    float x, y;
};

// 32-bit RGBA color, channel order is blue, green, red, alpha.
class Color
{
public:
    UByte Blue, Green, Red, Alpha;
};

enum FilterType
{
    Filter_Blur            = 0,
    Filter_Shadow          = 1,
    Filter_Glow            = 2,
    Filter_Bevel           = 3,
    Filter_GradientGlow    = 4,
    Filter_GradientBevel   = 5,
    Filter_Blur_End        = Filter_GradientBevel,
    Filter_ColorMatrix     = 8,
    Filter_Convolution     = 9,
    Filter_DisplacementMap = 10,
    Filter_CacheAsBitmap
};

// Filter arguments shared by the blur family; no gradient member in this build.
struct BlurFilterParams
{
    enum ModeConstants
    {
        Mode_FilterMask = 0x07,
        Mode_Knockout   = 0x10,
        Mode_Inner      = 0x20,
        Mode_HideObject = 0x40,
        Mode_Highlight  = 0x80,
        Mode_FlagsMask  = 0xF0
    };

    unsigned Mode;
    unsigned Passes;
    float    BlurX;
    float    BlurY;
    PointF   Offset;
    float    Strength;
    Color    Colors[2];
};

} // namespace Render

namespace GFx {

// SWF tag stream with its own byte buffer.
class Stream
{
public:
    void*    pBase;                    // 0x00, LogBase<Stream> subobject
    void*    pLog;                     // 0x08
    void*    pParseControl;            // 0x10
    unsigned ParseFlags;               // 0x18
    unsigned Padding1c;                // 0x1c
    void*    pInput;                   // 0x20
    UByte    CurrentByte;              // 0x28
    UByte    UnusedBits;               // 0x29
    UByte    Padding2a[6];             // 0x2a
    void*    FileName[2];              // 0x30
    int      TagStack[2];              // 0x40
    unsigned TagStackEntryCount;       // 0x48
    unsigned Pos;                      // 0x4c
    unsigned DataSize;                 // 0x50
    unsigned FilePos;                  // 0x54
    bool     ResyncFile;               // 0x58
    UByte    Padding59[7];             // 0x59
    UByte*   pBuffer;                  // 0x60
    unsigned BufferSize;               // 0x68
    UByte    BuiltinBuffer[512];       // 0x6c

    __forceinline void Align()
    {
        UnusedBits = 0;
    }

    __forceinline bool EnsureBufferSize1()
    {
        Align();
        if (((int)DataSize - (int)Pos) < 1)
            return PopulateBuffer1();
        return true;
    }

    __forceinline bool EnsureBufferSize(int size)
    {
        Align();
        if (((int)DataSize - (int)Pos) < size)
            return PopulateBuffer(size);
        return true;
    }

    __forceinline UByte ReadU8()
    {
        EnsureBufferSize1();
        return pBuffer[Pos++];
    }

    __forceinline UInt16 ReadU16()
    {
        EnsureBufferSize(sizeof(UInt16));
        UInt16 val = (UInt16(pBuffer[Pos])) |
                     (UInt16(pBuffer[Pos + 1] << 8));
        Pos += sizeof(UInt16);
        return val;
    }

    __forceinline UInt32 ReadU32()
    {
        EnsureBufferSize(sizeof(UInt32));
        UInt32 val = (UInt32(pBuffer[Pos]))       |
                     (UInt32(pBuffer[Pos + 1]) << 8)  |
                     (UInt32(pBuffer[Pos + 2]) << 16) |
                     (UInt32(pBuffer[Pos + 3]) << 24);
        Pos += sizeof(UInt32);
        return val;
    }

    void ReadRgb(Render::Color* pc);
    void ReadRgba(Render::Color* pc);

private:
    bool PopulateBuffer1();
    bool PopulateBuffer(int size);
};

enum BlurFilterReaderConstants
{
    BFR_Color0        = 0x01,
    BFR_Color1        = 0x02,
    BFR_AngleDistance = 0x04,
    BFR_Strength      = 0x08
};

__forceinline float GFx_Fixed1616toFloat(UInt32 v)
{
    return (float(v) / 65536.0f);
}

__forceinline float GFx_Fixed88toFloat(UInt16 v)
{
    return (float(v) / 256.0f);
}

__forceinline float PixelsToTwips(float v)
{
    return (v * 20.0f);
}

//------------------------------------------------------------------------
template <class T>
void ReadBlurFilter(T* ps, Render::BlurFilterParams* params,
                    float* angle, float* distance,
                    unsigned readConstants, Render::FilterType type,
                    unsigned passesMask)
{
    if (readConstants & BFR_Color0)
    {
        ps->ReadRgba(&params->Colors[0]);
        if (readConstants & BFR_Color1)
            ps->ReadRgba(&params->Colors[1]);
    }
    // The renderer's blur and distance arguments use the source text field
    // coordinate system, which is in twips for SWF.
    params->BlurX = PixelsToTwips(GFx_Fixed1616toFloat(ps->ReadU32()));
    params->BlurY = PixelsToTwips(GFx_Fixed1616toFloat(ps->ReadU32()));

    if (readConstants & BFR_AngleDistance)
    {
        *angle    = GFx_Fixed1616toFloat(ps->ReadU32());
        *distance = GFx_Fixed1616toFloat(ps->ReadU32());
    }
    if (readConstants & BFR_Strength)
        params->Strength = GFx_Fixed88toFloat(ps->ReadU16());

    unsigned f = ps->ReadU8();
    unsigned mode = 0;

    // Decode filter flags and pass count; the layout depends on the filter,
    // which is selected here through passesMask.
    if (passesMask == 0xF8)
    {
        params->Passes = f >> 3;
    }
    else
    {
        if (f & 0x80)          mode |= Render::BlurFilterParams::Mode_Inner;
        if (f & 0x40)          mode |= Render::BlurFilterParams::Mode_Knockout;
        if ((f & 0x20) == 0)   mode |= Render::BlurFilterParams::Mode_HideObject;

        if (passesMask <= 0xF)
        {
            if (f & 0x10)
                mode |= Render::BlurFilterParams::Mode_Highlight;
        }
        params->Passes = f & passesMask;
    }

    params->Mode = type | mode;
}

template void ReadBlurFilter<Stream>(
    Stream* ps, Render::BlurFilterParams* params,
    float* angle, float* distance, unsigned readConstants,
    Render::FilterType type, unsigned passesMask);

}} // Scaleform::GFx
}   // namespace ns_Scaleform_GFx_ReadBlurFilter_Scaleform_GFx_Stream
