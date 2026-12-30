// Functions of Scaleform/render/Render_ResizeImage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <math.h>
#include "enums/Scaleform_Render.h"

// @f4 0x14242e6b0  Scaleform/render/Render_ResizeImage.cpp:741
namespace ns_Scaleform_Render_CreateResizeInterpolationArray {
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, template arguments)
namespace Scaleform
{
    template <class Element, int StatId>
    struct AllocatorGH;

    // src: PDB 1.10.155 (class, members, methods and their parameters): an array whose elements are left
    // uninitialised; Reserve, out of line in the game, is declared
    template <class Element, class Allocation>
    class ArrayUnsafeBase
    {
    public:
        // Makes room for at least cap elements (plus extraTail); what the array held is lost.
        void Reserve(unsigned __int64 cap, unsigned __int64 extraTail);

        void Resize(unsigned __int64 size, unsigned __int64 extraTail = 0)
        {
            Reserve(size, extraTail);
            Size = size;
        }

        Element& operator[](unsigned __int64 i) { return Data[i]; }

    protected:
        Element* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class, base)
    template <class Element, int StatId>
    class ArrayUnsafe : public ArrayUnsafeBase<Element, AllocatorGH<Element, StatId> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ImageFilterConstants
        {
            ImgSubpixelShift = 8,
            ImgSubpixelScale = 1 << ImgSubpixelShift,
            ImgSubpixelOffset = ImgSubpixelScale / 2
        };

        // src: PDB 1.10.155 (members, methods, the constructor's parameters): steps from y1 to y2 in count equal
        // integer steps, spreading the remainder over the steps
        class LinearInterpolator
        {
        public:
            LinearInterpolator(int y1, int y2, int count)
                : Cnt(count), Lft((y2 - y1) / count), Rem((y2 - y1) % count), m_y(y1)
            {
                Mod = Rem;
                if (Mod <= 0)
                {
                    Mod += count;
                    Rem += count;
                    Lft--;
                }
                Mod -= count;
            }

            void operator++()
            {
                Mod += Rem;
                m_y += Lft;
                if (Mod > 0)
                {
                    Mod -= Cnt;
                    m_y++;
                }
            }

            int y() const { return m_y; }

        private:
            int Cnt;
            int Lft;
            int Rem;
            int Mod;
            int m_y;
        };

        // Scaleform::Render::CreateResizeInterpolationArray (src: PDB 1.10.155), a file-static function of the image
        // resizer that the shared map does not name.
        // Fills srcCoord with the source x of every one of dstWidth destination columns, in subpixels, measured from the
        // left source pixel's centre.
        void CreateResizeInterpolationArray(ArrayUnsafe<int, 2>& srcCoord, int dstWidth, int srcWidth)
        {
            int column;
            int firstSample = ImgSubpixelOffset * srcWidth / dstWidth;
            LinearInterpolator alongX(firstSample, firstSample + (srcWidth << ImgSubpixelShift), dstWidth);

            srcCoord.Resize(dstWidth);
            for (column = 0; column < dstWidth; ++column)
            {
                srcCoord[column] = alongX.y() - ImgSubpixelOffset;
                ++alongX;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_CreateResizeInterpolationArray

// @f4 0x14242e7e0  Scaleform/render/Render_ResizeImage.cpp:548
namespace ns_Scaleform_Render_PixelFilterRGB24_Filter {
// src: PC_PDB_2019 0x14242e7e0 (function name)
// src: PDB 1.10.155 (struct, method, enumerator, parameter and local names)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ImageFilterConstants
        {
            ImgSubpixelShift = 8,
            ImgSubpixelScale = 0x100,
            ImgFilterShift = 14,
            ImgFilterScale = 0x4000
        };

        // src: PDB 1.10.155 (struct, method)
        struct PixelFilterRGB24
        {
            static void Filter(unsigned char* pDst, const unsigned char* pSrc, const short* weightArray, int xFilter,
                               int xCounter);
        };

        // One destination pixel of three channels from xCounter source pixels in a row, each weighted by the filter
        // weight at xFilter (one weight per subpixel step), rounded and clamped to a byte.
        void PixelFilterRGB24::Filter(unsigned char* pDst, const unsigned char* pSrc, const short* weightArray,
                                      int xFilter, int xCounter)
        {
            int dst[] = { ImgFilterScale / 2, ImgFilterScale / 2, ImgFilterScale / 2 };
            for (;;)
            {
                int share = weightArray[xFilter];
                dst[0] += share * pSrc[0];
                dst[1] += share * pSrc[1];
                dst[2] += share * pSrc[2];
                if (--xCounter == 0)
                {
                    break;
                }
                xFilter += ImgSubpixelScale;
                pSrc += 3;
            }

            dst[0] >>= ImgFilterShift;
            dst[1] >>= ImgFilterShift;
            dst[2] >>= ImgFilterShift;

            if (dst[0] < 0)
            {
                dst[0] = 0;
            }
            if (dst[1] < 0)
            {
                dst[1] = 0;
            }
            if (dst[2] < 0)
            {
                dst[2] = 0;
            }

            if (dst[0] > 255)
            {
                dst[0] = 255;
            }
            if (dst[1] > 255)
            {
                dst[1] = 255;
            }
            if (dst[2] > 255)
            {
                dst[2] = 255;
            }

            pDst[0] = (unsigned char)dst[0];
            pDst[1] = (unsigned char)dst[1];
            pDst[2] = (unsigned char)dst[2];
        }
    }
}
}   // namespace ns_Scaleform_Render_PixelFilterRGB24_Filter

// @f4 0x14242e8e0  Scaleform/render/Render_ResizeImage.cpp:652
namespace ns_Scaleform_Render_PixelFilterRGB24toRGBA32_Filter {
namespace Scaleform { namespace Render {

struct PixelFilterRGB24toRGBA32
{
    static void Filter(unsigned char* pDst, unsigned char const* pSrc, short const* weightArray, int xFilter, int xCounter);
};

// src: PC_PDB_2019 0x14242e8e0
void PixelFilterRGB24toRGBA32::Filter(unsigned char* pDst, unsigned char const* pSrc, short const* weightArray, int xFilter, int xCounter)
{
    int fg[3] = { 1 << 13, 1 << 13, 1 << 13 };
    for (;;)
    {
        int weight = weightArray[xFilter];
        fg[0] += weight * pSrc[0];
        fg[1] += weight * pSrc[1];
        fg[2] += weight * pSrc[2];
        if (--xCounter == 0)
            break;
        xFilter += 256;
        pSrc += 3;
    }

    fg[0] >>= 14;
    fg[1] >>= 14;
    fg[2] >>= 14;

    if (fg[0] < 0) fg[0] = 0;
    if (fg[1] < 0) fg[1] = 0;
    if (fg[2] < 0) fg[2] = 0;
    if (fg[0] > 255) fg[0] = 255;
    if (fg[1] > 255) fg[1] = 255;
    if (fg[2] > 255) fg[2] = 255;

    pDst[0] = (unsigned char)fg[0];
    pDst[1] = (unsigned char)fg[1];
    pDst[2] = (unsigned char)fg[2];
    pDst[3] = 255;
}

}} // namespace Scaleform::Render
}   // namespace ns_Scaleform_Render_PixelFilterRGB24toRGBA32_Filter

// @f4 0x14242e9e0  Scaleform/render/Render_ResizeImage.cpp:597
namespace ns_Scaleform_Render_PixelFilterRGBA32_Filter {
// Scaleform_Render_PixelFilterRGBA32_Filter: 297 bytes.
// Real name (PC_PDB_2019): Scaleform::Render::PixelFilterRGBA32::Filter
// Declaration: static void Scaleform::Render::PixelFilterRGBA32::Filter(unsigned char* pDst, unsigned char const* pSrc, short const* weightArray, int xFilter, int xCounter)
// Decorated: ?Filter@PixelFilterRGBA32@Render@Scaleform@@SAXPEAEPEBEPEBFHH@Z
// Locals: dst
// Original source file: Scaleform/Render/Render_ResizeImage.cpp
// Tag it: // src: PC_PDB_2019 0x14242e9e0   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x14242e9e0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

namespace Scaleform {
namespace Render {
class PixelFilterRGBA32 {
public:
    static void Filter(
        unsigned char* pDst,
        const unsigned char* pSrc,
        const short* weightArray,
        int xFilter,
        int xCounter);
};
}
}

// src: PC_PDB_2019 0x14242e9e0
void Scaleform::Render::PixelFilterRGBA32::Filter(
    unsigned char* pDst,
    const unsigned char* pSrc,
    const short* weightArray,
    int xFilter,
    int xCounter)
{
    const short* weight = weightArray + xFilter;
    int filter = *weight;
    int sumB = pSrc[2] * filter;
    int sumR = pSrc[0] * filter;
    int sumG = pSrc[1] * filter;
    int sumA = pSrc[3] * filter;
    sumR += 0x2000;
    sumG += 0x2000;
    sumB += 0x2000;
    sumA += 0x2000;

    const unsigned char* source = pSrc + 2;
    --xCounter;
    if (xCounter) {
        do {
            int red = source[2];
            source += 4;
            weight += 256;
            filter = *weight;
            sumR += red * filter;
            sumG += source[-1] * filter;
            sumB += source[0] * filter;
            sumA += source[1] * filter;
        } while (--xCounter);
    }

    sumB >>= 14;
    sumR >>= 14;
    sumG >>= 14;
    sumA >>= 14;
    if (sumR < 0)
        sumR = 0;
    if (sumG < 0)
        sumG = 0;
    if (sumB < 0)
        sumB = 0;
    if (sumA < 0)
        sumA = 0;
    int dst[4];
    dst[0] = sumR > 255 ? 255 : sumR;
    dst[1] = sumG > 255 ? 255 : sumG;
    dst[2] = sumB > 255 ? 255 : sumB;
    dst[3] = sumA > 255 ? 255 : sumA;

    pDst[0] = static_cast<unsigned char>(dst[0]);
    pDst[1] = static_cast<unsigned char>(dst[1]);
    pDst[2] = static_cast<unsigned char>(dst[2]);
    pDst[3] = static_cast<unsigned char>(dst[3]);
}
}   // namespace ns_Scaleform_Render_PixelFilterRGBA32_Filter

// @f4 0x14242eb50  Scaleform/render/Render_ResizeImage.cpp:46
// stand-in: a polyphase filter with 256 phases; coefficient (tap, phase) is at coefficients[tap * 256 + phase]
struct PolyphaseFilter {
    void NormalizeCoefficients();

    uint32_t unk00;
    uint32_t numTaps;
    uint64_t unk08;
    int16_t* coefficients;
};

// src: reasoned name
// scales the taps of every phase so they sum to exactly 1.0 in 2.14 fixed point, spreading the rounding error from
// the centre tap outwards, then mirrors the table
void PolyphaseFilter::NormalizeCoefficients()
{
    uint32_t side = 1;
    uint32_t phase;
    uint32_t taps;
    uint32_t tap;
    uint32_t i;
    int sum;
    int error;
    int step;
    float scale;
    uint32_t half;
    for (phase = 0; phase < 256; phase++) {
        for (;;) {
            taps = numTaps;
            sum = 0;
            for (tap = 0; tap < taps; tap++)
                sum += coefficients[tap * 256 + phase];
            if (sum == 0x4000)
                break;
            scale = 16384.0f / (float)sum;
            error = 0;
            for (tap = 0; tap < numTaps; tap++) {
                float value = coefficients[tap * 256 + phase] * scale;
                int16_t rounded = (int16_t)(value > 0.0f ? value + 0.5 : value - 0.5);
                coefficients[tap * 256 + phase] = rounded;
                error += rounded;
            }
            error -= 0x4000;
            step = error > 0 ? -1 : 1;
            for (i = 0; i < numTaps && error != 0; i++) {
                tap = numTaps / 2;
                side ^= 1;
                if (side)
                    tap += i / 2;
                else
                    tap -= i / 2;
                int16_t& coefficient = coefficients[tap * 256 + phase];
                if (coefficient < 0x4000) {
                    coefficient += step;
                    error += step;
                }
            }
        }
    }
    half = numTaps * 128;
    for (i = 0; i < half; i++)
        coefficients[half + i] = coefficients[half - i];
    coefficients[0] = coefficients[numTaps * 256 - 1];
}

// @f4 0x14242ed60  Scaleform/render/Render_ResizeImage.cpp:349
namespace ns_Scaleform_Render_PixelFilterBilinearGray8 {
namespace Scaleform { namespace Render {

// Blends four gray8 source pixels with bilinear fractional weights and stores the rounded result.  // src: PDB 1.10.155
void PixelFilterBilinearGray8(
    unsigned char* pDst,             // src: PDB 1.10.155
    const unsigned char* pSrc1,
    const unsigned char* pSrc2,
    const unsigned char* pSrc3,
    const unsigned char* pSrc4,
    int xFract,
    int yFract)
{
    *pDst = (unsigned char)(((256 - xFract) * (256 - yFract) * *pSrc1
        + xFract * (256 - yFract) * *pSrc2
        + yFract * (256 - xFract) * *pSrc3
        + xFract * yFract * *pSrc4
        + 0x8000) >> 16);
}

} } // namespace Scaleform::Render
}   // namespace ns_Scaleform_Render_PixelFilterBilinearGray8

// @f4 0x14242edd0  Scaleform/render/Render_ResizeImage.cpp:299
namespace ns_Scaleform_Render_PixelFilterBilinearRGB24 {
// src: PDB 1.10.155 (enumerator and parameter names)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ImageFilterConstants
        {
            ImgSubpixelShift = 8,
            ImgSubpixelShift2 = 16,
            ImgSubpixelScale = 1 << ImgSubpixelShift,
            ImgSubpixelInitial = 1 << (ImgSubpixelShift2 - 1)
        };

        // Scaleform::Render::PixelFilterBilinearRGB24 (src: PDB 1.10.155), a file-static function of the image resizer
        // that the shared map does not name.
        // One destination pixel of 3 channels from the four source pixels around it (upper left, upper right,
        // lower left, lower right), each weighted by its share of the subpixel fractions xFract and yFract, rounded.
        void PixelFilterBilinearRGB24(unsigned char* pDst, const unsigned char* pSrc1, const unsigned char* pSrc2,
                           const unsigned char* pSrc3, const unsigned char* pSrc4, int xFract, int yFract)
        {
            int total[3] = { ImgSubpixelInitial, ImgSubpixelInitial, ImgSubpixelInitial };
            int share;

            share = (ImgSubpixelScale - xFract) * (ImgSubpixelScale - yFract);
            total[0] += share * pSrc1[0];
            total[1] += share * pSrc1[1];
            total[2] += share * pSrc1[2];

            share = xFract * (ImgSubpixelScale - yFract);
            total[0] += share * pSrc2[0];
            total[1] += share * pSrc2[1];
            total[2] += share * pSrc2[2];

            share = (ImgSubpixelScale - xFract) * yFract;
            total[0] += share * pSrc3[0];
            total[1] += share * pSrc3[1];
            total[2] += share * pSrc3[2];

            share = xFract * yFract;
            total[0] += share * pSrc4[0];
            total[1] += share * pSrc4[1];
            total[2] += share * pSrc4[2];

            pDst[0] = (unsigned char)(total[0] >> ImgSubpixelShift2);
            pDst[1] = (unsigned char)(total[1] >> ImgSubpixelShift2);
            pDst[2] = (unsigned char)(total[2] >> ImgSubpixelShift2);
        }
    }
}
}   // namespace ns_Scaleform_Render_PixelFilterBilinearRGB24

// @f4 0x14242eed0  Scaleform/render/Render_ResizeImage.cpp:256
namespace ns_Scaleform_Render_PixelFilterBilinearRGBA32 {
// src: PDB 1.10.155 (enumerator and parameter names)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ImageFilterConstants
        {
            ImgSubpixelShift = 8,
            ImgSubpixelShift2 = 16,
            ImgSubpixelScale = 1 << ImgSubpixelShift,
            ImgSubpixelInitial = 1 << (ImgSubpixelShift2 - 1)
        };

        // Scaleform::Render::PixelFilterBilinearRGBA32 (src: PDB 1.10.155), a file-static function of the image resizer
        // that the shared map does not name.
        // One destination pixel of 4 channels from the four source pixels around it (upper left, upper right,
        // lower left, lower right), each weighted by its share of the subpixel fractions xFract and yFract, rounded.
        void PixelFilterBilinearRGBA32(unsigned char* pDst, const unsigned char* pSrc1, const unsigned char* pSrc2,
                           const unsigned char* pSrc3, const unsigned char* pSrc4, int xFract, int yFract)
        {
            int total[4] = { ImgSubpixelInitial, ImgSubpixelInitial, ImgSubpixelInitial, ImgSubpixelInitial };
            int share;

            share = (ImgSubpixelScale - xFract) * (ImgSubpixelScale - yFract);
            total[0] += share * pSrc1[0];
            total[1] += share * pSrc1[1];
            total[2] += share * pSrc1[2];
            total[3] += share * pSrc1[3];

            share = xFract * (ImgSubpixelScale - yFract);
            total[0] += share * pSrc2[0];
            total[1] += share * pSrc2[1];
            total[2] += share * pSrc2[2];
            total[3] += share * pSrc2[3];

            share = (ImgSubpixelScale - xFract) * yFract;
            total[0] += share * pSrc3[0];
            total[1] += share * pSrc3[1];
            total[2] += share * pSrc3[2];
            total[3] += share * pSrc3[3];

            share = xFract * yFract;
            total[0] += share * pSrc4[0];
            total[1] += share * pSrc4[1];
            total[2] += share * pSrc4[2];
            total[3] += share * pSrc4[3];

            pDst[0] = (unsigned char)(total[0] >> ImgSubpixelShift2);
            pDst[1] = (unsigned char)(total[1] >> ImgSubpixelShift2);
            pDst[2] = (unsigned char)(total[2] >> ImgSubpixelShift2);
            pDst[3] = (unsigned char)(total[3] >> ImgSubpixelShift2);
        }
    }
}
}   // namespace ns_Scaleform_Render_PixelFilterBilinearRGBA32

// @f4 0x14242f010  Scaleform/render/Render_ResizeImage.cpp:336
// Bilinear blend of four colours of four bytes with 8-bit fractions a_fx and a_fy (0 to 256), rounded; alpha opaque.
// Written in the order of an accumulating bilinear span filter: start at half, add each corner times its weight.
void Scaleform_Render_PixelFilterBilinearRGBtoRGBA32(uint8_t* a_out, const uint8_t* a_c00, const uint8_t* a_c10, const uint8_t* a_c01, const uint8_t* a_c11, int a_fx, int a_fy)
{
	int fg[3];
	fg[0] = fg[1] = fg[2] = 256 * 256 / 2;

	int weight = (256 - a_fx) * (256 - a_fy);
	fg[0] += weight * a_c00[0];
	fg[1] += weight * a_c00[1];
	fg[2] += weight * a_c00[2];

	weight = a_fx * (256 - a_fy);
	fg[0] += weight * a_c10[0];
	fg[1] += weight * a_c10[1];
	fg[2] += weight * a_c10[2];

	weight = (256 - a_fx) * a_fy;
	fg[0] += weight * a_c01[0];
	fg[1] += weight * a_c01[1];
	fg[2] += weight * a_c01[2];

	weight = a_fx * a_fy;
	fg[0] += weight * a_c11[0];
	fg[1] += weight * a_c11[1];
	fg[2] += weight * a_c11[2];

	a_out[0] = (uint8_t)(fg[0] >> 16);
	a_out[1] = (uint8_t)(fg[1] >> 16);
	a_out[2] = (uint8_t)(fg[2] >> 16);
	a_out[3] = 0xff;
}

// @f4 0x14242f120  Scaleform/render/Render_ResizeImage.cpp:102
void Scaleform_Render_PixelFilterBoxGray8(unsigned char* dest, const unsigned char* source)
{
    *dest = *source;
}

// @f4 0x14242f130  Scaleform/render/Render_ResizeImage.cpp:108
// src: reasoned name (copies a pixel of three bytes; passed to the image scaling loop)
void CopyPixel24(uint8_t* destination, const uint8_t* source)
{
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
}

// @f4 0x14242f150  Scaleform/render/Render_ResizeImage.cpp:116
// src: reasoned name (copies a pixel of four bytes; passed to the image scaling loop)
void CopyPixel32(uint8_t* destination, const uint8_t* source)
{
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
    destination[3] = source[3];
}

// @f4 0x14242f170  Scaleform/render/Render_ResizeImage.cpp:126
// src: reasoned name (copies a pixel of three bytes and makes it opaque; passed to the image scaling loop)
void CopyPixel24To32(uint8_t* destination, const uint8_t* source)
{
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
    destination[3] = 0xFF;
}

// @f4 0x14242f190  Scaleform/kernel/sf_arrayunsafe.h:98
namespace ns_Scaleform_ArrayUnsafeBase_Reserve_AllocatorGH {
class MemoryHeap
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void* Allocate(unsigned long long size, const unsigned int& alignment);
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Buffer
{
    void* data;
    unsigned long long used;
    unsigned long long capacity;
};

void Scaleform_ArrayUnsafeBase_Reserve_AllocatorGH(Buffer* buffer, unsigned long long cap, unsigned long long extraTail)
{
    if (cap > buffer->capacity)
    {
        if (buffer->data)
            Scaleform_Memory_pGlobalHeap->Deallocate(buffer->data);
        buffer->capacity = cap + extraTail;
        buffer->data = buffer->capacity ? Scaleform_Memory_pGlobalHeap->Allocate(buffer->capacity, 2) : 0;
    }
    buffer->used = 0;
}
}   // namespace ns_Scaleform_ArrayUnsafeBase_Reserve_AllocatorGH

// @f4 0x14242f240  Scaleform/kernel/sf_arrayunsafe.h:98
namespace ns_Scaleform_ArrayUnsafeBase_short_Scaleform_AllocatorGH_short_2_Reserve {
// src: PC_PDB_2019 0x14242f240
namespace Scaleform {

struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void* Alloc(unsigned __int64 size, const AllocInfo& info); // slot 10 (+0x50)
    virtual void V11();
    virtual void Free(void* p);                                                                    // slot 12 (+0x60)
    virtual void V13();
    virtual void* AllocAutoHeap(const void* paddr, unsigned __int64 size, const AllocInfo& info); // slot 14 (+0x70)
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Memory::pGlobalHeap

namespace Scaleform {

template <class T, int SID> struct AllocatorGH
{
    static void* Alloc(const void*, unsigned __int64 size, const char*, unsigned)
    {
        return Scaleform_Memory_pGlobalHeap->Alloc(size, AllocInfo(SID));
    }
    static void Free(void* p) { if (p) Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, class Allocator> class ArrayUnsafeBase
{
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void Reserve(unsigned __int64 cap, unsigned __int64 extraTail);
};

template <>
void ArrayUnsafeBase<short, AllocatorGH<short, 2> >::Reserve(unsigned __int64 cap, unsigned __int64 extraTail)
{
    if (cap > Capacity)
    {
        AllocatorGH<short, 2>::Free(Data);
        Capacity = cap + extraTail;
        Data = Capacity ? (short*)AllocatorGH<short, 2>::Alloc(this, Capacity * sizeof(short), 0, 0) : 0;
    }
    Size = 0;
}

}
}   // namespace ns_Scaleform_ArrayUnsafeBase_short_Scaleform_AllocatorGH_short_2_Reserve

// @f4 0x14242f2f0  Scaleform/kernel/sf_arrayunsafe.h:98
namespace ns_Scaleform_ArrayUnsafeBase_int_Scaleform_AllocatorGH_int_2_Reserve {
// src: PC_PDB_2019 0x14242f2f0
namespace Scaleform {

struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void* Alloc(unsigned __int64 size, const AllocInfo& info); // slot 10 (+0x50)
    virtual void V11();
    virtual void Free(void* p);                                                                    // slot 12 (+0x60)
    virtual void V13();
    virtual void* AllocAutoHeap(const void* paddr, unsigned __int64 size, const AllocInfo& info); // slot 14 (+0x70)
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Memory::pGlobalHeap

namespace Scaleform {

template <class T, int SID> struct AllocatorGH
{
    static void* Alloc(const void*, unsigned __int64 size, const char*, unsigned)
    {
        return Scaleform_Memory_pGlobalHeap->Alloc(size, AllocInfo(SID));
    }
    static void Free(void* p) { if (p) Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, class Allocator> class ArrayUnsafeBase
{
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void Reserve(unsigned __int64 cap, unsigned __int64 extraTail);
};

template <>
void ArrayUnsafeBase<int, AllocatorGH<int, 2> >::Reserve(unsigned __int64 cap, unsigned __int64 extraTail)
{
    if (cap > Capacity)
    {
        AllocatorGH<int, 2>::Free(Data);
        Capacity = cap + extraTail;
        Data = Capacity ? (int*)AllocatorGH<int, 2>::Alloc(this, Capacity * sizeof(int), 0, 0) : 0;
    }
    Size = 0;
}

}
}   // namespace ns_Scaleform_ArrayUnsafeBase_int_Scaleform_AllocatorGH_int_2_Reserve

// @f4 0x14242f3a0  Scaleform/kernel/sf_arrayunsafe.h:122
namespace ns_Scaleform_ArrayUnsafeBase_Resize_AllocatorGH {
extern "C" {
    void Scaleform_ArrayUnsafeBase_Reserve_AllocatorGH(void* param1);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void Scaleform_ArrayUnsafeBase_Resize_AllocatorGH(TargetObject* self, void* size) {
    void* rdi = size;
    TargetObject* rbx = self;

    Scaleform_ArrayUnsafeBase_Reserve_AllocatorGH(rbx);

    rbx->unk_field_1 = rdi;
}
}   // namespace ns_Scaleform_ArrayUnsafeBase_Resize_AllocatorGH

// @f4 0x14242f3d0  Scaleform/kernel/sf_arrayunsafe.h:122
namespace ns_Scaleform_ArrayUnsafeBase_short_Scaleform_AllocatorGH_short_2_Resize {
extern "C" {
    void Scaleform_ArrayUnsafeBase_short_Scaleform_AllocatorGH_short_2_Reserve(void* param1);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void Scaleform_ArrayUnsafeBase_short_Scaleform_AllocatorGH_short_2_Resize(TargetObject* self, void* size) {
    void* rdi = size;
    TargetObject* rbx = self;

    Scaleform_ArrayUnsafeBase_short_Scaleform_AllocatorGH_short_2_Reserve(rbx);

    rbx->unk_field_1 = rdi;
}
}   // namespace ns_Scaleform_ArrayUnsafeBase_short_Scaleform_AllocatorGH_short_2_Resize

// @f4 0x14242f400  Scaleform/kernel/sf_arrayunsafe.h:122
namespace ns_Scaleform_ArrayUnsafeBase_int_Scaleform_AllocatorGH_int_2_Resize {
extern "C" {
    void Scaleform_ArrayUnsafeBase_int_Scaleform_AllocatorGH_int_2_Reserve(void* param1);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void Scaleform_ArrayUnsafeBase_int_Scaleform_AllocatorGH_int_2_Resize(TargetObject* self, void* size) {
    void* rdi = size;
    TargetObject* rbx = self;

    Scaleform_ArrayUnsafeBase_int_Scaleform_AllocatorGH_int_2_Reserve(rbx);

    rbx->unk_field_1 = rdi;
}
}   // namespace ns_Scaleform_ArrayUnsafeBase_int_Scaleform_AllocatorGH_int_2_Resize

// @f4 0x14242f430  Scaleform/render/Render_ResizeImage.cpp:812
namespace ns_Scaleform_Render_ResizeImage {
namespace Scaleform {
namespace Render {

class ImageFilterLut; // src: PC_PDB_2019 0x14242f430

enum ResizeImageType { // src: PC_PDB_2019 0x14242f430
    ResizeRgbToRgb = 1,
    ResizeRgbaToRgba = 2,
    ResizeRgbToRgba = 3,
    ResizeGray = 4
};

extern "C" {
void Scaleform_Render_ResizeImageTwoPass_PixelFilterGray8(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                   const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                   const void* filterX, const void* filterY, const ImageFilterLut& lut);
void Scaleform_Render_ResizeImageTwoPass_PixelFilterRGB24(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                   const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                   const void* filterX, const void* filterY, const ImageFilterLut& lut);
void Scaleform_Render_ResizeImageTwoPass_PixelFilterRGB24toRGBA32(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                   const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                   const void* filterX, const void* filterY, const ImageFilterLut& lut);
void Scaleform_Render_ResizeImageTwoPass_PixelFilterRGBA32(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                   const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                   const void* filterX, const void* filterY, const ImageFilterLut& lut);
}

void ResizeImage(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                 const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                 ResizeImageType type, const ImageFilterLut& lut) // src: PC_PDB_2019 0x14242f430
{
    char filter;
    if (dstWidth > 0 && dstHeight > 0 && srcWidth > 0 && srcHeight > 0)
    {
        switch (type)
        {
        case ResizeRgbToRgb:
            Scaleform_Render_ResizeImageTwoPass_PixelFilterRGB24(pDst, dstWidth, dstHeight, dstPitch, pSrc, srcWidth, srcHeight, srcPitch,
                          &filter, &filter, lut);
            break;
        case ResizeRgbaToRgba:
            Scaleform_Render_ResizeImageTwoPass_PixelFilterRGBA32(pDst, dstWidth, dstHeight, dstPitch, pSrc, srcWidth, srcHeight, srcPitch,
                          &filter, &filter, lut);
            break;
        case ResizeRgbToRgba:
            Scaleform_Render_ResizeImageTwoPass_PixelFilterRGB24toRGBA32(pDst, dstWidth, dstHeight, dstPitch, pSrc, srcWidth, srcHeight, srcPitch,
                          &filter, &filter, lut);
            break;
        case ResizeGray:
            Scaleform_Render_ResizeImageTwoPass_PixelFilterGray8(pDst, dstWidth, dstHeight, dstPitch, pSrc, srcWidth, srcHeight, srcPitch,
                          &filter, &filter, lut);
            break;
        }
    }
}

} }
}   // namespace ns_Scaleform_Render_ResizeImage

// @f4 0x14242f5f0  Scaleform/render/Render_ResizeImage.cpp:464
namespace ns_Scaleform_Render_ResizeImageBilinear {
typedef void (*PixelConverter)(uint8_t* destination, const uint8_t* source, int32_t count);

// Per-pixel converters for the four source formats.
void Scaleform_Render_PixelFilterBilinearRGB24(uint8_t* destination, const uint8_t* source, int32_t count);
void Scaleform_Render_PixelFilterBilinearRGBA32(uint8_t* destination, const uint8_t* source, int32_t count);
void Scaleform_Render_PixelFilterBilinearRGBtoRGBA32(uint8_t* destination, const uint8_t* source, int32_t count);
void Scaleform_Render_PixelFilterBilinearGray8(uint8_t* destination, const uint8_t* source, int32_t count);

// Copies a rectangle row by row, converting each row with the converter.
void Scaleform_Render_ImageResizeFilter2x2(uint8_t* destination, int32_t width, int32_t height, int32_t destinationPitch, int32_t destinationBytesPerPixel,
                   const uint8_t* source, int32_t sourceWidth, int32_t sourceHeight, int32_t sourcePitch, int32_t sourceBytesPerPixel,
                   PixelConverter converter);

// Copies a source image of the given format (1-4) into the destination; empty sizes do nothing.
void Scaleform_Render_ResizeImageBox(uint8_t* pDst, int32_t dstWidth, int32_t dstHeight, int32_t dstPitch, const uint8_t* pSrc,
                   int32_t srcWidth, int32_t srcHeight, int32_t srcPitch, int32_t type)
{
    if (dstWidth <= 0 || dstHeight <= 0 || srcWidth <= 0 || srcHeight <= 0)
        return;
    switch (type)
    {
    case Scaleform::Render::ResizeRgbToRgb:
        Scaleform_Render_ImageResizeFilter2x2(pDst, dstWidth, dstHeight, dstPitch, 3, pSrc, srcWidth, srcHeight, srcPitch, 3, Scaleform_Render_PixelFilterBilinearRGB24);
        break;
    case Scaleform::Render::ResizeRgbaToRgba:
        Scaleform_Render_ImageResizeFilter2x2(pDst, dstWidth, dstHeight, dstPitch, 4, pSrc, srcWidth, srcHeight, srcPitch, 4, Scaleform_Render_PixelFilterBilinearRGBA32);
        break;
    case Scaleform::Render::ResizeRgbToRgba:
        Scaleform_Render_ImageResizeFilter2x2(pDst, dstWidth, dstHeight, dstPitch, 4, pSrc, srcWidth, srcHeight, srcPitch, 3, Scaleform_Render_PixelFilterBilinearRGBtoRGBA32);
        break;
    case Scaleform::Render::ResizeGray:
        Scaleform_Render_ImageResizeFilter2x2(pDst, dstWidth, dstHeight, dstPitch, 1, pSrc, srcWidth, srcHeight, srcPitch, 1, Scaleform_Render_PixelFilterBilinearGray8);
        break;
    }
}
}   // namespace ns_Scaleform_Render_ResizeImageBilinear

// @f4 0x14242f760  Scaleform/render/Render_ResizeImage.cpp:212
namespace ns_Scaleform_Render_ResizeImageBox {
typedef void (*PixelConverter)(uint8_t* destination, const uint8_t* source, int32_t count);

// Per-pixel converters for the four source formats.
void Scaleform_Render_PixelFilterBoxRGB24(uint8_t* destination, const uint8_t* source, int32_t count);
void Scaleform_Render_PixelFilterBoxRGBA32(uint8_t* destination, const uint8_t* source, int32_t count);
void Scaleform_Render_PixelFilterBoxRGBtoRGBA32(uint8_t* destination, const uint8_t* source, int32_t count);
void Scaleform_Render_PixelFilterBoxGray8(uint8_t* destination, const uint8_t* source, int32_t count);

// Copies a rectangle row by row, converting each row with the converter.
void Scaleform_Render_ImageResizeBox_void_cdecl_unsigned_char_unsigned_char(uint8_t* destination, int32_t width, int32_t height, int32_t destinationPitch, int32_t destinationBytesPerPixel,
                   const uint8_t* source, int32_t sourceWidth, int32_t sourceHeight, int32_t sourcePitch, int32_t sourceBytesPerPixel,
                   PixelConverter converter);

// Copies a source image of the given format (1-4) into the destination; empty sizes do nothing.
void Scaleform_Render_ResizeImageBox(uint8_t* pDst, int32_t dstWidth, int32_t dstHeight, int32_t dstPitch, const uint8_t* pSrc,
                   int32_t srcWidth, int32_t srcHeight, int32_t srcPitch, int32_t type)
{
    if (dstWidth <= 0 || dstHeight <= 0 || srcWidth <= 0 || srcHeight <= 0)
        return;
    switch (type)
    {
    case Scaleform::Render::ResizeRgbToRgb:
        Scaleform_Render_ImageResizeBox_void_cdecl_unsigned_char_unsigned_char(pDst, dstWidth, dstHeight, dstPitch, 3, pSrc, srcWidth, srcHeight, srcPitch, 3, Scaleform_Render_PixelFilterBoxRGB24);
        break;
    case Scaleform::Render::ResizeRgbaToRgba:
        Scaleform_Render_ImageResizeBox_void_cdecl_unsigned_char_unsigned_char(pDst, dstWidth, dstHeight, dstPitch, 4, pSrc, srcWidth, srcHeight, srcPitch, 4, Scaleform_Render_PixelFilterBoxRGBA32);
        break;
    case Scaleform::Render::ResizeRgbToRgba:
        Scaleform_Render_ImageResizeBox_void_cdecl_unsigned_char_unsigned_char(pDst, dstWidth, dstHeight, dstPitch, 4, pSrc, srcWidth, srcHeight, srcPitch, 3, Scaleform_Render_PixelFilterBoxRGBtoRGBA32);
        break;
    case Scaleform::Render::ResizeGray:
        Scaleform_Render_ImageResizeBox_void_cdecl_unsigned_char_unsigned_char(pDst, dstWidth, dstHeight, dstPitch, 1, pSrc, srcWidth, srcHeight, srcPitch, 1, Scaleform_Render_PixelFilterBoxGray8);
        break;
    }
}
}   // namespace ns_Scaleform_Render_ResizeImageBox

// @f4 0x14242f8d0  Scaleform/render/Render_ResizeImage.cpp:28
namespace ns_Scaleform_Render_ImageFilterLut_reallocLut {
extern "C" float __cdecl ceilf(float);

namespace Scaleform {
template <class T, int S> struct AllocatorGH;
template <class T, class A> class ArrayUnsafeBase
{
public:
    void Reserve(uint64_t newCapacity, uint64_t extra);
    T* Data;
    uint64_t Size;
    uint64_t Capacity;
};

namespace Render {
class ImageFilterLut
{
public:
    void reallocLut(float radius);

    float Radius;
    unsigned Diameter;
    int Start;
    uint32_t pad0c;
    ArrayUnsafeBase<short, AllocatorGH<short, 2> > Weights;
};

// src: PC_PDB_2019 0x14242f8d0
void ImageFilterLut::reallocLut(float radius)
{
    Radius = radius;
    unsigned diameter = (unsigned)ceilf(radius) * 2;
    Diameter = diameter;
    Start = 1 - (int)(diameter >> 1);
    unsigned size = diameter << 8;
    if (size > Weights.Size)
    {
        Weights.Reserve(size, 0);
        Weights.Size = size;
    }
}
}}
}   // namespace ns_Scaleform_Render_ImageFilterLut_reallocLut
