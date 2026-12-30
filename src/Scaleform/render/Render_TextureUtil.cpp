// Functions of Scaleform/render/Render_TextureUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142322060  Scaleform/render/Render_TextureUtil.cpp:399
namespace ns_Scaleform_Render_Image_CopyScanline_BGRA_BGR {
namespace Scaleform
{
typedef unsigned char UByte;
typedef unsigned __int64 UPInt;

namespace Render
{
struct Palette;

// src: reasoned name. Scanline converter in the Scaleform image format table (Image_B8G8R8A8 to Image_B8G8R8).
void ConvertScanline_B8G8R8A8_B8G8R8(UByte* pd, const UByte* ps, UPInt size, Palette*, void*)
{
    for (UPInt i = 0; i < size; i += 4, ps += 4)
    {
        pd[0] = ps[0];
        pd[1] = ps[1];
        pd[2] = ps[2];
        pd += 3;
    }
}
}
}
}   // namespace ns_Scaleform_Render_Image_CopyScanline_BGRA_BGR

// @f4 0x1423220b0  Scaleform/render/Render_TextureUtil.cpp:409
namespace ns_Scaleform_Render_Image_CopyScanline_BGRA_RGB {
namespace Scaleform
{
typedef unsigned char UByte;
typedef unsigned __int64 UPInt;

namespace Render
{
struct Palette;

// src: reasoned name. Scanline converter in the Scaleform image format table (Image_B8G8R8A8 to Image_R8G8B8).
void ConvertScanline_B8G8R8A8_R8G8B8(UByte* pd, const UByte* ps, UPInt size, Palette*, void*)
{
    for (UPInt i = 0; i < size; i += 4, ps += 4)
    {
        pd[0] = ps[2];
        pd[1] = ps[1];
        pd[2] = ps[0];
        pd += 3;
    }
}
}
}
}   // namespace ns_Scaleform_Render_Image_CopyScanline_BGRA_RGB

// @f4 0x142322100  Scaleform/render/Render_TextureUtil.cpp:421
namespace ns_Scaleform_Render_Image_CopyScanline_BGRA_A {
namespace Scaleform
{
typedef unsigned char UByte;
typedef unsigned __int64 UPInt;

namespace Render
{
struct Palette;

// src: reasoned name. Scanline converter in the Scaleform image format table (Image_B8G8R8A8 to Image_A8).
void ConvertScanline_B8G8R8A8_A8(UByte* pd, const UByte* ps, UPInt size, Palette*, void*)
{
    for (UPInt i = 0; i < size; i += 4, ps += 4)
    {
        *pd++ = ps[3];
    }
}
}
}
}   // namespace ns_Scaleform_Render_Image_CopyScanline_BGRA_A

// @f4 0x142322140  Scaleform/render/Render_TextureUtil.cpp:429
namespace ns_Scaleform_Render_Image_CopyScanline_BGR_A_Avg {
namespace Scaleform
{
typedef unsigned char UByte;
typedef unsigned __int64 UPInt;

namespace Render
{
struct Palette;

// src: reasoned name. Scanline converter in the Scaleform image format table (Image_R8G8B8 to Image_A8).
void ConvertScanline_R8G8B8_A8(UByte* pd, const UByte* ps, UPInt size, Palette*, void*)
{
    for (UPInt i = 0; i < size; i += 3, ps += 3)
    {
        *pd++ = (UByte)(((unsigned)ps[0] + ps[1] + ps[2]) / 3);
    }
}
}
}
}   // namespace ns_Scaleform_Render_Image_CopyScanline_BGR_A_Avg

// @f4 0x1423221a0  Scaleform/render/Render_TextureUtil.cpp:439
namespace ns_Scaleform_Render_Image_CopyScanline_A_BGRA {
namespace Scaleform
{
typedef unsigned char UByte;
typedef unsigned __int64 UPInt;

namespace Render
{
class Palette;

// src: reasoned name. Scanline converter in the Scaleform image format table (Image_A8 to
// Image_R8G8B8A8 / Image_B8G8R8A8): white colour, alpha taken from the source byte.
void CopyScanline8_Extend_A_RGBA(UByte* pd, const UByte* ps, UPInt size, Palette*, void*)
{
    for (UPInt i = 0; i < size; i++, pd += 4, ps++)
    {
        pd[0] = 255;
        pd[1] = 255;
        pd[2] = 255;
        pd[3] = *ps;
    }
}
}
}
}   // namespace ns_Scaleform_Render_Image_CopyScanline_A_BGRA

// @f4 0x1423221d0  Scaleform/render/Render_TextureUtil.cpp:451
namespace ns_Scaleform_Render_Image_CopyScanline_A_BGR {
namespace Scaleform
{
typedef unsigned char UByte;
typedef unsigned __int64 UPInt;

namespace Render
{
class Palette;

// src: reasoned name. Scanline converter in the Scaleform image format table (Image_A8 to
// Image_R8G8B8 / Image_B8G8R8): the source byte copied into every channel.
void CopyScanline8_Extend_A_RGB(UByte* pd, const UByte* ps, UPInt size, Palette*, void*)
{
    for (UPInt i = 0; i < size; i++, pd += 3, ps++)
    {
        pd[0] = *ps;
        pd[1] = *ps;
        pd[2] = *ps;
    }
}
}
}
}   // namespace ns_Scaleform_Render_Image_CopyScanline_A_BGR

// @f4 0x142322210  Scaleform/render/Render_TextureUtil.cpp:464
namespace ns_Scaleform_Render_Image_CopyScanline_P_BGRA {
namespace Scaleform
{
typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

namespace Render
{
// src: Scaleform GFx (Render::Color, raw 0xAARRGGBB)
struct Color
{
    UInt32 Raw;

    UByte GetAlpha() const { return (UByte)(Raw >> 24); }
    UByte GetRed() const { return (UByte)(Raw >> 16); }
    UByte GetGreen() const { return (UByte)(Raw >> 8); }
    UByte GetBlue() const { return (UByte)Raw; }
};

// src: Scaleform GFx (Render::Palette)
struct Palette
{
    int RefCount;       // 00
    UInt16 ColorCount;  // 04
    bool HasAlpha;      // 06
    Color Colors[1];    // 08
};

// src: reasoned name. Scanline converter in the Scaleform image format table (Image_P8 to Image_R8G8B8A8).
void ConvertScanline_P8_R8G8B8A8(UByte* pd, const UByte* ps, UPInt size, Palette* colorMap, void*)
{
    for (UPInt i = 0; i < size; i++, pd += 4, ps++)
    {
        Color c = colorMap->Colors[*ps];
        pd[0] = c.GetBlue();
        pd[1] = c.GetGreen();
        pd[2] = c.GetRed();
        pd[3] = c.GetAlpha();
    }
}
}
}
}   // namespace ns_Scaleform_Render_Image_CopyScanline_P_BGRA

// @f4 0x142322260  Scaleform/render/Render_TextureUtil.cpp:476
namespace ns_Scaleform_Render_Image_CopyScanline_P_RGBA {
namespace Scaleform
{
typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

namespace Render
{
// src: Scaleform GFx (Render::Color, raw 0xAARRGGBB)
struct Color
{
    UInt32 Raw;

    UByte GetAlpha() const { return (UByte)(Raw >> 24); }
    UByte GetRed() const { return (UByte)(Raw >> 16); }
    UByte GetGreen() const { return (UByte)(Raw >> 8); }
    UByte GetBlue() const { return (UByte)Raw; }
};

// src: Scaleform GFx (Render::Palette)
struct Palette
{
    int RefCount;       // 00
    UInt16 ColorCount;  // 04
    bool HasAlpha;      // 06
    Color Colors[1];    // 08
};

// src: reasoned name. Scanline converter in the Scaleform image format table (Image_P8 to Image_B8G8R8A8).
void ConvertScanline_P8_B8G8R8A8(UByte* pd, const UByte* ps, UPInt size, Palette* colorMap, void*)
{
    for (UPInt i = 0; i < size; i++, pd += 4, ps++)
    {
        Color c = colorMap->Colors[*ps];
        pd[0] = c.GetRed();
        pd[1] = c.GetGreen();
        pd[2] = c.GetBlue();
        pd[3] = c.GetAlpha();
    }
}
}
}
}   // namespace ns_Scaleform_Render_Image_CopyScanline_P_RGBA

// @f4 0x1423222b0  Scaleform/render/Render_TextureUtil.cpp:489
namespace ns_Scaleform_Render_Image_CopyScanline_P_BGR {
namespace Scaleform
{
typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

namespace Render
{
// src: Scaleform GFx (Render::Color, raw 0xAARRGGBB)
struct Color
{
    UInt32 Raw;

    UByte GetAlpha() const { return (UByte)(Raw >> 24); }
    UByte GetRed() const { return (UByte)(Raw >> 16); }
    UByte GetGreen() const { return (UByte)(Raw >> 8); }
    UByte GetBlue() const { return (UByte)Raw; }
};

// src: Scaleform GFx (Render::Palette)
struct Palette
{
    int RefCount;       // 00
    UInt16 ColorCount;  // 04
    bool HasAlpha;      // 06
    Color Colors[1];    // 08
};

// src: reasoned name. Scanline converter in the Scaleform image format table (Image_P8 to Image_R8G8B8).
void ConvertScanline_P8_R8G8B8(UByte* pd, const UByte* ps, UPInt size, Palette* colorMap, void*)
{
    for (UPInt i = 0; i < size; i++, pd += 3, ps++)
    {
        Color c = colorMap->Colors[*ps];
        pd[0] = c.GetBlue();
        pd[1] = c.GetGreen();
        pd[2] = c.GetRed();
    }
}
}
}
}   // namespace ns_Scaleform_Render_Image_CopyScanline_P_BGR

// @f4 0x1423222f0  Scaleform/render/Render_TextureUtil.cpp:501
namespace ns_Scaleform_Render_Image_CopyScanline_P_RGB {
namespace Scaleform
{
typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

namespace Render
{
// src: Scaleform GFx (Render::Color, raw 0xAARRGGBB)
struct Color
{
    UInt32 Raw;

    UByte GetAlpha() const { return (UByte)(Raw >> 24); }
    UByte GetRed() const { return (UByte)(Raw >> 16); }
    UByte GetGreen() const { return (UByte)(Raw >> 8); }
    UByte GetBlue() const { return (UByte)Raw; }
};

// src: Scaleform GFx (Render::Palette)
struct Palette
{
    int RefCount;       // 00
    UInt16 ColorCount;  // 04
    bool HasAlpha;      // 06
    Color Colors[1];    // 08
};

// src: reasoned name. Scanline converter in the Scaleform image format table (Image_P8 to Image_B8G8R8).
void ConvertScanline_P8_B8G8R8(UByte* pd, const UByte* ps, UPInt size, Palette* colorMap, void*)
{
    for (UPInt i = 0; i < size; i++, pd += 3, ps++)
    {
        Color c = colorMap->Colors[*ps];
        pd[0] = c.GetRed();
        pd[1] = c.GetGreen();
        pd[2] = c.GetBlue();
    }
}
}
}
}   // namespace ns_Scaleform_Render_Image_CopyScanline_P_RGB

// @f4 0x142322330  Scaleform/render/Render_TextureUtil.cpp:513
namespace ns_Scaleform_Render_Image_CopyScanline_P_A {
namespace Scaleform
{
typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

namespace Render
{
// src: Scaleform GFx (Render::Color, raw 0xAARRGGBB)
struct Color
{
    UInt32 Raw;

    UByte GetAlpha() const { return (UByte)(Raw >> 24); }
    UByte GetRed() const { return (UByte)(Raw >> 16); }
    UByte GetGreen() const { return (UByte)(Raw >> 8); }
    UByte GetBlue() const { return (UByte)Raw; }
};

// src: Scaleform GFx (Render::Palette)
struct Palette
{
    int RefCount;       // 00
    UInt16 ColorCount;  // 04
    bool HasAlpha;      // 06
    Color Colors[1];    // 08
};

// src: reasoned name. Scanline converter in the Scaleform image format table (Image_P8 to Image_A8).
void ConvertScanline_P8_A8(UByte* pd, const UByte* ps, UPInt size, Palette* colorMap, void*)
{
    for (UPInt i = 0; i < size; i++, pd += 1, ps++)
    {
        Color c = colorMap->Colors[*ps];
        if (colorMap->HasAlpha)
            *pd = c.GetAlpha();
        else
            *pd = (UByte)(((unsigned)c.GetRed() + c.GetGreen() + c.GetBlue()) / 3);
    }
}
}
}
}   // namespace ns_Scaleform_Render_Image_CopyScanline_P_A

// @f4 0x142322390  Scaleform/render/Render_TextureUtil.cpp:309
namespace ns_Scaleform_Render_Image_CopyScanline24_SwapBR {
namespace Scaleform
{
typedef unsigned char UByte;
typedef unsigned __int64 UPInt;

namespace Render
{
struct Palette;

// src: reasoned name. Scanline converter in the Scaleform image format table (Image_R8G8B8 to Image_B8G8R8).
void ConvertScanline_R8G8B8_B8G8R8(UByte* pd, const UByte* ps, UPInt size, Palette*, void*)
{
    for (UPInt i = 0; i < size; i += 3, ps += 3)
    {
        pd[0] = ps[2];
        pd[1] = ps[1];
        pd[2] = ps[0];
        pd += 3;
    }
}
}
}
}   // namespace ns_Scaleform_Render_Image_CopyScanline24_SwapBR

// @f4 0x1423223f0  Scaleform/render/Render_TextureUtil.cpp:286
namespace ns_Scaleform_Render_Image_CopyScanline32_SwapBR {
namespace Scaleform
{
typedef unsigned char UByte;
typedef unsigned __int64 UPInt;

namespace Render
{
struct Palette;

// src: reasoned name. Scanline converter in the Scaleform image format table (Image_B8G8R8A8 to Image_R8G8B8A8).
void ConvertScanline_B8G8R8A8_R8G8B8A8(UByte* pd, const UByte* ps, UPInt size, Palette*, void*)
{
    for (UPInt i = 0; i < size; i += 4, ps += 4)
    {
        pd[0] = ps[2];
        pd[1] = ps[1];
        pd[2] = ps[0];
        pd[3] = ps[3];
        pd += 4;
    }
}
}
}
}   // namespace ns_Scaleform_Render_Image_CopyScanline32_SwapBR

// @f4 0x142322440  Scaleform/render/Render_TextureUtil.cpp:321
namespace ns_Scaleform_Render_Image_CopyScanline24_Extend_RGB_RGBA {
namespace Scaleform
{
typedef unsigned char UByte;
typedef unsigned __int64 UPInt;

namespace Render
{
struct Palette;

// src: reasoned name. Scanline converter in the Scaleform image format table (Image_R8G8B8 to Image_R8G8B8A8).
void ConvertScanline_R8G8B8_R8G8B8A8(UByte* pd, const UByte* ps, UPInt size, Palette*, void*)
{
    for (UPInt i = 0; i < size; i += 3, ps += 3)
    {
        pd[0] = ps[0];
        pd[1] = ps[1];
        pd[2] = ps[2];
        pd[3] = 0xFF;
        pd += 4;
    }
}
}
}
}   // namespace ns_Scaleform_Render_Image_CopyScanline24_Extend_RGB_RGBA

// @f4 0x1423224a0  Scaleform/render/Render_TextureUtil.cpp:333
namespace ns_Scaleform_Render_Image_CopyScanline24_Extend_RGB_BGRA {
namespace Scaleform
{
typedef unsigned char UByte;
typedef unsigned __int64 UPInt;

namespace Render
{
struct Palette;

// src: reasoned name. Scanline converter in the Scaleform image format table (Image_R8G8B8 to Image_B8G8R8A8).
void ConvertScanline_R8G8B8_B8G8R8A8(UByte* pd, const UByte* ps, UPInt size, Palette*, void*)
{
    for (UPInt i = 0; i < size; i += 3, ps += 3)
    {
        pd[0] = ps[2];
        pd[1] = ps[1];
        pd[2] = ps[0];
        pd[3] = 255;
        pd += 4;
    }
}
}
}
}   // namespace ns_Scaleform_Render_Image_CopyScanline24_Extend_RGB_BGRA

// @f4 0x142322500  Scaleform/render/Render_TextureUtil.cpp:86
namespace ns_Scaleform_Render_ConvertImageData {
namespace Scaleform { namespace Render {
struct Palette;
struct ImagePlane { uint32_t Width; uint32_t Height; uint64_t Pitch; uint64_t Unk10; uint8_t* Data; };
struct ImageData { uint32_t Format; uint32_t Use; uint8_t Flags; uint8_t LevelCount; uint16_t RawPlaneCount; uint8_t pad0E[2]; ImagePlane* pPlanes; void* pPalette; ImagePlane Plane0; };
}}
typedef void (*ConvertImageDataCallback)(unsigned char*, unsigned char const*, unsigned __int64, Scaleform::Render::Palette*, void*);
extern "C" uint32_t Scaleform_Render_ImageData_GetFormatPlaneCount(uint32_t f);
extern "C" uint32_t Scaleform_Render_ImageData_GetPlaneCount(const Scaleform::Render::ImageData* i);
extern "C" void Scaleform_Render_ImageData_GetPlane(const Scaleform::Render::ImageData* i, uint32_t n, Scaleform::Render::ImagePlane* p);
extern "C" uint32_t Scaleform_Render_ImageData_GetFormatBitsPerPixel(uint32_t f, uint32_t n);
extern "C" uint64_t Scaleform_Render_ImageData_GetFormatScanlineCount(uint32_t f, uint32_t h, uint32_t n);
// src: PC_PDB_2019 0x142322500
namespace Scaleform { namespace Render {
void ConvertImageData(ImageData& dest, ImageData& src, ConvertImageDataCallback copyScanline, void* scanlineArg)
{
    uint32_t format = src.Format;
    uint32_t fmtPlanes = Scaleform_Render_ImageData_GetFormatPlaneCount(format);
    uint32_t planeCount = Scaleform_Render_ImageData_GetPlaneCount(&src);
    uint32_t planeIndex = 0;
    if (planeCount == 0)
        return;
    uint32_t rem = planeCount % fmtPlanes;
    ImagePlane splane;
    ImagePlane dplane;
    do {
        splane.Width=0; splane.Height=0; splane.Pitch=0; splane.Unk10=0; splane.Data=0;
        dplane.Width=0; dplane.Height=0; dplane.Pitch=0; dplane.Unk10=0; dplane.Data=0;
        Scaleform_Render_ImageData_GetPlane(&src, planeIndex, &splane);
        Scaleform_Render_ImageData_GetPlane(&dest, planeIndex, &dplane);
        Palette* palette = (Palette*)dest.pPalette;
        unsigned long long bpp = Scaleform_Render_ImageData_GetFormatBitsPerPixel(format, rem);
        uint64_t scanlines = Scaleform_Render_ImageData_GetFormatScanlineCount(format, splane.Height, rem);
        uint8_t* sourceData = splane.Data;
        uint8_t* destData = dplane.Data;
        if (scanlines != 0)
        {
            do {
                copyScanline(destData, sourceData, ((uint64_t)splane.Width * bpp) >> 3, palette, scanlineArg);
                sourceData += splane.Pitch;
                destData += dplane.Pitch;
                --scanlines;
            } while (scanlines != 0);
        }
    } while (++planeIndex < planeCount);
}
}}
}   // namespace ns_Scaleform_Render_ConvertImageData

// @f4 0x142322650  Scaleform/render/Render_TextureUtil.cpp:67
namespace ns_Scaleform_Render_ConvertImagePlane {
struct ImagePlane
{
    uint32_t pixelBits;     // 0x00
    uint32_t height;        // 0x04
    size_t stride;          // 0x08
    char pad10[8];
    unsigned char* data;    // 0x18
};

uint32_t Scaleform_Render_ImageData_GetFormatBitsPerPixel(uint32_t x, uint32_t y);
size_t Scaleform_Render_ImageData_GetFormatScanlineCount(uint32_t x, uint32_t height, uint32_t y);

typedef void (*RowFunc)(unsigned char* dst, unsigned char* src, size_t bytes, void* arg1, void* arg2);

void Scaleform_Render_ConvertImagePlane(ImagePlane* dplane, ImagePlane* splane, uint32_t format, uint32_t formatPlaneIndex,
                   RowFunc copyScanline, void* pcolorMap, void* scanlineArg)
{
    uint64_t width = Scaleform_Render_ImageData_GetFormatBitsPerPixel(format, formatPlaneIndex);
    size_t rows = Scaleform_Render_ImageData_GetFormatScanlineCount(format, splane->height, formatPlaneIndex);
    unsigned char* src = splane->data;
    unsigned char* dst = dplane->data;
    for (; rows != 0; --rows)
    {
        copyScanline(dst, src, (splane->pixelBits * width) >> 3, pcolorMap, scanlineArg);
        src += splane->stride;
        dst += dplane->stride;
    }
}
}   // namespace ns_Scaleform_Render_ConvertImagePlane

// @f4 0x142322710  Scaleform/render/Render_TextureUtil.cpp:109
namespace ns_Scaleform_Render_GenerateMipLevel {
// src: PC_PDB_2019 0x142322710 (function name)
// src: PDB 1.10.155 (parameter names, the constants, ImagePlane's members, ImageFormat's enumerators)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enumerators used here)
        enum ImageFormat
        {
            Image_R8G8B8A8 = 1,
            Image_B8G8R8A8 = 2,
            Image_A8 = 9,
            Image_Y8_U2_V2 = 0xc8,
            Image_Y8_U2_V2_A8 = 0xc9,
            ImageFormat_Convertible = 0x100000
        };

        // src: PDB 1.10.155 (members)
        struct ImagePlane
        {
            unsigned long Width;
            unsigned long Height;
            unsigned __int64 Pitch;
            unsigned __int64 DataSize;
            unsigned char* pData;
        };

        // Builds the next smaller mip level of splane into dplane by sampling the source with a fixed-point step of
        // 10 fraction bits and blending each sample with its right and lower neighbours. Four-byte colour formats
        // and one-byte formats are handled; a source one pixel wide or high is blended along one axis only. The
        // two planes may be the same.
        void GenerateMipLevel(ImagePlane& dplane, ImagePlane& splane, ImageFormat format, unsigned int formatPlaneIndex)
        {
            // src: PDB 1.10.155 (constants)
            enum
            {
                FixedPointShift = 10,
                FixedPointMul = 1 << FixedPointShift,
                FixedPointMask = FixedPointMul - 1
            };
            unsigned __int64 srcPitch = splane.Pitch, dstPitch = dplane.Pitch;
            unsigned int stepX = (splane.Width * FixedPointMul) / dplane.Width;
            unsigned int stepY = (splane.Height * FixedPointMul) / dplane.Height;
            unsigned int posX, posY;
            unsigned int col, row;

            // the first sample sits a quarter step in, less one, so the second sample never passes the last pixel
            if ((splane.Width != 1) && (splane.Height != 1))
            {
                for (row = 0, posY = (stepY - 1) / 4; row < dplane.Height; row++, posY += stepY)
                {
                    unsigned char* dst = dplane.pData + row * dstPitch;
                    unsigned char* srcRow = splane.pData + (posY >> FixedPointShift) * srcPitch;
                    unsigned int fracY = (posY & FixedPointMask);
                    unsigned int fracYInv = FixedPointMask - fracY;

                    switch (format & ~ImageFormat_Convertible)
                    {
                    case Image_R8G8B8A8:
                    case Image_B8G8R8A8:
                        for (col = 0, posX = (stepX - 1) / 4; col < dplane.Width; col++, posX += stepX)
                        {
                            unsigned int fracX = (posX & FixedPointMask);
                            unsigned int fracXInv = FixedPointMask - fracX;
                            unsigned char* src = srcRow + (posX >> FixedPointShift) * 4;

                            unsigned int red = (src[0] * fracX + src[4] * fracXInv) * fracY +
                                               (src[0 + srcPitch] * fracX + src[4 + srcPitch] * fracXInv) * fracYInv;
                            unsigned int green = (src[1] * fracX + src[5] * fracXInv) * fracY +
                                                 (src[1 + srcPitch] * fracX + src[5 + srcPitch] * fracXInv) * fracYInv;
                            unsigned int blue = (src[2] * fracX + src[6] * fracXInv) * fracY +
                                                (src[2 + srcPitch] * fracX + src[6 + srcPitch] * fracXInv) * fracYInv;
                            unsigned int alpha = (src[3] * fracX + src[7] * fracXInv) * fracY +
                                                 (src[3 + srcPitch] * fracX + src[7 + srcPitch] * fracXInv) * fracYInv;

                            dst[0] = (unsigned char)(red >> (FixedPointShift * 2));
                            dst[1] = (unsigned char)(green >> (FixedPointShift * 2));
                            dst[2] = (unsigned char)(blue >> (FixedPointShift * 2));
                            dst[3] = (unsigned char)(alpha >> (FixedPointShift * 2));
                            dst += 4;
                        }
                        break;

                    case Image_A8:
                    case Image_Y8_U2_V2:
                    case Image_Y8_U2_V2_A8:
                        for (col = 0, posX = (stepX - 1) / 4; col < dplane.Width; col++, posX += stepX)
                        {
                            unsigned int fracX = (posX & FixedPointMask);
                            unsigned int fracXInv = FixedPointMask - fracX;
                            unsigned char* src = srcRow + (posX >> FixedPointShift);

                            unsigned int alpha = (src[0] * fracX + src[1] * fracXInv) * fracY +
                                                 (src[0 + srcPitch] * fracX + src[1 + srcPitch] * fracXInv) * fracYInv;
                            dst[0] = (unsigned char)(alpha >> (FixedPointShift * 2));
                            dst++;
                        }
                        break;
                    }
                }
            }
            else if (splane.Width != 1)
            {
                // one source row
                unsigned char* dst = dplane.pData;
                unsigned char* srcRow = splane.pData;

                switch (format & ~ImageFormat_Convertible)
                {
                case Image_R8G8B8A8:
                case Image_B8G8R8A8:
                    for (col = 0, posX = (stepX - 1) / 4; col < dplane.Width; col++, posX += stepX)
                    {
                        unsigned int fracX = (posX & FixedPointMask);
                        unsigned int fracXInv = FixedPointMask - fracX;
                        unsigned char* src = srcRow + (posX >> FixedPointShift) * 4;

                        unsigned int red = src[0] * fracX + src[4] * fracXInv;
                        unsigned int green = src[1] * fracX + src[5] * fracXInv;
                        unsigned int blue = src[2] * fracX + src[6] * fracXInv;
                        unsigned int alpha = src[3] * fracX + src[7] * fracXInv;

                        dst[0] = (unsigned char)(red >> FixedPointShift);
                        dst[1] = (unsigned char)(green >> FixedPointShift);
                        dst[2] = (unsigned char)(blue >> FixedPointShift);
                        dst[3] = (unsigned char)(alpha >> FixedPointShift);
                        dst += 4;
                    }
                    break;

                case Image_A8:
                case Image_Y8_U2_V2:
                case Image_Y8_U2_V2_A8:
                    for (col = 0, posX = (stepX - 1) / 4; col < dplane.Width; col++, posX += stepX)
                    {
                        unsigned int fracX = (posX & FixedPointMask);
                        unsigned int fracXInv = FixedPointMask - fracX;
                        unsigned char* src = srcRow + (posX >> FixedPointShift);
                        unsigned int alpha = src[0] * fracX + src[1] * fracXInv;
                        dst[0] = (unsigned char)(alpha >> FixedPointShift);
                        dst++;
                    }
                    break;
                }
            }
            else if (splane.Height != 1)
            {
                // one source column
                unsigned char* dst = dplane.pData;
                unsigned char* srcRow = splane.pData;

                switch (format & ~ImageFormat_Convertible)
                {
                case Image_R8G8B8A8:
                case Image_B8G8R8A8:
                    for (row = 0, posY = (stepY - 1) / 4; row < dplane.Height; row++, posY += stepY)
                    {
                        unsigned char* src = srcRow + (posY >> FixedPointShift) * srcPitch;
                        unsigned int fracY = (posY & FixedPointMask);
                        unsigned int fracYInv = FixedPointMask - fracY;

                        unsigned int red = src[0] * fracY + src[0 + srcPitch] * fracYInv;
                        unsigned int green = src[1] * fracY + src[1 + srcPitch] * fracYInv;
                        unsigned int blue = src[2] * fracY + src[2 + srcPitch] * fracYInv;
                        unsigned int alpha = src[3] * fracY + src[3 + srcPitch] * fracYInv;

                        dst[0] = (unsigned char)(red >> FixedPointShift);
                        dst[1] = (unsigned char)(green >> FixedPointShift);
                        dst[2] = (unsigned char)(blue >> FixedPointShift);
                        dst[3] = (unsigned char)(alpha >> FixedPointShift);
                        dst += dstPitch;
                    }
                    break;

                case Image_A8:
                case Image_Y8_U2_V2:
                case Image_Y8_U2_V2_A8:
                    for (row = 0, posY = (stepY - 1) / 4; row < dplane.Height; row++, posY += stepY)
                    {
                        unsigned char* src = srcRow + (posY >> FixedPointShift) * srcPitch;
                        unsigned int fracY = (posY & FixedPointMask);
                        unsigned int fracYInv = FixedPointMask - fracY;

                        unsigned int alpha = src[0] * fracY + src[0 + srcPitch] * fracYInv;
                        dst[0] = (unsigned char)(alpha >> FixedPointShift);
                        dst += dstPitch;
                    }
                    break;
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_GenerateMipLevel

// @f4 0x142322cd0  Scaleform/render/Render_TextureUtil.cpp:574
extern "C" void* Scaleform_Render_ImageBase_CopyScanlineDefault();

struct Node {
    uint32_t key;
    uint32_t value;
    void* func;
    uint32_t next;
    uint32_t pad14;
};

extern "C" Node ImageScanlineConvertTable;

extern "C" void* Scaleform_Render_GetImageConvertFunc(uint32_t a, uint32_t b)
{
    if (a == b) {
        return &Scaleform_Render_ImageBase_CopyScanlineDefault;
    }
    Node* node = &ImageScanlineConvertTable;
    while (node->key != 0) {
        if (node->key == b && node->value == a) {
            return node->func;
        }
        node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(node) + 0x10);
    }
    return nullptr;
}

// @f4 0x142322d10  Scaleform/render/Render_TextureUtil.cpp:26
// Scaleform_Render_GetImageFormatRescaleType: maps a value onto a small category number.  src: reasoned name (placeholder kept)
int Scaleform_Render_GetImageFormatRescaleType(int value)
{
    if (value > 0) {
        if (value > 2) {
            if (value > 4) {
                if (value == 9)
                    return value - 5;
            } else {
                return 1;
            }
        } else {
            return 2;
        }
    }
    return 0;
}

// @f4 0x142322d40  Scaleform/render/Render_TextureUtil.cpp:345
namespace ns_Scaleform_Render_Image_CopyScanline24_Extend_RGB_ABGR {
namespace Scaleform {
namespace Render {

// Copies a 24-bit RGB scanline to 32-bit ABGR with an opaque alpha byte.
// src: PDB 1.10.155
void Image_CopyScanline24_Extend_RGB_ABGR(unsigned char* pd, const unsigned char* ps, unsigned __int64 size, void* formal)
{
    if (size != 0)
    {
        const unsigned char* p = ps + 1;
        unsigned char* d = pd + 2;
        unsigned __int64 n = (size - 1) / 3 + 1;
        do
        {
            *(d - 2) = 0xff;
            unsigned char* q = d + 4;
            *(q - 5) = p[1];
            unsigned char b = *p;
            p += 3;
            *(q - 4) = b;
            *(q - 3) = *(p - 4);
            d = q;
        } while (--n != 0);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_Image_CopyScanline24_Extend_RGB_ABGR

// @f4 0x142322da0  Scaleform/render/Render_TextureUtil.cpp:357
void Scaleform_Render_Image_CopyScanline24_Extend_RGB_ARGB(uint8_t* dst, const uint8_t* src, size_t count)
{
    if (count == 0) return;
    const uint8_t* s = src + 2;
    uint8_t* d = dst + 2;
    size_t n = (count - 1) / 3 + 1;
    do {
        d[-2] = 0xff;
        d[-1] = s[-2];
        d[0]  = s[-1];
        d[1]  = s[0];
        d += 4;
        s += 3;
    } while (--n);
}

// @f4 0x142322e00  Scaleform/render/Render_TextureUtil.cpp:297
void Scaleform_Render_Image_CopyScanline32_RGBA_ARGB(unsigned char* dst, const unsigned char* src, size_t n)
{
    for (size_t i = 0; i < n; i += 4)
    {
        dst[0] = src[3];
        dst[1] = src[0];
        dst[2] = src[1];
        dst[3] = src[2];
        dst += 4;
        src += 4;
    }
}

// @f4 0x142322e50  Scaleform/render/Render_TextureUtil.cpp:388
void Scaleform_Render_Image_CopyScanline32_Retract_ARGB_RGB(uint8_t* dest, const uint8_t* src, uint64_t count)
{
    if (count == 0)
        return;

    uint8_t* d = dest + 2;
    const uint8_t* s = src + 2;
    uint64_t groups = (count - 1) / 3 + 1;

    do
    {
        d[-2] = s[-1];
        d[-1] = s[0];
        d[0] = s[1];
        d += 3;
        s += 4;
    } while (--groups != 0);
}

// @f4 0x142322eb0  Scaleform/render/Render_TextureUtil.cpp:368
// Scaleform_Render_Image_CopyScanline32_Retract_BGRA_RGB: converts BGRA pixels to RGB: a_byteCount output bytes (3 per pixel) are
// produced from 4-byte source pixels with the colour order reversed.

void Scaleform_Render_Image_CopyScanline32_Retract_BGRA_RGB(unsigned char* a_out, const unsigned char* a_in, unsigned long long a_byteCount)
{
    for (unsigned long long i = 0; i < a_byteCount; i += 3) {
        a_out[0] = a_in[2];
        a_out[1] = a_in[1];
        a_out[2] = a_in[0];
        a_out += 3;
        a_in += 4;
    }
}

// @f4 0x142322f10  Scaleform/render/Render_TextureUtil.cpp:378
void Scaleform_Render_Image_CopyScanline32_Retract_RGBA_RGB(uint8_t* dest, const uint8_t* src, uint64_t count)
{
    if (count == 0)
        return;

    uint8_t* out = dest + 2;
    const uint8_t* in = src + 2;
    uint64_t groups = (count - 1) / 3 + 1;

    do
    {
        out[-2] = in[-2];
        out[-1] = in[-1];
        out[0] = in[0];
        out += 3;
        in += 4;
    } while (--groups != 0);
}

// @f4 0x142322f70  Scaleform/render/Render_TextureUtil.cpp:45
namespace ns_Scaleform_Render_RescaleImageData {
namespace Scaleform {
namespace Render {

enum ResizeImageType {
    ResizeRgbToRgb,
    ResizeRgbaToRgba,
    ResizeRgbToRgba,
    ResizeGray
};

struct ImagePlane {
    uint32_t Width;
    uint32_t Height;
    size_t Pitch;
    size_t DataSize;
    unsigned char* pData;

    ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}
};

class ImageData {
public:
    unsigned int GetPlaneCount() const;
    void GetPlane(unsigned int index, ImagePlane* pplane) const;
};

void ResizeImageBilinear(
    unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
    const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
    ResizeImageType type);

// src: PC_PDB_2019 0x142322f70
void RescaleImageData(ImageData& dest, ImageData& src, ResizeImageType resizeType) {
    unsigned int nplanes = src.GetPlaneCount();
    for (unsigned int i = 0; i < nplanes; i++) {
        ImagePlane splane, dplane;
        src.GetPlane(i, &splane);
        dest.GetPlane(i, &dplane);
        ResizeImageBilinear(
            dplane.pData, (int)dplane.Width, (int)dplane.Height, (int)dplane.Pitch,
            splane.pData, (int)splane.Width, (int)splane.Height, (int)splane.Pitch,
            resizeType);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_RescaleImageData
