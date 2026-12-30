// Functions of Scaleform/render/Render_ResizeImage in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14242be20  Scaleform/render/Render_ResizeImage.cpp:140
namespace ns_Scaleform_Render_ImageResizeBox_void_cdecl_unsigned_char_unsigned_char {
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, template arguments)
namespace Scaleform
{
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor and its parameter)
    struct AllocInfo
    {
        unsigned StatId;

        AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}
    };

    // src: PDB 1.10.155 (virtual slots 0 to 14 and their names); overloads are listed in the order that gives the
    // PDB's slots
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(unsigned __int64, SysAllocPaged*) = 0;
        virtual void DestroyArena(unsigned __int64) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(unsigned __int64) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(unsigned __int64, const AllocInfo*) = 0;
        virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
        virtual void* Realloc(void*, unsigned __int64) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, const AllocInfo*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
    };

    // Memory::pGlobalHeap (src: PDB 1.10.155), a static member the shared map does not name
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class, methods and their parameters): the global heap's entry points
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }

        static void Free(void* p)
        {
            if (p)
            {
                Scaleform_Memory_pGlobalHeap->Free(p);
            }
        }
    };

    // src: PDB 1.10.155 (class, members, methods): an array on the global heap whose elements are left
    // uninitialised; the base and allocator classes of the PDB are folded into this stand-in
    template <class Element, int StatId>
    class ArrayUnsafe
    {
    public:
        ArrayUnsafe() : Data(0), Size(0), Capacity(0) {}
        ~ArrayUnsafe() { Memory::Free(Data); }

        // Makes room for count elements; what the array held is lost.
        void Resize(unsigned __int64 count)
        {
            if (count > Capacity)
            {
                Memory::Free(Data);
                Capacity = count;
                Data = Capacity ? (Element*)Memory::Alloc(Capacity * sizeof(Element), AllocInfo(StatId, 0, 0)) : 0;
            }
            Size = count;
        }

        Element& operator[](unsigned __int64 index) { return Data[index]; }

    private:
        Element* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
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

        // Scaleform::Render::ImageResizeBox<void (*)(unsigned char*, const unsigned char*)> (src: PDB 1.10.155), a
        // file-static instance of a function template that the shared map does not name.
        // Resizes the image pSrc into pDst by nearest sampling: each destination pixel is made by filter from the
        // source pixel under its centre, the source's edge pixels standing in where the centre falls outside it.
        void ImageResizeBox(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch, int dstBpp,
                           const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch, int srcBpp,
                           void (*filter)(unsigned char*, const unsigned char*))
        {
            ArrayUnsafe<int, 2> columnSource;
            columnSource.Resize(dstWidth);
            int column;
            int row;
            int firstSample = ImgSubpixelOffset * srcWidth / dstWidth;

            // the source x of every destination column, in subpixels
            LinearInterpolator alongX(firstSample, firstSample + (srcWidth << ImgSubpixelShift), dstWidth);
            for (column = 0; column < dstWidth; column++)
            {
                columnSource[column] = alongX.y();
                ++alongX;
            }

            firstSample = ImgSubpixelOffset * srcHeight / dstHeight;
            LinearInterpolator alongY(firstSample, firstSample + (srcHeight << ImgSubpixelShift), dstHeight);

            for (row = 0; row < dstHeight; row++)
            {
                int sourceColumn;
                int sourceRow = alongY.y() >> ImgSubpixelShift;
                if (sourceRow < 0)
                {
                    sourceRow = 0;
                }
                if (sourceRow >= srcHeight)
                {
                    sourceRow = srcHeight - 1;
                }
                const unsigned char* sourceLine = pSrc + srcPitch * sourceRow;
                unsigned char* target = pDst + dstPitch * row;

                // columns left of the source: its first pixel
                for (column = 0; column < dstWidth; column++)
                {
                    sourceColumn = columnSource[column] >> ImgSubpixelShift;
                    if (sourceColumn >= 0)
                    {
                        break;
                    }
                    filter(target, sourceLine);
                    target += dstBpp;
                }

                // columns inside the source
                int lastColumn = srcWidth - 1;
                for (; column < dstWidth; column++)
                {
                    sourceColumn = columnSource[column] >> ImgSubpixelShift;
                    if (sourceColumn >= lastColumn)
                    {
                        break;
                    }
                    filter(target, sourceLine + sourceColumn * srcBpp);
                    target += dstBpp;
                }

                // columns right of the source: its last pixel
                sourceLine += (srcWidth - 1) * srcBpp;
                for (; column < dstWidth; column++)
                {
                    filter(target, sourceLine);
                    target += dstBpp;
                }
                ++alongY;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ImageResizeBox_void_cdecl_unsigned_char_unsigned_char

// @f4 0x14242c120  Scaleform/render/Render_ResizeImage.cpp:366
namespace ns_Scaleform_Render_ImageResizeFilter2x2 {
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, template arguments)
namespace Scaleform
{
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor and its parameter)
    struct AllocInfo
    {
        unsigned StatId;

        AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}
    };

    // src: PDB 1.10.155 (virtual slots 0 to 14 and their names); overloads are listed in the order that gives the
    // PDB's slots
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(unsigned __int64, SysAllocPaged*) = 0;
        virtual void DestroyArena(unsigned __int64) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(unsigned __int64) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(unsigned __int64, const AllocInfo*) = 0;
        virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
        virtual void* Realloc(void*, unsigned __int64) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, const AllocInfo*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
    };

    // Memory::pGlobalHeap (src: PDB 1.10.155), a static member the shared map does not name
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class, methods and their parameters): the global heap's entry points
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }

        static void Free(void* p)
        {
            if (p)
            {
                Scaleform_Memory_pGlobalHeap->Free(p);
            }
        }
    };

    // src: PDB 1.10.155 (class, members, methods): an array on the global heap whose elements are left
    // uninitialised; the base and allocator classes of the PDB are folded into this stand-in
    template <class Element, int StatId>
    class ArrayUnsafe
    {
    public:
        ArrayUnsafe() : Data(0), Size(0), Capacity(0) {}
        ~ArrayUnsafe() { Memory::Free(Data); }

        // Makes room for count elements; what the array held is lost.
        void Resize(unsigned __int64 count)
        {
            if (count > Capacity)
            {
                Memory::Free(Data);
                Capacity = count;
                Data = Capacity ? (Element*)Memory::Alloc(Capacity * sizeof(Element), AllocInfo(StatId, 0, 0)) : 0;
            }
            Size = count;
        }

        Element& operator[](unsigned __int64 index) { return Data[index]; }

    private:
        Element* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enumerators)
        enum ImageFilterConstants
        {
            ImgSubpixelShift = 8,
            ImgSubpixelScale = 1 << ImgSubpixelShift,
            ImgSubpixelMask = ImgSubpixelScale - 1,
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

        // Scaleform::Render::ImageResizeFilter2x2<void (*)(unsigned char*, const unsigned char*, const unsigned char*,
        // const unsigned char*, const unsigned char*, int, int)> (src: PDB 1.10.155), a file-static instance of a
        // function template that the shared map does not name.
        // Resizes the image pSrc into pDst with a 2 x 2 filter: each destination pixel is made by filter from the four
        // source pixels around its centre and the centre's subpixel fractions, the source's edge pixels standing in
        // where the window falls outside it.
        void ImageResizeFilter2x2(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch, int dstBpp,
                           const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch, int srcBpp,
                           void (*filter)(unsigned char*, const unsigned char*, const unsigned char*,
                                          const unsigned char*, const unsigned char*, int, int))
        {
            ArrayUnsafe<int, 2> columnSource;
            columnSource.Resize(dstWidth);
            int column;
            int row;
            int firstSample = ImgSubpixelOffset * srcWidth / dstWidth;

            // the source x of every destination column, in subpixels, measured from the left pixel's centre
            LinearInterpolator alongX(firstSample, firstSample + (srcWidth << ImgSubpixelShift), dstWidth);
            for (column = 0; column < dstWidth; column++)
            {
                columnSource[column] = alongX.y() - ImgSubpixelOffset;
                ++alongX;
            }

            firstSample = ImgSubpixelOffset * srcHeight / dstHeight;
            LinearInterpolator alongY(firstSample, firstSample + (srcHeight << ImgSubpixelShift), dstHeight);

            unsigned char* rowStart = pDst;

            for (row = 0; row < dstHeight; row++)
            {
                int rowFraction = alongY.y() - ImgSubpixelOffset;
                int sourceRow = rowFraction >> ImgSubpixelShift;
                rowFraction &= ImgSubpixelMask;

                const unsigned char* upperLine = (sourceRow < 0) ? pSrc : pSrc + srcPitch * sourceRow;
                ++sourceRow;
                if (sourceRow >= srcHeight)
                {
                    sourceRow = srcHeight - 1;
                }
                const unsigned char* lowerLine = pSrc + srcPitch * sourceRow;

                unsigned char* target = rowStart;
                int sourceColumn;
                int columnFraction;
                int leftOffset;
                int rightOffset;

                // columns left of the source: its first pixels
                for (column = 0; column < dstWidth; column++)
                {
                    columnFraction = columnSource[column];
                    sourceColumn = columnFraction >> ImgSubpixelShift;
                    columnFraction &= ImgSubpixelMask;
                    if (sourceColumn >= 0)
                    {
                        break;
                    }
                    filter(target, upperLine, upperLine, lowerLine, lowerLine, columnFraction, rowFraction);
                    target += dstBpp;
                }

                // columns inside the source
                int lastColumn = srcWidth - 1;
                for (; column < dstWidth; column++)
                {
                    columnFraction = columnSource[column];
                    sourceColumn = columnFraction >> ImgSubpixelShift;
                    columnFraction &= ImgSubpixelMask;
                    if (sourceColumn >= lastColumn)
                    {
                        break;
                    }
                    leftOffset = sourceColumn * srcBpp;
                    rightOffset = (sourceColumn + 1) * srcBpp;
                    filter(target, upperLine + leftOffset, upperLine + rightOffset, lowerLine + leftOffset,
                           lowerLine + rightOffset, columnFraction, rowFraction);
                    target += dstBpp;
                }

                // columns right of the source: its last pixels
                upperLine += (srcWidth - 1) * srcBpp;
                lowerLine += (srcWidth - 1) * srcBpp;
                for (; column < dstWidth; column++)
                {
                    columnFraction = columnSource[column] & ImgSubpixelMask;
                    filter(target, upperLine, upperLine, lowerLine, lowerLine, columnFraction, rowFraction);
                    target += dstBpp;
                }

                ++alongY;
                rowStart += dstPitch;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ImageResizeFilter2x2

// @f4 0x14242d760  Scaleform/render/Render_ResizeImage.cpp:766
namespace ns_Scaleform_Render_ResizeImageTwoPass_PixelFilterGray8 {
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, template arguments)
namespace Scaleform
{
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor and its parameter)
    struct AllocInfo
    {
        unsigned StatId;

        AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}
    };

    // src: PDB 1.10.155 (virtual slots 0 to 14 and their names); overloads are listed in the order that gives the
    // PDB's slots
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(unsigned __int64, SysAllocPaged*) = 0;
        virtual void DestroyArena(unsigned __int64) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(unsigned __int64) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(unsigned __int64, const AllocInfo*) = 0;
        virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
        virtual void* Realloc(void*, unsigned __int64) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, const AllocInfo*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
    };

    // Memory::pGlobalHeap (src: PDB 1.10.155), a static member the shared map does not name
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class, methods and their parameters): the global heap's entry points
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }

        static void Free(void* p)
        {
            if (p)
            {
                Scaleform_Memory_pGlobalHeap->Free(p);
            }
        }
    };

    // src: PDB 1.10.155 (class, members, methods): an array on the global heap whose elements are left
    // uninitialised; the base and allocator classes of the PDB are folded into this stand-in
    template <class Element, int StatId>
    class ArrayUnsafe
    {
    public:
        ArrayUnsafe() : Data(0), Size(0), Capacity(0) {}
        ~ArrayUnsafe() { Memory::Free(Data); }

        // Makes room for count elements; what the array held is lost.
        void Resize(unsigned __int64 count)
        {
            if (count > Capacity)
            {
                Memory::Free(Data);
                Capacity = count;
                Data = Capacity ? (Element*)Memory::Alloc(Capacity * sizeof(Element), AllocInfo(StatId, 0, 0)) : 0;
            }
            Size = count;
        }

        Element& operator[](unsigned __int64 index) { return Data[index]; }

    private:
        Element* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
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

        struct PixelFilterGray8
        {
        };

        class ImageFilterLut;

        template <class TPixelFilter>
        void ResizeImageRow(unsigned char* pDst, unsigned int dstCount, int dstStep,
                            const unsigned char* pSrc, unsigned int srcCount, const int* srcCoord,
                            const TPixelFilter& filter, const ImageFilterLut& lut);

        // Scaleform::Render::ResizeImageTwoPass<Scaleform::Render::PixelFilterGray8,Scaleform::Render::PixelFilterGray8> (src: PC_PDB_2019 0x14242d760)
        // Resizes the image pSrc into pDst in two passes with a transposed temporary: the first pass filters
        // each source row and writes it down a column of the temporary, the second filters down the source
        // columns held in the temporary and writes each destination column.
        void ResizeImageTwoPass(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                           const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                           const PixelFilterGray8& filter1, const PixelFilterGray8& filter2,
                           const ImageFilterLut& lut)
        {
            ArrayUnsafe<int, 2> columnSource;
            ArrayUnsafe<unsigned char, 2> temporary;
            int row;

            temporary.Resize(dstWidth * srcHeight);
            unsigned char* transposed = &temporary[0];
            {
                int column;
                int firstSample = ImgSubpixelOffset * srcWidth / dstWidth;
                LinearInterpolator step(firstSample, firstSample + (srcWidth << ImgSubpixelShift), dstWidth);

                columnSource.Resize(dstWidth);
                for (column = 0; column < dstWidth; column++)
                {
                    columnSource[column] = step.y() - ImgSubpixelOffset;
                    ++step;
                }
            }
            for (row = 0; row < srcHeight; row++)
            {
                ResizeImageRow<PixelFilterGray8>(transposed, dstWidth, srcHeight, pSrc, srcWidth,
                                                 &columnSource[0], filter1, lut);
                pSrc += srcPitch;
                transposed++;
            }

            transposed = &temporary[0];
            {
                int column;
                int firstSample = ImgSubpixelOffset * srcHeight / dstHeight;
                LinearInterpolator step(firstSample, firstSample + (srcHeight << ImgSubpixelShift), dstHeight);

                columnSource.Resize(dstHeight);
                for (column = 0; column < dstHeight; column++)
                {
                    columnSource[column] = step.y() - ImgSubpixelOffset;
                    ++step;
                }
            }
            for (row = 0; row < dstWidth; row++)
            {
                ResizeImageRow<PixelFilterGray8>(pDst, dstHeight, dstPitch, transposed, srcHeight,
                                                 &columnSource[0], filter2, lut);
                transposed += srcHeight;
                pDst++;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ResizeImageTwoPass_PixelFilterGray8

// @f4 0x14242da90  Scaleform/render/Render_ResizeImage.cpp:766
namespace ns_Scaleform_Render_ResizeImageTwoPass_PixelFilterRGB24 {
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, template arguments)
namespace Scaleform
{
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor and its parameter)
    struct AllocInfo
    {
        unsigned StatId;

        AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}
    };

    // src: PDB 1.10.155 (virtual slots 0 to 14 and their names); overloads are listed in the order that gives the
    // PDB's slots
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(unsigned __int64, SysAllocPaged*) = 0;
        virtual void DestroyArena(unsigned __int64) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(unsigned __int64) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(unsigned __int64, const AllocInfo*) = 0;
        virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
        virtual void* Realloc(void*, unsigned __int64) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, const AllocInfo*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
    };

    // Memory::pGlobalHeap (src: PDB 1.10.155), a static member the shared map does not name
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class, methods and their parameters): the global heap's entry points
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }

        static void Free(void* p)
        {
            if (p)
            {
                Scaleform_Memory_pGlobalHeap->Free(p);
            }
        }
    };

    // src: PDB 1.10.155 (class, members, methods): an array on the global heap whose elements are left
    // uninitialised; the base and allocator classes of the PDB are folded into this stand-in
    template <class Element, int StatId>
    class ArrayUnsafe
    {
    public:
        ArrayUnsafe() : Data(0), Size(0), Capacity(0) {}
        ~ArrayUnsafe() { Memory::Free(Data); }

        // Makes room for count elements; what the array held is lost.
        void Resize(unsigned __int64 count)
        {
            if (count > Capacity)
            {
                Memory::Free(Data);
                Capacity = count;
                Data = Capacity ? (Element*)Memory::Alloc(Capacity * sizeof(Element), AllocInfo(StatId, 0, 0)) : 0;
            }
            Size = count;
        }

        Element& operator[](unsigned __int64 index) { return Data[index]; }

    private:
        Element* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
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

        struct PixelFilterRGB24
        {
        };

        struct PixelFilterRGB24toRGBA32
        {
        };

        class ImageFilterLut;

        template <class TPixelFilter>
        void ResizeImageRow(unsigned char* pDst, unsigned int dstCount, int dstStep,
                            const unsigned char* pSrc, unsigned int srcCount, const int* srcCoord,
                            const TPixelFilter& filter, const ImageFilterLut& lut);

        // Scaleform::Render::ResizeImageTwoPass<Scaleform::Render::PixelFilterRGB24,Scaleform::Render::PixelFilterRGB24> (src: PC_PDB_2019 0x14242da90)
        // Resizes the image pSrc into pDst in two passes with a transposed temporary holding three bytes per
        // pixel: the first pass filters each source row and writes it down a column of the temporary, the
        // second filters down the source columns held in the temporary and writes each destination column
        // as three bytes per pixel.
        void ResizeImageTwoPass(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                           const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                           const PixelFilterRGB24& filter1, const PixelFilterRGB24& filter2,
                           const ImageFilterLut& lut)
        {
            ArrayUnsafe<int, 2> columnSource;
            ArrayUnsafe<unsigned char, 2> temporary;
            int row;

            temporary.Resize(dstWidth * srcHeight * 3);
            unsigned char* transposed = &temporary[0];
            {
                int column;
                int firstSample = ImgSubpixelOffset * srcWidth / dstWidth;
                LinearInterpolator step(firstSample, firstSample + (srcWidth << ImgSubpixelShift), dstWidth);

                columnSource.Resize(dstWidth);
                for (column = 0; column < dstWidth; column++)
                {
                    columnSource[column] = step.y() - ImgSubpixelOffset;
                    ++step;
                }
            }
            for (row = 0; row < srcHeight; row++)
            {
                ResizeImageRow<PixelFilterRGB24>(transposed, dstWidth, srcHeight * 3, pSrc, srcWidth,
                                                 &columnSource[0], filter1, lut);
                pSrc += srcPitch;
                transposed += 3;
            }

            transposed = &temporary[0];
            {
                int column;
                int firstSample = ImgSubpixelOffset * srcHeight / dstHeight;
                LinearInterpolator step(firstSample, firstSample + (srcHeight << ImgSubpixelShift), dstHeight);

                columnSource.Resize(dstHeight);
                for (column = 0; column < dstHeight; column++)
                {
                    columnSource[column] = step.y() - ImgSubpixelOffset;
                    ++step;
                }
            }
            for (row = 0; row < dstWidth; row++)
            {
                ResizeImageRow<PixelFilterRGB24>(pDst, dstHeight, dstPitch, transposed, srcHeight,
                                                         &columnSource[0], filter2, lut);
                transposed += srcHeight * 3;
                pDst += 3;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ResizeImageTwoPass_PixelFilterRGB24

// @f4 0x14242ddd0  Scaleform/render/Render_ResizeImage.cpp:766
namespace ns_Scaleform_Render_ResizeImageTwoPass_PixelFilterRGB24toRGBA32 {
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, template arguments)
namespace Scaleform
{
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor and its parameter)
    struct AllocInfo
    {
        unsigned StatId;

        AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}
    };

    // src: PDB 1.10.155 (virtual slots 0 to 14 and their names); overloads are listed in the order that gives the
    // PDB's slots
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(unsigned __int64, SysAllocPaged*) = 0;
        virtual void DestroyArena(unsigned __int64) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(unsigned __int64) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(unsigned __int64, const AllocInfo*) = 0;
        virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
        virtual void* Realloc(void*, unsigned __int64) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, const AllocInfo*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
    };

    // Memory::pGlobalHeap (src: PDB 1.10.155), a static member the shared map does not name
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class, methods and their parameters): the global heap's entry points
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }

        static void Free(void* p)
        {
            if (p)
            {
                Scaleform_Memory_pGlobalHeap->Free(p);
            }
        }
    };

    // src: PDB 1.10.155 (class, members, methods): an array on the global heap whose elements are left
    // uninitialised; the base and allocator classes of the PDB are folded into this stand-in
    template <class Element, int StatId>
    class ArrayUnsafe
    {
    public:
        ArrayUnsafe() : Data(0), Size(0), Capacity(0) {}
        ~ArrayUnsafe() { Memory::Free(Data); }

        // Makes room for count elements; what the array held is lost.
        void Resize(unsigned __int64 count)
        {
            if (count > Capacity)
            {
                Memory::Free(Data);
                Capacity = count;
                Data = Capacity ? (Element*)Memory::Alloc(Capacity * sizeof(Element), AllocInfo(StatId, 0, 0)) : 0;
            }
            Size = count;
        }

        Element& operator[](unsigned __int64 index) { return Data[index]; }

    private:
        Element* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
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

        struct PixelFilterRGB24
        {
        };

        struct PixelFilterRGB24toRGBA32
        {
        };

        class ImageFilterLut;

        template <class TPixelFilter>
        void ResizeImageRow(unsigned char* pDst, unsigned int dstCount, int dstStep,
                            const unsigned char* pSrc, unsigned int srcCount, const int* srcCoord,
                            const TPixelFilter& filter, const ImageFilterLut& lut);

        // Scaleform::Render::ResizeImageTwoPass<Scaleform::Render::PixelFilterRGB24,Scaleform::Render::PixelFilterRGB24toRGBA32> (src: PC_PDB_2019 0x14242ddd0)
        // Resizes the image pSrc into pDst in two passes with a transposed temporary holding three bytes per
        // pixel: the first pass filters each source row and writes it down a column of the temporary, the
        // second filters down the source columns held in the temporary and writes each destination column
        // as four bytes per pixel.
        void ResizeImageTwoPass(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                           const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                           const PixelFilterRGB24& filter1, const PixelFilterRGB24toRGBA32& filter2,
                           const ImageFilterLut& lut)
        {
            ArrayUnsafe<int, 2> columnSource;
            ArrayUnsafe<unsigned char, 2> temporary;
            int row;

            temporary.Resize(dstWidth * srcHeight * 3);
            unsigned char* transposed = &temporary[0];
            {
                int column;
                int firstSample = ImgSubpixelOffset * srcWidth / dstWidth;
                LinearInterpolator step(firstSample, firstSample + (srcWidth << ImgSubpixelShift), dstWidth);

                columnSource.Resize(dstWidth);
                for (column = 0; column < dstWidth; column++)
                {
                    columnSource[column] = step.y() - ImgSubpixelOffset;
                    ++step;
                }
            }
            for (row = 0; row < srcHeight; row++)
            {
                ResizeImageRow<PixelFilterRGB24>(transposed, dstWidth, srcHeight * 3, pSrc, srcWidth,
                                                 &columnSource[0], filter1, lut);
                pSrc += srcPitch;
                transposed += 3;
            }

            transposed = &temporary[0];
            {
                int column;
                int firstSample = ImgSubpixelOffset * srcHeight / dstHeight;
                LinearInterpolator step(firstSample, firstSample + (srcHeight << ImgSubpixelShift), dstHeight);

                columnSource.Resize(dstHeight);
                for (column = 0; column < dstHeight; column++)
                {
                    columnSource[column] = step.y() - ImgSubpixelOffset;
                    ++step;
                }
            }
            for (row = 0; row < dstWidth; row++)
            {
                ResizeImageRow<PixelFilterRGB24toRGBA32>(pDst, dstHeight, dstPitch, transposed, srcHeight,
                                                         &columnSource[0], filter2, lut);
                transposed += srcHeight * 3;
                pDst += 4;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ResizeImageTwoPass_PixelFilterRGB24toRGBA32

// @f4 0x14242e110  Scaleform/render/Render_ResizeImage.cpp:766
namespace ns_Scaleform_Render_ResizeImageTwoPass_PixelFilterRGBA32 {
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, template arguments)
namespace Scaleform
{
    class SysAllocPaged;

    // src: PDB 1.10.155 (member, constructor and its parameter)
    struct AllocInfo
    {
        unsigned StatId;

        AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}
    };

    // src: PDB 1.10.155 (virtual slots 0 to 14 and their names); overloads are listed in the order that gives the
    // PDB's slots
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(unsigned __int64, SysAllocPaged*) = 0;
        virtual void DestroyArena(unsigned __int64) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(unsigned __int64) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(unsigned __int64, const AllocInfo*) = 0;
        virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
        virtual void* Realloc(void*, unsigned __int64) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, const AllocInfo*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
    };

    // Memory::pGlobalHeap (src: PDB 1.10.155), a static member the shared map does not name
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class, methods and their parameters): the global heap's entry points
    class Memory
    {
    public:
        static void* Alloc(unsigned __int64 size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }

        static void Free(void* p)
        {
            if (p)
            {
                Scaleform_Memory_pGlobalHeap->Free(p);
            }
        }
    };

    // src: PDB 1.10.155 (class, members, methods): an array on the global heap whose elements are left
    // uninitialised; the base and allocator classes of the PDB are folded into this stand-in
    template <class Element, int StatId>
    class ArrayUnsafe
    {
    public:
        ArrayUnsafe() : Data(0), Size(0), Capacity(0) {}
        ~ArrayUnsafe() { Memory::Free(Data); }

        // Makes room for count elements; what the array held is lost.
        void Resize(unsigned __int64 count)
        {
            if (count > Capacity)
            {
                Memory::Free(Data);
                Capacity = count;
                Data = Capacity ? (Element*)Memory::Alloc(Capacity * sizeof(Element), AllocInfo(StatId, 0, 0)) : 0;
            }
            Size = count;
        }

        Element& operator[](unsigned __int64 index) { return Data[index]; }

    private:
        Element* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    namespace Render
    {
        class ImageFilterLut;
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

        struct PixelFilterRGBA32;

        template <class TPixelFilter>
        void ResizeImageRow(unsigned char* pDst, unsigned int dstWidth, int dstPitch,
                            const unsigned char* pSrc, unsigned int srcWidth, const int* srcCoord,
                            const TPixelFilter& filter, const ImageFilterLut& lut);

        // src: PDB 1.10.155 (function name)
        // Fills coords with the source coordinate of every destination step in subpixels.
        static void CreateResizeInterpolationArray(ArrayUnsafe<int, 2>& coords, int dstWidth, int srcWidth)
        {
            int firstSample = ImgSubpixelOffset * srcWidth / dstWidth;
            LinearInterpolator alongX(firstSample, firstSample + (srcWidth << ImgSubpixelShift), dstWidth);
            int column;

            coords.Resize(dstWidth);
            for (column = 0; column < dstWidth; column++)
            {
                coords[column] = alongX.y() - ImgSubpixelOffset;
                ++alongX;
            }
        }

        template <class TSourceFilter, class TDestFilter>
        void ResizeImageTwoPass(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                                const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                                const TSourceFilter& filter1, const TDestFilter& filter2,
                                const ImageFilterLut& lut);

        // Scaleform::Render::ResizeImageTwoPass<Scaleform::Render::PixelFilterRGBA32,Scaleform::Render::PixelFilterRGBA32> (src: PC_PDB_2019 0x14242e110)
        // Resizes the image in two filtered passes through a transposed temporary image: the first pass
        // filters each source row into the temporary, the second filters each temporary column into the
        // destination.
        template <>
        void ResizeImageTwoPass<PixelFilterRGBA32, PixelFilterRGBA32>(unsigned char* pDst, int dstWidth, int dstHeight, int dstPitch,
                           const unsigned char* pSrc, int srcWidth, int srcHeight, int srcPitch,
                           const PixelFilterRGBA32& filter1, const PixelFilterRGBA32& filter2,
                           const ImageFilterLut& lut)
        {
            ArrayUnsafe<int, 2> coords;
            ArrayUnsafe<unsigned char, 2> tempImage;
            int row;

            tempImage.Resize(dstWidth * srcHeight * 4);
            unsigned char* tempRow = &tempImage[0];

            CreateResizeInterpolationArray(coords, dstWidth, srcWidth);
            for (row = 0; row < srcHeight; row++)
            {
                ResizeImageRow<PixelFilterRGBA32>(tempRow, dstWidth, srcHeight * 4, pSrc, srcWidth,
                                                 &coords[0], filter1, lut);
                pSrc += srcPitch;
                tempRow += 4;
            }

            tempRow = &tempImage[0];
            CreateResizeInterpolationArray(coords, dstHeight, srcHeight);
            for (row = 0; row < dstWidth; row++)
            {
                ResizeImageRow<PixelFilterRGBA32>(pDst, dstHeight, dstPitch, tempRow, srcHeight,
                                                 &coords[0], filter2, lut);
                tempRow += srcHeight * 4;
                pDst += 4;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ResizeImageTwoPass_PixelFilterRGBA32
