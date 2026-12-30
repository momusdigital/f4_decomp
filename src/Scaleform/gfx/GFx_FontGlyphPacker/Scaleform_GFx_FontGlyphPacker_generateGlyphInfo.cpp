// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontGlyphPacker.cpp, FontGlyphPacker::generateGlyphInfo
// src: PC_PDB_2019 0x1423a0600
#include "f4_common.h"

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) { }

namespace Scaleform {

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4(); virtual void h5();
    virtual void h6(); virtual void h7(); virtual void h8(); virtual void h9();
    virtual void* Alloc(size_t size, const void* info);
};

class RefCountNTSImpl { public: void Release() const; int RefCount; };

template<class C> class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) { }
    Ptr(C* p) : pObject(p) { }
    ~Ptr() { if (pObject) pObject->Release(); }
    C* GetPtr() const { return pObject; }
    C* operator -> () const { return pObject; }
};

struct ArrayDefaultPolicy { };
template<class T, int SID> struct AllocatorGH { };
template<class T, class A, class P> class ArrayData;
template<class T, int SID, class P> class Array;

namespace Render {

template<class T> class Rect
{
public:
    __declspec(align(16)) T x1;
    T y1, x2, y2;
    Rect() { }
    Rect(T xx1, T yy1, T xx2, T yy2) : x1(xx1), y1(yy1), x2(xx2), y2(yy2) { }
    T Width() const { return x2 - x1; }
    T Height() const { return y2 - y1; }
};
typedef Rect<float> RectF;

template<class T> class Point
{
public:
    T x, y;
};
typedef Point<float> PointF;

template<class T> class Matrix2x4
{
public:
    __declspec(align(16)) float M[2][4];
    Matrix2x4()
    {
        M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
    }
};
typedef Matrix2x4<float> Matrix2F;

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

enum ShapePathType { Shape_NewPath = 1, Shape_NewLayer = 2, Shape_EndShape = 0 };
enum { Edge_MaxCoord = 6 };
enum BoundEdges { Bound_OuterEdges, Bound_FillEdges, Bound_AllEdges };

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
    virtual int ReadEdge(ShapePosInfo* pos, float* coord) const;
    virtual void SkipPathData(ShapePosInfo* pos) const;
    int RefCount;
};

template<class Transformer>
void ExpandBoundsToPath(const ShapeDataInterface& shape, const Transformer& trans, ShapePosInfo* pos, float* coord, RectF* bounds);

template<class Transformer>
void ExpandBoundsToFill(const ShapeDataInterface& shape, const Transformer& trans, RectF* bounds,
                        BoundEdges edgesToCheck = Bound_OuterEdges)
{
    ShapePosInfo pos(shape.GetStartingPos());
    ShapePathType pathType;
    float coord[Edge_MaxCoord];
    unsigned styles[3];

    while((pathType = shape.ReadPathInfo(&pos, coord, styles)) != Shape_EndShape)
    {
        bool compute = false;
        switch(edgesToCheck)
        {
        case Bound_OuterEdges: compute = (styles[0] == 0) != (styles[1] == 0); break;
        case Bound_FillEdges:  compute = styles[0] != styles[1];               break;
        case Bound_AllEdges:   compute = true;                                 break;
        }
        if (compute)
        {
            ExpandBoundsToPath(shape, trans, &pos, coord, bounds);
        }
        else
        {
            shape.SkipPathData(&pos);
        }
    }
}

template<class Transformer>
RectF ComputeBoundsFill(const ShapeDataInterface& shape, const Transformer& trans,
                        BoundEdges edgesToCheck = Bound_OuterEdges)
{
    RectF bounds(1e30f, 1e30f, -1e30f, -1e30f);
    ExpandBoundsToFill(shape, trans, &bounds, edgesToCheck);
    return bounds;
}

struct TextureGlyph { char pad[0x10]; void* pImage; };

class Font
{
public:
    virtual ~Font();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11();
    virtual void SetTextureGlyphData(void* pdata);
    virtual void v13();
    virtual ShapeDataInterface* GetPermanentGlyphShape(unsigned index);
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual unsigned GetGlyphShapeCount() const;
};

}

namespace GFx {

typedef unsigned long UInt32;

struct TextureConfig { int NominalSize, PadPixels, TextureWidth, TextureHeight; };

class TextureGlyphData : public RefCountNTSImpl
{
public:
    TextureGlyphData(unsigned glyphCount = 0, bool isLoadedFromFile = false);
    const Render::TextureGlyph& GetTextureGlyph(unsigned index) const;
    void SetTextureConfig(const TextureConfig& config) { PackTextureConfig = config; }
    char pad[0x10 - sizeof(RefCountNTSImpl)];
    TextureConfig PackTextureConfig;
    char pad2[0x48 - 0x20];
};

class FontResource
{
public:
    virtual ~FontResource();
    char pad[0x18 - 8];
    Ptr<Render::Font> pFont;
    Render::Font* GetFont() const { return pFont.GetPtr(); }
    unsigned GetGlyphShapeCount() const { return pFont->GetGlyphShapeCount(); }
};

UInt32 ComputeGeometryHash(const Render::ShapeDataInterface& sh);

extern const float real_44c00000;

class FontGlyphPacker
{
public:
    struct GlyphInfo
    {
        FontResource*      pFont;
        unsigned           GlyphIndex;
        unsigned           GlyphReuse;
        unsigned           TextureIdx;
        Render::RectF      Bounds;
        Render::PointF     Origin;
    };

    struct GlyphGeometryKey
    {
        const FontResource*                 pFont;
        const Render::ShapeDataInterface*   pShape;
        UInt32                              Hash;

        GlyphGeometryKey() : pFont(0), pShape(0), Hash(0) {}
        GlyphGeometryKey(const FontResource* font, const Render::ShapeDataInterface* shape, UInt32 hash)
            : pFont(font), pShape(shape), Hash(hash) {}
        size_t operator()(const GlyphGeometryKey& data) const
        {
            return (size_t)data.Hash ^ ((size_t)data.pFont >> 6) ^ (size_t)data.pFont;
        }
    };

    struct NodeRef
    {
        const GlyphGeometryKey* pFirst;
        const unsigned*         pSecond;
        NodeRef(const GlyphGeometryKey& f, const unsigned& s) : pFirst(&f), pSecond(&s) { }
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) { }
        size_t GetHash() const { return GlyphGeometryKey()(*pFirst); }
    };

    struct HashNode
    {
        GlyphGeometryKey First;
        unsigned         Second;
    };

    struct Entry
    {
        long long NextInChain;
        size_t    HashValue;
        HashNode  Value;
    };

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;
    };

    class GeometryHash
    {
    public:
        long long Scaleform_HashSetBase_findIndexCore_FontGlyphPacker(const GlyphGeometryKey& key, size_t hashValue) const;
        void Scaleform_HashSetBase_add_FontGlyphPacker(void* pmemAddr, const NodeRef& key, size_t hashValue);

        const Entry& E(size_t index) const { return ((const Entry*)(pTable + 1))[index]; }

        long long findIndexAlt(const GlyphGeometryKey& key) const
        {
            if (pTable == 0)
                return -1;
            size_t hashValue = GlyphGeometryKey()(key) & pTable->SizeMask;
            return Scaleform_HashSetBase_findIndexCore_FontGlyphPacker(key, hashValue);
        }
        const HashNode* GetAlt(const GlyphGeometryKey& key) const
        {
            long long index = findIndexAlt(key);
            if (index >= 0)
                return &E(index).Value;
            return 0;
        }
        const unsigned* Get(const GlyphGeometryKey& key) const
        {
            const HashNode* p = GetAlt(key);
            return p ? &p->Second : 0;
        }
        void Add(const GlyphGeometryKey& key, const unsigned& value)
        {
            NodeRef e(key, value);
            Scaleform_HashSetBase_add_FontGlyphPacker(this, e, e.GetHash());
        }
        TableType* pTable;
    };

    void generateGlyphInfo(Array<GlyphInfo, 2, ArrayDefaultPolicy>* glyphs, FontResource* font);

    char                pad0[0x10];
    void*               pFontPackParams;
    TextureConfig       PackTextureConfig;
    void*               pTextureIdGen;
    void*               pImageCreator;
    void*               pLog;
    MemoryHeap*         pFontHeap;
    char                Packer[0x3f8 - 0x48];
    GeometryHash        GlyphGeometryHash;
    bool                ThreadedLoading;
};

}

template<class T, class A, class P>
class ArrayData
{
public:
    T*     Data;
    size_t Size;
    size_t Policy;
    void Scaleform_ArrayData_PushBack_FontGlyphPacker(const T& val);
    size_t GetSize() const { return Size; }
    void PushBack(const T& val) { Scaleform_ArrayData_PushBack_FontGlyphPacker(val); }
};

template<class T, int SID, class P>
class Array : public ArrayData<T, AllocatorGH<T, SID>, P>
{
};

namespace GFx {

void FontGlyphPacker::generateGlyphInfo(Array<GlyphInfo, 2, ArrayDefaultPolicy>* glyphs, FontResource* font)
{
    if (font->GetGlyphShapeCount() == 0)
        return;

    Ptr<TextureGlyphData> ptextureGlyphData =
        new(pFontHeap->Alloc(sizeof(TextureGlyphData), 0)) TextureGlyphData(font->GetGlyphShapeCount());

    ptextureGlyphData->SetTextureConfig(PackTextureConfig);
    font->GetFont()->SetTextureGlyphData(ptextureGlyphData.GetPtr());

    float    glyphToPix = PackTextureConfig.NominalSize / real_44c00000;
    unsigned i;
    unsigned n = font->GetGlyphShapeCount();

    for (i = 0; i < n; i++)
    {
        const Render::TextureGlyph& tg = ptextureGlyphData->GetTextureGlyph(i);

        if (!tg.pImage)
        {
            const Render::ShapeDataInterface* sh = font->GetFont()->GetPermanentGlyphShape(i);
            if (sh)
            {
                Render::RectF glyphBounds = Render::ComputeBoundsFill(*sh, Render::Matrix2F(), Render::Bound_FillEdges);

                if (glyphBounds.Width() > 0 && glyphBounds.Height() > 0)
                {
                    GlyphInfo gi;
                    gi.Bounds.x1 = glyphBounds.x1 * glyphToPix - PackTextureConfig.PadPixels;
                    gi.Bounds.y1 = glyphBounds.y1 * glyphToPix - PackTextureConfig.PadPixels;
                    gi.Bounds.x2 = glyphBounds.x2 * glyphToPix + PackTextureConfig.PadPixels;
                    gi.Bounds.y2 = glyphBounds.y2 * glyphToPix + PackTextureConfig.PadPixels;
                    gi.Origin.x  = 0;
                    gi.Origin.y  = 0;

                    if (gi.Bounds.Width() > 0 && gi.Bounds.Height() > 0)
                    {
                        gi.pFont       = font;
                        gi.GlyphIndex  = i;
                        gi.GlyphReuse  = ~0U;
                        gi.TextureIdx  = ~0U;

                        GlyphGeometryKey key(font, sh, ComputeGeometryHash(*sh));
                        const unsigned*  val = GlyphGeometryHash.Get(key);
                        if (val)
                        {
                            gi.GlyphReuse = *val;
                        }
                        else
                        {
                            unsigned glyphIdx = (unsigned)glyphs->GetSize();
                            GlyphGeometryHash.Add(key, glyphIdx);
                        }
                        glyphs->PushBack(gi);
                    }
                }
            }
        }
    }
}

} }
