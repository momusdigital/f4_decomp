// Functions of Scaleform/render/Render_DrawableImage_SW in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>
#include <stdint.h>
#include <new>
#include "shared/Matrix3x4.h"
#include "shared/TargetStruct.h"

// @f4 0x1423fb420  Scaleform/kernel/sf_alg.h:57
int64_t Scaleform_Alg_Lerp_unsigned_char_float(uint8_t base, uint8_t offset, float scale)
{
    int32_t difference = static_cast<int32_t>(offset) - static_cast<int32_t>(base);
    return static_cast<int64_t>(static_cast<float>(difference) * scale + static_cast<float>(base));
}

// @f4 0x1423fb450  Scaleform/kernel/sf_array.h:803
extern "C" TargetStruct* Scaleform_Array_ctor_Render(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1423fb470  Scaleform/kernel/sf_array.h:430
extern "C" TargetStruct* Scaleform_ArrayBase_ctor_Point(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1423fb490  Scaleform/kernel/sf_array.h:219
extern "C" TargetStruct* Scaleform_ArrayData_ctor_Point(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1423fb4b0  Scaleform/kernel/sf_array.h:88
extern "C" TargetStruct* Scaleform_ArrayDataBase_ctor_Point(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1423fb4d0  Scaleform/render/render_types2d.h:368
namespace ns_Scaleform_Render_Rect_long_ctor {
// src: reasoned name. Combines two pairs of values into an output record.
struct Pair { int first; int second; };
struct Result { int a0; int a4; int b0; int b4; };

Result* Scaleform_Render_Rect_long_ctor(Result* out, Pair* tl, Pair* br)
{
    int bSecond = br->second;
    int bFirst = br->first;
    int aFirst = tl->first;
    int aSecond = tl->second;
    out->a0 = aFirst;
    out->a4 = aSecond;
    out->b0 = bFirst;
    out->b4 = bSecond;
    return out;
}
}   // namespace ns_Scaleform_Render_Rect_long_ctor

// @f4 0x1423fb4f0  Scaleform/render/Render_Image.h:734
namespace ns_Scaleform_Render_ImageSwizzlerContext_ctor {
struct ImageSwizzlerContext {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    void* unk20;
    void* unk28;
};

extern "C" ImageSwizzlerContext* Scaleform_Render_ImageSwizzlerContext_ctor(ImageSwizzlerContext* self, void* swizzler, void* d)
{
    self->unk00 = swizzler;
    self->unk10 = d;
    self->unk08 = nullptr;
    self->unk18 = 0;
    self->unk20 = nullptr;
    self->unk28 = nullptr;
    void** vtable = *reinterpret_cast<void***>(swizzler);
    typedef void (*VFunc)(void*, ImageSwizzlerContext*);
    VFunc func = reinterpret_cast<VFunc>(vtable[1]);
    func(swizzler, self);
    return self;
}
}   // namespace ns_Scaleform_Render_ImageSwizzlerContext_ctor

// @f4 0x1423fb960  Scaleform/render/Render_DrawableImage_SW.cpp:777
extern const float real_3f800000;  // 1.0f
extern const float real_3f000000;  // 0.5f

// Interpolator that eases between two values along half a cosine wave.
class CosineInterpolator
{
public:
    float Interpolate(float from, float to, float t) const;
};

// src: reasoned name (blend weight (1 - cos(t * pi)) / 2 between from and to).
float CosineInterpolator::Interpolate(float from, float to, float t) const
{
    float weight = (real_3f800000 - cosf(t * 3.14159265f)) * real_3f000000;
    return (real_3f800000 - weight) * from + weight * to;
}

// @f4 0x1423fb9e0  Scaleform/render/Render_DrawableImage_SW.cpp:51
namespace ns_Scaleform_Render_DICommand_Clear_ExecuteSW {
struct Ctx;

struct ImageSwizzler
{
    virtual void v0();
    virtual void Begin(Ctx* ctx);
    virtual void Row(Ctx* ctx, uint32_t row);
    virtual void Cell(Ctx* ctx, uint32_t col, uint32_t value);
};

struct ImagePlane
{
    uint32_t cols;                    // 0x00
    uint32_t rows;                    // 0x04
};

struct ImageData
{
    char pad00[0x10];
    ImagePlane* dims;             // 0x10
};

struct Ctx
{
    ImageSwizzler* writer;         // 0x00
    void* a;                          // 0x08
    ImageData* grid;             // 0x10
    uint32_t n;                       // 0x18
    void* b;                          // 0x20
    void* c;                          // 0x28

    Ctx(ImageSwizzler* w, ImageData* g) throw() : writer(w), a(0), grid(g), n(0), b(0), c(0) {}
};

struct TextureManager
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual ImageSwizzler* GetWriter();
};

struct HAL
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual TextureManager* GetProvider();
};

struct DICommandContext
{
    char pad00[8];
    HAL* source;         // 0x08
};

struct DICommand_Clear
{
    char pad00[0x10];
    uint32_t FillColor;                   // 0x10

    void Scaleform_Render_DICommand_Clear_ExecuteSW(DICommandContext* holder, ImageData* grid);
};

void DICommand_Clear::Scaleform_Render_DICommand_Clear_ExecuteSW(DICommandContext* context, ImageData* dest)
{
    ImageSwizzler* writer = context->source->GetProvider()->GetWriter();
    Ctx dstSwiz(writer, dest);
    writer->Begin(&dstSwiz);
    uint32_t v = FillColor;
    for (uint32_t row = 0; row < dest->dims->rows; ++row)
    {
        dstSwiz.writer->Row(&dstSwiz, row);
        for (uint32_t col = 0; col < dest->dims->cols; ++col)
            dstSwiz.writer->Cell(&dstSwiz, col, v);
    }
}
}   // namespace ns_Scaleform_Render_DICommand_Clear_ExecuteSW

// @f4 0x1423fbff0  Scaleform/render/Render_DrawableImage_SW.cpp:156
namespace ns_Scaleform_Render_DICommand_Compare_ExecuteSW {
// src: PC_PDB_2019 0x1423fbff0
// Compares two images pixel by pixel and writes the difference of every pixel
// pair into the destination image, through the software swizzlers of all three.


namespace Scaleform {

// A byte colour in the order it is stored in an image: blue first, alpha last.
class Color
{
public:
    struct Rgb32
    {
        unsigned char Blue;     // 0x00
        unsigned char Green;    // 0x01
        unsigned char Red;      // 0x02
        unsigned char Alpha;    // 0x03
    };

    union
    {
        Rgb32       Channels;
        unsigned    Raw;
    };

    Color() {}
    Color(const Color& c) { SetColor(c); }
    Color(unsigned raw32) { SetColor(raw32); }
    Color(unsigned char red, unsigned char green, unsigned char blue, unsigned char a8 = 0)
    { SetColor(red, green, blue, a8); }

    void SetColor(const Color& c) { Raw = c.Raw; }
    void SetColor(unsigned raw) { Raw = raw; }
    void SetColor(unsigned char r, unsigned char g, unsigned char b, unsigned char a = 0)
    { SetRGBA(r, g, b, a); }

    unsigned ToColor32() const { return Raw; }

    unsigned char GetRed() const   { return Channels.Red;   }
    unsigned char GetGreen() const { return Channels.Green; }
    unsigned char GetBlue() const  { return Channels.Blue;  }
    unsigned char GetAlpha() const { return Channels.Alpha; }

    void SetRed(unsigned char r)   { Channels.Red = r;   }
    void SetGreen(unsigned char g) { Channels.Green = g; }
    void SetBlue(unsigned char b)  { Channels.Blue = b;  }
    void SetAlpha(unsigned char a) { Channels.Alpha = a; }

    void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
    {
        SetRGB(r, g, b);
        SetAlpha(a);
    }
    void SetRGB(unsigned char r, unsigned char g, unsigned char b)
    {
        SetRed(r);
        SetGreen(g);
        SetBlue(b);
    }
};

} // namespace Scaleform

namespace Scaleform { namespace Render {

typedef unsigned char UByte;
typedef unsigned      UInt32;
typedef unsigned long long UPInt;
typedef int           SInt32;

template<class T>
class Size
{
public:
    Size() : Width(0), Height(0) {}
    Size(T w, T h) : Width(w), Height(h) {}

    T Width;    // 0x00
    T Height;   // 0x04
};

typedef Size<UInt32> ImageSize;

// One addressable plane of an image: its size, its stride and its pixels.
struct ImagePlane
{
    ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

    ImageSize GetSize() const { return ImageSize(Width, Height); }

    UInt32  Width;      // 0x00
    UInt32  Height;     // 0x04
    UPInt   Pitch;      // 0x08
    UPInt   DataSize;   // 0x10
    UByte*  pData;      // 0x18
};

// The pixels of an image: its format and the planes they live in.
class ImageData
{
public:
    void GetPlane(unsigned index, ImagePlane* pplane) const;

    ImageSize GetSize() const { return pPlanes[0].GetSize(); }

    UInt32          Format;         // 0x00
    UInt32          Use;            // 0x04
    UByte           Flags;          // 0x08
    UByte           LevelCount;     // 0x09
    unsigned short  RawPlaneCount;  // 0x0a
    ImagePlane*     pPlanes;        // 0x10
    void*           pPalette;       // 0x18
    ImagePlane      Plane0;         // 0x20
};

struct ImageSwizzlerContext;

// Reads and writes single pixels of an image in the image's own format.
class ImageSwizzler
{
public:
    virtual ~ImageSwizzler() {}                                              // 0x00
    virtual void Initialize(ImageSwizzlerContext&) {}                        // 0x08
    virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned y);        // 0x10
    // The two pixel setters share their pair of slots in the table: the colour
    // one comes after the packed one, which the command uses.
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, Color c);    // 0x20
    virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x, UInt32 c);   // 0x18
    virtual Color GetPixelInScanline(ImageSwizzlerContext& ctx, unsigned x);            // 0x28
};

// The operational data of one swizzler, kept where the swizzling happens.
struct ImageSwizzlerContext
{
    ImageSwizzlerContext(ImageSwizzler& swizzler, ImageData* d) :
        Swizzler(swizzler), pCurrentScanline(0), pImage(d), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
    {
        Swizzler.Initialize(*this);
    }

    ImageSwizzler&  Swizzler;               // 0x00
    UByte*          pCurrentScanline;       // 0x08
    ImageData*      pImage;                 // 0x10
    unsigned        CachedBlockY;           // 0x18
    const int*      CachedBlockLine;        // 0x20
    ImagePlane*     pPlane;                 // 0x28

    void CacheScanline(unsigned y)                { Swizzler.CacheScanline(*this, y); }
    void SetPixelInScanline(unsigned x, UInt32 c) { Swizzler.SetPixelInScanline(*this, x, c); }
    void SetPixelInScanline(unsigned x, Color c)  { Swizzler.SetPixelInScanline(*this, x, c.ToColor32()); }
    Color GetPixelInScanline(unsigned x)          { return Swizzler.GetPixelInScanline(*this, x); }

    // A context is set up in place and never copied into another one.
        ImageSwizzlerContext& operator=(const ImageSwizzlerContext& other)
        { (void)other; return *this; }
};

// The texture manager hands out the swizzler the software rasterizer runs on.
class TextureManager
{
public:
    virtual void Unused00(); virtual void Unused01(); virtual void Unused02();
    virtual void Unused03(); virtual void Unused04(); virtual void Unused05();
    virtual void Unused06(); virtual void Unused07(); virtual void Unused08();
    virtual void Unused09(); virtual void Unused10(); virtual void Unused11();
    virtual void Unused12(); virtual void Unused13(); virtual void Unused14();

    virtual ImageSwizzler& GetImageSwizzler() const;    // 0x78
};

// The render device. Only the texture manager accessor is named; the entries in
// front of it keep their places in the device's table.
class HAL
{
public:
    virtual void Unused00(); virtual void Unused01(); virtual void Unused02();
    virtual void Unused03(); virtual void Unused04(); virtual void Unused05();
    virtual void Unused06(); virtual void Unused07(); virtual void Unused08();
    virtual void Unused09(); virtual void Unused10(); virtual void Unused11();
    virtual void Unused12(); virtual void Unused13(); virtual void Unused14();
    virtual void Unused15(); virtual void Unused16(); virtual void Unused17();
    virtual void Unused18(); virtual void Unused19(); virtual void Unused20();
    virtual void Unused21(); virtual void Unused22(); virtual void Unused23();
    virtual void Unused24(); virtual void Unused25(); virtual void Unused26();
    virtual void Unused27(); virtual void Unused28(); virtual void Unused29();
    virtual void Unused30(); virtual void Unused31(); virtual void Unused32();
    virtual void Unused33(); virtual void Unused34(); virtual void Unused35();
    virtual void Unused36(); virtual void Unused37(); virtual void Unused38();
    virtual void Unused39(); virtual void Unused40(); virtual void Unused41();
    virtual void Unused42(); virtual void Unused43(); virtual void Unused44();
    virtual void Unused45(); virtual void Unused46(); virtual void Unused47();
    virtual void Unused48(); virtual void Unused49(); virtual void Unused50();
    virtual void Unused51(); virtual void Unused52(); virtual void Unused53();
    virtual void Unused54(); virtual void Unused55(); virtual void Unused56();
    virtual void Unused57(); virtual void Unused58(); virtual void Unused59();
    virtual void Unused60();

    virtual TextureManager* GetTextureManager() const;  // 0x1e8
};

// What a command is run against: the 2D renderer and the device.
struct DICommandContext
{
    void*   pR2D;   // 0x00
    HAL*    pHAL;   // 0x08
};

// An image the game draws into; a transparent one has an alpha channel to read.
class DrawableImage
{
public:
    // True when the image carries transparency.
    bool IsTransparent() const { return Transparent; }

private:
    // The rest of the image object; only the transparency flag is read here.
    UByte   Reserved[0x48];     // 0x00
    bool    Transparent;        // 0x48
};

// A counted pointer: the wrapped object sits at offset 0.
template<class T>
class Ptr
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;     // 0x00
};

template<class T>
class Rect
{
public:
    T Left;     // 0x00
    T Top;      // 0x04
    T Right;    // 0x08
    T Bottom;   // 0x0c
};

template<class T>
class Point
{
public:
    T x;        // 0x00
    T y;        // 0x04
};

// A queued image command: it holds the destination image it writes into.
struct DICommand
{
    virtual ~DICommand() {}                                                     // 0x00
    virtual int      GetType() const = 0;                                       // 0x08
    virtual unsigned GetCPUCaps() const = 0;                                    // 0x10
    virtual unsigned GetRenderCaps() const;                                     // 0x18
    virtual unsigned GetSize() const = 0;                                       // 0x20
    virtual unsigned GetSourceImages(void*) const;                              // 0x28
    virtual void     ExecuteHW(DICommandContext&) const {}                      // 0x30
    virtual void     ExecuteSW(DICommandContext& context, ImageData& dest,
                               ImageData** psrc) const {}                       // 0x38

    Ptr<DrawableImage>  pImage;     // 0x08
};

// A queued image command that also reads a source image through a rectangle.
struct DICommand_SourceRect : public DICommand
{
    Ptr<DrawableImage>  pSource;        // 0x10
    Rect<SInt32>        SourceRect;     // 0x18
    Point<SInt32>       DestPoint;      // 0x28
};

// A command that also writes into a second image.
struct DICommand_Compare : public DICommand_SourceRect
{
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const;

    Ptr<DrawableImage>  pImageCompare1; // 0x30
};

void DICommand_Compare::ExecuteSW(DICommandContext& context,
                                  ImageData& dest,
                                  ImageData** psrc) const
{
    const ImageData& src0 = *psrc[0];
    const ImageData& src1 = *psrc[1];
    ImagePlane d, s[2];
    dest.GetPlane(0, &d);
    src0.GetPlane(0, &s[0]);
    src1.GetPlane(0, &s[1]);

    ImageSwizzlerContext dstSwiz(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);
    ImageSwizzlerContext src0Swiz(context.pHAL->GetTextureManager()->GetImageSwizzler(), &(*psrc[0]));
    ImageSwizzlerContext src1Swiz(context.pHAL->GetTextureManager()->GetImageSwizzler(), &(*psrc[1]));

    for (unsigned y = 0; y < src0.GetSize().Height; ++y)
    {
        dstSwiz.CacheScanline(y);
        src0Swiz.CacheScanline(y);
        src1Swiz.CacheScanline(y);

        for (unsigned x = 0; x < src0.GetSize().Width; ++x)
        {
            Color s0Col = src0Swiz.GetPixelInScanline(x);
            Color s1Col = src1Swiz.GetPixelInScanline(x);

            UByte s0Alpha = pSource->IsTransparent() ? s0Col.GetAlpha() : 255;
            UByte s1Alpha = pImageCompare1->IsTransparent() ? s1Col.GetAlpha() : 255;

            UByte delta[4] = { s0Col.GetRed()   - s1Col.GetRed(),
                               s0Col.GetGreen() - s1Col.GetGreen(),
                               s0Col.GetBlue()  - s1Col.GetBlue(),
                               s0Alpha          - s1Alpha };
            // If no colour channel is different the result is white with the
            // alpha difference as its alpha; if any is, the difference itself
            // is the result, made opaque.
            if (delta[0] == 0 && delta[1] == 0 && delta[2] == 0 && delta[3] != 0)
            {
                delta[2] = delta[1] = delta[0] = 0xff;
            }
            else
            {
                delta[3] = 0xff;
            }

            Color dCol(delta[0], delta[1], delta[2], delta[3]);
            dstSwiz.SetPixelInScanline(x, dCol.ToColor32());
        }
    }
}

}} // namespace Scaleform::Render
}   // namespace ns_Scaleform_Render_DICommand_Compare_ExecuteSW

// @f4 0x1423fcbb0  Scaleform/render/Render_DrawableImage_SW.cpp:337
namespace ns_Scaleform_Render_DICommand_FillRect_ExecuteSW {
// src: PC_PDB_2019 0x1423fcbb0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    namespace Render
    {
        struct ImageSwizzlerContext;
        class ImageData;
        class Renderer2D;

        // src: PDB 1.10.155 (members, constructor, ToColor32)
        class Color
        {
        public:
            Color() {}

            unsigned long ToColor32() const { return Raw; }

            union
            {
                unsigned long Raw;
                uint8_t unknown000[0x4];
            };
        };

        // src: PDB 1.10.155 (members)
        template <class T>
        class Size
        {
        public:
            Size(T sizeX, T sizeY) : Width(sizeX), Height(sizeY) {}

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (members)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (base, constructors, Intersects, IntersectRect)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect() { this->x1 = this->y1 = this->x2 = this->y2 = 0; }

            Rect(T minX, T minY, T maxX, T maxY)
            {
                this->x1 = minX;
                this->y1 = minY;
                this->x2 = maxX;
                this->y2 = maxY;
            }

            // true when the two rectangles overlap or touch
            bool Intersects(const Rect<T>& other) const
            {
                if (this->y2 >= other.y1 && other.y2 >= this->y1)
                {
                    if (other.x2 >= this->x1 && this->x2 >= other.x1)
                    {
                        return true;
                    }
                }
                return false;
            }

            // writes the common part of both rectangles; false when they are apart
            bool IntersectRect(Rect<T>* out, const Rect<T>& other) const
            {
                if (!Intersects(other))
                {
                    return false;
                }
                out->x1 = (this->x1 > other.x1) ? this->x1 : other.x1;
                out->x2 = (this->x2 > other.x2) ? other.x2 : this->x2;
                out->y1 = (this->y1 > other.y1) ? this->y1 : other.y1;
                out->y2 = (this->y2 > other.y2) ? other.y2 : this->y2;
                return true;
            }
        };

        // src: PDB 1.10.155 (members, GetSize)
        struct ImagePlane
        {
            Size<unsigned long> GetSize() const { return Size<unsigned long>(Width, Height); }

            unsigned long Width;
            unsigned long Height;
            unsigned __int64 Pitch;
            unsigned __int64 DataSize;
            unsigned char* pData;
        };

        // src: PDB 1.10.155 (member, GetSize)
        class ImageData
        {
        public:
            Size<unsigned long> GetSize() const { return pPlanes[0].GetSize(); }

            uint8_t unknown000[0x10];
            ImagePlane* pPlanes;
            uint8_t unknown018[0x28];
        };

        // src: PDB 1.10.155 (slots 0-5)
        class ImageSwizzler
        {
        public:
            virtual ~ImageSwizzler() {}
            virtual void Initialize(ImageSwizzlerContext&) {}
            virtual void CacheScanline(ImageSwizzlerContext& state, unsigned int row);
            // the compiler lays out overloads in reverse order: Color goes to slot 4, unsigned long to slot 3
            virtual void SetPixelInScanline(ImageSwizzlerContext& state, unsigned int column, Color value);
            virtual void SetPixelInScanline(ImageSwizzlerContext& state, unsigned int column, unsigned long value);
            virtual Color GetPixelInScanline(ImageSwizzlerContext& state, unsigned int column);
        };

        struct ImagePlane;

        // src: PDB 1.10.155 (members, constructor, CacheScanline, SetPixelInScanline)
        struct ImageSwizzlerContext
        {
            ImageSwizzlerContext(ImageSwizzler& converter, ImageData* image)
                : Swizzler(converter), pCurrentScanline(0), pImage(image), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
            {
                Swizzler.Initialize(*this);
            }

            void CacheScanline(unsigned int row) { Swizzler.CacheScanline(*this, row); }
            void SetPixelInScanline(unsigned int column, unsigned long value) { Swizzler.SetPixelInScanline(*this, column, value); }

            ImageSwizzler& Swizzler;
            unsigned char* pCurrentScanline;
            ImageData* pImage;
            unsigned int CachedBlockY;
            const int* CachedBlockLine;
            ImagePlane* pPlane;
        };

        // src: PDB 1.10.155 (slot 15)
        class TextureManager
        {
        public:
            virtual ~TextureManager();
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
            virtual ImageSwizzler& GetImageSwizzler() const;
        };

        // src: PDB 1.10.155 (slot 61)
        class HAL
        {
        public:
            virtual ~HAL();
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
            virtual TextureManager* GetTextureManager() const = 0;
        };

        // src: PDB 1.10.155 (members)
        struct DICommandContext
        {
            Renderer2D* pR2D;
            HAL* pHAL;
        };

        // src: PDB 1.10.155 (members, IsTransparent)
        class DrawableImage
        {
        public:
            bool IsTransparent() const { return Transparent; }

            uint8_t unknown000[0x48];
            bool Transparent;
        };

        // src: PDB 1.10.155 (member, operator->)
        template <class T>
        class Ptr
        {
        public:
            T* operator->() const { return pObject; }

            T* pObject;
        };

        // src: PDB 1.10.155 (slot 0, members)
        struct DICommand
        {
            virtual ~DICommand();

            Ptr<DrawableImage> pImage;
        };

        template <class Self, class Parent>
        struct DICommandImpl : public Parent
        {
        };

        // src: PDB 1.10.155 (base, members, ExecuteSW)
        struct DICommand_FillRect : public DICommandImpl<DICommand_FillRect, DICommand>
        {
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData**) const;

            Rect<long> ApplyRect;
            Color FillColor;
        };

        void DICommand_FillRect::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData**) const
        {
            ImageSwizzlerContext dstSwiz =
                ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);

            // clip the requested rectangle to the image; nothing to do when it lies outside
            Rect<long> bounds(0, 0, dest.GetSize().Width, dest.GetSize().Height);
            Rect<long> area;
            if (!bounds.IntersectRect(&area, ApplyRect))
            {
                return;
            }

            // an opaque image gets the colour with full alpha
            unsigned long color = FillColor.ToColor32();
            if (!pImage->IsTransparent())
            {
                color |= 0xFFu << 24;
            }

            for (int row = area.y1; row < area.y2; ++row)
            {
                dstSwiz.CacheScanline(row);
                for (int column = area.x1; column < area.x2; ++column)
                {
                    dstSwiz.SetPixelInScanline(column, color);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_FillRect_ExecuteSW

// @f4 0x1423fd110  Scaleform/render/Render_DrawableImage_SW.cpp:407
namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_ExecuteSW {
// src: PC_PDB_2019 0x1423fd110 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    namespace Alg
    {
        template <class T>
        inline T Min(T first, T second)
        {
            return (first < second) ? first : second;
        }

        template <class T>
        inline T Max(T first, T second)
        {
            return (second < first) ? first : second;
        }
    }

    namespace Render
    {
        struct ImageSwizzlerContext;
        class ImageData;
        class Renderer2D;

        // src: PDB 1.10.155 (members, constructor, ToColor32)
        class Color
        {
        public:
            Color() {}

            unsigned long ToColor32() const { return Raw; }

            union
            {
                unsigned long Raw;
                uint8_t unknown000[0x4];
            };
        };

        // src: PDB 1.10.155 (members)
        template <class T>
        class Size
        {
        public:
            Size(T width, T height) : Width(width), Height(height) {}

            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (members)
        template <class T>
        class Point
        {
        public:
            Point(T px, T py) : x(px), y(py) {}

            T x;
            T y;
        };

        // src: PDB 1.10.155 (members)
        template <class T>
        struct RectData
        {
            T x1;
            T y1;
            T x2;
            T y2;
        };

        // src: PDB 1.10.155 (base, constructors)
        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(const Point<T>& topLeft, const Point<T>& bottomRight)
            {
                this->x1 = topLeft.x;
                this->y1 = topLeft.y;
                this->x2 = bottomRight.x;
                this->y2 = bottomRight.y;
            }

            // a rectangle at the origin of the given size
            explicit Rect(const Size<T>& size)
            {
                this->x1 = 0;
                this->y1 = 0;
                this->x2 = size.Width;
                this->y2 = size.Height;
            }
        };

        // src: PDB 1.10.155 (members, GetSize)
        struct ImagePlane
        {
            Size<unsigned long> GetSize() const { return Size<unsigned long>(Width, Height); }

            unsigned long Width;
            unsigned long Height;
            unsigned __int64 Pitch;
            unsigned __int64 DataSize;
            unsigned char* pData;
        };

        // src: PDB 1.10.155 (member, GetSize)
        class ImageData
        {
        public:
            Size<unsigned long> GetSize() const { return pPlanes[0].GetSize(); }

            uint8_t unknown000[0x10];
            ImagePlane* pPlanes;
            uint8_t unknown018[0x28];
        };

        // src: PDB 1.10.155 (slots 0-5)
        class ImageSwizzler
        {
        public:
            virtual ~ImageSwizzler() {}
            virtual void Initialize(ImageSwizzlerContext&) {}
            virtual void CacheScanline(ImageSwizzlerContext& ctx, unsigned int y);
            virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned int x, unsigned long c);
            virtual void SetPixelInScanline(ImageSwizzlerContext& ctx, unsigned int x, Color c);
            virtual Color GetPixelInScanline(ImageSwizzlerContext& ctx, unsigned int x);
        };

        struct ImagePlane;

        // src: PDB 1.10.155 (members, constructor, CacheScanline, GetPixelInScanline)
        struct ImageSwizzlerContext
        {
            ImageSwizzlerContext(ImageSwizzler& converter, ImageData* image)
                : Swizzler(converter), pCurrentScanline(0), pImage(image), CachedBlockY(0), CachedBlockLine(0), pPlane(0)
            {
                Swizzler.Initialize(*this);
            }

            void CacheScanline(unsigned int y) { Swizzler.CacheScanline(*this, y); }
            Color GetPixelInScanline(unsigned int x) { return Swizzler.GetPixelInScanline(*this, x); }

            ImageSwizzler& Swizzler;
            unsigned char* pCurrentScanline;
            ImageData* pImage;
            unsigned int CachedBlockY;
            const int* CachedBlockLine;
            ImagePlane* pPlane;
        };

        // src: PDB 1.10.155 (slot 15)
        class TextureManager
        {
        public:
            virtual ~TextureManager();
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
            virtual ImageSwizzler& GetImageSwizzler() const;
        };

        // src: PDB 1.10.155 (slot 61)
        class HAL
        {
        public:
            virtual ~HAL();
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
            virtual TextureManager* GetTextureManager() const = 0;
        };

        // src: PDB 1.10.155 (members)
        struct DICommandContext
        {
            Renderer2D* pR2D;
            HAL* pHAL;
        };

        // src: PDB 1.10.155 (slot 0, layout)
        struct DICommand
        {
            virtual ~DICommand();

            uint8_t unknown008[0x8];
        };

        template <class Derived, class Base>
        struct DICommandImpl : public Base
        {
        };

        // src: PDB 1.10.155 (base, members, ExecuteSW)
        struct DICommand_GetColorBoundsRect : public DICommandImpl<DICommand_GetColorBoundsRect, DICommand>
        {
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData**) const;

            unsigned long Mask;
            unsigned long SearchColor;
            bool FindColor;
            Rect<long>* Result;
        };

        void DICommand_GetColorBoundsRect::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData**) const
        {
            ImageSwizzlerContext dstSwiz =
                ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);

            // scan every pixel; the bounds grow around each one that passes the colour test
            bool found = false;
            Point<long> low = Point<long>(dest.GetSize().Width, dest.GetSize().Height);
            Point<long> high = Point<long>(0, 0);
            for (unsigned int y = 0; y < dest.GetSize().Height; ++y)
            {
                dstSwiz.CacheScanline(y);
                for (unsigned int x = 0; x < dest.GetSize().Width; ++x)
                {
                    Color c = dstSwiz.GetPixelInScanline(x);
                    if ((FindColor && (c.ToColor32() & Mask) == SearchColor) ||
                        (!FindColor && (c.ToColor32() & Mask) != SearchColor))
                    {
                        low.x = Alg::Min<long>(low.x, x);
                        low.y = Alg::Min<long>(low.y, y);
                        high.x = Alg::Max<long>(high.x, x + 1);
                        high.y = Alg::Max<long>(high.y, y + 1);
                        found = true;
                    }
                }
            }

            // nothing found gives an empty rectangle at the origin
            if (Result)
            {
                if (found)
                {
                    *Result = Rect<long>(low, high);
                }
                else
                {
                    *Result = Rect<long>(Size<long>(0, 0));
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_GetColorBoundsRect_ExecuteSW

// @f4 0x1423fd2a0  Scaleform/render/Render_DrawableImage_SW.cpp:442
struct DrawContext;
struct DrawArguments;

struct DrawDispatch
{
    void* destructor;
    void (*begin)(DrawContext*, DrawArguments*);
    void (*render)(DrawContext*, DrawArguments*, uint32_t);
    void* end;
    void* reset;
    void (*query)(DrawContext*, uint32_t*, DrawArguments*, uint32_t);
};

struct DrawContext
{
    const DrawDispatch* dispatch;
};

struct DrawArguments
{
    DrawContext* context;
    void* state;
    const void* input;
    uint32_t flags;
    void* output;
    void* callback;
};

struct DrawProvider
{
    typedef DrawContext* (*GetContext)(DrawProvider*);
    const GetContext* dispatch;

    DrawContext* GetDrawContext()
    {
        return dispatch[0x78 / sizeof(void*)](this);
    }
};

struct DrawOwner
{
    typedef DrawProvider* (*GetProvider)(DrawOwner*);
    const GetProvider* dispatch;

    DrawProvider* GetDrawProvider()
    {
        return dispatch[0x1e8 / sizeof(void*)](this);
    }
};

struct DrawRequest
{
    const void* resource;
    DrawOwner* owner;
};

struct DrawOperation
{
    const void* vtable;
    void* resource;
    uint32_t queryKind;
    uint32_t drawMode;
    uint32_t* result;
};

void Scaleform_Render_DICommand_GetPixel32_ExecuteSW(DrawOperation* operation, const DrawRequest& request, const void* input)
{
    DrawContext* context = request.owner->GetDrawProvider()->GetDrawContext();
    DrawArguments args;
    args.state = 0;
    args.input = input;
    args.flags = 0;
    args.output = 0;
    args.callback = 0;
    args.context = context;

    context->dispatch->begin(context, &args);
    args.context->dispatch->render(args.context, &args, operation->drawMode);
    if (operation->result)
    {
        uint32_t result;
        args.context->dispatch->query(args.context, &result, &args, operation->queryKind);
        *operation->result = result;
    }
}

// @f4 0x1423fd340  Scaleform/render/Render_DrawableImage_SW.cpp:450
namespace ns_Scaleform_Render_DICommand_GetPixels_ExecuteSW {
struct DICommandContext;
struct HAL;
struct TextureManager;
struct ImageSwizzler;
struct DICommand_GetPixels;
struct Object6;
struct DIPixelProvider;

struct DICommandContext
{
    uint8_t pad0[0x8];
    HAL* m8; // +0x8
};

struct HAL
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual TextureManager* vf61(DICommandContext*, void*);
};

struct TextureManager
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual ImageSwizzler* vf15();
};

struct ImageSwizzler
{
    virtual void vf0();
    virtual void* vf1(void*);
};

struct DICommand_GetPixels
{
    uint8_t pad0[0x10];
    int SourceRect_x1; // +0x10
    int SourceRect_y1; // +0x14
    int SourceRect_x2; // +0x18
    int SourceRect_y2; // +0x1c
    DIPixelProvider* Provider; // +0x20
};

struct Object6
{
    virtual void vf0();
    virtual void Initialize();
    virtual void* CacheScanline(void*, int);
    virtual void vf3();
    virtual void vf4();
    virtual void* GetPixelInScanline(void*, void*, int);
};

struct DIPixelProvider
{
    virtual void vf0();
    virtual void GetLength();
    virtual void ReadNextPixel();
    virtual void* WriteNextPixel(int);
};

struct StackObj20
{
    Object6* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    void* m28; // +0x28
};


void Scaleform_Render_DICommand_GetPixels_ExecuteSW(DICommand_GetPixels* apArg1, DICommandContext* context, void* dest)
{
    StackObj20 mappedSwizzler;
    int tmp2;
    TextureManager* result = (TextureManager*)(context->m8->vf61(context, dest));
    ImageSwizzler* result2 = result->vf15();
    mappedSwizzler.m10 = dest;
    mappedSwizzler.m8 = 0;
    mappedSwizzler.m18 = 0;
    mappedSwizzler.m20 = 0;
    mappedSwizzler.m28 = 0;
    mappedSwizzler.m0 = (Object6*)result2;
    result2->vf1(&mappedSwizzler);
    unsigned __int64 value11 = (unsigned __int64)dest;
    int value12 = apArg1->SourceRect_y1;
    if (apArg1->SourceRect_y1 < apArg1->SourceRect_y2)
    {
        int value4 = apArg1->SourceRect_y1;
        int cur = value4;
        int cur2;
        do
        {
            mappedSwizzler.m0->CacheScanline(&mappedSwizzler, cur);
            int value7 = apArg1->SourceRect_x1;
            cur2 = value7;
            while ((cur2) < apArg1->SourceRect_x2)
            {
                mappedSwizzler.m0->GetPixelInScanline(&tmp2, &mappedSwizzler, cur2);
                apArg1->Provider->WriteNextPixel(tmp2);
                cur2 = cur2 + 1;
            }
            cur = cur + 1;
        } while ((cur) < apArg1->SourceRect_y2);
        value11 = cur2;
        value12 = cur;
    }
}
}   // namespace ns_Scaleform_Render_DICommand_GetPixels_ExecuteSW

// @f4 0x1423fd420  Scaleform/render/Render_DrawableImage_SW.cpp:466
// src: PC_PDB_2019 0x1423fd420

struct Dims {
    int w;
    int h;
};

struct ImageInfo {
    uint8_t unk00[0x10];
    Dims* dims;
};

struct PixelCtx;

struct PixelAccessor {
    virtual void fn00();
    virtual void begin(PixelCtx* ctx);
    virtual void setRow(PixelCtx* ctx, int y);
    virtual void fn18();
    virtual void fn20();
    virtual void getPixel(uint32_t* out, PixelCtx* ctx, int x);
};

struct PixelCtx {
    PixelAccessor* acc;
    uint64_t p08;
    ImageInfo* info;
    uint32_t d18;
    uint32_t pad1c;
    uint64_t q20;
    uint64_t q28;
};

struct Surface {
    virtual void f00(); virtual void f08(); virtual void f10(); virtual void f18();
    virtual void f20(); virtual void f28(); virtual void f30(); virtual void f38();
    virtual void f40(); virtual void f48(); virtual void f50(); virtual void f58();
    virtual void f60(); virtual void f68(); virtual void f70();
    virtual PixelAccessor* createAccessor();
};

struct RenderTargetInner {
    virtual void f00(); virtual void f08(); virtual void f10(); virtual void f18();
    virtual void f20(); virtual void f28(); virtual void f30(); virtual void f38();
    virtual void f40(); virtual void f48(); virtual void f50(); virtual void f58();
    virtual void f60(); virtual void f68(); virtual void f70(); virtual void f78();
    virtual void f80(); virtual void f88(); virtual void f90(); virtual void f98();
    virtual void fa0(); virtual void fa8(); virtual void fb0(); virtual void fb8();
    virtual void fc0(); virtual void fc8(); virtual void fd0(); virtual void fd8();
    virtual void fe0(); virtual void fe8(); virtual void ff0(); virtual void ff8();
    virtual void f100(); virtual void f108(); virtual void f110(); virtual void f118();
    virtual void f120(); virtual void f128(); virtual void f130(); virtual void f138();
    virtual void f140(); virtual void f148(); virtual void f150(); virtual void f158();
    virtual void f160(); virtual void f168(); virtual void f170(); virtual void f178();
    virtual void f180(); virtual void f188(); virtual void f190(); virtual void f198();
    virtual void f1a0(); virtual void f1a8(); virtual void f1b0(); virtual void f1b8();
    virtual void f1c0(); virtual void f1c8(); virtual void f1d0(); virtual void f1d8();
    virtual void f1e0();
    virtual Surface* getSurface();
};

struct RenderTarget {
    uint8_t unk00[0x8];
    RenderTargetInner* inner;
};

struct Histogram {
    uint8_t unk00[0x10];
    int x0;
    int y0;
    int x1;
    int y1;
    uint32_t* bins;

    void compute(RenderTarget* rt, ImageInfo* info);
};

static inline int minInt(int a, int b) {
    return a < b ? a : b;
}

void Histogram::compute(RenderTarget* rt, ImageInfo* info) {
    PixelAccessor* acc = rt->inner->getSurface()->createAccessor();
    PixelCtx ctx;
    ctx.info = info;
    ctx.p08 = 0;
    ctx.d18 = 0;
    ctx.q20 = 0;
    ctx.q28 = 0;
    ctx.acc = acc;
    acc->begin(&ctx);

    int y = y0;
    if (y < 0) {
        y = 0;
    }
    for (; y < minInt(info->dims->h, y1); ++y) {
        ctx.acc->setRow(&ctx, y);
        int x = x0;
        if (x < 0) {
            x = 0;
        }
        for (; x < minInt(info->dims->w, x1); ++x) {
            uint32_t px;
            ctx.acc->getPixel(&px, &ctx, x);
            uint32_t p = px;
            bins[(p & 0xffU) + 0x200U]++;
            p >>= 8;
            bins[(p & 0xffU) + 0x100U]++;
            p >>= 8;
            bins[p & 0xffU]++;
            p >>= 8;
            bins[(p & 0xffU) + 0x300U]++;
        }
    }
}

// @f4 0x1423fd570  Scaleform/render/Render_DrawableImage_SW.cpp:487
namespace ns_Scaleform_Render_DICommand_HitTest_ExecuteSW {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_SW.cpp, DICommand_HitTest::ExecuteSW
// src: PC_PDB_2019 0x1423fd570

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
    Size() {}
    Size(T w, T h) : Width(w), Height(h) {}
    Size(const Size<T>& s) : Width(s.Width), Height(s.Height) {}
};
typedef Size<UInt32> ImageSize;

template<class T> struct Rect
{
    T x1, y1, x2, y2;
    T Width() const { return x2 - x1; }
    T Height() const { return y2 - y1; }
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
    ImageSize GetSize() const { return ImageSize(Width, Height); }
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
    UInt32 GetWidth() const { return pPlanes[0].Width; }
    UInt32 GetHeight() const { return pPlanes[0].Height; }
    void Scaleform_Render_ImageData_GetPlane(unsigned index, ImagePlane* plane) const;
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


class Image
{
public:
    virtual ~Image();
    virtual void i1();
    virtual void i2();
    virtual void i3();
    virtual void i4();
    virtual ImageSize GetSize() const;
};

template<class C> class Ptr
{
public:
    C* pObject;
    C* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }
};

class DICommand_HitTest
{
public:
    virtual ~DICommand_HitTest();
    void*           pNextCmd;
    Ptr<Image>      SecondImage;
    Rect<SInt32>    SecondArea;
    Point<SInt32>   FirstPoint;
    Point<SInt32>   SecondPoint;
    UInt32          FirstThreshold;
    UInt32          SecondThreshold;
    bool*           Result;

    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const;
};

void DICommand_HitTest::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const
{
    if (!SecondImage)
    {
        ImageSwizzlerContext imgSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);

        Size<SInt32> compareDimensions = Size<SInt32>(
            Alg::Min<SInt32>(dest.GetSize().Width, SecondArea.Width()),
            Alg::Min<SInt32>(dest.GetSize().Height, SecondArea.Height()));

        for ( SInt32 y = Alg::Max<SInt32>(0, SecondArea.y1 - FirstPoint.y); y < SecondArea.y1 - FirstPoint.y + compareDimensions.Height; ++y )
        {
            if ( y < 0 || y >= (SInt32)dest.GetHeight())
                break;
            imgSwiz.CacheScanline(y);
            for ( SInt32 x = Alg::Max<SInt32>(0, SecondArea.x1 - FirstPoint.x); x < SecondArea.x1 - FirstPoint.x + compareDimensions.Width; ++x )
            {
                if (x < 0 || x >= (SInt32)dest.GetWidth())
                    break;
                Color c0 = imgSwiz.GetPixelInScanline(x);
                if ( c0.GetAlpha() < FirstThreshold )
                    continue;

                if (Result)
                    *Result = true;
                return;
            }
        }
    }
    else
    {
        ImageSwizzlerContext img0Swiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);
        ImageSwizzlerContext img1Swiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), psrc[0]);

        Size<SInt32> compareDimensions = Size<SInt32>(
            Alg::Min(dest.GetSize().Width, SecondImage->GetSize().Width),
            Alg::Min(dest.GetSize().Height, SecondImage->GetSize().Height));

        for ( SInt32 y0 = Alg::Max<SInt32>(0, SecondPoint.y - FirstPoint.y); y0 < SecondPoint.y - FirstPoint.y + compareDimensions.Height; ++y0 )
        {
            SInt32 y1 = y0 - SecondPoint.y + FirstPoint.y;
            if ( y0 < 0 || y0 >= (SInt32)dest.GetHeight() ||
                y1 < 0 || y1 >= (SInt32)psrc[0]->GetHeight() )
                break;

            img0Swiz.CacheScanline(y0);
            img1Swiz.CacheScanline(y1);

            for ( SInt32 x0 = Alg::Max<SInt32>(0, SecondPoint.x - FirstPoint.x); x0 < SecondPoint.x - FirstPoint.x + compareDimensions.Width; ++x0 )
            {
                SInt32 x1 = x0 - SecondPoint.x + FirstPoint.x;
                if ( x0 < 0 || x0 >= (SInt32)dest.GetWidth() ||
                    x1 < 0 || x1 >= (SInt32)psrc[0]->GetWidth() )
                    break;
                Color c0 = img0Swiz.GetPixelInScanline(x0);
                if ( c0.GetAlpha() < FirstThreshold )
                    continue;
                Color c1 = img1Swiz.GetPixelInScanline(x1);
                if ( c1.GetAlpha() < SecondThreshold )
                    continue;

                if (Result)
                    *Result = true;
                return;
            }
        }
    }

    if (Result)
        *Result = false;
}

}}
}   // namespace ns_Scaleform_Render_DICommand_HitTest_ExecuteSW

// @f4 0x1423fe250  Scaleform/render/Render_DrawableImage_SW.cpp:797
namespace ns_Scaleform_Render_DICommand_PerlinNoise_ExecuteSW {
// src: PC_PDB_2019 0x1423fe250 (function name, parameter names)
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

            Color(unsigned int raw32) { Raw = raw32; }
            void SetRGBFloat(float r, float g, float b)
            {
                SetRed((unsigned char)(r * 255));
                SetGreen((unsigned char)(g * 255));
                SetBlue((unsigned char)(b * 255));
            }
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
        // src: PDB 1.10.155 (struct, the prime numbers one noise channel uses)
        struct NoisePrimeSet
        {
            unsigned int primes[4];
        };

        // The generator's table of eight prime sets (a static member of the generator in the library), written as a namespace-scope table.
        extern const NoisePrimeSet Scaleform_Render_PerlinGenerator_NoisePrimeFactors[8];

        // src: PDB 1.10.155 (class, the noise generator: its prime set, InterpolatedNoise, SmoothNoise, Noise)
        class PerlinGenerator
        {
        public:
            PerlinGenerator(unsigned seed, unsigned channel) { PrimeSet = Scaleform_Render_PerlinGenerator_NoisePrimeFactors[(seed * 173 + channel * 157) % 8]; }

            float InterpolatedNoise(float x, float y)
            {
                int integer_X = int(x);
                float fractional_X = x - integer_X;

                int integer_Y = int(y);
                float fractional_Y = y - integer_Y;

                float v1 = SmoothNoise(integer_X, integer_Y);
                float v2 = SmoothNoise(integer_X + 1, integer_Y);
                float v3 = SmoothNoise(integer_X, integer_Y + 1);
                float v4 = SmoothNoise(integer_X + 1, integer_Y + 1);

                float i1 = CosInterpolate(v1, v2, fractional_X);
                float i2 = CosInterpolate(v3, v4, fractional_X);

                return CosInterpolate(i1, i2, fractional_Y);
            }

        private:
            NoisePrimeSet PrimeSet;

            float Noise(int x, int y)
            {
                int n = x + y * PrimeSet.primes[0];
                n = (n << 13) ^ n;
                return (1.0f - ((n * (n * n * PrimeSet.primes[1] + PrimeSet.primes[2]) + PrimeSet.primes[3]) & 0x7fffffff) / 1073741824.0f);
            }

            float SmoothNoise(int x, int y)
            {
                float corners = (Noise(x - 1, y - 1) + Noise(x + 1, y - 1) + Noise(x - 1, y + 1) + Noise(x + 1, y + 1)) / 16;
                float sides = (Noise(x - 1, y) + Noise(x + 1, y) + Noise(x, y - 1) + Noise(x, y + 1)) / 8;
                float center = Noise(x, y) / 4;
                return corners + sides + center;
            }

            float CosInterpolate(float a, float b, float x)
            {
                float ft = x * 3.1415927f;
                float f = (1 - cos(ft)) * .5f;
                return a * (1 - f) + b * f;
            }
        };

        // src: PDB 1.10.155 (class, members FrequencyX, FrequencyY, NumOctaves, RandomSeed, ChannelMask, GrayScale, Offsets, OffsetCount)
        class DICommand_PerlinNoise : public DICommand
        {
        public:
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const;

            float FrequencyX;
            float FrequencyY;
            unsigned int NumOctaves;
            unsigned int RandomSeed;
            unsigned int unknown020;
            unsigned int ChannelMask;
            bool GrayScale;
            float Offsets[32];
            unsigned int OffsetCount;
        };

        void DICommand_PerlinNoise::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData**) const
        {
            unsigned channelMask = ChannelMask;

            if (GrayScale)
            {
                channelMask &= ~(DrawableImage::Channel_Red | DrawableImage::Channel_Green | DrawableImage::Channel_Blue);
                channelMask |= DrawableImage::Channel_Red;
            }

            ImageSwizzlerContext dstSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);

            for (unsigned y = 0; y < dest.GetSize().Height; ++y)
            {
                dstSwiz.CacheScanline(y);
                for (unsigned x = 0; x < dest.GetSize().Width; ++x)
                {
                    Color color(0xFF000000);
                    unsigned channelCount = pImage->IsTransparent() ? 4 : 3;
                    for (unsigned channel = 0; channel < channelCount; ++channel)
                    {
                        if ((channelMask & 1 << channel) == 0)
                            continue;
                        PerlinGenerator generator(RandomSeed, channel);

                        float freqX = 2.0f / FrequencyX;
                        float freqY = 2.0f / FrequencyY;
                        float amplitude = 1.0f;
                        float noise = 0.0f;
                        float fmax = 0.0f;
                        for (unsigned octave = 0; octave < NumOctaves; ++octave)
                        {
                            float xPos = x * freqX;
                            float yPos = y * freqY;
                            if (octave < OffsetCount)
                            {
                                xPos += Offsets[octave * 2 + 0];
                                yPos += Offsets[octave * 2 + 1];
                            }
                            noise += (1.0f + generator.InterpolatedNoise(xPos, yPos)) * 0.5f * amplitude;
                            freqX *= 2.0f;
                            freqY *= 2.0f;
                            fmax += amplitude;
                            amplitude /= 2.0f;
                        }
                        noise /= fmax;

                        if (GrayScale && channel != 3)
                        {
                            color.SetRGBFloat(noise, noise, noise);
                        }
                        else
                        {
                            switch (channel)
                            {
                            default:
                            case 0: color.SetRed((unsigned char)(255 * noise)); break;
                            case 1: color.SetGreen((unsigned char)(255 * noise)); break;
                            case 2: color.SetBlue((unsigned char)(255 * noise)); break;
                            case 3: color.SetAlpha((unsigned char)(255 * noise)); break;
                            }
                        }
                    }

                    if (!pImage->IsTransparent())
                        color.SetAlpha(255);

                    dstSwiz.SetPixelInScanline(x, color.ToColor32());
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_PerlinNoise_ExecuteSW

// @f4 0x1423fe630  Scaleform/render/Render_DrawableImage_SW.cpp:932
namespace ns_Scaleform_Render_DICommand_PixelDissolve_ExecuteSW {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_SW.cpp, DICommand_PixelDissolve::ExecuteSW
// src: PC_PDB_2019 0x1423fe630

extern const unsigned Scaleform_Render_LFSR_FeedbackPoly[];

namespace Scaleform { namespace Render {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned char UByte;

namespace Alg { template<class T> inline T Min(T a, T b) { return (a < b) ? a : b; } }

template<class T> class Size
{
public:
    T Width, Height;
    Size() : Width(0), Height(0) {}
    Size(T w, T h) : Width(w), Height(h) {}
    inline T Area() const { return Width * Height; }
};

template<class T> struct Point { T x, y; };

template<class T> class Rect
{
public:
    T x1, y1, x2, y2;
    Rect() { x1 = 0; y1 = 0; x2 = 0; y2 = 0; }
    Rect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    Rect(const Size<T>& s) { x1 = 0; y1 = 0; x2 = s.Width; y2 = s.Height; }
    Rect(const Rect& rc) { x1 = rc.x1; y1 = rc.y1; x2 = rc.x2; y2 = rc.y2; }
    Rect& operator=(const Rect& rc) { x1 = rc.x1; y1 = rc.y1; x2 = rc.x2; y2 = rc.y2; return *this; }
    inline T Width() const { return x2 - x1; }
    inline T Height() const { return y2 - y1; }
    inline T Area() const { return Width() * Height(); }
    inline bool Intersects(const Rect& r) const
    {
        if ((y2 >= r.y1) && (r.y2 >= y1))
            if ((r.x2 >= x1) && (x2 >= r.x1))
                return 1;
        return 0;
    }
    inline bool IntersectRect(Rect* pdest, const Rect& r) const
    {
        if (!Intersects(r)) return 0;
        pdest->x1 = (x1 > r.x1) ? x1 : r.x1;
        pdest->x2 = (x2 > r.x2) ? r.x2 : x2;
        pdest->y1 = (y1 > r.y1) ? y1 : r.y1;
        pdest->y2 = (y2 > r.y2) ? r.y2 : y2;
        return 1;
    }
};

class Color
{
public:
    UInt32 Raw;
    Color() : Raw(0) {}
    Color(const Color& c) : Raw(c.Raw) {}
    inline UInt32 ToColor32() const { return Raw; }
};

struct ImagePlane
{
    unsigned Width, Height;
};

class ImageData
{
public:
    char        pad0[16];
    ImagePlane* pPlanes;
    inline Size<SInt32> GetSize() const { return Size<SInt32>(pPlanes[0].Width, pPlanes[0].Height); }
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
    ImageSwizzlerContext& operator=(const struct ImageSwizzlerContext& other) { return *this; }
};

class TextureManager
{
public:
    virtual ~TextureManager();
    virtual void TMSlot1();
    virtual void TMSlot2();
    virtual void TMSlot3();
    virtual void TMSlot4();
    virtual void TMSlot5();
    virtual void TMSlot6();
    virtual void TMSlot7();
    virtual void TMSlot8();
    virtual void TMSlot9();
    virtual void TMSlot10();
    virtual void TMSlot11();
    virtual void TMSlot12();
    virtual void TMSlot13();
    virtual void TMSlot14();
    virtual ImageSwizzler& GetImageSwizzler();
};

class HAL
{
public:
    virtual ~HAL();
    virtual void HALSlot1();
    virtual void HALSlot2();
    virtual void HALSlot3();
    virtual void HALSlot4();
    virtual void HALSlot5();
    virtual void HALSlot6();
    virtual void HALSlot7();
    virtual void HALSlot8();
    virtual void HALSlot9();
    virtual void HALSlot10();
    virtual void HALSlot11();
    virtual void HALSlot12();
    virtual void HALSlot13();
    virtual void HALSlot14();
    virtual void HALSlot15();
    virtual void HALSlot16();
    virtual void HALSlot17();
    virtual void HALSlot18();
    virtual void HALSlot19();
    virtual void HALSlot20();
    virtual void HALSlot21();
    virtual void HALSlot22();
    virtual void HALSlot23();
    virtual void HALSlot24();
    virtual void HALSlot25();
    virtual void HALSlot26();
    virtual void HALSlot27();
    virtual void HALSlot28();
    virtual void HALSlot29();
    virtual void HALSlot30();
    virtual void HALSlot31();
    virtual void HALSlot32();
    virtual void HALSlot33();
    virtual void HALSlot34();
    virtual void HALSlot35();
    virtual void HALSlot36();
    virtual void HALSlot37();
    virtual void HALSlot38();
    virtual void HALSlot39();
    virtual void HALSlot40();
    virtual void HALSlot41();
    virtual void HALSlot42();
    virtual void HALSlot43();
    virtual void HALSlot44();
    virtual void HALSlot45();
    virtual void HALSlot46();
    virtual void HALSlot47();
    virtual void HALSlot48();
    virtual void HALSlot49();
    virtual void HALSlot50();
    virtual void HALSlot51();
    virtual void HALSlot52();
    virtual void HALSlot53();
    virtual void HALSlot54();
    virtual void HALSlot55();
    virtual void HALSlot56();
    virtual void HALSlot57();
    virtual void HALSlot58();
    virtual void HALSlot59();
    virtual void HALSlot60();
    virtual TextureManager* GetTextureManager() const;
};

struct Renderer2D;
struct DICommandContext
{
    Renderer2D* pR2D;
    HAL*        pHAL;
};

class LFSR
{
private:
    unsigned MaximumOutput;
    unsigned FeedbackIndex;
public:
    LFSR(unsigned maximum) : MaximumOutput(maximum)
    {
        FeedbackIndex = 0;
        while (MaximumOutput > (unsigned)(1<<FeedbackIndex))
            FeedbackIndex++;
    }
    unsigned Next(int lfsr)
    {
        do
        {
            lfsr = (lfsr >> 1) ^ (-(lfsr & 1) & Scaleform_Render_LFSR_FeedbackPoly[FeedbackIndex]);
        } while ((unsigned)lfsr > MaximumOutput);
        return (unsigned)lfsr;
    }
};

class DrawableImage;

class DICommand
{
public:
    virtual ~DICommand();
    DrawableImage* pImage;
};

struct DICommand_PixelDissolve : public DICommand
{
    DrawableImage*   pSource;
    Rect<SInt32>     SourceRect;
    Point<SInt32>    DestPoint;
    unsigned         RandomSeed;
    unsigned         NumPixels;
    Color            Fill;
    mutable unsigned* Result;

    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const;
};

// src: PC_PDB_2019 0x1423fe630
void DICommand_PixelDissolve::ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc) const
{
    ImageSwizzlerContext destSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), &dest);

    if (pImage == pSource)
    {
        Rect<SInt32> dstImageRect = Rect<SInt32>(dest.GetSize());
        Rect<SInt32> clippedRect;
        if (!dstImageRect.IntersectRect(&clippedRect, SourceRect))
        {
            Result = 0;
            return;
        }
        LFSR pixelGen(clippedRect.Area());

        unsigned pixelIndex = RandomSeed;
        for (unsigned i = 0; i < NumPixels; ++i)
        {
            pixelIndex = pixelGen.Next(pixelIndex);
            destSwiz.CacheScanline((pixelIndex-1)/clippedRect.Width());
            destSwiz.SetPixelInScanline((pixelIndex-1)%clippedRect.Width(), Fill.ToColor32());
        }
        if (Result)
            *Result = pixelIndex;
    }
    else
    {
        ImageSwizzlerContext srcSwiz = ImageSwizzlerContext(context.pHAL->GetTextureManager()->GetImageSwizzler(), psrc[0]);

        Rect<SInt32> dstImageRect = Rect<SInt32>(DestPoint.x, DestPoint.y,
            dest.GetSize().Width-DestPoint.x, dest.GetSize().Height-DestPoint.y);
        if (dstImageRect.Width() <= 0 || dstImageRect.Height() <= 0)
        {
            Result = 0;
            return;
        }
        Rect<SInt32> srcClippedRect;
        if (!SourceRect.IntersectRect(&srcClippedRect, Rect<SInt32>(psrc[0]->GetSize())))
        {
            Result = 0;
            return;
        }
        Size<SInt32> dimensions(
            Alg::Min(srcClippedRect.Width(), dstImageRect.Width()),
            Alg::Min(srcClippedRect.Height(), dstImageRect.Height()));

        LFSR pixelGen(dimensions.Area());
        unsigned pixelIndex = RandomSeed;
        for (unsigned i = 0; i < NumPixels; ++i)
        {
            pixelIndex = pixelGen.Next(pixelIndex);
            srcSwiz.CacheScanline(SourceRect.y1 + (pixelIndex-1)/dimensions.Width);
            Color color = srcSwiz.GetPixelInScanline(SourceRect.x1 + (pixelIndex-1)%dimensions.Width);
            destSwiz.CacheScanline(DestPoint.y + (pixelIndex-1)/dimensions.Width);
            destSwiz.SetPixelInScanline(DestPoint.x + (pixelIndex-1)%dimensions.Width, color.ToColor32());
        }
        if (Result)
            *Result = pixelIndex;
    }
}

}}
}   // namespace ns_Scaleform_Render_DICommand_PixelDissolve_ExecuteSW

// @f4 0x1423fec40  Scaleform/render/Render_DrawableImage_SW.cpp:1037
namespace ns_Scaleform_Render_DICommand_SetPixel32_ExecuteSW {
struct CallContext;

// The result object: the used slots are 0x08, 0x10, 0x18, 0x28 and 0x78.  src: reasoned name
class ProviderResult
{
public:
    virtual void Unknown00();
    virtual void SetContext(CallContext* pContext);                                 // 0x08
    virtual void SetMode(CallContext* pContext, uint32_t uiValue);                  // 0x10
    virtual void Apply(CallContext* pContext, uint32_t uiValue, uint32_t uiFlags);  // 0x18
    virtual void Unused04();                                                        // 0x20
    virtual void Query(uint32_t* pOut, CallContext* pContext, uint32_t uiValue);    // 0x28
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual ProviderResult* GetInner();                                             // 0x78
};

// The provider the request holds at +0x08.  src: reasoned name
class HAL
{
public:
    virtual void Unknown00();
    virtual void initHAL();
    virtual void initMatrices();
    virtual void shutdownHAL();
    virtual void IsInitialized();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void FinishFrame();
    virtual void Flush();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void beginDisplay();
    virtual void endDisplay();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void CalcHWViewMatrix();
    virtual void GetOrientationMatrix();
    virtual void updateViewport();
    virtual void clearSolidRectangle();
    virtual void GetRenderBufferManager();
    virtual void GetDefaultRenderTarget();
    virtual void CreateRenderTarget();
    virtual void CreateTempRenderTarget();
    virtual void SetRenderTarget();
    virtual void PushRenderTarget();
    virtual void PopRenderTarget();
    virtual void createDefaultRenderBuffer();
    virtual void destroyRenderBuffers();
    virtual void CreatePrimitiveFill();
    virtual void IsPrepassRequired();
    virtual void SetDisplayPass();
    virtual void GetDisplayPass();
    virtual void DrawBundleEntries();
    virtual void Draw();
    virtual void DrawProcessedPrimitive();
    virtual void DrawProcessedComplexMeshes();
    virtual void PushMask_BeginSubmit();
    virtual void EndMaskSubmit();
    virtual void PopMask();
    virtual void PushBlendMode();
    virtual void PopBlendMode();
    virtual void applyBlendModeEnable();
    virtual void applyBlendModeImpl();
    virtual void applyBlendModeEnableImpl();
    virtual void shouldRenderTargetBlend();
    virtual void IsRasterModeSupported();
    virtual void PrepareCacheable();
    virtual void PushFilters();
    virtual void PopFilters();
    virtual void drawUncachedFilter();
    virtual void drawCachedFilter();
    virtual void DrawableCommandGetFlags();
    virtual void DrawableCxform();
    virtual void DrawableCompare();
    virtual void DrawableCopyChannel();
    virtual void DrawableMerge();
    virtual void DrawableCopyPixels();
    virtual void DrawablePaletteMap();
    virtual void DrawableCopyback();
    virtual void GetStats();
    virtual void GetEvent();
    virtual ProviderResult* CreateResult();  // 0x1E8
};

// The request handed to the initialiser.  src: reasoned name
struct ProviderRequest
{
    uint8_t m_uiUnk000[0x08];
    HAL* m_pProvider;  // 0x08
};

// The per-call context block the result's methods receive.  src: reasoned name
struct CallContext
{
    ProviderResult* m_pObject;  // 0x00
    void* m_pUnk08;             // 0x08
    void* m_pArg;               // 0x10
    uint32_t m_uiUnk18;         // 0x18
    void* m_pUnk20;             // 0x20
    void* m_pUnk28;             // 0x28
};

// The object this initialiser fills in.  src: reasoned name
struct Holder
{
    uint8_t m_uiUnk000[0x10];
    uint32_t m_uiValue10;  // 0x10
    uint32_t m_uiValue14;  // 0x14
    uint32_t m_uiValue18;  // 0x18
    bool m_bFlag1C;        // 0x1C
    uint8_t m_uiUnk1D[0x1E0 - 0x1D];
    uint8_t m_uiBlock1E0[0x20];  // 0x1E0

    void Init(ProviderRequest* pRequest, void* pArg);
};

// Builds the result through the request's provider and drives it with the context.
// src: reasoned name
void Holder::Init(ProviderRequest* pRequest, void* dest)
{
    CallContext imgSwiz;
    imgSwiz.m_pObject = pRequest->m_pProvider->CreateResult()->GetInner();
    imgSwiz.m_pUnk08 = NULL;
    imgSwiz.m_pArg = dest;
    imgSwiz.m_uiUnk18 = 0;
    imgSwiz.m_pUnk20 = NULL;
    imgSwiz.m_pUnk28 = NULL;

    imgSwiz.m_pObject->SetContext(&imgSwiz);
    imgSwiz.m_pObject->SetMode(&imgSwiz, m_uiValue14);

    uint32_t c = m_uiValue18;
    if (!m_bFlag1C)
    {
        uint32_t uiOther;
        imgSwiz.m_pObject->Query(&uiOther, &imgSwiz, m_uiValue10);
        *(uint8_t*)((char*)&c + 3) = *(uint8_t*)((char*)&uiOther + 3);
    }
    imgSwiz.m_pObject->Apply(&imgSwiz, m_uiValue10, c);
}
}   // namespace ns_Scaleform_Render_DICommand_SetPixel32_ExecuteSW

// @f4 0x1423fed00  Scaleform/render/Render_DrawableImage_SW.cpp:1047
namespace ns_Scaleform_Render_DICommand_SetPixels_ExecuteSW {
struct PixelAccess;

// Writes pixels into a surface; every call gets the access state.
struct ImageSwizzler {
    virtual void v00();
    virtual void Begin(PixelAccess* access);
    virtual void SetRow(PixelAccess* access, int y);
    virtual void SetPixel(PixelAccess* access, int x, uint32_t color);
};

struct PixelAccess {
    ImageSwizzler* writer;
    void* data;
    void* image;
    int pitch;
    void* row;
    void* extra;
};

struct TextureManager {
    virtual void v00();
    virtual void CreateTexture();
    virtual void GetTextureFormatSupport();
    virtual void GetTextureUseCaps();
    virtual void IsNonPow2Supported();
    virtual void CreateDepthStencilSurface();
    virtual void CreateDSBuffer();
    virtual void CanCreateTextureCurrentThread();
    virtual void ProcessQueues();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void GetDrawableImageFormat();
    virtual void IsDrawableImageFormat();
    virtual ImageSwizzler* GetWriter();
};

// Only slot 0x1e8 / 8 = 61 is used: it returns the pixel format.
struct HAL {
    virtual void v000(); virtual void initHAL(); virtual void initMatrices(); virtual void shutdownHAL();
    virtual void IsInitialized(); virtual void BeginFrame(); virtual void EndFrame(); virtual void FinishFrame();
    virtual void Flush(); virtual void BeginScene(); virtual void EndScene(); virtual void beginDisplay();
    virtual void endDisplay(); virtual void v068(); virtual void v070(); virtual void CalcHWViewMatrix();
    virtual void GetOrientationMatrix(); virtual void updateViewport(); virtual void clearSolidRectangle(); virtual void GetRenderBufferManager();
    virtual void GetDefaultRenderTarget(); virtual void CreateRenderTarget(); virtual void CreateTempRenderTarget(); virtual void SetRenderTarget();
    virtual void PushRenderTarget(); virtual void PopRenderTarget(); virtual void createDefaultRenderBuffer(); virtual void destroyRenderBuffers();
    virtual void CreatePrimitiveFill(); virtual void IsPrepassRequired(); virtual void SetDisplayPass(); virtual void GetDisplayPass();
    virtual void DrawBundleEntries(); virtual void Draw(); virtual void DrawProcessedPrimitive(); virtual void DrawProcessedComplexMeshes();
    virtual void PushMask_BeginSubmit(); virtual void EndMaskSubmit(); virtual void PopMask(); virtual void PushBlendMode();
    virtual void PopBlendMode(); virtual void applyBlendModeEnable(); virtual void applyBlendModeImpl(); virtual void applyBlendModeEnableImpl();
    virtual void shouldRenderTargetBlend(); virtual void IsRasterModeSupported(); virtual void PrepareCacheable(); virtual void PushFilters();
    virtual void PopFilters(); virtual void drawUncachedFilter(); virtual void drawCachedFilter(); virtual void DrawableCommandGetFlags();
    virtual void DrawableCxform(); virtual void DrawableCompare(); virtual void DrawableCopyChannel(); virtual void DrawableMerge();
    virtual void DrawableCopyPixels(); virtual void DrawablePaletteMap(); virtual void DrawableCopyback(); virtual void GetStats();
    virtual void GetEvent();
    virtual TextureManager* GetFormat();
};

struct DICommandContext {
    void* pR2D;
    HAL* image;
};

// A source of colours read one after another.
struct DIPixelProvider {
    virtual void v00();
    virtual size_t GetCount();
    virtual uint32_t Next();
};

struct DICommand_SetPixels {
    uint8_t pad[0x10];
    int DestRect_x1;
    int DestRect_y1;
    int DestRect_x2;
    int DestRect_y2;
    DIPixelProvider* Provider;
    bool* Result;
};

// Fills the rectangle [left,right) x [top,bottom) of the image row by row with colours from the source; the result
// flag is cleared when the source runs out before the rectangle is full and set otherwise.
void Scaleform_Render_DICommand_SetPixels_ExecuteSW(DICommand_SetPixels* fill, DICommandContext* context, void* dest)
{
    PixelAccess imgSwiz;
    imgSwiz.writer = context->image->GetFormat()->GetWriter();
    imgSwiz.data = 0;
    imgSwiz.image = dest;
    imgSwiz.pitch = 0;
    imgSwiz.row = 0;
    imgSwiz.extra = 0;
    imgSwiz.writer->Begin(&imgSwiz);
    uint32_t index = 0;
    for (int y = fill->DestRect_y1; y < fill->DestRect_y2; ++y) {
        imgSwiz.writer->SetRow(&imgSwiz, y);
        for (int x = fill->DestRect_x1; x < fill->DestRect_x2; ++x) {
            if (index >= fill->Provider->GetCount()) {
                if (fill->Result)
                    *fill->Result = false;
                return;
            }
            uint32_t color = fill->Provider->Next();
            imgSwiz.writer->SetPixel(&imgSwiz, x, color);
            ++index;
        }
    }
    if (fill->Result)
        *fill->Result = true;
}
}   // namespace ns_Scaleform_Render_DICommand_SetPixels_ExecuteSW

// @f4 0x1423ff160  Scaleform/render/Render_Image.h:749
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5(unsigned __int64, Object*, unsigned int);
};

unsigned __int64 Scaleform_Render_ImageSwizzlerContext_GetPixelInScanline(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	apThis->p0->V5(auiArg1, apThis, (unsigned int)auiArg2);
	return auiArg1;
}

// @f4 0x1423ff1b0  Scaleform/render/Render_DrawableImage_SW.cpp:729
namespace ns_Scaleform_Render_PerlinGenerator_InterpolatedNoise {
// src: PC_PDB_2019 0x1423ff1b0 (function name)
// src: PDB 1.10.155 (class and member names and layout of the stand-in type; the gaps are named by offset)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (class, member PrimeSet)
        class PerlinGenerator
        {
        public:
            float InterpolatedNoise(float x, float y);

        private:
            struct NoisePrimeSet
            {
                unsigned primes[4];
            };
            NoisePrimeSet PrimeSet;

            // One lattice value from the integer hash of a grid point; the game inlines it into SmoothNoise.
            float Noise(int gx, int gy)
            {
                int h = gx + gy * PrimeSet.primes[0];
                h = (h << 13) ^ h;
                unsigned bits = (h * (h * h * PrimeSet.primes[1] + PrimeSet.primes[2]) + PrimeSet.primes[3]) & 0x7fffffff;
                return 1.0f - bits / 1073741824.0f;
            }

            // @f4-second-body 0x1423ff670
            // src: PC_PDB_2019 0x1423ff670 (kept copy; written after the Scaleform GFx 4.3 source)
            float SmoothNoise(int gx, int gy)
            {
                float cornerSum = (Noise(gx - 1, gy - 1) + Noise(gx + 1, gy - 1) + Noise(gx - 1, gy + 1) + Noise(gx + 1, gy + 1)) / 16;
                float sideSum = (Noise(gx - 1, gy) + Noise(gx + 1, gy) + Noise(gx, gy - 1) + Noise(gx, gy + 1)) / 8;
                float centerPart = Noise(gx, gy) / 4;
                return cornerSum + sideSum + centerPart;
            }

            // Cosine easing between two lattice values.
            float Blend(float lo, float hi, float t)
            {
                float angle = t * 3.1415927f;
                float weight = (1 - cos(angle)) * 0.5f;
                return lo * (1 - weight) + hi * weight;
            }
        };

        float PerlinGenerator::InterpolatedNoise(float x, float y)
        {
            int cellX = int(x);
            float fracX = x - cellX;

            int cellY = int(y);
            float fracY = y - cellY;

            float p00 = SmoothNoise(cellX, cellY);
            float p10 = SmoothNoise(cellX + 1, cellY);
            float p01 = SmoothNoise(cellX, cellY + 1);
            float p11 = SmoothNoise(cellX + 1, cellY + 1);

            float top = Blend(p00, p10, fracX);
            float bottom = Blend(p01, p11, fracX);

            return Blend(top, bottom, fracY);
        }
    }
}
}   // namespace ns_Scaleform_Render_PerlinGenerator_InterpolatedNoise

// @f4 0x1423ff430  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_Point_long {
// src: Scaleform SDK (ArrayData<T>::PushBack with ResizeNoConstruct inlined) for an 8-byte element of two 32-bit
// values: grows the size by one (reserving size + size/4 when over capacity, or shrinking to the new size when it
// falls under half the capacity, via Scaleform_ArrayDataBase_Reserve_Point_long = Reserve), then copy-constructs the value at the end.

namespace Scaleform {

struct Pair
{
    Pair(const Pair& other)
    {
        uint32_t a = other.first;
        uint32_t b = other.second;
        first = a;
        second = b;
    }

    uint32_t first;    // 00
    uint32_t second;   // 04
};

// src: Scaleform SDK (ArrayDataBase<T, Allocator, SizePolicy>)
struct PairArrayData
{
    void Reserve(const void* pheapAddr, size_t newCapacity) { Scaleform_ArrayDataBase_Reserve_Point_long(pheapAddr, newCapacity); }
    void Scaleform_ArrayDataBase_Reserve_Point_long(const void* pheapAddr, size_t newCapacity);

    void ResizeNoConstruct(size_t newSize)
    {
        if (newSize < Size) {
            if (newSize < (Capacity >> 1))
                Reserve(this, newSize);
        } else if (newSize > Capacity) {
            Reserve(this, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    void PushBack(const Pair& val);

    Pair* Data;   // 00
    size_t Size;           // 08
    size_t Capacity;       // 10
};

void PairArrayData::PushBack(const Pair& val)
{
    size_t newSize = Size + 1;
    if (newSize < Size) {
        if (newSize < (Capacity >> 1))
            Reserve(this, newSize);
    } else if (newSize > Capacity) {
        Reserve(this, newSize + (newSize >> 2));
    }
    Size = newSize;
    ::new ((void*)(Data + Size - 1)) Pair(val);
}

}   // Scaleform
}   // namespace ns_Scaleform_ArrayData_PushBack_Point_long

// @f4 0x1423ff4b0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Point_long {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(const void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
namespace Render {
template <class T>
class Point
{
    T x, y;
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1423ff4b0
template <>
void ArrayDataBase<Scaleform::Render::Point<long>, AllocatorGH<Scaleform::Render::Point<long>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorGH<Scaleform::Render::Point<long>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::Point<long>*)Allocator::Realloc(Data, sizeof(Scaleform::Render::Point<long>) * newCapacity);
        } else {
            Data = (Scaleform::Render::Point<long>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::Point<long>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Point_long

// @f4 0x1423ff550  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_Point_long {
extern "C" void Scaleform_ArrayDataBase_Reserve_Point_long(void* self, void* param_rdx, uint64_t param_r8);

struct Scaleform_ArrayData_Resize_UserDataState_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void Scaleform_ArrayData_Resize_Point(Scaleform_ArrayData_Resize_UserDataState_Struct* self, uint64_t newSize)
{
    if (newSize < self->unk08)
    {
        if (newSize < (self->unk10 >> 1))
        {
            Scaleform_ArrayDataBase_Reserve_Point_long(self, self, newSize);
            self->unk08 = newSize;
            return;
        }
    }
    else if (newSize > self->unk10)
    {
        Scaleform_ArrayDataBase_Reserve_Point_long(self, self, newSize + (newSize >> 2));
        self->unk08 = newSize;
        return;
    }
    self->unk08 = newSize;
}
}   // namespace ns_Scaleform_ArrayData_Resize_Point_long

// @f4 0x1423ff5d0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Point_long {
extern "C" void Scaleform_ArrayDataBase_Reserve_Point_long(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void Scaleform_ArrayDataBase_ResizeNoConstruct_Point(void* alloc, size_t newSize);
};
void GArr::Scaleform_ArrayDataBase_ResizeNoConstruct_Point(void* pheapAddr, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_Point_long(this, pheapAddr, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_Point_long(this, pheapAddr, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Point_long

// @f4 0x1423ff670  Scaleform/render/Render_DrawableImage_SW.cpp:764
// src: the integer lattice hash and the center, edge and corner weights of a 3x3 smoothing kernel.
struct LatticeNoise {
    uint32_t rowStride;
    uint32_t cubic, linear, bias;

    float Sample(uint32_t x, uint32_t y) const
    {
        uint32_t n = x + y * rowStride;
        n ^= n << 13;
        const uint32_t hash = (n * (n * n * cubic + linear) + bias) & 0x7fffffffu;
        return 1.0f - static_cast<float>(hash) / 1073741824.0f;
    }

    float SampleSmoothed(int32_t x, int32_t y) const;
};

float LatticeNoise::SampleSmoothed(int32_t gridX, int32_t gridY) const
{
    const uint32_t x = static_cast<uint32_t>(gridX);
    const uint32_t y = static_cast<uint32_t>(gridY);
    const float corners = (Sample(x - 1, y - 1) + Sample(x + 1, y - 1)
                         + Sample(x - 1, y + 1) + Sample(x + 1, y + 1)) / 16.0f;
    const float edges = (Sample(x - 1, y) + Sample(x + 1, y)
                       + Sample(x, y - 1) + Sample(x, y + 1)) / 8.0f;
    const float center = Sample(x, y) / 4.0f;
    return corners + edges + center;
}

// @f4 0x142b365b0  Scaleform/kernel/sf_array.h:61
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
