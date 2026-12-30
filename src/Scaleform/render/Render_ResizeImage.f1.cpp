// Functions of Scaleform/render/Render_ResizeImage in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14242c4c0  Scaleform/render/Render_ResizeImage.cpp:667
namespace ns_Scaleform_Render_ResizeImageRow_Scaleform_Render_PixelFilterGray8 {
// src: PC_PDB_2019 0x14242c4c0
// Scaleform::Render::ResizeImageRow<Scaleform::Render::PixelFilterGray8>,
// from Scaleform/Render/Render_ResizeImage.cpp.

namespace Scaleform {
namespace Render {

typedef unsigned char  UByte;
typedef int16_t        SInt16;
typedef size_t         UPInt;

//------------------------------------------------------------------------
enum ImageFilterConstants
{
    ImgSubpixelShift   = 8,
    ImgSubpixelShift2  = ImgSubpixelShift * 2,
    ImgSubpixelScale   = 1 << ImgSubpixelShift,
    ImgSubpixelMask    = ImgSubpixelScale - 1,
    ImgSubpixelOffset  = ImgSubpixelScale / 2,
    ImgSubpixelInitial = ImgSubpixelScale * ImgSubpixelScale / 2,

    ImgFilterShift = 14,
    ImgFilterScale = 1 << ImgFilterShift,
    ImgFilterMask  = ImgFilterScale - 1,

    ImgMaxFilterRadius = 8
};

//------------------------------------------------------------------------
// Lookup table with one row of integer weights per subpixel position.
class ImageFilterLut
{
public:
    unsigned      GetDiameter()    const { return Diameter; }
    int           GetStart()       const { return Start; }
    const SInt16* GetWeightArray() const { return WeightArray.Data; }

private:
    struct WeightArrayType
    {
        SInt16* Data;
        UPInt   Size;
        UPInt   Capacity;
    };

    float           Radius;
    unsigned        Diameter;
    int             Start;
    WeightArrayType WeightArray;
};

//------------------------------------------------------------------------
struct PixelFilterGray8
{
    enum { SrcBpp = 1, DstBpp = 1 };

    static __forceinline void CopySrcPixel(UByte* pDst, const UByte* pSrc)
    {
        *pDst = *pSrc;
    }

    static __forceinline void Filter(UByte* pDst,
                                     const UByte* pSrc,
                                     const SInt16* weightArray,
                                     int xFilter, int xCounter)
    {
        int dst = ImgFilterScale/2;
        for(;;)
        {
            dst += weightArray[xFilter] * *pSrc++;
            if(--xCounter == 0) break;
            xFilter += ImgSubpixelScale;
        }
        dst >>= ImgFilterShift;
        if(dst < 0)   dst = 0;
        if(dst > 255) dst = 255;
        *pDst = (UByte)dst;
    }
};

//------------------------------------------------------------------------
template<class FilterType>
void ResizeImageRow(      UByte* pDst, unsigned dstWidth, int dstInc,
                          const UByte* pSrc, unsigned srcWidth,
                          const int* srcCoordX,
                          const FilterType& filter,
                          const ImageFilterLut& lut)
{
    (void)filter;
    unsigned      diameter = lut.GetDiameter();
    int           start    = lut.GetStart();
    const SInt16* weights  = lut.GetWeightArray();

    unsigned i;
    unsigned x;
    int xFract;
    int xInt;
    int j;
    UByte tmpSrc[(ImgMaxFilterRadius*2+2) * FilterType::SrcBpp];

    // Filter left pixels, while the filtering window
    // is out of the left bound of the source image.
    for(x = 0; x < dstWidth; ++x)
    {
        xFract = srcCoordX[x];
        xInt   = (xFract >> ImgSubpixelShift) + start;
        if (xInt >= 0) break;

        for (i = 0; i < diameter; ++i)
        {
            j = xInt + int(i);
            if (j < 0) j = 0;
            filter.CopySrcPixel(tmpSrc + i * FilterType::SrcBpp,
                                pSrc   + j * FilterType::SrcBpp);
        }
        filter.Filter(pDst, tmpSrc, weights,
                      ImgSubpixelMask - (xFract & ImgSubpixelMask),
                      diameter);
        pDst += dstInc;
    }

    // Filter central pixels, while the filtering window
    // is fully visible in the source image.
    for(; x < dstWidth; ++x)
    {
        xFract = srcCoordX[x];
        xInt   = (xFract >> ImgSubpixelShift) + start;
        if (xInt + diameter > srcWidth) break;
        filter.Filter(pDst,
                      pSrc + FilterType::SrcBpp * xInt,
                      weights,
                      ImgSubpixelMask - (xFract & ImgSubpixelMask),
                      diameter);
        pDst += dstInc;
    }

    // Filter right pixels, when the filtering window
    // is out of the right bound of the source image.
    for(; x < dstWidth; ++x)
    {
        xFract  = srcCoordX[x];
        xInt    = (xFract >> ImgSubpixelShift) + start;

        for (i = 0; i < diameter; ++i)
        {
            j = xInt + int(i);
            if (j >= int(srcWidth)) j = int(srcWidth) - 1;
            filter.CopySrcPixel(tmpSrc + i * FilterType::SrcBpp,
                                pSrc   + j * FilterType::SrcBpp);
        }
        filter.Filter(pDst, tmpSrc, weights,
                      ImgSubpixelMask - (xFract & ImgSubpixelMask),
                      diameter);
        pDst += dstInc;
    }
}

template void ResizeImageRow<PixelFilterGray8>(UByte* pDst, unsigned dstWidth,
    int dstInc, const UByte* pSrc, unsigned srcWidth, const int* srcCoordX,
    const PixelFilterGray8& filter, const ImageFilterLut& lut);

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ResizeImageRow_Scaleform_Render_PixelFilterGray8

// @f4 0x14242c7e0  Scaleform/render/Render_ResizeImage.cpp:667
namespace ns_Scaleform_Render_ResizeImageRow_Scaleform_Render_PixelFilterRGB24 {
// src: PC_PDB_2019 0x14242c7e0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, operator[])
    template <class Element, class Storage>
    class ArrayUnsafeBase
    {
    public:
        const Element& operator[](unsigned __int64 slot) const { return Data[slot]; }

        Element* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    template <class Element, int HeapTag>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int HeapTag>
    class ArrayUnsafe : public ArrayUnsafeBase<Element, AllocatorGH<Element, HeapTag> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enumerators and their values)
        enum ImageFilterConstants
        {
            ImgSubpixelShift = 8,
            ImgSubpixelShift2 = 0x10,
            ImgSubpixelScale = 0x100,
            ImgSubpixelMask = 0xff,
            ImgSubpixelOffset = 0x80,
            ImgSubpixelInitial = 0x8000,
            ImgFilterShift = 14,
            ImgFilterScale = 0x4000,
            ImgFilterMask = 0x3fff,
            ImgMaxFilterRadius = 8
        };

        // src: PDB 1.10.155 (members, accessors)
        class ImageFilterLut
        {
        public:
            unsigned int GetDiameter() const { return Diameter; }
            int GetStart() const { return Start; }
            const short* GetWeightArray() const { return &WeightArray[0]; }

        private:
            float Radius;
            unsigned int Diameter;
            int Start;
            ArrayUnsafe<short, 2> WeightArray;
        };

        // src: PDB 1.10.155 (CopySrcPixel, Filter): three bytes per pixel in and out; the helpers are forced inline
        // because the library declares them so
        struct PixelFilterRGB24
        {
            enum
            {
                SourceBytes = 3,
                TargetBytes = 3
            };

            static __forceinline void CopySrcPixel(unsigned char* output, const unsigned char* input)
            {
                output[0] = input[0];
                output[1] = input[1];
                output[2] = input[2];
            }

            // one output pixel: the weighted sum of tapCount input pixels, the weights read every subpixel step from
            // phase on, rounded and clamped to a byte
            static __forceinline void Filter(unsigned char* output, const unsigned char* input, const short* table,
                                             int phase, int tapCount)
            {
                int total[] = {ImgFilterScale / 2, ImgFilterScale / 2, ImgFilterScale / 2};
                for (;;)
                {
                    int factor = table[phase];
                    total[0] += factor * input[0];
                    total[1] += factor * input[1];
                    total[2] += factor * input[2];
                    if (--tapCount == 0)
                        break;
                    phase += ImgSubpixelScale;
                    input += SourceBytes;
                }

                total[0] >>= ImgFilterShift;
                total[1] >>= ImgFilterShift;
                total[2] >>= ImgFilterShift;

                if (total[0] < 0)
                    total[0] = 0;
                if (total[1] < 0)
                    total[1] = 0;
                if (total[2] < 0)
                    total[2] = 0;

                if (total[0] > 255)
                    total[0] = 255;
                if (total[1] > 255)
                    total[1] = 255;
                if (total[2] > 255)
                    total[2] = 255;

                output[0] = (unsigned char)total[0];
                output[1] = (unsigned char)total[1];
                output[2] = (unsigned char)total[2];
            }
        };

        template <class PixelFilter>
        void ResizeImageRow(unsigned char* pDst, unsigned int dstWidth, int dstInc, const unsigned char* pSrc,
                            unsigned int srcWidth, const int* srcCoordX, const PixelFilter& filter,
                            const ImageFilterLut& lut);

        // Resamples one row: each output pixel filters the source pixels under the window at its subpixel position.
        // Near the edges the window's pixels are gathered into tmpSrc with the edge pixel repeated.
        template <>
        void ResizeImageRow<PixelFilterRGB24>(unsigned char* pDst, unsigned int dstWidth, int dstInc,
                                              const unsigned char* pSrc, unsigned int srcWidth, const int* srcCoordX,
                                              const PixelFilterRGB24& filter, const ImageFilterLut& lut)
        {
            unsigned int taps = lut.GetDiameter();
            int windowStart = lut.GetStart();
            const short* table = lut.GetWeightArray();

            unsigned int tap;
            unsigned int column;
            int position;
            int first;
            int sourceColumn;
            unsigned char tmpSrc[(ImgMaxFilterRadius * 2 + 2) * PixelFilterRGB24::SourceBytes];

            // the window starts left of the source
            for (column = 0; column < dstWidth; ++column)
            {
                position = srcCoordX[column];
                first = (position >> ImgSubpixelShift) + windowStart;
                if (first >= 0)
                    break;

                for (tap = 0; tap < taps; ++tap)
                {
                    sourceColumn = first + int(tap);
                    if (sourceColumn < 0)
                        sourceColumn = 0;
                    filter.CopySrcPixel(tmpSrc + tap * PixelFilterRGB24::SourceBytes,
                                        pSrc + sourceColumn * PixelFilterRGB24::SourceBytes);
                }
                filter.Filter(pDst, tmpSrc, table, ImgSubpixelMask - (position & ImgSubpixelMask), taps);
                pDst += dstInc;
            }

            // the window lies inside the source
            for (; column < dstWidth; ++column)
            {
                position = srcCoordX[column];
                first = (position >> ImgSubpixelShift) + windowStart;
                if (first + taps > srcWidth)
                    break;
                filter.Filter(pDst, pSrc + PixelFilterRGB24::SourceBytes * first, table,
                              ImgSubpixelMask - (position & ImgSubpixelMask), taps);
                pDst += dstInc;
            }

            // the window ends right of the source
            for (; column < dstWidth; ++column)
            {
                position = srcCoordX[column];
                first = (position >> ImgSubpixelShift) + windowStart;

                for (tap = 0; tap < taps; ++tap)
                {
                    sourceColumn = first + int(tap);
                    if (sourceColumn >= int(srcWidth))
                        sourceColumn = int(srcWidth) - 1;
                    filter.CopySrcPixel(tmpSrc + tap * PixelFilterRGB24::SourceBytes,
                                        pSrc + sourceColumn * PixelFilterRGB24::SourceBytes);
                }
                filter.Filter(pDst, tmpSrc, table, ImgSubpixelMask - (position & ImgSubpixelMask), taps);
                pDst += dstInc;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ResizeImageRow_Scaleform_Render_PixelFilterRGB24

// @f4 0x14242ccc0  Scaleform/render/Render_ResizeImage.cpp:667
namespace ns_Scaleform_Render_ResizeImageRow {
// src: PC_PDB_2019 0x14242ccc0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, operator[])
    template <class Element, class Storage>
    class ArrayUnsafeBase
    {
    public:
        const Element& operator[](unsigned __int64 slot) const { return Data[slot]; }

        Element* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    template <class Element, int HeapTag>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int HeapTag>
    class ArrayUnsafe : public ArrayUnsafeBase<Element, AllocatorGH<Element, HeapTag> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enumerators and their values)
        enum ImageFilterConstants
        {
            ImgSubpixelShift = 8,
            ImgSubpixelShift2 = 0x10,
            ImgSubpixelScale = 0x100,
            ImgSubpixelMask = 0xff,
            ImgSubpixelOffset = 0x80,
            ImgSubpixelInitial = 0x8000,
            ImgFilterShift = 14,
            ImgFilterScale = 0x4000,
            ImgFilterMask = 0x3fff,
            ImgMaxFilterRadius = 8
        };

        // src: PDB 1.10.155 (members, accessors)
        class ImageFilterLut
        {
        public:
            unsigned int GetDiameter() const { return Diameter; }
            int GetStart() const { return Start; }
            const short* GetWeightArray() const { return &WeightArray[0]; }

        private:
            float Radius;
            unsigned int Diameter;
            int Start;
            ArrayUnsafe<short, 2> WeightArray;
        };

        // src: PDB 1.10.155 (CopySrcPixel, Filter): three bytes per pixel in and out; the helpers are forced inline
        // because the library declares them so
        struct PixelFilterRGB24
        {
            enum
            {
                SourceBytes = 3,
                TargetBytes = 3
            };

            static __forceinline void CopySrcPixel(unsigned char* output, const unsigned char* input)
            {
                output[0] = input[0];
                output[1] = input[1];
                output[2] = input[2];
            }

            // one output pixel: the weighted sum of tapCount input pixels, the weights read every subpixel step from
            // phase on, rounded and clamped to a byte
            static __forceinline void Filter(unsigned char* output, const unsigned char* input, const short* table,
                                             int phase, int tapCount)
            {
                int total[] = {ImgFilterScale / 2, ImgFilterScale / 2, ImgFilterScale / 2};
                for (;;)
                {
                    int factor = table[phase];
                    total[0] += factor * input[0];
                    total[1] += factor * input[1];
                    total[2] += factor * input[2];
                    if (--tapCount == 0)
                        break;
                    phase += ImgSubpixelScale;
                    input += SourceBytes;
                }

                total[0] >>= ImgFilterShift;
                total[1] >>= ImgFilterShift;
                total[2] >>= ImgFilterShift;

                if (total[0] < 0)
                    total[0] = 0;
                if (total[1] < 0)
                    total[1] = 0;
                if (total[2] < 0)
                    total[2] = 0;

                if (total[0] > 255)
                    total[0] = 255;
                if (total[1] > 255)
                    total[1] = 255;
                if (total[2] > 255)
                    total[2] = 255;

                output[0] = (unsigned char)total[0];
                output[1] = (unsigned char)total[1];
                output[2] = (unsigned char)total[2];
            }
        };

        // src: PDB 1.10.155 (CopySrcPixel, Filter): three bytes in, four out with an opaque alpha; forced inline as the
        // library declares them
        struct PixelFilterRGB24toRGBA32
        {
            enum
            {
                SourceBytes = 3,
                TargetBytes = 4
            };

            static __forceinline void CopySrcPixel(unsigned char* output, const unsigned char* input)
            {
                output[0] = input[0];
                output[1] = input[1];
                output[2] = input[2];
            }

            static __forceinline void Filter(unsigned char* output, const unsigned char* input, const short* table,
                                             int phase, int tapCount)
            {
                PixelFilterRGB24::Filter(output, input, table, phase, tapCount);
                output[3] = 255;
            }
        };

        template <class PixelFilter>
        void ResizeImageRow(unsigned char* pDst, unsigned int dstWidth, int dstInc, const unsigned char* pSrc,
                            unsigned int srcWidth, const int* srcCoordX, const PixelFilter& filter,
                            const ImageFilterLut& lut);

        // Resamples one row: each output pixel filters the source pixels under the window at its subpixel position.
        // Near the edges the window's pixels are gathered into tmpSrc with the edge pixel repeated.
        template <>
        void ResizeImageRow<PixelFilterRGB24toRGBA32>(unsigned char* pDst, unsigned int dstWidth, int dstInc,
                                              const unsigned char* pSrc, unsigned int srcWidth, const int* srcCoordX,
                                              const PixelFilterRGB24toRGBA32& filter, const ImageFilterLut& lut)
        {
            unsigned int taps = lut.GetDiameter();
            int windowStart = lut.GetStart();
            const short* table = lut.GetWeightArray();

            unsigned int tap;
            unsigned int column;
            int position;
            int first;
            int sourceColumn;
            unsigned char tmpSrc[(ImgMaxFilterRadius * 2 + 2) * PixelFilterRGB24toRGBA32::SourceBytes];

            // the window starts left of the source
            for (column = 0; column < dstWidth; ++column)
            {
                position = srcCoordX[column];
                first = (position >> ImgSubpixelShift) + windowStart;
                if (first >= 0)
                    break;

                for (tap = 0; tap < taps; ++tap)
                {
                    sourceColumn = first + int(tap);
                    if (sourceColumn < 0)
                        sourceColumn = 0;
                    filter.CopySrcPixel(tmpSrc + tap * PixelFilterRGB24toRGBA32::SourceBytes,
                                        pSrc + sourceColumn * PixelFilterRGB24toRGBA32::SourceBytes);
                }
                filter.Filter(pDst, tmpSrc, table, ImgSubpixelMask - (position & ImgSubpixelMask), taps);
                pDst += dstInc;
            }

            // the window lies inside the source
            for (; column < dstWidth; ++column)
            {
                position = srcCoordX[column];
                first = (position >> ImgSubpixelShift) + windowStart;
                if (first + taps > srcWidth)
                    break;
                filter.Filter(pDst, pSrc + PixelFilterRGB24toRGBA32::SourceBytes * first, table,
                              ImgSubpixelMask - (position & ImgSubpixelMask), taps);
                pDst += dstInc;
            }

            // the window ends right of the source
            for (; column < dstWidth; ++column)
            {
                position = srcCoordX[column];
                first = (position >> ImgSubpixelShift) + windowStart;

                for (tap = 0; tap < taps; ++tap)
                {
                    sourceColumn = first + int(tap);
                    if (sourceColumn >= int(srcWidth))
                        sourceColumn = int(srcWidth) - 1;
                    filter.CopySrcPixel(tmpSrc + tap * PixelFilterRGB24toRGBA32::SourceBytes,
                                        pSrc + sourceColumn * PixelFilterRGB24toRGBA32::SourceBytes);
                }
                filter.Filter(pDst, tmpSrc, table, ImgSubpixelMask - (position & ImgSubpixelMask), taps);
                pDst += dstInc;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ResizeImageRow

// @f4 0x14242d1b0  Scaleform/render/Render_ResizeImage.cpp:667
namespace ns_Scaleform_Render_ResizeImageRow_Scaleform_Render_PixelFilterRGBA32 {
// src: PC_PDB_2019 0x14242d1b0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter, local and enumerator names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, operator[])
    template <class Element, class Storage>
    class ArrayUnsafeBase
    {
    public:
        const Element& operator[](unsigned __int64 slot) const { return Data[slot]; }

        Element* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    template <class Element, int HeapTag>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int HeapTag>
    class ArrayUnsafe : public ArrayUnsafeBase<Element, AllocatorGH<Element, HeapTag> >
    {
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enumerators and their values)
        enum ImageFilterConstants
        {
            ImgSubpixelShift = 8,
            ImgSubpixelShift2 = 0x10,
            ImgSubpixelScale = 0x100,
            ImgSubpixelMask = 0xff,
            ImgSubpixelOffset = 0x80,
            ImgSubpixelInitial = 0x8000,
            ImgFilterShift = 14,
            ImgFilterScale = 0x4000,
            ImgFilterMask = 0x3fff,
            ImgMaxFilterRadius = 8
        };

        // src: PDB 1.10.155 (members, accessors)
        class ImageFilterLut
        {
        public:
            unsigned int GetDiameter() const { return Diameter; }
            int GetStart() const { return Start; }
            const short* GetWeightArray() const { return &WeightArray[0]; }

        private:
            float Radius;
            unsigned int Diameter;
            int Start;
            ArrayUnsafe<short, 2> WeightArray;
        };

        // src: PDB 1.10.155 (CopySrcPixel, Filter): four bytes per pixel in and out; forced inline as the library
        // declares them
        struct PixelFilterRGBA32
        {
            enum
            {
                SourceBytes = 4,
                TargetBytes = 4
            };

            static __forceinline void CopySrcPixel(unsigned char* output, const unsigned char* input)
            {
                output[0] = input[0];
                output[1] = input[1];
                output[2] = input[2];
                output[3] = input[3];
            }

            static __forceinline void Filter(unsigned char* output, const unsigned char* input, const short* table,
                                             int phase, int tapCount)
            {
                int total[4] = {ImgFilterScale / 2, ImgFilterScale / 2, ImgFilterScale / 2, ImgFilterScale / 2};

                for (;;)
                {
                    int factor = table[phase];
                    total[0] += factor * input[0];
                    total[1] += factor * input[1];
                    total[2] += factor * input[2];
                    total[3] += factor * input[3];
                    if (--tapCount == 0)
                        break;
                    phase += ImgSubpixelScale;
                    input += SourceBytes;
                }

                total[0] >>= ImgFilterShift;
                total[1] >>= ImgFilterShift;
                total[2] >>= ImgFilterShift;
                total[3] >>= ImgFilterShift;

                if (total[0] < 0)
                    total[0] = 0;
                if (total[1] < 0)
                    total[1] = 0;
                if (total[2] < 0)
                    total[2] = 0;
                if (total[3] < 0)
                    total[3] = 0;

                if (total[0] > 255)
                    total[0] = 255;
                if (total[1] > 255)
                    total[1] = 255;
                if (total[2] > 255)
                    total[2] = 255;
                if (total[3] > 255)
                    total[3] = 255;

                output[0] = (unsigned char)total[0];
                output[1] = (unsigned char)total[1];
                output[2] = (unsigned char)total[2];
                output[3] = (unsigned char)total[3];
            }
        };

        template <class PixelFilter>
        void ResizeImageRow(unsigned char* pDst, unsigned int dstWidth, int dstInc, const unsigned char* pSrc,
                            unsigned int srcWidth, const int* srcCoordX, const PixelFilter& filter,
                            const ImageFilterLut& lut);

        // Resamples one row: each output pixel filters the source pixels under the window at its subpixel position.
        // Near the edges the window's pixels are gathered into tmpSrc with the edge pixel repeated.
        template <>
        void ResizeImageRow<PixelFilterRGBA32>(unsigned char* pDst, unsigned int dstWidth, int dstInc,
                                              const unsigned char* pSrc, unsigned int srcWidth, const int* srcCoordX,
                                              const PixelFilterRGBA32& filter, const ImageFilterLut& lut)
        {
            unsigned int taps = lut.GetDiameter();
            int windowStart = lut.GetStart();
            const short* table = lut.GetWeightArray();

            unsigned int tap;
            unsigned int column;
            int position;
            int first;
            int sourceColumn;
            unsigned char tmpSrc[(ImgMaxFilterRadius * 2 + 2) * PixelFilterRGBA32::SourceBytes];

            // the window starts left of the source
            for (column = 0; column < dstWidth; ++column)
            {
                position = srcCoordX[column];
                first = (position >> ImgSubpixelShift) + windowStart;
                if (first >= 0)
                    break;

                for (tap = 0; tap < taps; ++tap)
                {
                    sourceColumn = first + int(tap);
                    if (sourceColumn < 0)
                        sourceColumn = 0;
                    filter.CopySrcPixel(tmpSrc + tap * PixelFilterRGBA32::SourceBytes,
                                        pSrc + sourceColumn * PixelFilterRGBA32::SourceBytes);
                }
                filter.Filter(pDst, tmpSrc, table, ImgSubpixelMask - (position & ImgSubpixelMask), taps);
                pDst += dstInc;
            }

            // the window lies inside the source
            for (; column < dstWidth; ++column)
            {
                position = srcCoordX[column];
                first = (position >> ImgSubpixelShift) + windowStart;
                if (first + taps > srcWidth)
                    break;
                filter.Filter(pDst, pSrc + PixelFilterRGBA32::SourceBytes * first, table,
                              ImgSubpixelMask - (position & ImgSubpixelMask), taps);
                pDst += dstInc;
            }

            // the window ends right of the source
            for (; column < dstWidth; ++column)
            {
                position = srcCoordX[column];
                first = (position >> ImgSubpixelShift) + windowStart;

                for (tap = 0; tap < taps; ++tap)
                {
                    sourceColumn = first + int(tap);
                    if (sourceColumn >= int(srcWidth))
                        sourceColumn = int(srcWidth) - 1;
                    filter.CopySrcPixel(tmpSrc + tap * PixelFilterRGBA32::SourceBytes,
                                        pSrc + sourceColumn * PixelFilterRGBA32::SourceBytes);
                }
                filter.Filter(pDst, tmpSrc, table, ImgSubpixelMask - (position & ImgSubpixelMask), taps);
                pDst += dstInc;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ResizeImageRow_Scaleform_Render_PixelFilterRGBA32
