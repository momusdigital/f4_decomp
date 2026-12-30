// Functions of Scaleform/render/Render_DrawableImage_SW in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1423fb650  Scaleform/render/render_types2d.h:570
namespace ns_Scaleform_Render_Rect_long_operator_add {
// src: PC_PDB_2019 0x1423fb650 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y)
        template <class T>
        class Point
        {
        public:
            T x, y;
        };

        // src: PDB 1.10.155 (data base of Rect: the four edges)
        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        // src: PDB 1.10.155 (class template over RectData; the copy constructor goes through SetRect, Offset moves both edges of each axis)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            using RectData<T>::x1;
            using RectData<T>::y1;
            using RectData<T>::x2;
            using RectData<T>::y2;

            Rect(const Rect<T>& rc) { SetRect(rc); }
            Rect(T left, T top, T right, T bottom) { SetRect(left, top, right, bottom); }

            void SetRect(T l, T t, T r, T b)
            {
                x1 = l;
                y1 = t;
                x2 = r;
                y2 = b;
            }
            void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

            Rect<T>& Offset(T ox, T oy)
            {
                x1 += ox;
                x2 += ox;
                y1 += oy;
                y2 += oy;
                return *this;
            }
            Rect<T>& Offset(const Point<T>& pt) { return Offset(pt.x, pt.y); }

            const Rect<T> operator+(const Point<T>& pt) const;
        };

        // The game's out-of-line copy for Rect<long>: an explicit specialization of the class template's member.
        template <>
        const Rect<long> Rect<long>::operator+(const Point<long>& pt) const
        {
            return Rect<long>(*this).Offset(pt);
        }
    }
}
}   // namespace ns_Scaleform_Render_Rect_long_operator_add

// @f4 0x1423fb700  Scaleform/render/Render_DrawableImage_SW.cpp:68
namespace ns_Scaleform_Render_DICommand_SourceRect_CalculateDestClippedRect_Size {
// src: PC_PDB_2019 0x1423fb700 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y)
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(T x2, T y2) { SetPoint(x2, y2); }
            Point(const Point<T>& pt) { SetPoint(pt); }

            void SetPoint(T x2, T y2)
            {
                x = x2;
                y = y2;
            }
            void SetPoint(const Point<T>& pt) { SetPoint(pt.x, pt.y); }

            const Point<T>& operator=(const Point<T>& pt)
            {
                SetPoint(pt);
                return *this;
            }

            const Point<T> operator-(const Point<T>& pt) const { return Point<T>(x - pt.x, y - pt.y); }

            T x, y;
        };

        // src: PDB 1.10.155 (class template, members Width and Height)
        template <class T>
        class Size
        {
        public:
            Size() {}
            Size(T w, T h) : Width(w), Height(h) {}

            template <class Dst>
            operator Size<Dst>() const { return Size<Dst>((Dst)Width, (Dst)Height); }

            T Width, Height;
        };

        // src: PDB 1.10.155 (data base of Rect: the four edges)
        template <class T>
        class RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        // src: PDB 1.10.155 (class template over RectData; the operations the function uses)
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

            void SetRect(T l, T t, T r, T b)
            {
                x1 = l;
                y1 = t;
                x2 = r;
                y2 = b;
            }
            void SetRect(const Size<T>& sz) { SetRect(0, 0, sz.Width, sz.Height); }
            void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }

            Point<T> TopLeft() const { return Point<T>(x1, y1); }

            Rect<T>& Offset(T ox, T oy)
            {
                x1 += ox;
                x2 += ox;
                y1 += oy;
                y2 += oy;
                return *this;
            }
            Rect<T>& Offset(const Point<T>& pt) { return Offset(pt.x, pt.y); }

            bool Intersects(const Rect<T>& r) const;
            bool IntersectRect(Rect<T>* pdest, const Rect<T>& r) const;

            const Rect<T> operator+(const Point<T>& pt) const { return Rect<T>(*this).Offset(pt); }
        };

        template <class T>
        inline bool Rect<T>::Intersects(const Rect<T>& r) const
        {
            if ((y2 >= r.y1) && (r.y2 >= y1))
                if ((r.x2 >= x1) && (x2 >= r.x1))
                    return 1;
            return 0;
        }

        template <class T>
        inline bool Rect<T>::IntersectRect(Rect<T>* pdest, const Rect<T>& r) const
        {
            if (!Intersects(r)) return 0;
            pdest->x1 = (x1 > r.x1) ? x1 : r.x1;
            pdest->x2 = (x2 > r.x2) ? r.x2 : x2;
            pdest->y1 = (y1 > r.y1) ? y1 : r.y1;
            pdest->y2 = (y2 > r.y2) ? r.y2 : y2;
            return 1;
        }

        typedef Size<unsigned long> ImageSize;

        class DrawableImage;

        // src: PDB 1.10.155 (class template, the one pointer member)
        template <class T>
        class Ptr
        {
        public:
            T* pObject;
        };

        // src: PDB 1.10.155 (struct, the command base: the vtable pointer and the target image; the slots are named by offset)
        struct DICommand
        {
            virtual ~DICommand();
            virtual void unknown008() = 0;
            virtual void unknown010() = 0;
            virtual void unknown018();
            virtual void unknown020() = 0;
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();

            Ptr<DrawableImage> pImage;
        };

        // src: PDB 1.10.155 (struct, members pSource, SourceRect, DestPoint, CalculateDestClippedRect)
        struct DICommand_SourceRect : public DICommand
        {
            bool CalculateDestClippedRect(const ImageSize& srcSize, const ImageSize& destSize, const Rect<long>& srcRect,
                Rect<long>& dstClippedRect, Point<long>& delta) const;

            Ptr<DrawableImage> pSource;
            Rect<long> SourceRect;
            Point<long> DestPoint;
        };

        bool DICommand_SourceRect::CalculateDestClippedRect(const ImageSize& srcSize, const ImageSize& destSize, const Rect<long>& srcRect,
            Rect<long>& dstClippedRect, Point<long>& delta) const
        {
            delta = DestPoint - srcRect.TopLeft();

            Rect<long> srcImageRect(srcSize);
            Rect<long> dstImageRect(destSize);
            Rect<long> srcClippedRect;

            if (!srcImageRect.IntersectRect(&srcClippedRect, srcRect))
                return false;
            if (!(srcClippedRect + delta).IntersectRect(&dstClippedRect, dstImageRect))
                return false;
            return true;
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_SourceRect_CalculateDestClippedRect_Size

// @f4 0x1423fbad0  Scaleform/render/Render_DrawableImage_SW.cpp:87
namespace ns_Scaleform_Render_DICommand_ColorTransform_ExecuteSW {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_SW.cpp, DICommand_ColorTransform::ExecuteSW
// src: PC_PDB_2019 0x1423fbad0

namespace Scaleform { namespace Render {

typedef unsigned char UByte;
typedef int SInt32;
typedef unsigned int UInt32;
typedef size_t UPInt;

template<class T> struct Point
{
    T x, y;
    Point() {}
    Point(T x2, T y2) { x = x2; y = y2; }
    Point(const Point<T>& pt) { x = pt.x; y = pt.y; }
    const Point operator - (const Point& p) const { return Point(x - p.x, y - p.y); }
    Point& operator = (const Point& p) { x = p.x; y = p.y; return *this; }
};

template<class T> struct Size
{
    T Width, Height;
};
typedef Size<UInt32> ImageSize;

template<class T> struct Rect
{
    T x1, y1, x2, y2;
    Rect() { SetRect(0, 0, 0, 0); }
    Rect(const Rect<T>& rc) { SetRect(rc); }
    Rect(T l, T t, T r, T b) { SetRect(l, t, r, b); }
    Rect(const Size<UInt32>& sz) { SetRect(0, 0, (T)sz.Width, (T)sz.Height); }
    void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    Point<T> TopLeft() const { return Point<T>(x1, y1); }
    Rect& Offset(T x, T y) { x1 += x; x2 += x; y1 += y; y2 += y; return *this; }
    Rect& Offset(const Point<T>& pt) { return Offset(pt.x, pt.y); }
    bool Intersects(const Rect& r) const
    {
        if ((y2 >= r.y1) && (r.y2 >= y1))
            if ((r.x2 >= x1) && (x2 >= r.x1))
                return 1;
        return 0;
    }
    bool IntersectRect(Rect* pdest, const Rect& r) const
    {
        if (!Intersects(r)) return 0;
        pdest->x1 = (x1 > r.x1) ? x1 : r.x1;
        pdest->x2 = (x2 > r.x2) ? r.x2 : x2;
        pdest->y1 = (y1 > r.y1) ? y1 : r.y1;
        pdest->y2 = (y2 > r.y2) ? r.y2 : y2;
        return 1;
    }
    const Rect operator + (const Point<T>& pt) const { return Rect(*this).Offset(pt); }
};

struct ImagePlane
{
    UInt32 Width, Height;
    UPInt  Pitch;
    UPInt  DataSize;
    UByte* pData;
    ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}
    ImageSize GetSize() const { ImageSize s = { Width, Height }; return s; }
};

class ImageData
{
public:
    unsigned    Format;
    UInt32      Use;
    UByte       Flags;
    UByte       LevelCount;
    unsigned short RawPlaneCount;
    ImagePlane* pPlanes;
    void*       pPalette;
    ImagePlane  Plane0;

    ImageSize GetSize() const { return pPlanes[0].GetSize(); }
    void GetPlane(unsigned index, ImagePlane* plane) const;
};

class Color
{
public:
    union {
        struct { UByte Blue, Green, Red, Alpha; } Channels;
        UInt32 Raw;
    };
    Color() {}
    Color(UByte r, UByte g, UByte b, UByte a)
    {
        Channels.Red = r; Channels.Green = g; Channels.Blue = b; Channels.Alpha = a;
    }
    Color(const Color& c) : Raw(c.Raw) {}
    UByte GetAlpha() const { return Channels.Alpha; }
    UByte GetRed()   const { return Channels.Red; }
    UByte GetGreen() const { return Channels.Green; }
    UByte GetBlue()  const { return Channels.Blue; }
    void  SetAlpha(UByte a) { Channels.Alpha = a; }
    UInt32 ToColor32() const { return Raw; }
};

struct ImageSwizzlerContext;
class ImageSwizzler
{
public:
    virtual ~ImageSwizzler() { }
    virtual void Initialize(ImageSwizzlerContext&) { }
    virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned y);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, Color c);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, UInt32 c);
    virtual Color GetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x);
};

struct ImageSwizzlerContext
{
    ImageSwizzlerContext(ImageSwizzler& swizzler, ImageData* d) :
        Swizzler(swizzler), pCurrentScanline(0), pImage(d), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
    {
        Swizzler.Initialize(*this);
    }

    ImageSwizzler&  Swizzler;
    UByte*          pCurrentScanline;
    ImageData*      pImage;
    unsigned        CachedBlockY;
    const int*      CachedBlockLine;
    ImagePlane*     pPlane;

    void CacheScanline(unsigned y)                  { Swizzler.CacheScanline(*this, y); }
    void SetPixelInScanline(unsigned x, Color c)    { Swizzler.SetPixelInScanline(*this, x, c.ToColor32()); }
    void SetPixelInScanline(unsigned x, UInt32 c)   { Swizzler.SetPixelInScanline(*this, x, c); }
    Color GetPixelInScanline(unsigned x)            { return Swizzler.GetPixelInScanline(*this, x); }
    ImageSwizzlerContext& operator= (const ImageSwizzlerContext& other) { return *this; }
};

class TextureManager
{
public:
    virtual void t0();
    virtual void t1();
    virtual void t2();
    virtual void t3();
    virtual void t4();
    virtual void t5();
    virtual void t6();
    virtual void t7();
    virtual void t8();
    virtual void t9();
    virtual void t10();
    virtual void t11();
    virtual void t12();
    virtual void t13();
    virtual void t14();
    virtual ImageSwizzler& GetImageSwizzler();
};

class HAL
{
public:
    virtual void h0();
    virtual void h1();
    virtual void h2();
    virtual void h3();
    virtual void h4();
    virtual void h5();
    virtual void h6();
    virtual void h7();
    virtual void h8();
    virtual void h9();
    virtual void h10();
    virtual void h11();
    virtual void h12();
    virtual void h13();
    virtual void h14();
    virtual void h15();
    virtual void h16();
    virtual void h17();
    virtual void h18();
    virtual void h19();
    virtual void h20();
    virtual void h21();
    virtual void h22();
    virtual void h23();
    virtual void h24();
    virtual void h25();
    virtual void h26();
    virtual void h27();
    virtual void h28();
    virtual void h29();
    virtual void h30();
    virtual void h31();
    virtual void h32();
    virtual void h33();
    virtual void h34();
    virtual void h35();
    virtual void h36();
    virtual void h37();
    virtual void h38();
    virtual void h39();
    virtual void h40();
    virtual void h41();
    virtual void h42();
    virtual void h43();
    virtual void h44();
    virtual void h45();
    virtual void h46();
    virtual void h47();
    virtual void h48();
    virtual void h49();
    virtual void h50();
    virtual void h51();
    virtual void h52();
    virtual void h53();
    virtual void h54();
    virtual void h55();
    virtual void h56();
    virtual void h57();
    virtual void h58();
    virtual void h59();
    virtual void h60();
    virtual TextureManager* GetTextureManager();
};

struct DICommandContext
{
    void* pR2D;
    HAL*  pHAL;
};

__declspec(align(16)) struct Cxform
{
    float M[2][4];
};

namespace Alg
{
    template<typename T> inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
    template<typename T> inline const T Max(const T a, const T b) { return (b < a) ? a : b; }
    template<typename T> inline const T Clamp(const T v, const T minVal, const T maxVal)
    { return Max<T>(minVal, Min<T>(v, maxVal)); }
}

class DrawableImage
{
public:
    char pad[0x48];
    bool Transparent;
    bool IsTransparent() const { return Transparent; }
};

struct DICommand_ColorTransform
{
    virtual ~DICommand_ColorTransform();
    DrawableImage*  pImage;
    DrawableImage*  pSource;
    Rect<SInt32>    SourceRect;
    Point<SInt32>   DestPoint;
    Cxform          Cx;

    bool CalculateDestClippedRect(const ImageSize& srcSize, const ImageSize& destSize, const Rect<SInt32>& srcRect,
                                  Rect<SInt32>& dstClippedRect, Point<SInt32>& delta) const
    {
        delta = DestPoint - srcRect.TopLeft();

        Rect<SInt32> srcImageRect(srcSize);
        Rect<SInt32> dstImageRect(destSize);
        Rect<SInt32> srcClippedRect;

        if (!srcImageRect.IntersectRect(&srcClippedRect, srcRect))
            return false;
        if (!(srcClippedRect + delta).IntersectRect(&dstClippedRect, dstImageRect))
            return false;
        return true;
    }
    bool CalculateDestClippedRect(const ImageData& src, const ImageData& dest, const Rect<SInt32>& srcRect,
                                  Rect<SInt32>& dstClippedRect, Point<SInt32>& delta) const
    {
        return CalculateDestClippedRect(src.GetSize(), dest.GetSize(), srcRect, dstClippedRect, delta);
    }

    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const;
};

void DICommand_ColorTransform::ExecuteSW(DICommandContext& context,
                                         ImageData& dest,
                                         ImageData** psrc) const
{
    const ImageData& src = *psrc[0];
    ImagePlane d, s;
    dest.GetPlane(0, &d);
    src.GetPlane(0, &s);

    Point<SInt32> delta;
    Rect<SInt32> dstClippedRect;

    if (!CalculateDestClippedRect(src, dest, SourceRect, dstClippedRect, delta))
    {
        return;
    }

    Cxform cx = Cx;
    if (!pImage->IsTransparent())
    {
        float falpha = cx.M[0][3] + cx.M[1][3];
        for (int i = 0; i < 3; ++i)
        {
            cx.M[0][i] *= falpha;
            cx.M[1][i] *= falpha;
        }
        cx.M[0][3] = 1.0f;
        cx.M[1][3] = 0.0f;
    }

    ImageSwizzlerContext dstSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);
    ImageSwizzlerContext srcSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &(*psrc[0]));

    SInt32 x, y;
    for (y = dstClippedRect.y1; y < dstClippedRect.y2; y++)
    {
        dstSwiz.CacheScanline(y);
        srcSwiz.CacheScanline(y - delta.y);

        for (x = dstClippedRect.x1; x < dstClippedRect.x2; x++)
        {
            Color sCol = srcSwiz.GetPixelInScanline(x - delta.x);

            if (!pSource->IsTransparent())
                sCol.SetAlpha(255);

            float rgbaM[4] = { ((float)sCol.GetRed()   / 255.0f) * cx.M[0][0],
                               ((float)sCol.GetGreen() / 255.0f) * cx.M[0][1],
                               ((float)sCol.GetBlue()  / 255.0f) * cx.M[0][2],
                               ((float)sCol.GetAlpha() / 255.0f) * cx.M[0][3] };
            Color  dCol(
                (UByte)Alg::Clamp<float>((rgbaM[0] + cx.M[1][0]) * 256.0f, 0, 255),
                (UByte)Alg::Clamp<float>((rgbaM[1] + cx.M[1][1]) * 256.0f, 0, 255),
                (UByte)Alg::Clamp<float>((rgbaM[2] + cx.M[1][2]) * 256.0f, 0, 255),
                (UByte)Alg::Clamp<float>((rgbaM[3] + cx.M[1][3]) * 256.0f, 0, 255));

            if (!pImage->IsTransparent())
                dCol.SetAlpha(255);

            dstSwiz.SetPixelInScanline(x, dCol.ToColor32());
        }
    }
}

}}
}   // namespace ns_Scaleform_Render_DICommand_ColorTransform_ExecuteSW

// @f4 0x1423fc2a0  Scaleform/render/Render_DrawableImage_SW.cpp:212
namespace ns_Scaleform_Render_DICommand_CopyChannel_ExecuteSW {
// src: PC_PDB_2019 0x1423fc2a0 (function name, parameter names)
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

        typedef Size<unsigned int> ImageSize;

        // src: PDB 1.10.155 (struct, the plane of an image: width, height, pitch, data size, data)
        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

            ImageSize GetSize() const { return ImageSize(Width, Height); }

            unsigned int Width, Height;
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
                unsigned int Raw;
            };

            Color() {}
            Color(const Color& c) { SetColor(c); }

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
            unsigned int ToColor32() const { return Raw; }
        };

        struct ImageSwizzlerContext;

        // src: PDB 1.10.155 (class, the swizzler's virtual interface)
        class ImageSwizzler
        {
        public:
            virtual ~ImageSwizzler() {}
            virtual void Initialize(ImageSwizzlerContext&) {}
            virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned int y);
            virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned int x, Color c);
            virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned int x, unsigned int c);
            virtual Color GetPixelInScanline(ImageSwizzlerContext& ctx, unsigned int x);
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
            unsigned int CachedBlockY;
            const int* CachedBlockLine;
            ImagePlane* pPlane;

            void CacheScanline(unsigned int y) { Swizzler.CacheScanline(*this, y); }
            void SetPixelInScanline(unsigned int x, unsigned int c) { Swizzler.SetPixelInScanline(*this, x, c); }
            Color GetPixelInScanline(unsigned int x) { return Swizzler.GetPixelInScanline(*this, x); }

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

        // The library's channel table has no name in the shared map.
        extern unsigned char Scaleform_Render_ChannelIndexMap[9];

        // src: PDB 1.10.155 (the library's channel-to-index mapping, inlined here)
        inline unsigned char MapChannelIndex(DrawableImage::ChannelBits channel)
        {
            if (channel <= DrawableImage::Channel_Alpha)
                return Scaleform_Render_ChannelIndexMap[channel];
            return 0xFF;
        }

        // src: PDB 1.10.155 (class, members pSource, SourceRect, DestPoint; CalculateDestClippedRect)
        class DICommand_SourceRect : public DICommand
        {
        public:
            bool CalculateDestClippedRect(const ImageData& src, const ImageData& dest, const Rect<int>& srcRect,
                                          Rect<int>& dstClippedRect, Point<int>& delta) const
            {
                return CalculateDestClippedRect(src.GetSize(), dest.GetSize(), srcRect, dstClippedRect, delta);
            }

            bool CalculateDestClippedRect(const ImageSize& srcSize, const ImageSize& destSize, const Rect<int>& srcRect,
                                          Rect<int>& dstClippedRect, Point<int>& delta) const
            {
                delta = DestPoint - srcRect.TopLeft();

                Rect<int> srcImageRect(srcSize);
                Rect<int> dstImageRect(destSize);
                Rect<int> srcClippedRect;

                if (!srcImageRect.IntersectRect(&srcClippedRect, srcRect))
                    return false;
                if (!(srcClippedRect + delta).IntersectRect(&dstClippedRect, dstImageRect))
                    return false;
                return true;
            }

            Ptr<DrawableImage> pSource;
            Rect<int> SourceRect;
            Point<int> DestPoint;
        };

        // src: PDB 1.10.155 (class, base DICommand_SourceRect, members SourceChannel and DestChannel)
        class DICommand_CopyChannel : public DICommand_SourceRect
        {
        public:
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const;

            DrawableImage::ChannelBits SourceChannel;
            DrawableImage::ChannelBits DestChannel;
        };

        void DICommand_CopyChannel::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const
        {
            const ImageData& src = *psrc[0];
            ImagePlane d, s;
            dest.GetPlane(0, &d);
            src.GetPlane(0, &s);

            Point<int> delta;
            Rect<int> dstClippedRect;

            if (!CalculateDestClippedRect(src, dest, SourceRect, dstClippedRect, delta))
            {
                return;
            }

            int x, y;
            unsigned char sCI = MapChannelIndex(SourceChannel);
            unsigned char dCI = MapChannelIndex(DestChannel);

            if ((sCI == 0xFF) || (dCI == 0xFF))
                return;

            ImageSwizzlerContext dstSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);
            ImageSwizzlerContext srcSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &(*psrc[0]));

            for (y = dstClippedRect.y1; y < dstClippedRect.y2; y++)
            {
                dstSwiz.CacheScanline(y);
                srcSwiz.CacheScanline(y - delta.y);

                for (x = dstClippedRect.x1; x < dstClippedRect.x2; x++)
                {
                    Color dCol = dstSwiz.GetPixelInScanline(x);
                    Color sCol = srcSwiz.GetPixelInScanline(x - delta.x);

                    unsigned char dChannels[4] = { dCol.GetRed(), dCol.GetGreen(), dCol.GetBlue(), dCol.GetAlpha() };
                    unsigned char sChannels[4] = { sCol.GetRed(), sCol.GetGreen(), sCol.GetBlue(), sCol.GetAlpha() };

                    if (!pSource->IsTransparent())
                        sChannels[3] = 255;

                    dChannels[dCI] = sChannels[sCI];

                    if (!pImage->IsTransparent())
                        dChannels[3] = 255;

                    dCol.SetRGBA(dChannels[0], dChannels[1], dChannels[2], dChannels[3]);

                    dstSwiz.SetPixelInScanline(x, dCol.ToColor32());
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_CopyChannel_ExecuteSW

// @f4 0x1423fc650  Scaleform/render/Render_DrawableImage_SW.cpp:268
namespace ns_Scaleform_Render_DICommand_CopyPixels_ExecuteSW {
// src: PC_PDB_2019 0x1423fc650 (function name, parameter names)
// src: PDB 1.10.155 (class templates, structs, members and layout of the stand-in types; the gaps and virtual slots are named by offset)
namespace Scaleform
{

    namespace Alg
    {
        // src: PDB 1.10.155 (the library's two-type Lerp)
        template <typename Elem, typename Weight>
        inline Elem Lerp(Elem a, Elem b, Weight f)
        {
            return (Elem)((b - a) * f + a);
        }
    }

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
            Rect(const Point<T>& tl, const Size<T>& sz) { SetRect(tl, sz); }

            void SetRect(T left, T top, T right, T bottom)
            {
                x1 = left;
                y1 = top;
                x2 = right;
                y2 = bottom;
            }

            void SetRect(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
            void SetRect(const Size<T>& sz) { SetRect(0, 0, sz.Width, sz.Height); }
            void SetRect(T x, T y, const Size<T>& sz) { SetRect(x, y, x + sz.Width, y + sz.Height); }
            void SetRect(const Point<T>& tl, const Size<T>& sz) { SetRect(tl.x, tl.y, sz); }

            const Rect<T>& operator=(const Rect<T>& r)
            {
                SetRect(r);
                return *this;
            }

            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }

            Point<T> TopLeft() const { return Point<T>(x1, y1); }
            Size<T> GetSize() const { return Size<T>(Width(), Height()); }

            Rect<T>& Offset(T dx, T dy)
            {
                x1 += dx;
                x2 += dx;
                y1 += dy;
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

            unsigned int Width, Height;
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
                unsigned int Raw;
            };

            Color() {}
            Color(const Color& c) { SetColor(c); }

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
            unsigned int ToColor32() const { return Raw; }

            static Color Blend(Color c1, Color c2, float factor);
        };

        struct ImageSwizzlerContext;

        // src: PDB 1.10.155 (class, the swizzler's virtual interface)
        class ImageSwizzler
        {
        public:
            virtual ~ImageSwizzler() {}
            virtual void Initialize(ImageSwizzlerContext&) {}
            virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned int y);
            virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned int x, Color c);
            virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned int x, unsigned int c);
            virtual Color GetPixelInScanline(ImageSwizzlerContext& ctx, unsigned int x);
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
            unsigned int CachedBlockY;
            const int* CachedBlockLine;
            ImagePlane* pPlane;

            void CacheScanline(unsigned int y) { Swizzler.CacheScanline(*this, y); }
            void SetPixelInScanline(unsigned int x, unsigned int c) { Swizzler.SetPixelInScanline(*this, x, c); }
            Color GetPixelInScanline(unsigned int x) { return Swizzler.GetPixelInScanline(*this, x); }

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

        // src: PDB 1.10.155 (class, members pSource, SourceRect, DestPoint; CalculateDestClippedRect)
        class DICommand_SourceRect : public DICommand
        {
        public:
            bool CalculateDestClippedRect(const ImageData& src, const ImageData& dest, const Rect<long>& srcRect,
                                          Rect<long>& dstClippedRect, Point<long>& delta) const
            {
                return CalculateDestClippedRect(src.GetSize(), dest.GetSize(), srcRect, dstClippedRect, delta);
            }

            bool CalculateDestClippedRect(const ImageSize& srcSize, const ImageSize& destSize, const Rect<long>& srcRect,
                                          Rect<long>& dstClippedRect, Point<long>& delta) const
            {
                delta = DestPoint - srcRect.TopLeft();

                Rect<long> srcImageRect(srcSize);
                Rect<long> dstImageRect(destSize);
                Rect<long> srcClippedRect;

                if (!srcImageRect.IntersectRect(&srcClippedRect, srcRect))
                    return false;
                if (!(srcClippedRect + delta).IntersectRect(&dstClippedRect, dstImageRect))
                    return false;
                return true;
            }

            Ptr<DrawableImage> pSource;
            Rect<long> SourceRect;
            Point<long> DestPoint;
        };

        // src: PDB 1.10.155 (class, members pAlphaSource, AlphaPoint and MergeAlpha)
        class DICommand_CopyPixels : public DICommand_SourceRect
        {
        public:
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const;

            Ptr<DrawableImage> pAlphaSource;
            Point<long> AlphaPoint;
            bool MergeAlpha;
        };

        void DICommand_CopyPixels::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const
        {
            ImageData& src = *psrc[0];

            Rect<long> dstClippedRect;
            Point<long> delta, deltaAlpha;
            if (!CalculateDestClippedRect(src, dest, SourceRect, dstClippedRect, delta))
                return;

            bool alphaImage = pAlphaSource.pObject != 0;
            ImageData& alphaSrc = alphaImage ? *psrc[1] : *psrc[0];
            int x, y;
            if (alphaImage)
            {
                if (!CalculateDestClippedRect(alphaSrc, dest, Rect<long>(AlphaPoint, SourceRect.GetSize()), dstClippedRect, deltaAlpha))
                    return;
            }
            else
            {
                deltaAlpha = delta;
            }

            ImageSwizzlerContext dstSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);
            ImageSwizzlerContext srcSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &(*psrc[0]));
            ImageSwizzlerContext alphaSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), alphaImage ? &alphaSrc : &(*psrc[0]));

            for (y = dstClippedRect.y1; y < dstClippedRect.y2; y++)
            {
                dstSwiz.CacheScanline(y);
                srcSwiz.CacheScanline(y - delta.y);
                alphaSwiz.CacheScanline(y - deltaAlpha.y);

                for (x = dstClippedRect.x1; x < dstClippedRect.x2; x++)
                {
                    Color s = srcSwiz.GetPixelInScanline(x - delta.x);

                    if (!pSource->IsTransparent())
                        s.SetAlpha(255);

                    Color alpha = alphaImage ? alphaSwiz.GetPixelInScanline(x - deltaAlpha.x) : s;
                    Color d = dstSwiz.GetPixelInScanline(x);
                    Color final = s;

                    unsigned char alphaIn = s.GetAlpha();
                    long secAlpha = (alphaImage ? (alpha.GetAlpha() + 1) : 256);
                    unsigned char srcAlpha = (unsigned char)((alphaIn * secAlpha) >> 8);
                    unsigned char dstAlpha = d.GetAlpha();
                    unsigned char outAlpha = srcAlpha;
                    if (MergeAlpha)
                    {
                        outAlpha = Alg::Lerp<unsigned char, float>(srcAlpha, 0xFF, dstAlpha / 255.0f);
                    }
                    if (!pImage->IsTransparent())
                    {
                        outAlpha = 255;
                    }

                    final = Color::Blend(d, s, (float)srcAlpha / (float)outAlpha);
                    final.SetAlpha(outAlpha);

                    dstSwiz.SetPixelInScanline(x, final.ToColor32());
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_CopyPixels_ExecuteSW

// @f4 0x1423fd8e0  Scaleform/render/Render_DrawableImage_SW.cpp:559
namespace ns_Scaleform_Render_DICommand_Merge_ExecuteSW {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_SW.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423fd8e0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(UInt32 raw32)                                                ;
    inline Color(UByte red, UByte green, UByte blue, UByte a8=0)              { SetColor(red, green, blue, a8); }
    inline void            SetColor(UByte r, UByte g, UByte b, UByte a=0)      { SetRGBA(r, g, b, a); }
    inline UInt32          ToColor32       () const                 { return Raw; }
    inline void            SetRGB (UByte r, UByte g, UByte b);
    inline void            SetRGBA(UByte r, UByte g, UByte b, UByte a);
    inline UByte           GetAlpha() const        { return Channels.Alpha; }
    inline UByte           GetRed  () const        { return Channels.Red;  }
    inline UByte           GetGreen() const        { return Channels.Green; }
    inline UByte           GetBlue () const        { return Channels.Blue; }
    inline void            SetAlpha(UByte a)       { Channels.Alpha = a; }
    inline void            SetRed  (UByte r)       { Channels.Red   = r; }
    inline void            SetGreen(UByte g)       { Channels.Green = g; }
    inline void            SetBlue (UByte b)       { Channels.Blue  = b; }
};
inline void        Color::SetRGB(UByte r, UByte g, UByte b)
{
    SetRed(r);
    SetGreen(g);
    SetBlue(b);
}
inline void        Color::SetRGBA(UByte r, UByte g, UByte b, UByte a)
{
    SetRGB(r, g, b);
    SetAlpha(a);
}
}}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
    template<class S>
    inline operator Size<S>() const            { return Size<S>((S)Width, (S)Height); }
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
    inline const Point<T>   operator - (const Point<T> &pt) const { return Point<T>(x-pt.x, y-pt.y); }
};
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
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline Rect(const Size<T> &sz)                         { SetRect(sz); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Size<T> &sz)                       { SetRect(0, 0, sz.Width, sz.Height); }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline Point<T> TopLeft() const       { return Point<T>(x1, y1); }
    inline Rect<T>& Offset(T x, T y)              { x1+=x; x2+=x; y1+=y; y2+=y; return *this; }
    inline Rect<T>& Offset(const Point<T> &pt)    { return Offset(pt.x, pt.y); }
    inline bool Intersects(const Rect<T> &r) const;
    inline bool IntersectRect(Rect<T> *pdest, const Rect<T> &r) const;
    inline const Rect<T>    operator +  ( const Point<T> &pt) const   { return Rect<T>(*this).Offset(pt); }
};
template <class T>
inline bool    Rect<T>::Intersects(const Rect<T> &r) const
{
    if ( (y2>=r.y1)&&(r.y2>=y1) )
        if ( (r.x2>=x1)&&(x2>=r.x1) )
            return 1;
    return 0;
}
template <class T>
inline bool    Rect<T>::IntersectRect(Rect<T> *pdest, const Rect<T> &r) const
{
    if (!Intersects(r)) return 0;
    pdest->x1 = (x1>r.x1) ? x1   : r.x1;
    pdest->x2 = (x2>r.x2) ? r.x2 : x2;
    pdest->y1 = (y1>r.y1) ? y1   : r.y1;
    pdest->y2 = (y2>r.y2) ? r.y2 : y2;
    return 1;
}
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class HAL;
class Renderer2D;
}}
namespace Scaleform { namespace Render {
class DepthStencilBuffer;
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
    ImageSize   GetSize() const
    {
        return ImageSize(Width, Height);
    }
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
public:
    void            GetPlane(unsigned index, ImagePlane* pplane) const;
    ImageSize       GetSize() const             { return pPlanes[0].GetSize(); }
};
struct ImageSwizzlerContext;
class ImageSwizzler
{
public:
    virtual ~ImageSwizzler() ;
    virtual void Initialize(ImageSwizzlerContext&) ;
    virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned y);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, Color c);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, UInt32 c);
    virtual Color GetPixelInScanline(ImageSwizzlerContext& ctx,unsigned x);
};
struct ImageSwizzlerContext
{
    ImageSwizzlerContext(ImageSwizzler& swizzler, ImageData *d) :
        Swizzler(swizzler), pCurrentScanline(0), pImage(d), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
    {
        Swizzler.Initialize(*this);
    }
    ImageSwizzler&  Swizzler;
    UByte *         pCurrentScanline;
    ImageData *     pImage;
    unsigned        CachedBlockY;
    const int *     CachedBlockLine;
    ImagePlane *    pPlane;
    void CacheScanline(unsigned y)                  { Swizzler.CacheScanline(*this, y); }
    void SetPixelInScanline(unsigned x, UInt32 c)   { Swizzler.SetPixelInScanline(*this, x, c); }
    Color GetPixelInScanline(unsigned x)            { return Swizzler.GetPixelInScanline(*this, x); }
};
class ImageBase;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class DepthStencilSurface : public RefCountBase<DepthStencilSurface, StatRender_TextureManager_Mem>, public ListNode<DepthStencilSurface>
{
};
class ImageUpdateSync
{
};
class MemoryManager ;
class TextureManager : public RefCountBase<TextureManager, StatRender_TextureManager_Mem>,
                       public ImageUpdateSync
{
public:
    virtual Texture*        CreateTexture(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size,
                                          unsigned use, ImageBase* pimage = 0,
                                          MemoryManager* mmanager = 0) = 0;
    virtual unsigned        GetTextureFormatSupport() const ;
    virtual unsigned        GetTextureUseCaps(ImageFormat format) = 0;
    virtual bool            IsNonPow2Supported(ImageFormat, UInt16) ;
    virtual DepthStencilSurface* CreateDepthStencilSurface(const ImageSize& size,
                                                           MemoryManager* manager = 0) = 0;
    virtual DepthStencilBuffer* CreateDSBuffer(const ImageSize& size,
                                               MemoryManager* manager = 0);
    virtual bool             CanCreateTextureCurrentThread() const ;
    virtual void             ProcessQueues();
    virtual void             BeginFrame();
    virtual void             EndFrame();
    virtual void             BeginScene()    ;
    virtual void             EndScene()      ;
    virtual ImageFormat      GetDrawableImageFormat() const ;
    virtual bool             IsDrawableImageFormat(ImageFormat format) const ;
    virtual ImageSwizzler&   GetImageSwizzler() const;
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
}}
namespace Scaleform { namespace Render {
template<class C>
class StrideArray
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
}
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
}}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
}}
namespace Scaleform { namespace Render {
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
};
class RenderTarget : public RenderBuffer
{
};
class RenderBufferManager : public RefCountBase<RenderBufferManager, StatRender_TextureManager_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    bool                    IsTransparent() const  { return Transparent; }
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    unsigned           DrawableImageState;
    bool                        Transparent;
};
}}
namespace Scaleform { namespace Render {
struct DICommandContext
{
    Renderer2D*     pR2D;
    Render::HAL*    pHAL;
};
struct DICommand
{
protected:
    Ptr<DrawableImage> pImage;
};
struct DICommand_SourceRect : public DICommand
{
    Ptr<DrawableImage>  pSource;
    Rect<SInt32>        SourceRect;
    Point<SInt32>       DestPoint;
    bool CalculateDestClippedRect( const ImageData &src, const ImageData &dest, const Rect<SInt32>& srcRect,
        Rect<SInt32> &dstClippedRect, Point<SInt32> &delta ) const
    {
        return CalculateDestClippedRect(src.GetSize(), dest.GetSize(), srcRect, dstClippedRect, delta);
    }
    bool CalculateDestClippedRect( const ImageSize &src, const ImageSize &dest, const Rect<SInt32>& srcRect,
        Rect<SInt32> &dstClippedRect, Point<SInt32> &delta ) const;
};
template<class D>
struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
};
struct DICommand_Merge : public DICommand_SourceRectImpl<DICommand_Merge>
{
    unsigned RedMultiplier;
    unsigned GreenMultiplier;
    unsigned BlueMultiplier;
    unsigned AlphaMultiplier;
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src = 0) const;
};
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
struct PrimitiveFillData
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class RenderQueueItem
{
public:
    class Interface
    {
    };
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
};
class ComplexMesh : public MeshBase
{
};
class MaskPrimitive : public RefCountBase<MaskPrimitive, StatRender_RenderPipeline_Mem>,
                      public RenderQueueItem::Interface
{
};
class CacheablePrimitive : public RefCountBase<CacheablePrimitive, StatRender_RenderPipeline_Mem>,
                           public RenderQueueItem::Interface
{
};
class FilterPrimitive : public CacheablePrimitive
{
};
class BlendPrimitive : public CacheablePrimitive
{
};
}}
namespace Scaleform { namespace Render {
class BundleIterator;
}}
namespace Scaleform { namespace Render {
enum EventType
{
    Event_InitHAL,
    Event_Frame,
    Event_Scene,
    Event_BeginScene,
    Event_Display,
    Event_Clear,
    Event_Mask,
    Event_PopMask,
    Event_MaskClear,
    Event_DrawPrimitive,
    Event_DrawComplex,
    Event_RenderTarget,
    Event_Filter,
    Event_ApplyBlend,
    Event_ApplyDepthStencil,
    Event_DrawableImage,
    Event_DICxform,
    Event_DICompare,
    Event_DICopyPixels,
    Event_DIMerge,
    Event_DIPaletteMap,
    Event_DIThreshold,
    Event_DICopyback,
    Event_Count
};
class RenderEvent
{
};
}}
namespace Scaleform { namespace Render {
enum DisplayPass
{
    Display_Prepass =   0x0001,
    Display_Final   =   0x0002,
    Display_All     =   0x0003
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
struct HALInitParams
{
};
class BeginDisplayData : public ListNode<BeginDisplayData>
{
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
public:
    struct Stats
    {
    };
protected:
    virtual bool initHAL(const HALInitParams& params);
    virtual void initMatrices();
    virtual bool shutdownHAL();
public:
    virtual bool        IsInitialized() const ;
    virtual bool        BeginFrame();
    virtual void        EndFrame();
    virtual void        FinishFrame();
    virtual void        Flush();
    virtual bool        BeginScene();
    virtual bool        EndScene();
    virtual void        beginDisplay(BeginDisplayData* data);
    virtual void        endDisplay();
    virtual void        SetUserMatrix(const Matrix& m) ;
    virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D) ;
    virtual void        CalcHWViewMatrix(unsigned vpFlags, Matrix* pmatrix, const Rect<int>& viewRect, int dx, int dy);
    virtual Matrix2F    GetOrientationMatrix() const ;
    virtual void        updateViewport() = 0;
    virtual void        clearSolidRectangle(const Rect<int>& r, Color color, bool blend) = 0;
    virtual RenderBufferManager* GetRenderBufferManager() const ;
    virtual RenderTarget* GetDefaultRenderTarget();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil) = 0;
    virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;
    virtual bool    SetRenderTarget(RenderTarget* target, bool setState = 1) = 0;
    virtual void    PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = 0) = 0;
    virtual void    PopRenderTarget(unsigned flags = 0) = 0;
    virtual bool    createDefaultRenderBuffer() = 0;
    virtual void    destroyRenderBuffers();
    virtual PrimitiveFill*  CreatePrimitiveFill(const PrimitiveFillData& data);
    virtual bool        IsPrepassRequired() const ;
    virtual void        SetDisplayPass(DisplayPass pass) ;
    virtual DisplayPass GetDisplayPass() const ;
    virtual void        DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
    virtual void        Draw(const RenderQueueItem& item);
    virtual void        DrawProcessedPrimitive(Primitive* pprimitive,
                                               PrimitiveBatch* pstart, PrimitiveBatch *pend) = 0;
    virtual void        DrawProcessedComplexMeshes(ComplexMesh* p,
                                                   const StrideArray<HMatrix> &matrices) = 0;
    virtual void        PushMask_BeginSubmit(MaskPrimitive* primitive);
    virtual void        EndMaskSubmit();
    virtual void        PopMask();
    virtual void          PushBlendMode(BlendPrimitive* prim);
    virtual void          PopBlendMode();
    virtual void          applyBlendModeEnable(bool enabled);
protected:
    virtual void          applyBlendModeImpl(BlendMode mode, bool sourceAc = false, bool forceAc = false) = 0;
    virtual void          applyBlendModeEnableImpl(bool enabled) ;
    virtual bool          shouldRenderTargetBlend(const BlendPrimitive*) const ;
public:
    enum RasterModeType
    {
        RasterMode_Solid,
        RasterMode_Wireframe,
        RasterMode_Point,
        RasterMode_Count,
        RasterMode_Default = RasterMode_Solid
    };
    virtual bool IsRasterModeSupported(RasterModeType mode) const   ;
public:
    virtual void        PrepareCacheable(CacheablePrimitive*, bool unprepare);
    struct FilterStackEntry;
    virtual void        PushFilters(FilterPrimitive*);
    virtual void        PopFilters();
    virtual void        drawUncachedFilter(const FilterStackEntry&)  ;
    virtual void        drawCachedFilter(FilterPrimitive*)           ;
    virtual unsigned    DrawableCommandGetFlags(const DICommand* pcmd) const;
    virtual void        DrawableCxform( Texture** tex, const Matrix2F* texgen, const Cxform* cx);
    virtual void        DrawableCompare( Texture** tex, const Matrix2F* texgen);
    virtual void        DrawableCopyChannel( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul );
    virtual void        DrawableMerge( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul );
    virtual void        DrawableCopyPixels( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                            bool mergeAlpha, bool destAlpha );
    virtual void        DrawablePaletteMap( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                            unsigned channelMask, const UInt32* values);
    virtual void        DrawableCopyback( Render::Texture* tex, const Matrix2F& mvp, const Matrix2F& texgen, unsigned flagMask = 0xFFFFFFFF );
    virtual void        GetStats(Stats* pstats, bool clear = true);
    virtual RenderEvent& GetEvent(EventType);
    virtual TextureManager*           GetTextureManager() const = 0;
};
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x1423fb700
bool DICommand_SourceRect::CalculateDestClippedRect( const ImageSize &srcSize, const ImageSize &destSize, const Rect<SInt32>& srcRect,
                                                            Rect<SInt32>& dstClippedRect, Point<SInt32>& delta ) const
{
    delta = DestPoint - srcRect.TopLeft();
    Rect<SInt32> srcImageRect(srcSize);
    Rect<SInt32> dstImageRect(destSize);
    Rect<SInt32> srcClippedRect;
    if (!srcImageRect.IntersectRect(&srcClippedRect, srcRect))
        return false;
    if (!(srcClippedRect + delta).IntersectRect(&dstClippedRect, dstImageRect))
        return false;
    return true;
}
void DICommand_Merge::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const
{
	const ImageData& src = *psrc[0];
	ImagePlane d, s;
	dest.GetPlane(0, &d);
	src.GetPlane(0, &s);
	Point<SInt32> delta;
	Rect<SInt32> dstClippedRect;
	if(!CalculateDestClippedRect(src, dest, SourceRect, dstClippedRect, delta))
	{
		return;
	}
	ImageSwizzlerContext dstSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);
	ImageSwizzlerContext srcSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &(*psrc[0]));
	SInt32 x, y, channel;
	for (y = dstClippedRect.y1; y < dstClippedRect.y2; y++)
	{
		dstSwiz.CacheScanline(y);
		srcSwiz.CacheScanline(y - delta.y);
		for (x = dstClippedRect.x1; x < dstClippedRect.x2; x++)
		{
			Color dCol = dstSwiz.GetPixelInScanline(x);
			Color sCol = srcSwiz.GetPixelInScanline(x - delta.x);
			UInt32 factors[4] = { RedMultiplier, GreenMultiplier, BlueMultiplier, AlphaMultiplier };
			UInt32 sChan[4] = { sCol.GetRed(), sCol.GetGreen(), sCol.GetBlue(), sCol.GetAlpha() };
			UInt32 dChan[4] = { dCol.GetRed(), dCol.GetGreen(), dCol.GetBlue(), dCol.GetAlpha() };
			UByte bChan[4];
			if (!pSource->IsTransparent())
				sChan[3] = 255;
			if (!pImage->IsTransparent())
				dChan[3] = 255;
			for(channel = 0; channel < 4; channel++)
			{
				bChan[channel] = (UByte)((sChan[channel] * factors[channel] + dChan[channel] * (256 - factors[channel])) >> 8);
			}
			if (!pImage->IsTransparent())
				bChan[3] = 255;
			Color blendedCol(bChan[0], bChan[1], bChan[2], bChan[3]);
			dstSwiz.SetPixelInScanline(x, blendedCol.ToColor32());
		}
	}
}
}}
}   // namespace ns_Scaleform_Render_DICommand_Merge_ExecuteSW

// @f4 0x1423fdcb0  Scaleform/render/Render_DrawableImage_SW.cpp:612
namespace ns_Scaleform_Render_DICommand_Noise_ExecuteSW {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_SW.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423fdcb0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
    inline UInt32          ToColor32       () const                 { return Raw; }
    inline void            SetRGBFloat  (float r, float g, float b);
    inline void            SetRGBAFloat (float r, float g, float b, float a);
    inline void            SetAlphaFloat(float a);
    inline void            SetAlpha(UByte a)       { Channels.Alpha = a; }
    inline void            SetRed  (UByte r)       { Channels.Red   = r; }
    inline void            SetGreen(UByte g)       { Channels.Green = g; }
    inline void            SetBlue (UByte b)       { Channels.Blue  = b; }
};
inline void        Color::SetRGBAFloat(float r, float g, float b, float a)
{
    SetRGBFloat(r,g,b);
    SetAlphaFloat(a);
}
inline void        Color::SetRGBFloat(float r, float g, float b)
{
    SetRed  ( UByte(r*255) );
    SetGreen( UByte(g*255) );
    SetBlue ( UByte(b*255) );
}
inline void        Color::SetAlphaFloat(float a)
{
    SetAlpha( UByte(a*255) );
}
}}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class HAL;
class Renderer2D;
}}
namespace Scaleform { namespace Render {
class DepthStencilBuffer;
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
struct ImagePlane
{
    UInt32      Width, Height;
    ImageSize   GetSize() const
    {
        return ImageSize(Width, Height);
    }
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
public:
    ImageSize       GetSize() const             { return pPlanes[0].GetSize(); }
};
struct ImageSwizzlerContext;
class ImageSwizzler
{
public:
    virtual ~ImageSwizzler() ;
    virtual void Initialize(ImageSwizzlerContext&) ;
    virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned y);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, UInt32 c);
};
struct ImageSwizzlerContext
{
    ImageSwizzlerContext(ImageSwizzler& swizzler, ImageData *d) :
        Swizzler(swizzler), pCurrentScanline(0), pImage(d), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
    {
        Swizzler.Initialize(*this);
    }
    ImageSwizzler&  Swizzler;
    UByte *         pCurrentScanline;
    ImageData *     pImage;
    unsigned        CachedBlockY;
    const int *     CachedBlockLine;
    ImagePlane *    pPlane;
    void CacheScanline(unsigned y)                  { Swizzler.CacheScanline(*this, y); }
    void SetPixelInScanline(unsigned x, UInt32 c)   { Swizzler.SetPixelInScanline(*this, x, c); }
};
class ImageBase;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class DepthStencilSurface : public RefCountBase<DepthStencilSurface, StatRender_TextureManager_Mem>, public ListNode<DepthStencilSurface>
{
};
class ImageUpdateSync
{
};
class MemoryManager ;
class TextureManager : public RefCountBase<TextureManager, StatRender_TextureManager_Mem>,
                       public ImageUpdateSync
{
public:
    virtual Texture*        CreateTexture(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size,
                                          unsigned use, ImageBase* pimage = 0,
                                          MemoryManager* mmanager = 0) = 0;
    virtual unsigned        GetTextureFormatSupport() const ;
    virtual unsigned        GetTextureUseCaps(ImageFormat format) = 0;
    virtual bool            IsNonPow2Supported(ImageFormat, UInt16) ;
    virtual DepthStencilSurface* CreateDepthStencilSurface(const ImageSize& size,
                                                           MemoryManager* manager = 0) = 0;
    virtual DepthStencilBuffer* CreateDSBuffer(const ImageSize& size,
                                               MemoryManager* manager = 0);
    virtual bool             CanCreateTextureCurrentThread() const ;
    virtual void             ProcessQueues();
    virtual void             BeginFrame();
    virtual void             EndFrame();
    virtual void             BeginScene()    ;
    virtual void             EndScene()      ;
    virtual ImageFormat      GetDrawableImageFormat() const ;
    virtual bool             IsDrawableImageFormat(ImageFormat format) const ;
    virtual ImageSwizzler&   GetImageSwizzler() const;
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
}}
namespace Scaleform { namespace Render {
template<class C>
class StrideArray
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
}
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
}}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
}}
namespace Scaleform { namespace Render {
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
};
class RenderTarget : public RenderBuffer
{
};
class RenderBufferManager : public RefCountBase<RenderBufferManager, StatRender_TextureManager_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    bool                    IsTransparent() const  { return Transparent; }
    enum ChannelBits
    {
        Channel_Red     = 1,
        Channel_Green   = 2,
        Channel_Blue    = 4,
        Channel_Alpha   = 8,
        Channel_RGB     = Channel_Red | Channel_Green | Channel_Blue
    };
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    unsigned           DrawableImageState;
    bool                        Transparent;
};
}}
namespace Scaleform { namespace Render {
struct DICommandContext
{
    Renderer2D*     pR2D;
    Render::HAL*    pHAL;
};
struct DICommand
{
protected:
    Ptr<DrawableImage> pImage;
};
template <class D, class B = DICommand>
struct DICommandImpl : public B
{
};
struct DICommand_SourceRect : public DICommand
{
};
template<class D>
struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
};
struct DICommand_Noise : public DICommandImpl<DICommand_Noise>
{
    unsigned RandomSeed;
    unsigned Low;
    unsigned High;
    unsigned ChannelMask;
    bool     GrayScale;
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest,
        ImageData** psrc = 0) const;
};
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
struct PrimitiveFillData
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class RenderQueueItem
{
public:
    class Interface
    {
    };
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
};
class ComplexMesh : public MeshBase
{
};
class MaskPrimitive : public RefCountBase<MaskPrimitive, StatRender_RenderPipeline_Mem>,
                      public RenderQueueItem::Interface
{
};
class CacheablePrimitive : public RefCountBase<CacheablePrimitive, StatRender_RenderPipeline_Mem>,
                           public RenderQueueItem::Interface
{
};
class FilterPrimitive : public CacheablePrimitive
{
};
class BlendPrimitive : public CacheablePrimitive
{
};
}}
namespace Scaleform { namespace Render {
class BundleIterator;
}}
namespace Scaleform { namespace Render {
enum EventType
{
    Event_InitHAL,
    Event_Frame,
    Event_Scene,
    Event_BeginScene,
    Event_Display,
    Event_Clear,
    Event_Mask,
    Event_PopMask,
    Event_MaskClear,
    Event_DrawPrimitive,
    Event_DrawComplex,
    Event_RenderTarget,
    Event_Filter,
    Event_ApplyBlend,
    Event_ApplyDepthStencil,
    Event_DrawableImage,
    Event_DICxform,
    Event_DICompare,
    Event_DICopyPixels,
    Event_DIMerge,
    Event_DIPaletteMap,
    Event_DIThreshold,
    Event_DICopyback,
    Event_Count
};
class RenderEvent
{
};
}}
namespace Scaleform { namespace Render {
enum DisplayPass
{
    Display_Prepass =   0x0001,
    Display_Final   =   0x0002,
    Display_All     =   0x0003
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
struct HALInitParams
{
};
class BeginDisplayData : public ListNode<BeginDisplayData>
{
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
public:
    struct Stats
    {
    };
protected:
    virtual bool initHAL(const HALInitParams& params);
    virtual void initMatrices();
    virtual bool shutdownHAL();
public:
    virtual bool        IsInitialized() const ;
    virtual bool        BeginFrame();
    virtual void        EndFrame();
    virtual void        FinishFrame();
    virtual void        Flush();
    virtual bool        BeginScene();
    virtual bool        EndScene();
    virtual void        beginDisplay(BeginDisplayData* data);
    virtual void        endDisplay();
    virtual void        SetUserMatrix(const Matrix& m) ;
    virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D) ;
    virtual void        CalcHWViewMatrix(unsigned vpFlags, Matrix* pmatrix, const Rect<int>& viewRect, int dx, int dy);
    virtual Matrix2F    GetOrientationMatrix() const ;
    virtual void        updateViewport() = 0;
    virtual void        clearSolidRectangle(const Rect<int>& r, Color color, bool blend) = 0;
    virtual RenderBufferManager* GetRenderBufferManager() const ;
    virtual RenderTarget* GetDefaultRenderTarget();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil) = 0;
    virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;
    virtual bool    SetRenderTarget(RenderTarget* target, bool setState = 1) = 0;
    virtual void    PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = 0) = 0;
    virtual void    PopRenderTarget(unsigned flags = 0) = 0;
    virtual bool    createDefaultRenderBuffer() = 0;
    virtual void    destroyRenderBuffers();
    virtual PrimitiveFill*  CreatePrimitiveFill(const PrimitiveFillData& data);
    virtual bool        IsPrepassRequired() const ;
    virtual void        SetDisplayPass(DisplayPass pass) ;
    virtual DisplayPass GetDisplayPass() const ;
    virtual void        DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
    virtual void        Draw(const RenderQueueItem& item);
    virtual void        DrawProcessedPrimitive(Primitive* pprimitive,
                                               PrimitiveBatch* pstart, PrimitiveBatch *pend) = 0;
    virtual void        DrawProcessedComplexMeshes(ComplexMesh* p,
                                                   const StrideArray<HMatrix> &matrices) = 0;
    virtual void        PushMask_BeginSubmit(MaskPrimitive* primitive);
    virtual void        EndMaskSubmit();
    virtual void        PopMask();
    virtual void          PushBlendMode(BlendPrimitive* prim);
    virtual void          PopBlendMode();
    virtual void          applyBlendModeEnable(bool enabled);
protected:
    virtual void          applyBlendModeImpl(BlendMode mode, bool sourceAc = false, bool forceAc = false) = 0;
    virtual void          applyBlendModeEnableImpl(bool enabled) ;
    virtual bool          shouldRenderTargetBlend(const BlendPrimitive*) const ;
public:
    enum RasterModeType
    {
        RasterMode_Solid,
        RasterMode_Wireframe,
        RasterMode_Point,
        RasterMode_Count,
        RasterMode_Default = RasterMode_Solid
    };
    virtual bool IsRasterModeSupported(RasterModeType mode) const   ;
public:
    virtual void        PrepareCacheable(CacheablePrimitive*, bool unprepare);
    struct FilterStackEntry;
    virtual void        PushFilters(FilterPrimitive*);
    virtual void        PopFilters();
    virtual void        drawUncachedFilter(const FilterStackEntry&)  ;
    virtual void        drawCachedFilter(FilterPrimitive*)           ;
    virtual unsigned    DrawableCommandGetFlags(const DICommand* pcmd) const;
    virtual void        DrawableCxform( Texture** tex, const Matrix2F* texgen, const Cxform* cx);
    virtual void        DrawableCompare( Texture** tex, const Matrix2F* texgen);
    virtual void        DrawableCopyChannel( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul );
    virtual void        DrawableMerge( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul );
    virtual void        DrawableCopyPixels( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                            bool mergeAlpha, bool destAlpha );
    virtual void        DrawablePaletteMap( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                            unsigned channelMask, const UInt32* values);
    virtual void        DrawableCopyback( Render::Texture* tex, const Matrix2F& mvp, const Matrix2F& texgen, unsigned flagMask = 0xFFFFFFFF );
    virtual void        GetStats(Stats* pstats, bool clear = true);
    virtual RenderEvent& GetEvent(EventType);
    virtual TextureManager*           GetTextureManager() const = 0;
};
}}
namespace Scaleform { namespace Alg {
class Random
{
public:
    enum RandomConstants {
        Random_SeedCount = 8
    };
    class Generator
    {
    public:
        UInt32  Q[Random_SeedCount];
        UInt32  C;
    public:
        Generator();
        void    SeedRandom(UInt32 seed);
        float   GetUnitFloat();
    };
};
}}
namespace Scaleform { namespace Render {
void DICommand_Noise::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData**) const
{
    Alg::Random::Generator rng;
    rng.SeedRandom(RandomSeed);
	ImageSwizzlerContext dstSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);
    for (unsigned x = 0; x < dest.GetSize().Width; ++x)
    {
        for (unsigned y = 0; y < dest.GetSize().Height; ++y)
        {
            dstSwiz.CacheScanline(y);
            Color c(0);
            if ( GrayScale )
            {
                float val = rng.GetUnitFloat();
                c.SetRGBAFloat(val, val, val, ChannelMask & DrawableImage::Channel_Alpha ? rng.GetUnitFloat() : 1.0f);
            }
            else
            {
                if ( ChannelMask & DrawableImage::Channel_Red )
                    c.SetRed((UByte)(rng.GetUnitFloat()*255));
                if ( ChannelMask & DrawableImage::Channel_Green )
                    c.SetGreen((UByte)(rng.GetUnitFloat()*255));
                if ( ChannelMask & DrawableImage::Channel_Blue )
                    c.SetBlue((UByte)(rng.GetUnitFloat()*255));
                if ( ChannelMask & DrawableImage::Channel_Alpha )
                    c.SetAlpha((UByte)(rng.GetUnitFloat()*255));
                else
                    c.SetAlpha(255);
            }
			if (!pImage->IsTransparent())
				c.SetAlpha(255);
            dstSwiz.SetPixelInScanline(x, c.ToColor32());
        }
    }
}
}}
}   // namespace ns_Scaleform_Render_DICommand_Noise_ExecuteSW

// @f4 0x1423fdee0  Scaleform/render/Render_DrawableImage_SW.cpp:653
namespace ns_Scaleform_Render_DICommand_PaletteMap_ExecuteSW {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_SW.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423fdee0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
    inline UInt32          ToColor32       () const                 { return Raw; }
    inline void            GetRGB (UByte *pr, UByte *pg, UByte *pb) const;
    inline void            GetRGBA(UByte *pr, UByte *pg, UByte *pb, UByte *pa) const;
    inline UByte           GetAlpha() const        { return Channels.Alpha; }
    inline UByte           GetRed  () const        { return Channels.Red;  }
    inline UByte           GetGreen() const        { return Channels.Green; }
    inline UByte           GetBlue () const        { return Channels.Blue; }
    inline void            SetAlpha(UByte a)       { Channels.Alpha = a; }
};
inline void        Color::GetRGB(UByte *pr, UByte *pg, UByte *pb) const
{
    *pr = GetRed();
    *pg = GetGreen();
    *pb = GetBlue();
}
inline void        Color::GetRGBA(UByte *pr, UByte *pg, UByte *pb, UByte *pa) const
{
    GetRGB(pr, pg, pb);
    *pa = GetAlpha();
}
}}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
    template<class S>
    inline operator Size<S>() const            { return Size<S>((S)Width, (S)Height); }
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
    inline const Point<T>   operator - (const Point<T> &pt) const { return Point<T>(x-pt.x, y-pt.y); }
};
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
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline Rect(const Size<T> &sz)                         { SetRect(sz); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Size<T> &sz)                       { SetRect(0, 0, sz.Width, sz.Height); }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline Point<T> TopLeft() const       { return Point<T>(x1, y1); }
    inline Rect<T>& Offset(T x, T y)              { x1+=x; x2+=x; y1+=y; y2+=y; return *this; }
    inline Rect<T>& Offset(const Point<T> &pt)    { return Offset(pt.x, pt.y); }
    inline bool Intersects(const Rect<T> &r) const;
    inline bool IntersectRect(Rect<T> *pdest, const Rect<T> &r) const;
    inline const Rect<T>    operator +  ( const Point<T> &pt) const   { return Rect<T>(*this).Offset(pt); }
};
template <class T>
inline bool    Rect<T>::Intersects(const Rect<T> &r) const
{
    if ( (y2>=r.y1)&&(r.y2>=y1) )
        if ( (r.x2>=x1)&&(x2>=r.x1) )
            return 1;
    return 0;
}
template <class T>
inline bool    Rect<T>::IntersectRect(Rect<T> *pdest, const Rect<T> &r) const
{
    if (!Intersects(r)) return 0;
    pdest->x1 = (x1>r.x1) ? x1   : r.x1;
    pdest->x2 = (x2>r.x2) ? r.x2 : x2;
    pdest->y1 = (y1>r.y1) ? y1   : r.y1;
    pdest->y2 = (y2>r.y2) ? r.y2 : y2;
    return 1;
}
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class HAL;
class Renderer2D;
}}
namespace Scaleform { namespace Render {
class DepthStencilBuffer;
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
    ImageSize   GetSize() const
    {
        return ImageSize(Width, Height);
    }
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
public:
    void            GetPlane(unsigned index, ImagePlane* pplane) const;
    ImageSize       GetSize() const             { return pPlanes[0].GetSize(); }
};
struct ImageSwizzlerContext;
class ImageSwizzler
{
public:
    virtual ~ImageSwizzler() ;
    virtual void Initialize(ImageSwizzlerContext&) ;
    virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned y);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, Color c);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, UInt32 c);
    virtual Color GetPixelInScanline(ImageSwizzlerContext& ctx,unsigned x);
};
struct ImageSwizzlerContext
{
    ImageSwizzlerContext(ImageSwizzler& swizzler, ImageData *d) :
        Swizzler(swizzler), pCurrentScanline(0), pImage(d), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
    {
        Swizzler.Initialize(*this);
    }
    ImageSwizzler&  Swizzler;
    UByte *         pCurrentScanline;
    ImageData *     pImage;
    unsigned        CachedBlockY;
    const int *     CachedBlockLine;
    ImagePlane *    pPlane;
    void CacheScanline(unsigned y)                  { Swizzler.CacheScanline(*this, y); }
    void SetPixelInScanline(unsigned x, UInt32 c)   { Swizzler.SetPixelInScanline(*this, x, c); }
    Color GetPixelInScanline(unsigned x)            { return Swizzler.GetPixelInScanline(*this, x); }
};
class ImageBase;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class DepthStencilSurface : public RefCountBase<DepthStencilSurface, StatRender_TextureManager_Mem>, public ListNode<DepthStencilSurface>
{
};
class ImageUpdateSync
{
};
class MemoryManager ;
class TextureManager : public RefCountBase<TextureManager, StatRender_TextureManager_Mem>,
                       public ImageUpdateSync
{
public:
    virtual Texture*        CreateTexture(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size,
                                          unsigned use, ImageBase* pimage = 0,
                                          MemoryManager* mmanager = 0) = 0;
    virtual unsigned        GetTextureFormatSupport() const ;
    virtual unsigned        GetTextureUseCaps(ImageFormat format) = 0;
    virtual bool            IsNonPow2Supported(ImageFormat, UInt16) ;
    virtual DepthStencilSurface* CreateDepthStencilSurface(const ImageSize& size,
                                                           MemoryManager* manager = 0) = 0;
    virtual DepthStencilBuffer* CreateDSBuffer(const ImageSize& size,
                                               MemoryManager* manager = 0);
    virtual bool             CanCreateTextureCurrentThread() const ;
    virtual void             ProcessQueues();
    virtual void             BeginFrame();
    virtual void             EndFrame();
    virtual void             BeginScene()    ;
    virtual void             EndScene()      ;
    virtual ImageFormat      GetDrawableImageFormat() const ;
    virtual bool             IsDrawableImageFormat(ImageFormat format) const ;
    virtual ImageSwizzler&   GetImageSwizzler() const;
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
}}
namespace Scaleform { namespace Render {
template<class C>
class StrideArray
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
}
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
}}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
}}
namespace Scaleform { namespace Render {
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
};
class RenderTarget : public RenderBuffer
{
};
class RenderBufferManager : public RefCountBase<RenderBufferManager, StatRender_TextureManager_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    bool                    IsTransparent() const  { return Transparent; }
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    unsigned           DrawableImageState;
    bool                        Transparent;
};
}}
namespace Scaleform { namespace Render {
struct DICommandContext
{
    Renderer2D*     pR2D;
    Render::HAL*    pHAL;
};
struct DICommand
{
protected:
    Ptr<DrawableImage> pImage;
};
template <class D, class B = DICommand>
struct DICommandImpl : public B
{
};
struct DICommand_SourceRect : public DICommand
{
    Ptr<DrawableImage>  pSource;
    Rect<SInt32>        SourceRect;
    Point<SInt32>       DestPoint;
    bool CalculateDestClippedRect( const ImageData &src, const ImageData &dest, const Rect<SInt32>& srcRect,
        Rect<SInt32> &dstClippedRect, Point<SInt32> &delta ) const
    {
        return CalculateDestClippedRect(src.GetSize(), dest.GetSize(), srcRect, dstClippedRect, delta);
    }
    bool CalculateDestClippedRect( const ImageSize &src, const ImageSize &dest, const Rect<SInt32>& srcRect,
        Rect<SInt32> &dstClippedRect, Point<SInt32> &delta ) const;
};
template<class D>
struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
};
struct DICommand_PaletteMap : public DICommand_SourceRectImpl<DICommand_PaletteMap>
{
    static const unsigned ChannelSize = 256 * sizeof(UInt32);
    UInt32* Channels;
    unsigned ChannelMask;
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src = 0) const;
};
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
struct PrimitiveFillData
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class RenderQueueItem
{
public:
    class Interface
    {
    };
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
};
class ComplexMesh : public MeshBase
{
};
class MaskPrimitive : public RefCountBase<MaskPrimitive, StatRender_RenderPipeline_Mem>,
                      public RenderQueueItem::Interface
{
};
class CacheablePrimitive : public RefCountBase<CacheablePrimitive, StatRender_RenderPipeline_Mem>,
                           public RenderQueueItem::Interface
{
};
class FilterPrimitive : public CacheablePrimitive
{
};
class BlendPrimitive : public CacheablePrimitive
{
};
}}
namespace Scaleform { namespace Render {
class BundleIterator;
}}
namespace Scaleform { namespace Render {
enum EventType
{
    Event_InitHAL,
    Event_Frame,
    Event_Scene,
    Event_BeginScene,
    Event_Display,
    Event_Clear,
    Event_Mask,
    Event_PopMask,
    Event_MaskClear,
    Event_DrawPrimitive,
    Event_DrawComplex,
    Event_RenderTarget,
    Event_Filter,
    Event_ApplyBlend,
    Event_ApplyDepthStencil,
    Event_DrawableImage,
    Event_DICxform,
    Event_DICompare,
    Event_DICopyPixels,
    Event_DIMerge,
    Event_DIPaletteMap,
    Event_DIThreshold,
    Event_DICopyback,
    Event_Count
};
class RenderEvent
{
};
}}
namespace Scaleform { namespace Render {
enum DisplayPass
{
    Display_Prepass =   0x0001,
    Display_Final   =   0x0002,
    Display_All     =   0x0003
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
struct HALInitParams
{
};
class BeginDisplayData : public ListNode<BeginDisplayData>
{
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
public:
    struct Stats
    {
    };
protected:
    virtual bool initHAL(const HALInitParams& params);
    virtual void initMatrices();
    virtual bool shutdownHAL();
public:
    virtual bool        IsInitialized() const ;
    virtual bool        BeginFrame();
    virtual void        EndFrame();
    virtual void        FinishFrame();
    virtual void        Flush();
    virtual bool        BeginScene();
    virtual bool        EndScene();
    virtual void        beginDisplay(BeginDisplayData* data);
    virtual void        endDisplay();
    virtual void        SetUserMatrix(const Matrix& m) ;
    virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D) ;
    virtual void        CalcHWViewMatrix(unsigned vpFlags, Matrix* pmatrix, const Rect<int>& viewRect, int dx, int dy);
    virtual Matrix2F    GetOrientationMatrix() const ;
    virtual void        updateViewport() = 0;
    virtual void        clearSolidRectangle(const Rect<int>& r, Color color, bool blend) = 0;
    virtual RenderBufferManager* GetRenderBufferManager() const ;
    virtual RenderTarget* GetDefaultRenderTarget();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil) = 0;
    virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;
    virtual bool    SetRenderTarget(RenderTarget* target, bool setState = 1) = 0;
    virtual void    PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = 0) = 0;
    virtual void    PopRenderTarget(unsigned flags = 0) = 0;
    virtual bool    createDefaultRenderBuffer() = 0;
    virtual void    destroyRenderBuffers();
    virtual PrimitiveFill*  CreatePrimitiveFill(const PrimitiveFillData& data);
    virtual bool        IsPrepassRequired() const ;
    virtual void        SetDisplayPass(DisplayPass pass) ;
    virtual DisplayPass GetDisplayPass() const ;
    virtual void        DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
    virtual void        Draw(const RenderQueueItem& item);
    virtual void        DrawProcessedPrimitive(Primitive* pprimitive,
                                               PrimitiveBatch* pstart, PrimitiveBatch *pend) = 0;
    virtual void        DrawProcessedComplexMeshes(ComplexMesh* p,
                                                   const StrideArray<HMatrix> &matrices) = 0;
    virtual void        PushMask_BeginSubmit(MaskPrimitive* primitive);
    virtual void        EndMaskSubmit();
    virtual void        PopMask();
    virtual void          PushBlendMode(BlendPrimitive* prim);
    virtual void          PopBlendMode();
    virtual void          applyBlendModeEnable(bool enabled);
protected:
    virtual void          applyBlendModeImpl(BlendMode mode, bool sourceAc = false, bool forceAc = false) = 0;
    virtual void          applyBlendModeEnableImpl(bool enabled) ;
    virtual bool          shouldRenderTargetBlend(const BlendPrimitive*) const ;
public:
    enum RasterModeType
    {
        RasterMode_Solid,
        RasterMode_Wireframe,
        RasterMode_Point,
        RasterMode_Count,
        RasterMode_Default = RasterMode_Solid
    };
    virtual bool IsRasterModeSupported(RasterModeType mode) const   ;
public:
    virtual void        PrepareCacheable(CacheablePrimitive*, bool unprepare);
    struct FilterStackEntry;
    virtual void        PushFilters(FilterPrimitive*);
    virtual void        PopFilters();
    virtual void        drawUncachedFilter(const FilterStackEntry&)  ;
    virtual void        drawCachedFilter(FilterPrimitive*)           ;
    virtual unsigned    DrawableCommandGetFlags(const DICommand* pcmd) const;
    virtual void        DrawableCxform( Texture** tex, const Matrix2F* texgen, const Cxform* cx);
    virtual void        DrawableCompare( Texture** tex, const Matrix2F* texgen);
    virtual void        DrawableCopyChannel( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul );
    virtual void        DrawableMerge( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul );
    virtual void        DrawableCopyPixels( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                            bool mergeAlpha, bool destAlpha );
    virtual void        DrawablePaletteMap( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                            unsigned channelMask, const UInt32* values);
    virtual void        DrawableCopyback( Render::Texture* tex, const Matrix2F& mvp, const Matrix2F& texgen, unsigned flagMask = 0xFFFFFFFF );
    virtual void        GetStats(Stats* pstats, bool clear = true);
    virtual RenderEvent& GetEvent(EventType);
    virtual TextureManager*           GetTextureManager() const = 0;
};
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x1423fb700
bool DICommand_SourceRect::CalculateDestClippedRect( const ImageSize &srcSize, const ImageSize &destSize, const Rect<SInt32>& srcRect,
                                                            Rect<SInt32>& dstClippedRect, Point<SInt32>& delta ) const
{
    delta = DestPoint - srcRect.TopLeft();
    Rect<SInt32> srcImageRect(srcSize);
    Rect<SInt32> dstImageRect(destSize);
    Rect<SInt32> srcClippedRect;
    if (!srcImageRect.IntersectRect(&srcClippedRect, srcRect))
        return false;
    if (!(srcClippedRect + delta).IntersectRect(&dstClippedRect, dstImageRect))
        return false;
    return true;
}
void DICommand_PaletteMap::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const
{
	const ImageData& src = *psrc[0];
	ImagePlane d, s;
	dest.GetPlane(0, &d);
	src.GetPlane(0, &s);
	Point<SInt32> delta;
	Rect<SInt32> dstClippedRect;
	if(!CalculateDestClippedRect(src, dest, SourceRect, dstClippedRect, delta))
	{
		return;
	}
	ImageSwizzlerContext dstSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);
	ImageSwizzlerContext srcSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &(*psrc[0]));
	SInt32 x, y, channel;
	for (y = dstClippedRect.y1; y < dstClippedRect.y2; y++)
	{
		dstSwiz.CacheScanline(y);
		srcSwiz.CacheScanline(y - delta.y);
		for (x = dstClippedRect.x1; x < dstClippedRect.x2; x++)
		{
			Color sCol = srcSwiz.GetPixelInScanline(x - delta.x);
			if (!pSource->IsTransparent())
				sCol.SetAlpha(255);
			UByte rgba[4];
			UInt32 outCols[4];
			UInt32 total = 0;
			sCol.GetRGBA(rgba + 0, rgba + 1, rgba + 2, rgba + 3);
			outCols[3] = rgba[3] << 24;
			outCols[0] = rgba[0] << 16;
			outCols[1] = rgba[1] << 8;
			outCols[2] = rgba[2];
			for(channel = 0; channel < 4; channel++)
			{
				if(ChannelMask & (1 << channel))
				{
					outCols[channel] = Channels[channel*(ChannelSize/sizeof(UInt32)) + rgba[channel]];
				}
				total += outCols[channel];
			}
			if (!pImage->IsTransparent())
                total |= (UInt32)255 << 24;
			Color  dCol(total);
			dstSwiz.SetPixelInScanline(x, dCol.ToColor32());
		}
	}
}
}}
}   // namespace ns_Scaleform_Render_DICommand_PaletteMap_ExecuteSW

// @f4 0x1423fe9a0  Scaleform/render/Render_DrawableImage_SW.cpp:993
namespace ns_Scaleform_Render_DICommand_Scroll_ExecuteSW {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_SW.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423fe9a0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(UInt32 raw32)                                                ;
    inline UInt32          ToColor32       () const                 { return Raw; }
    inline void            SetAlpha(UByte a)       { Channels.Alpha = a; }
};
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
    template<class S>
    inline operator Size<S>() const            { return Size<S>((S)Width, (S)Height); }
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline const Point<T>   operator - (const Point<T> &pt) const { return Point<T>(x-pt.x, y-pt.y); }
};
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
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline Rect(const Size<T> &sz)                         { SetRect(sz); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Size<T> &sz)                       { SetRect(0, 0, sz.Width, sz.Height); }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline Point<T> TopLeft() const       { return Point<T>(x1, y1); }
    inline Rect<T>& Offset(T x, T y)              { x1+=x; x2+=x; y1+=y; y2+=y; return *this; }
    inline Rect<T>& Offset(const Point<T> &pt)    { return Offset(pt.x, pt.y); }
    inline bool Intersects(const Rect<T> &r) const;
    inline bool IntersectRect(Rect<T> *pdest, const Rect<T> &r) const;
    inline const Rect<T>    operator +  ( const Point<T> &pt) const   { return Rect<T>(*this).Offset(pt); }
};
template <class T>
inline bool    Rect<T>::Intersects(const Rect<T> &r) const
{
    if ( (y2>=r.y1)&&(r.y2>=y1) )
        if ( (r.x2>=x1)&&(x2>=r.x1) )
            return 1;
    return 0;
}
template <class T>
inline bool    Rect<T>::IntersectRect(Rect<T> *pdest, const Rect<T> &r) const
{
    if (!Intersects(r)) return 0;
    pdest->x1 = (x1>r.x1) ? x1   : r.x1;
    pdest->x2 = (x2>r.x2) ? r.x2 : x2;
    pdest->y1 = (y1>r.y1) ? y1   : r.y1;
    pdest->y2 = (y2>r.y2) ? r.y2 : y2;
    return 1;
}
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class HAL;
class Renderer2D;
}}
namespace Scaleform { namespace Render {
class DepthStencilBuffer;
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
    ImageSize   GetSize() const
    {
        return ImageSize(Width, Height);
    }
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
public:
    void            GetPlane(unsigned index, ImagePlane* pplane) const;
    ImageSize       GetSize() const             { return pPlanes[0].GetSize(); }
};
struct ImageSwizzlerContext;
class ImageSwizzler
{
public:
    virtual ~ImageSwizzler() ;
    virtual void Initialize(ImageSwizzlerContext&) ;
    virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned y);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, Color c);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, UInt32 c);
    virtual Color GetPixelInScanline(ImageSwizzlerContext& ctx,unsigned x);
};
struct ImageSwizzlerContext
{
    ImageSwizzlerContext(ImageSwizzler& swizzler, ImageData *d) :
        Swizzler(swizzler), pCurrentScanline(0), pImage(d), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
    {
        Swizzler.Initialize(*this);
    }
    ImageSwizzler&  Swizzler;
    UByte *         pCurrentScanline;
    ImageData *     pImage;
    unsigned        CachedBlockY;
    const int *     CachedBlockLine;
    ImagePlane *    pPlane;
    void CacheScanline(unsigned y)                  { Swizzler.CacheScanline(*this, y); }
    void SetPixelInScanline(unsigned x, UInt32 c)   { Swizzler.SetPixelInScanline(*this, x, c); }
    Color GetPixelInScanline(unsigned x)            { return Swizzler.GetPixelInScanline(*this, x); }
};
class ImageBase;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class DepthStencilSurface : public RefCountBase<DepthStencilSurface, StatRender_TextureManager_Mem>, public ListNode<DepthStencilSurface>
{
};
class ImageUpdateSync
{
};
class MemoryManager ;
class TextureManager : public RefCountBase<TextureManager, StatRender_TextureManager_Mem>,
                       public ImageUpdateSync
{
public:
    virtual Texture*        CreateTexture(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size,
                                          unsigned use, ImageBase* pimage = 0,
                                          MemoryManager* mmanager = 0) = 0;
    virtual unsigned        GetTextureFormatSupport() const ;
    virtual unsigned        GetTextureUseCaps(ImageFormat format) = 0;
    virtual bool            IsNonPow2Supported(ImageFormat, UInt16) ;
    virtual DepthStencilSurface* CreateDepthStencilSurface(const ImageSize& size,
                                                           MemoryManager* manager = 0) = 0;
    virtual DepthStencilBuffer* CreateDSBuffer(const ImageSize& size,
                                               MemoryManager* manager = 0);
    virtual bool             CanCreateTextureCurrentThread() const ;
    virtual void             ProcessQueues();
    virtual void             BeginFrame();
    virtual void             EndFrame();
    virtual void             BeginScene()    ;
    virtual void             EndScene()      ;
    virtual ImageFormat      GetDrawableImageFormat() const ;
    virtual bool             IsDrawableImageFormat(ImageFormat format) const ;
    virtual ImageSwizzler&   GetImageSwizzler() const;
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
}}
namespace Scaleform { namespace Render {
template<class C>
class StrideArray
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class ContextCaptureNotify;
}
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
}}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
}}
namespace Scaleform { namespace Render {
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
};
class RenderTarget : public RenderBuffer
{
};
class RenderBufferManager : public RefCountBase<RenderBufferManager, StatRender_TextureManager_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    bool                    IsTransparent() const  { return Transparent; }
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    unsigned           DrawableImageState;
    bool                        Transparent;
};
}}
namespace Scaleform { namespace Render {
struct DICommandContext
{
    Renderer2D*     pR2D;
    Render::HAL*    pHAL;
};
struct DICommand
{
protected:
    Ptr<DrawableImage> pImage;
};
struct DICommand_SourceRect : public DICommand
{
    Ptr<DrawableImage>  pSource;
    Rect<SInt32>        SourceRect;
    Point<SInt32>       DestPoint;
};
template<class D>
struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
};
struct DICommand_Scroll : public DICommand_SourceRectImpl<DICommand_Scroll>
{
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src = 0) const;
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
struct PrimitiveFillData
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class RenderQueueItem
{
public:
    class Interface
    {
    };
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
};
class ComplexMesh : public MeshBase
{
};
class MaskPrimitive : public RefCountBase<MaskPrimitive, StatRender_RenderPipeline_Mem>,
                      public RenderQueueItem::Interface
{
};
class CacheablePrimitive : public RefCountBase<CacheablePrimitive, StatRender_RenderPipeline_Mem>,
                           public RenderQueueItem::Interface
{
};
class FilterPrimitive : public CacheablePrimitive
{
};
class BlendPrimitive : public CacheablePrimitive
{
};
}}
namespace Scaleform { namespace Render {
class BundleIterator;
}}
namespace Scaleform { namespace Render {
enum EventType
{
    Event_InitHAL,
    Event_Frame,
    Event_Scene,
    Event_BeginScene,
    Event_Display,
    Event_Clear,
    Event_Mask,
    Event_PopMask,
    Event_MaskClear,
    Event_DrawPrimitive,
    Event_DrawComplex,
    Event_RenderTarget,
    Event_Filter,
    Event_ApplyBlend,
    Event_ApplyDepthStencil,
    Event_DrawableImage,
    Event_DICxform,
    Event_DICompare,
    Event_DICopyPixels,
    Event_DIMerge,
    Event_DIPaletteMap,
    Event_DIThreshold,
    Event_DICopyback,
    Event_Count
};
class RenderEvent
{
};
}}
namespace Scaleform { namespace Render {
enum DisplayPass
{
    Display_Prepass =   0x0001,
    Display_Final   =   0x0002,
    Display_All     =   0x0003
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
struct HALInitParams
{
};
class BeginDisplayData : public ListNode<BeginDisplayData>
{
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
public:
    struct Stats
    {
    };
protected:
    virtual bool initHAL(const HALInitParams& params);
    virtual void initMatrices();
    virtual bool shutdownHAL();
public:
    virtual bool        IsInitialized() const ;
    virtual bool        BeginFrame();
    virtual void        EndFrame();
    virtual void        FinishFrame();
    virtual void        Flush();
    virtual bool        BeginScene();
    virtual bool        EndScene();
    virtual void        beginDisplay(BeginDisplayData* data);
    virtual void        endDisplay();
    virtual void        SetUserMatrix(const Matrix& m) ;
    virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D) ;
    virtual void        CalcHWViewMatrix(unsigned vpFlags, Matrix* pmatrix, const Rect<int>& viewRect, int dx, int dy);
    virtual Matrix2F    GetOrientationMatrix() const ;
    virtual void        updateViewport() = 0;
    virtual void        clearSolidRectangle(const Rect<int>& r, Color color, bool blend) = 0;
    virtual RenderBufferManager* GetRenderBufferManager() const ;
    virtual RenderTarget* GetDefaultRenderTarget();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil) = 0;
    virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;
    virtual bool    SetRenderTarget(RenderTarget* target, bool setState = 1) = 0;
    virtual void    PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = 0) = 0;
    virtual void    PopRenderTarget(unsigned flags = 0) = 0;
    virtual bool    createDefaultRenderBuffer() = 0;
    virtual void    destroyRenderBuffers();
    virtual PrimitiveFill*  CreatePrimitiveFill(const PrimitiveFillData& data);
    virtual bool        IsPrepassRequired() const ;
    virtual void        SetDisplayPass(DisplayPass pass) ;
    virtual DisplayPass GetDisplayPass() const ;
    virtual void        DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
    virtual void        Draw(const RenderQueueItem& item);
    virtual void        DrawProcessedPrimitive(Primitive* pprimitive,
                                               PrimitiveBatch* pstart, PrimitiveBatch *pend) = 0;
    virtual void        DrawProcessedComplexMeshes(ComplexMesh* p,
                                                   const StrideArray<HMatrix> &matrices) = 0;
    virtual void        PushMask_BeginSubmit(MaskPrimitive* primitive);
    virtual void        EndMaskSubmit();
    virtual void        PopMask();
    virtual void          PushBlendMode(BlendPrimitive* prim);
    virtual void          PopBlendMode();
    virtual void          applyBlendModeEnable(bool enabled);
protected:
    virtual void          applyBlendModeImpl(BlendMode mode, bool sourceAc = false, bool forceAc = false) = 0;
    virtual void          applyBlendModeEnableImpl(bool enabled) ;
    virtual bool          shouldRenderTargetBlend(const BlendPrimitive*) const ;
public:
    enum RasterModeType
    {
        RasterMode_Solid,
        RasterMode_Wireframe,
        RasterMode_Point,
        RasterMode_Count,
        RasterMode_Default = RasterMode_Solid
    };
    virtual bool IsRasterModeSupported(RasterModeType mode) const   ;
public:
    virtual void        PrepareCacheable(CacheablePrimitive*, bool unprepare);
    struct FilterStackEntry;
    virtual void        PushFilters(FilterPrimitive*);
    virtual void        PopFilters();
    virtual void        drawUncachedFilter(const FilterStackEntry&)  ;
    virtual void        drawCachedFilter(FilterPrimitive*)           ;
    virtual unsigned    DrawableCommandGetFlags(const DICommand* pcmd) const;
    virtual void        DrawableCxform( Texture** tex, const Matrix2F* texgen, const Cxform* cx);
    virtual void        DrawableCompare( Texture** tex, const Matrix2F* texgen);
    virtual void        DrawableCopyChannel( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul );
    virtual void        DrawableMerge( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul );
    virtual void        DrawableCopyPixels( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                            bool mergeAlpha, bool destAlpha );
    virtual void        DrawablePaletteMap( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                            unsigned channelMask, const UInt32* values);
    virtual void        DrawableCopyback( Render::Texture* tex, const Matrix2F& mvp, const Matrix2F& texgen, unsigned flagMask = 0xFFFFFFFF );
    virtual void        GetStats(Stats* pstats, bool clear = true);
    virtual RenderEvent& GetEvent(EventType);
    virtual TextureManager*           GetTextureManager() const = 0;
};
}}
namespace Scaleform { namespace Render {
void DICommand_Scroll::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const
{
	const ImageData& src = *psrc[0];
	ImagePlane d, s;
	dest.GetPlane(0, &d);
	src.GetPlane(0, &s);
	Point<SInt32> delta = DestPoint - SourceRect.TopLeft();
	Rect<SInt32> srcImageRect(src.GetSize());
	Rect<SInt32> dstImageRect(dest.GetSize());
	Rect<SInt32> srcClippedRect, dstClippedRect;
	if (!srcImageRect.IntersectRect(&srcClippedRect, SourceRect))
		return;
	if (!(srcClippedRect + delta).IntersectRect(&dstClippedRect, dstImageRect))
		return;
	ImageSwizzlerContext dstSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(),&dest);
	ImageSwizzlerContext srcSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(),&(*psrc[0]));
	SInt32 x, y;
	for (y = dstClippedRect.y2 - 1; y >= dstClippedRect.y1; y--)
	{
		dstSwiz.CacheScanline(y);
		srcSwiz.CacheScanline(y - delta.y);
		for (x = dstClippedRect.x2 - 1; x >= dstClippedRect.x1; x--)
		{
			Color sCol = srcSwiz.GetPixelInScanline(x - delta.x);
			if (!pSource->IsTransparent() || !pImage->IsTransparent())
				sCol.SetAlpha(255);
			dstSwiz.SetPixelInScanline(x, sCol.ToColor32());
		}
	}
}
}}
}   // namespace ns_Scaleform_Render_DICommand_Scroll_ExecuteSW

// @f4 0x1423fee10  Scaleform/render/Render_DrawableImage_SW.cpp:1070
namespace ns_Scaleform_Render_DICommand_Threshold_ExecuteSW {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_SW.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423fee10
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(UInt32 raw32)                                                ;
    inline UInt32          ToColor32       () const                 { return Raw; }
    inline void            SetAlpha(UByte a)       { Channels.Alpha = a; }
};
}}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
    template<class S>
    inline operator Size<S>() const            { return Size<S>((S)Width, (S)Height); }
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
    inline const Point<T>   operator - (const Point<T> &pt) const { return Point<T>(x-pt.x, y-pt.y); }
};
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
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline Rect(const Size<T> &sz)                         { SetRect(sz); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Size<T> &sz)                       { SetRect(0, 0, sz.Width, sz.Height); }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline Point<T> TopLeft() const       { return Point<T>(x1, y1); }
    inline Rect<T>& Offset(T x, T y)              { x1+=x; x2+=x; y1+=y; y2+=y; return *this; }
    inline Rect<T>& Offset(const Point<T> &pt)    { return Offset(pt.x, pt.y); }
    inline bool Intersects(const Rect<T> &r) const;
    inline bool IntersectRect(Rect<T> *pdest, const Rect<T> &r) const;
    inline const Rect<T>    operator +  ( const Point<T> &pt) const   { return Rect<T>(*this).Offset(pt); }
};
template <class T>
inline bool    Rect<T>::Intersects(const Rect<T> &r) const
{
    if ( (y2>=r.y1)&&(r.y2>=y1) )
        if ( (r.x2>=x1)&&(x2>=r.x1) )
            return 1;
    return 0;
}
template <class T>
inline bool    Rect<T>::IntersectRect(Rect<T> *pdest, const Rect<T> &r) const
{
    if (!Intersects(r)) return 0;
    pdest->x1 = (x1>r.x1) ? x1   : r.x1;
    pdest->x2 = (x2>r.x2) ? r.x2 : x2;
    pdest->y1 = (y1>r.y1) ? y1   : r.y1;
    pdest->y2 = (y2>r.y2) ? r.y2 : y2;
    return 1;
}
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class HAL;
class Renderer2D;
}}
namespace Scaleform { namespace Render {
class DepthStencilBuffer;
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
enum ImageFormat
{
    Image_None          = 0,
    Image_R8G8B8A8      = 1,
    Image_B8G8R8A8      = 2,
    Image_R8G8B8        = 3,
    Image_B8G8R8        = 4,
    Image_A8            = 9,
    Image_R4G4B4A4      = 20,
    Image_DXT1          = 50,
    Image_DXT3          = 51,
    Image_DXT5          = 52,
    Image_BC1           = Image_DXT1,
    Image_BC2           = Image_DXT3,
    Image_BC3           = Image_DXT5,
    Image_BC7,
    Image_PVRTC_RGB_4BPP,
    Image_PVRTC_RGBA_4BPP,
    Image_PVRTC_RGB_2BPP,
    Image_PVRTC_RGBA_2BPP,
    Image_ETC1_RGB_4BPP,
    Image_ETC1_RGBA_8BPP,
    Image_ETC2_RGB,
    Image_ETC2_RGBA,
    Image_ETC2_RGBA1,
    Image_ATCIC,
    Image_ATCICA,
    Image_ATCICI,
    Image_Compressed_Start = Image_DXT1,
    Image_Compressed_End   = Image_ATCICI,
    Image_P8            = 100,
    Image_VideoFormat_Start = 200,
    Image_Y8_U2_V2      = Image_VideoFormat_Start,
    Image_Y8_U2_V2_A8,
    Image_Y4_U2_V2,
    Image_VideoFormat_End = Image_Y4_U2_V2,
    ImageFormat_Mask    = 0xFFF,
    Image_Begin_HWSpecific     = 0x1000,
    Image_X360_R8G8B8A8        = ImageTarget_X360 | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_X360_A8              = ImageTarget_X360 | Image_A8       | ImageStorage_Tile,
    Image_X360_DXT1            = ImageTarget_X360 | Image_DXT1     | ImageStorage_Tile,
    Image_X360_DXT3            = ImageTarget_X360 | Image_DXT3     | ImageStorage_Tile,
    Image_X360_DXT5            = ImageTarget_X360 | Image_DXT5     | ImageStorage_Tile,
    Image_PS3_R8G8B8A8_SZ      = ImageTarget_PS3 | Image_R8G8B8A8 | ImageStorage_Swizzle,
    Image_PS3_A8_SZ            = ImageTarget_PS3 | Image_A8       | ImageStorage_Swizzle,
    Image_PS3_A8R8G8B8         = ImageTarget_PS3 | Image_R8G8B8A8,
    Image_PS3_R8G8B8           = ImageTarget_PS3 | Image_R8G8B8,
    Image_PS3_A8               = ImageTarget_PS3 | Image_A8,
    Image_PS3_DXT1             = ImageTarget_PS3 | Image_DXT1,
    Image_PS3_DXT3             = ImageTarget_PS3 | Image_DXT3,
    Image_PS3_DXT5             = ImageTarget_PS3 | Image_DXT5,
    Image_Wii_R8G8B8A8         = ImageTarget_Wii | Image_R8G8B8A8 | ImageStorage_Tile,
    Image_Wii_A8               = ImageTarget_Wii | Image_A8       | ImageStorage_Tile,
    Image_Wii_DXT1             = ImageTarget_Wii | Image_DXT1,
    Image_3DS_R8G8B8A8         = ImageTarget_3DS | Image_R8G8B8A8       | ImageStorage_Swizzle,
    Image_3DS_R8G8B8           = ImageTarget_3DS | Image_B8G8R8         | ImageStorage_Swizzle,
    Image_3DS_A8               = ImageTarget_3DS | Image_A8             | ImageStorage_Swizzle,
    Image_3DS_ETC1             = ImageTarget_3DS | Image_ETC1_RGB_4BPP  | ImageStorage_Tile,
    Image_3DS_ETC1_RGBA        = ImageTarget_3DS | Image_ETC1_RGBA_8BPP | ImageStorage_Tile,
    Image_PSVita_DXT1             = ImageTarget_PSVita | Image_DXT1            | ImageStorage_Swizzle,
    Image_PSVita_DXT3             = ImageTarget_PSVita | Image_DXT3            | ImageStorage_Swizzle,
    Image_PSVita_DXT5             = ImageTarget_PSVita | Image_DXT5            | ImageStorage_Swizzle,
    Image_WiiU_DXT1               = ImageTarget_WiiU   | Image_DXT1            | ImageStorage_Swizzle,
    Image_WiiU_DXT3               = ImageTarget_WiiU   | Image_DXT3            | ImageStorage_Swizzle,
    Image_WiiU_DXT5               = ImageTarget_WiiU   | Image_DXT5            | ImageStorage_Swizzle,
    Image_Orbis_BC1             = ImageTarget_Orbis    | Image_BC1            | ImageStorage_Tile,
    Image_Orbis_BC2             = ImageTarget_Orbis    | Image_BC2            | ImageStorage_Tile,
    Image_Orbis_BC3             = ImageTarget_Orbis    | Image_BC3            | ImageStorage_Tile,
    Image_Orbis_BC7             = ImageTarget_Orbis    | Image_BC7            | ImageStorage_Tile,
    ImageFormat_Convertible = 0x100000,
    Image_Conv_R8G8B8A8     = Image_R8G8B8A8 | ImageFormat_Convertible,
    Image_Conv_B8G8R8A8     = Image_B8G8R8A8 | ImageFormat_Convertible,
    Image_Conv_A8           = Image_A8 | ImageFormat_Convertible,
};
typedef Size<UInt32> ImageSize;
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
    ImageSize   GetSize() const
    {
        return ImageSize(Width, Height);
    }
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
public:
    void            GetPlane(unsigned index, ImagePlane* pplane) const;
    ImageSize       GetSize() const             { return pPlanes[0].GetSize(); }
};
struct ImageSwizzlerContext;
class ImageSwizzler
{
public:
    virtual ~ImageSwizzler() ;
    virtual void Initialize(ImageSwizzlerContext&) ;
    virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned y);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, Color c);
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, UInt32 c);
    virtual Color GetPixelInScanline(ImageSwizzlerContext& ctx,unsigned x);
};
struct ImageSwizzlerContext
{
    ImageSwizzlerContext(ImageSwizzler& swizzler, ImageData *d) :
        Swizzler(swizzler), pCurrentScanline(0), pImage(d), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
    {
        Swizzler.Initialize(*this);
    }
    ImageSwizzler&  Swizzler;
    UByte *         pCurrentScanline;
    ImageData *     pImage;
    unsigned        CachedBlockY;
    const int *     CachedBlockLine;
    ImagePlane *    pPlane;
    void CacheScanline(unsigned y)                  { Swizzler.CacheScanline(*this, y); }
    void SetPixelInScanline(unsigned x, UInt32 c)   { Swizzler.SetPixelInScanline(*this, x, c); }
    Color GetPixelInScanline(unsigned x)            { return Swizzler.GetPixelInScanline(*this, x); }
};
class ImageBase;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class DepthStencilSurface : public RefCountBase<DepthStencilSurface, StatRender_TextureManager_Mem>, public ListNode<DepthStencilSurface>
{
};
class ImageUpdateSync
{
};
class MemoryManager ;
class TextureManager : public RefCountBase<TextureManager, StatRender_TextureManager_Mem>,
                       public ImageUpdateSync
{
public:
    virtual Texture*        CreateTexture(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size,
                                          unsigned use, ImageBase* pimage = 0,
                                          MemoryManager* mmanager = 0) = 0;
    virtual unsigned        GetTextureFormatSupport() const ;
    virtual unsigned        GetTextureUseCaps(ImageFormat format) = 0;
    virtual bool            IsNonPow2Supported(ImageFormat, UInt16) ;
    virtual DepthStencilSurface* CreateDepthStencilSurface(const ImageSize& size,
                                                           MemoryManager* manager = 0) = 0;
    virtual DepthStencilBuffer* CreateDSBuffer(const ImageSize& size,
                                               MemoryManager* manager = 0);
    virtual bool             CanCreateTextureCurrentThread() const ;
    virtual void             ProcessQueues();
    virtual void             BeginFrame();
    virtual void             EndFrame();
    virtual void             BeginScene()    ;
    virtual void             EndScene()      ;
    virtual ImageFormat      GetDrawableImageFormat() const ;
    virtual bool             IsDrawableImageFormat(ImageFormat format) const ;
    virtual ImageSwizzler&   GetImageSwizzler() const;
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
}}
namespace Scaleform { namespace Render {
template<class C>
class StrideArray
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class ContextCaptureNotify;
}
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
}}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
}}
namespace Scaleform { namespace Render {
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
};
class RenderTarget : public RenderBuffer
{
};
class RenderBufferManager : public RefCountBase<RenderBufferManager, StatRender_TextureManager_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    bool                    IsTransparent() const  { return Transparent; }
    enum OperationType
    {
        Operator_LT,
        Operator_LE,
        Operator_GT,
        Operator_GE,
        Operator_EQ,
        Operator_NE
    };
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    unsigned           DrawableImageState;
    bool                        Transparent;
};
}}
namespace Scaleform { namespace Render {
struct DICommandContext
{
    Renderer2D*     pR2D;
    Render::HAL*    pHAL;
};
struct DICommand
{
protected:
    Ptr<DrawableImage> pImage;
};
struct DICommand_SourceRect : public DICommand
{
    Ptr<DrawableImage>  pSource;
    Rect<SInt32>        SourceRect;
    Point<SInt32>       DestPoint;
    bool CalculateDestClippedRect( const ImageData &src, const ImageData &dest, const Rect<SInt32>& srcRect,
        Rect<SInt32> &dstClippedRect, Point<SInt32> &delta ) const
    {
        return CalculateDestClippedRect(src.GetSize(), dest.GetSize(), srcRect, dstClippedRect, delta);
    }
    bool CalculateDestClippedRect( const ImageSize &src, const ImageSize &dest, const Rect<SInt32>& srcRect,
        Rect<SInt32> &dstClippedRect, Point<SInt32> &delta ) const;
};
template<class D>
struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
};
struct DICommand_Threshold : public DICommand_SourceRectImpl<DICommand_Threshold>
{
    DrawableImage::OperationType Operation;
    unsigned      Threshold;
    unsigned      ThresholdColor;
    unsigned      Mask;
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src = 0) const;
};
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
struct PrimitiveFillData
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class RenderQueueItem
{
public:
    class Interface
    {
    };
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
};
class ComplexMesh : public MeshBase
{
};
class MaskPrimitive : public RefCountBase<MaskPrimitive, StatRender_RenderPipeline_Mem>,
                      public RenderQueueItem::Interface
{
};
class CacheablePrimitive : public RefCountBase<CacheablePrimitive, StatRender_RenderPipeline_Mem>,
                           public RenderQueueItem::Interface
{
};
class FilterPrimitive : public CacheablePrimitive
{
};
class BlendPrimitive : public CacheablePrimitive
{
};
}}
namespace Scaleform { namespace Render {
class BundleIterator;
}}
namespace Scaleform { namespace Render {
enum EventType
{
    Event_InitHAL,
    Event_Frame,
    Event_Scene,
    Event_BeginScene,
    Event_Display,
    Event_Clear,
    Event_Mask,
    Event_PopMask,
    Event_MaskClear,
    Event_DrawPrimitive,
    Event_DrawComplex,
    Event_RenderTarget,
    Event_Filter,
    Event_ApplyBlend,
    Event_ApplyDepthStencil,
    Event_DrawableImage,
    Event_DICxform,
    Event_DICompare,
    Event_DICopyPixels,
    Event_DIMerge,
    Event_DIPaletteMap,
    Event_DIThreshold,
    Event_DICopyback,
    Event_Count
};
class RenderEvent
{
};
}}
namespace Scaleform { namespace Render {
enum DisplayPass
{
    Display_Prepass =   0x0001,
    Display_Final   =   0x0002,
    Display_All     =   0x0003
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
struct HALInitParams
{
};
class BeginDisplayData : public ListNode<BeginDisplayData>
{
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
public:
    struct Stats
    {
    };
protected:
    virtual bool initHAL(const HALInitParams& params);
    virtual void initMatrices();
    virtual bool shutdownHAL();
public:
    virtual bool        IsInitialized() const ;
    virtual bool        BeginFrame();
    virtual void        EndFrame();
    virtual void        FinishFrame();
    virtual void        Flush();
    virtual bool        BeginScene();
    virtual bool        EndScene();
    virtual void        beginDisplay(BeginDisplayData* data);
    virtual void        endDisplay();
    virtual void        SetUserMatrix(const Matrix& m) ;
    virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D) ;
    virtual void        CalcHWViewMatrix(unsigned vpFlags, Matrix* pmatrix, const Rect<int>& viewRect, int dx, int dy);
    virtual Matrix2F    GetOrientationMatrix() const ;
    virtual void        updateViewport() = 0;
    virtual void        clearSolidRectangle(const Rect<int>& r, Color color, bool blend) = 0;
    virtual RenderBufferManager* GetRenderBufferManager() const ;
    virtual RenderTarget* GetDefaultRenderTarget();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil) = 0;
    virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;
    virtual bool    SetRenderTarget(RenderTarget* target, bool setState = 1) = 0;
    virtual void    PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = 0) = 0;
    virtual void    PopRenderTarget(unsigned flags = 0) = 0;
    virtual bool    createDefaultRenderBuffer() = 0;
    virtual void    destroyRenderBuffers();
    virtual PrimitiveFill*  CreatePrimitiveFill(const PrimitiveFillData& data);
    virtual bool        IsPrepassRequired() const ;
    virtual void        SetDisplayPass(DisplayPass pass) ;
    virtual DisplayPass GetDisplayPass() const ;
    virtual void        DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
    virtual void        Draw(const RenderQueueItem& item);
    virtual void        DrawProcessedPrimitive(Primitive* pprimitive,
                                               PrimitiveBatch* pstart, PrimitiveBatch *pend) = 0;
    virtual void        DrawProcessedComplexMeshes(ComplexMesh* p,
                                                   const StrideArray<HMatrix> &matrices) = 0;
    virtual void        PushMask_BeginSubmit(MaskPrimitive* primitive);
    virtual void        EndMaskSubmit();
    virtual void        PopMask();
    virtual void          PushBlendMode(BlendPrimitive* prim);
    virtual void          PopBlendMode();
    virtual void          applyBlendModeEnable(bool enabled);
protected:
    virtual void          applyBlendModeImpl(BlendMode mode, bool sourceAc = false, bool forceAc = false) = 0;
    virtual void          applyBlendModeEnableImpl(bool enabled) ;
    virtual bool          shouldRenderTargetBlend(const BlendPrimitive*) const ;
public:
    enum RasterModeType
    {
        RasterMode_Solid,
        RasterMode_Wireframe,
        RasterMode_Point,
        RasterMode_Count,
        RasterMode_Default = RasterMode_Solid
    };
    virtual bool IsRasterModeSupported(RasterModeType mode) const   ;
public:
    virtual void        PrepareCacheable(CacheablePrimitive*, bool unprepare);
    struct FilterStackEntry;
    virtual void        PushFilters(FilterPrimitive*);
    virtual void        PopFilters();
    virtual void        drawUncachedFilter(const FilterStackEntry&)  ;
    virtual void        drawCachedFilter(FilterPrimitive*)           ;
    virtual unsigned    DrawableCommandGetFlags(const DICommand* pcmd) const;
    virtual void        DrawableCxform( Texture** tex, const Matrix2F* texgen, const Cxform* cx);
    virtual void        DrawableCompare( Texture** tex, const Matrix2F* texgen);
    virtual void        DrawableCopyChannel( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul );
    virtual void        DrawableMerge( Texture** tex, const Matrix2F* texgen, const Matrix4F* cxmul );
    virtual void        DrawableCopyPixels( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                            bool mergeAlpha, bool destAlpha );
    virtual void        DrawablePaletteMap( Texture** tex, const Matrix2F* texgen, const Matrix2F& mvp,
                                            unsigned channelMask, const UInt32* values);
    virtual void        DrawableCopyback( Render::Texture* tex, const Matrix2F& mvp, const Matrix2F& texgen, unsigned flagMask = 0xFFFFFFFF );
    virtual void        GetStats(Stats* pstats, bool clear = true);
    virtual RenderEvent& GetEvent(EventType);
    virtual TextureManager*           GetTextureManager() const = 0;
};
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x1423fb700
bool DICommand_SourceRect::CalculateDestClippedRect( const ImageSize &srcSize, const ImageSize &destSize, const Rect<SInt32>& srcRect,
                                                            Rect<SInt32>& dstClippedRect, Point<SInt32>& delta ) const
{
    delta = DestPoint - srcRect.TopLeft();
    Rect<SInt32> srcImageRect(srcSize);
    Rect<SInt32> dstImageRect(destSize);
    Rect<SInt32> srcClippedRect;
    if (!srcImageRect.IntersectRect(&srcClippedRect, srcRect))
        return false;
    if (!(srcClippedRect + delta).IntersectRect(&dstClippedRect, dstImageRect))
        return false;
    return true;
}
void DICommand_Threshold::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const
{
	const ImageData& src = *psrc[0];
	ImagePlane d, s;
	dest.GetPlane(0, &d);
	src.GetPlane(0, &s);
	Point<SInt32> delta;
	Rect<SInt32> dstClippedRect;
	if(!CalculateDestClippedRect(src, dest, SourceRect, dstClippedRect, delta))
	{
		return;
	}
	ImageSwizzlerContext dstSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);
	ImageSwizzlerContext srcSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &(*psrc[0]));
	SInt32 x, y;
	for (y = dstClippedRect.y1; y < dstClippedRect.y2; y++)
	{
		dstSwiz.CacheScanline(y);
		srcSwiz.CacheScanline(y - delta.y);
		for (x = dstClippedRect.x1; x < dstClippedRect.x2; x++)
		{
			Color sCol = srcSwiz.GetPixelInScanline(x - delta.x);
			UInt32 rVal = Threshold & Mask;
			UInt32 lVal = sCol.ToColor32() & Mask;
			bool compareSuccess = false;
			switch(Operation)
			{
			case DrawableImage::Operator_EQ:
				compareSuccess = (lVal == rVal);
				break;
			case DrawableImage::Operator_GE:
				compareSuccess = (lVal >= rVal);
				break;
			case DrawableImage::Operator_GT:
				compareSuccess = (lVal > rVal);
				break;
			case DrawableImage::Operator_LE:
				compareSuccess = (lVal <= rVal);
				break;
			case DrawableImage::Operator_LT:
				compareSuccess = (lVal < rVal);
				break;
			case DrawableImage::Operator_NE:
				compareSuccess = (lVal != rVal);
				break;
			}
			if (!pSource->IsTransparent())
				sCol.SetAlpha(255);
			UInt32 outColor = compareSuccess ? ThresholdColor : sCol.ToColor32();
			if (!pImage->IsTransparent())
                outColor |= (UInt32)255 << 24;
			dstSwiz.SetPixelInScanline(x, outColor);
		}
	}
}
}}
}   // namespace ns_Scaleform_Render_DICommand_Threshold_ExecuteSW
