// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontGlyphPacker.cpp, FontGlyphPacker::rasterizeGlyph
// src: PC_PDB_2019 0x1423a1520
#include "f4_common.h"
#include <intrin.h>

extern "C" float floorf(float);
extern const float real_44c00000;

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* Size(); virtual void* GetMemoryStats(); virtual void* ContainsBlockImpl();
    virtual void* AllocateAlignImpl(); virtual void* DeallocateAlignImpl(); virtual void* TryAllocateImpl(); virtual void* GetName();
    virtual void* Allocate(); virtual void* Deallocate(); virtual void* PointerInHeap(); virtual void* TotalSize();
    virtual void Free(void* memory);
};
extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef unsigned long UInt32;
typedef size_t UPInt;

template<class T> class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator -> () const { return pObject; }
    T* pObject;
};

namespace Render {

typedef float CoordType;
typedef int ImageFormat;

struct ToleranceParams
{
    float Epsilon, CurveTolerance, CollinearityTolerance, IntersectionEpsilon;
    float FillLowerScale, FillUpperScale;
    float FillAliasedLowerScale, FillAliasedUpperScale;
    float StrokeLowerScale, StrokeUpperScale;
    float HintedStrokeLowerScale, HintedStrokeUpperScale;
    float Scale9LowerScale, Scale9UpperScale;
    float EdgeAAScale, MorphTolerance, MinDet3D, MinScale3D;

    ToleranceParams() :
        Epsilon(1e-5f), CurveTolerance(1.0f), CollinearityTolerance(1.0f),
        IntersectionEpsilon(1e-3f), FillLowerScale(0.7071f), FillUpperScale(1.4142f),
        FillAliasedLowerScale(0.5f), FillAliasedUpperScale(2.0f),
        StrokeLowerScale(0.99f), StrokeUpperScale(1.01f),
        HintedStrokeLowerScale(0.999f), HintedStrokeUpperScale(1.001f),
        Scale9LowerScale(0.995f), Scale9UpperScale(1.005f),
        EdgeAAScale(0.95f), MorphTolerance(0.0001f), MinDet3D(0.001f), MinScale3D(0.05f)
    {}
};

class Palette
{
public:
    void Release()
    {
        if ((_InterlockedExchangeAdd((long*)&RefCount, -1) - 1) == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }
    int RefCount;
};

struct ImagePlane
{
    unsigned Width, Height;
    UPInt Pitch;
    UPInt DataSize;
    UByte* pData;
    ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}
    UByte* GetScanline(unsigned y) { return pData + Pitch * y; }
};

class ImageData
{
public:
    ImageFormat Format;
    unsigned Use;
    UByte Flags;
    UByte LevelCount;
    UInt16 RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
    ImagePlane Plane0;

    ImageData()
        : Format(0), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
          pPlanes(&Plane0) {}
    ~ImageData() { freePlanes(); }
private:
    void freePlanes();
};

class RawImage
{
public:
    bool GetImageData(ImageData* pdata);
};

enum ShapePathType { Shape_EndShape = 0, Shape_NewPath = 1, Shape_NewLayer = 2 };
enum PathEdgeType { Edge_EndPath = 0, Edge_LineTo = 1, Edge_QuadTo = 2, Edge_MaxCoord = 6 };

struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;

    ShapePosInfo(unsigned pos) : Pos(pos), StartX(0), StartY(0),
        LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
};

class ShapeDataInterface
{
public:
    virtual ~ShapeDataInterface();
    virtual bool IsEmpty() const;
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned idx, void* p) const;
    virtual void GetStrokeStyle(unsigned idx, void* p) const;
    virtual unsigned GetStartingPos() const;
    virtual void Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};

class TessBase
{
public:
    virtual ~TessBase();
    virtual void Clear() = 0;
    virtual CoordType GetLastX() const = 0;
    virtual CoordType GetLastY() const = 0;
    virtual void AddVertex(CoordType x, CoordType y) = 0;
    virtual void ClosePath() = 0;
};

void TessellateQuadCurve(TessBase* con, const ToleranceParams* param,
                         float x1, float y1, float x2, float y2);

class Rasterizer : public TessBase
{
public:
    virtual void Clear();
    void MoveTo(float x, float y);
    void LineTo(float x, float y);
    virtual CoordType GetLastX() const;
    virtual CoordType GetLastY() const;
    virtual void AddVertex(CoordType x, CoordType y);
    virtual void ClosePath();
    int GetMinY() const { return MinY; }
    int GetMaxY() const { return MaxY; }
    bool SortCells();
    void SweepScanline(unsigned scanline, unsigned char* raster,
                       unsigned numChannels = 1, int gammaIdx = 0) const;
private:
    char pad[0x2a0];
    int MinX, MinY, MaxX, MaxY;
};

template<class T> struct Rect { T x1, y1, x2, y2; };

}} // Scaleform::Render

namespace Scaleform { namespace GFx {

class Font
{
public:
    virtual ~Font();
    virtual void Size(); virtual void GetMemoryStats(); virtual void ContainsBlockImpl(); virtual void AllocateAlignImpl();
    virtual void DeallocateAlignImpl(); virtual void TryAllocateImpl(); virtual void GetName(); virtual void Allocate();
    virtual void Deallocate(); virtual void PointerInHeap(); virtual void TotalSize(); virtual void v0c();
    virtual void v0d();
    virtual const Render::ShapeDataInterface* GetPermanentGlyphShape(unsigned glyphIndex) const;
};

class FontResource
{
public:
    char pad[0x18];
    Font* pFont;
    Font* GetFont() const { return pFont; }
};

struct FontPackParams
{
    struct TextureConfig
    {
        int NominalSize;
        int PadPixels;
        int TextureWidth, TextureHeight;
    };
};

class FontGlyphPacker
{
    struct GlyphInfo
    {
        FontResource* pFont;
        unsigned GlyphIndex;
        unsigned GlyphReuse;
        unsigned TextureIdx;
        char pad[12];
        Render::Rect<float> Bounds;
        float OriginX, OriginY;
    };

    char pad0[0x18];
    FontPackParams::TextureConfig PackTextureConfig;
    char pad1[0x128 - 0x28];
    Render::Rasterizer Ras;

    void rasterizeGlyph(Render::RawImage* texImage, GlyphInfo* gi);
};

void FontGlyphPacker::rasterizeGlyph(Render::RawImage* texImage, GlyphInfo* gi)
{
    using namespace Render;
    const ShapeDataInterface* sh = gi->pFont->GetFont()->GetPermanentGlyphShape(gi->GlyphIndex);

    if (sh && !sh->IsEmpty())
    {
        ToleranceParams param;

        float scale = PackTextureConfig.NominalSize / real_44c00000;

        ShapePosInfo pos(sh->GetStartingPos());
        ShapePathType pathType;
        PathEdgeType pathEdge;
        float coord[Edge_MaxCoord];
        unsigned styles[3];
        bool first = true;

        Ras.Clear();
        while((pathType = sh->ReadPathInfo(&pos, coord, styles)) != Shape_EndShape)
        {
            if (!first && pathType == Shape_NewLayer)
                break;
            first = false;

            if (styles[0] != styles[1])
            {
                coord[0] *= scale;
                coord[1] *= scale;
                Ras.MoveTo(coord[0], coord[1]);
                while((pathEdge = sh->ReadEdge(&pos, coord)) != Edge_EndPath)
                {
                    if (pathEdge == Edge_LineTo)
                    {
                        coord[0] *= scale;
                        coord[1] *= scale;
                        Ras.LineTo(coord[0], coord[1]);
                    }
                    else
                    {
                        coord[0] *= scale;
                        coord[1] *= scale;
                        coord[2] *= scale;
                        coord[3] *= scale;
                        TessellateQuadCurve(&Ras, &param, coord[0], coord[1], coord[2], coord[3]);
                    }
                }
                Ras.ClosePath();
            }
            else
            {
                sh->SkipPathData(&pos);
            }
        }

        if(Ras.SortCells())
        {
            ImageData d;
            texImage->GetImageData(&d);

            unsigned h = Ras.GetMaxY() - Ras.GetMinY() + 1;
            int  x = int(floorf(gi->Bounds.x1)) + PackTextureConfig.PadPixels;
            int  y = int(floorf(gi->Bounds.y1)) + PackTextureConfig.PadPixels;
            for (unsigned i = 0; i < h; i++)
            {
                UByte* p = d.pPlanes->GetScanline(y+i);
                Ras.SweepScanline(i, p + x);
            }
        }
        Ras.Clear();
    }
}

}}
