// Functions of Scaleform/render/Render_DrawableImage_SW in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1423fcd00  Scaleform/render/Render_DrawableImage_SW.cpp:365
// src: PC_PDB_2019 0x1423fcd00 (function name, parameter names)
// src: PDB 1.10.155 (class templates, structs, members and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members Width and Height)
        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(T width, T height) { SetSize(width, height); }
            Size(const Size<T>& sz) { SetSize(sz.Width, sz.Height); }

            void SetSize(T w, T h) { Width = w; Height = h; }

            template <class Conv>
            operator Size<Conv>() const { return Size<Conv>((Conv)Width, (Conv)Height); }

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (class template, members x and y)
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point<T>& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2) { x = x2; y = y2; }
            void SetPoint(const Point<T>& pt) { SetPoint(pt.x, pt.y); }
            const Point<T>& operator=(const Point<T>& pt)
            {
                SetPoint(pt);
                return *this;
            }
            const Point<T> operator-(const Point<T>& pt) const { return Point<T>(x - pt.x, y - pt.y); }

            T x;
            T y;
        };

        // src: PDB 1.10.155 (class template, members x1, y1, x2, y2)
        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            using RectData<T>::x1;
            using RectData<T>::y1;
            using RectData<T>::x2;
            using RectData<T>::y2;

            Rect() { SetRect(0, 0, 0, 0); }
            Rect(const Rect<T>& rc) { SetRect(rc); }
            Rect(const Size<T>& sz) { SetRect(sz); }
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

            void SetRect(T left, T top, T right, T bottom)
            {
                x1 = left;
                y1 = top;
                x2 = right;
                y2 = bottom;
            }

            void SetRect(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
            void SetRect(const Size<T>& sz) { SetRect(0, 0, sz.Width, sz.Height); }

            const Rect<T>& operator=(const Rect<T>& r)
            {
                SetRect(r);
                return *this;
            }

            Rect(const Point<T>& tl, const Size<T>& sz) { SetRect(tl, sz); }

            void SetRect(T x, T y, const Size<T>& sz) { SetRect(x, y, x + sz.Width, y + sz.Height); }
            void SetRect(const Point<T>& tl, const Size<T>& sz) { SetRect(tl.x, tl.y, sz); }

            bool Contains(const Point<T>& pt) const { return ((pt.x <= x2) && (pt.x >= x1) && (pt.y <= y2) && (pt.y >= y1)); }
            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }
            T Area() const { return Width() * Height(); }

            Point<T> TopLeft() const { return Point<T>(x1, y1); }

            Rect<T>& Offset(T dx, T dy)
            {
                x1 += dx;
                y1 += dy;
                x2 += dx;
                y2 += dy;
                return *this;
            }

            Rect<T>& Offset(const Point<T>& pt) { return Offset(pt.x, pt.y); }

            const Rect<T> operator+(const Point<T>& pt) const { return Rect<T>(*this).Offset(pt); }

            bool Intersects(const Rect<T>& r) const
            {
                if ((y2 >= r.y1) && (r.y2 >= y1))
                    if ((r.x2 >= x1) && (x2 >= r.x1))
                        return true;
                return false;
            }

            bool IntersectRect(Rect<T>* pdest, const Rect<T>& r) const
            {
                if (!Intersects(r))
                    return false;
                pdest->x1 = (x1 > r.x1) ? x1 : r.x1;
                pdest->x2 = (x2 > r.x2) ? r.x2 : x2;
                pdest->y1 = (y1 > r.y1) ? y1 : r.y1;
                pdest->y2 = (y2 > r.y2) ? r.y2 : y2;
                return true;
            }
        };

        typedef Size<unsigned long> ImageSize;

        // src: PDB 1.10.155 (struct, the plane of an image: width, height, pitch, data size, data)
        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

            ImageSize GetSize() const { return ImageSize(Width, Height); }

            unsigned long Width, Height;
            size_t Pitch;
            size_t DataSize;
            unsigned char* pData;
        };

        // src: PDB 1.10.155 (class, member pPlanes; GetPlane)
        class ImageData
        {
        public:
            void GetPlane(unsigned int index, ImagePlane* pplane) const;
            ImageSize GetSize() const { return pPlanes[0].GetSize(); }

            unsigned char unknown000[0x10];
            ImagePlane* pPlanes;
            unsigned char unknown018[0x28];
        };

        // src: PDB 1.10.155 (class, the four channels of a colour and the raw word)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };

            Color() {}
            Color(const Color& c) { SetColor(c); }
            const Color& operator=(const Color& c)
            {
                Raw = c.Raw;
                return *this;
            }

            void SetColor(const Color& c) { Raw = c.Raw; }
            unsigned char GetRed() const { return Channels.Red; }
            unsigned char GetGreen() const { return Channels.Green; }
            unsigned char GetBlue() const { return Channels.Blue; }
            unsigned char GetAlpha() const { return Channels.Alpha; }
            void SetRed(unsigned char r) { Channels.Red = r; }
            void SetGreen(unsigned char g) { Channels.Green = g; }
            void SetBlue(unsigned char b) { Channels.Blue = b; }
            void SetAlpha(unsigned char a) { Channels.Alpha = a; }
            void SetRGB(unsigned char r, unsigned char g, unsigned char b)
            {
                SetRed(r);
                SetGreen(g);
                SetBlue(b);
            }
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                SetRGB(r, g, b);
                SetAlpha(a);
            }
            unsigned long ToColor32() const { return Raw; }
            bool operator==(Color c) const { return Raw == c.Raw; }
        };

        struct ImageSwizzlerContext;

        // src: PDB 1.10.155 (class, the swizzler's virtual interface)
        class ImageSwizzler
        {
        public:
            virtual ~ImageSwizzler() {}
            virtual void Initialize(ImageSwizzlerContext&) {}
            virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned long y);
            virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned long x, Color c);
            virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned long x, unsigned long c);
            virtual Color GetPixelInScanline(ImageSwizzlerContext& ctx, unsigned long x);
        };

        // src: PDB 1.10.155 (struct, the swizzler's working data)
        struct ImageSwizzlerContext
        {
            ImageSwizzlerContext(ImageSwizzler& swizzler, ImageData* d)
                : Swizzler(swizzler), pCurrentScanline(0), pImage(d), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
            {
                Swizzler.Initialize(*this);
            }

            ImageSwizzler& Swizzler;
            unsigned char* pCurrentScanline;
            ImageData* pImage;
            unsigned long CachedBlockY;
            const int* CachedBlockLine;
            ImagePlane* pPlane;

            void CacheScanline(unsigned long y) { Swizzler.CacheScanline(*this, y); }
            void SetPixelInScanline(unsigned long x, unsigned long c) { Swizzler.SetPixelInScanline(*this, x, c); }
            Color GetPixelInScanline(unsigned long x) { return Swizzler.GetPixelInScanline(*this, x); }

            ImageSwizzlerContext& operator=(const ImageSwizzlerContext& other) { return *this; }
        };

        // src: PDB 1.10.155 (class, the texture manager; GetImageSwizzler is its 16th virtual)
        class TextureManager
        {
        public:
            virtual void unknown000();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual ImageSwizzler& GetImageSwizzler();
        };

        // src: PDB 1.10.155 (class, the renderer; GetTextureManager is its 64th virtual)
        class HAL
        {
        public:
            virtual void unknown000();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void unknown1a8();
            virtual void unknown1b0();
            virtual void unknown1b8();
            virtual void unknown1c0();
            virtual void unknown1c8();
            virtual void unknown1d0();
            virtual void unknown1d8();
            virtual void unknown1e0();
            virtual TextureManager* GetTextureManager();
        };

        // src: PDB 1.10.155 (struct, members pR2D and pHAL)
        struct DICommandContext
        {
            void* pR2D;
            HAL* pHAL;
        };

        // src: PDB 1.10.155 (class, member Transparent; the pointed-to image of a command)
        class DrawableImage
        {
        public:
            enum ChannelBits
            {
                Channel_Red = 1,
                Channel_Green = 2,
                Channel_Blue = 4,
                Channel_Alpha = 8
            };

            bool IsTransparent() const { return Transparent; }

            unsigned char unknown000[0x48];
            bool Transparent;
        };

        // src: PDB 1.10.155 (class template, the smart pointer; only the pointer and the dereference)
        template <class Obj>
        class Ptr
        {
        public:
            Obj* operator->() const { return pObject; }

            Obj* pObject;
        };

        // src: PDB 1.10.155 (class, base of the draw-image commands: the image they work on)
        class DICommand
        {
        public:
            virtual ~DICommand();

            Ptr<DrawableImage> pImage;
        };

    }

    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
            virtual ~MemoryHeap();
            virtual void unknown008() = 0;
            virtual void unknown010() = 0;
            virtual void unknown018() = 0;
            virtual void unknown020() = 0;
            virtual void unknown028() = 0;
            virtual void unknown030() = 0;
            virtual void unknown038() = 0;
            virtual void unknown040() = 0;
            virtual void unknown048() = 0;
            virtual void* Alloc(size_t size, const void* info) = 0;
            virtual void* Realloc(void* p, size_t newSize) = 0;
            virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (struct, the array policy: the capacity member)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        size_t GetCapacity() const { return Capacity; }
        size_t GetMinCapacity() const { return 0; }
        bool NeverShrinking() const { return false; }
        size_t GetGranularity() const { return 4; }
        void SetCapacity(size_t c) { Capacity = c; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct, the allocation info passed to the heap: the statistics id)
    struct AllocInfo
    {
        AllocInfo() : StatId(0) {}
        AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) {}
        AllocInfo(const AllocInfo& src) : StatId(src.StatId) {}

        unsigned StatId;
    };

    // The library's Memory class wraps the global heap; its pointer has no name in the shared map.
    class Memory
    {
    public:
        static void* Alloc(size_t size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
        static void* Realloc(void* p, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    // src: PDB 1.10.155 (allocator class template, the global-heap array allocator)
    template <int id>
    class AllocatorBaseGH
    {
    public:
        static void* Alloc(const void*, size_t size, const char*, unsigned) { return Memory::Alloc(size, AllocInfo(id, 0, 0)); }
        static void* Realloc(void* p, size_t newSize, const char*, unsigned) { return Memory::Realloc(p, newSize); }
        static void Free(void* p)
        {
            if (p)
                Memory::Free(p);
        }
    };

    template <class Elem, int id>
    struct AllocatorGH : public AllocatorBaseGH<id>
    {
        static void DestructArray(Elem* pdata, size_t count)
        {
            pdata += count - 1;
            for (size_t i = 0; i < count; ++i, --pdata)
                pdata->~Elem();
        }

        static bool IsMovable() { return true; }
        static void Construct(void* p, const Elem& source) { ::new (p) Elem(source); }
        static void Destruct(Elem* p) { p->~Elem(); }
    };

    // src: PDB 1.10.155 (class template, members Data, Size, Policy; Reserve, ResizeNoConstruct)
    template <class Elem, class Alloc, class Pol>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0), Policy() {}

        ~ArrayDataBase()
        {
            Alloc::DestructArray(Data, Size);
            Alloc::Free(Data);
        }

        size_t GetCapacity() const { return Policy.GetCapacity(); }

        void Reserve(const void* pheapAddr, size_t newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
                return;
            if (newCapacity == 0)
            {
                if (Data)
                {
                    Alloc::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                size_t gran = Policy.GetGranularity();
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (Alloc::IsMovable())
                    {
                        Data = (Elem*)Alloc::Realloc(Data, sizeof(Elem) * newCapacity, 0, 0);
                    }
                    else
                    {
                        Elem* newData = (Elem*)Alloc::Alloc(pheapAddr, sizeof(Elem) * newCapacity, 0, 0);
                        size_t i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            Alloc::Construct(&newData[i], Data[i]);
                            Alloc::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                            Alloc::Destruct(&Data[i]);
                        Alloc::Free(Data);
                        Data = newData;
                    }
                }
                else
                {
                    Data = (Elem*)Alloc::Alloc(pheapAddr, sizeof(Elem) * newCapacity, 0, 0);
                }
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
        {
            size_t oldSize = Size;

            if (newSize < oldSize)
            {
                Alloc::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        Elem* Data;
        size_t Size;
        Pol Policy;
    };

    // src: PDB 1.10.155 (class template, the general array data: Resize, PushBack)
    template <class Elem, class Alloc, class Pol>
    struct ArrayData : public ArrayDataBase<Elem, Alloc, Pol>
    {
        typedef ArrayDataBase<Elem, Alloc, Pol> BaseType;

        void Resize(size_t newSize) { BaseType::ResizeNoConstruct(this, newSize); }

        void PushBack(const Elem& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Alloc::Construct(this->Data + this->Size - 1, val);
        }
    };

    // src: PDB 1.10.155 (class template, the array: members Data; IsEmpty, Back, PopBack, PushBack)
    template <class Elem, int id, class Pol>
    class Array
    {
    public:
        bool IsEmpty() const { return Data.Size == 0; }
        Elem& Back() { return Data.Data[Data.Size - 1]; }
        void PopBack(size_t count = 1) { Data.Resize(Data.Size - count); }
        void PushBack(const Elem& val) { Data.PushBack(val); }

        ArrayData<Elem, AllocatorGH<Elem, id>, Pol> Data;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class, members Pt and FillColor)
        class DICommand_FloodFill : public DICommand
        {
        public:
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src) const;

            Point<long> Pt;
            Color FillColor;
        };


        void DICommand_FloodFill::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData**) const
        {
            Rect<long> imageRect = Rect<long>(dest.GetSize());
            if (!imageRect.Contains(Pt))
                return;

            unsigned long fillColor = FillColor.ToColor32();
            if (!pImage->IsTransparent())
                fillColor |= (unsigned long)255 << 24;

            ImageSwizzlerContext dstSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);
            ImageSwizzlerContext srcSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);

            srcSwiz.CacheScanline(Pt.y);
            Color overwriteColor = srcSwiz.GetPixelInScanline(Pt.x);
            Array<Point<long>, 2, ArrayDefaultPolicy> toProcess;
            toProcess.PushBack(Point<long>(Pt.x, Pt.y));
            while (!toProcess.IsEmpty())
            {
                const Point<long> pt = toProcess.Back();
                toProcess.PopBack();
                Rect<long> intersection;
                imageRect.IntersectRect(&intersection, Rect<long>(pt, Size<long>(1, 1)));
                if (intersection.Area() > 0)
                {
                    srcSwiz.CacheScanline(pt.y);
                    if (srcSwiz.GetPixelInScanline(pt.x) == overwriteColor)
                    {
                        dstSwiz.CacheScanline(pt.y);
                        dstSwiz.SetPixelInScanline(pt.x, fillColor);

                        toProcess.PushBack(Point<long>(pt.x - 1, pt.y));
                        toProcess.PushBack(Point<long>(pt.x, pt.y - 1));
                        toProcess.PushBack(Point<long>(pt.x, pt.y + 1));
                        toProcess.PushBack(Point<long>(pt.x + 1, pt.y));
                    }
                }
            }
        }
    }
}
