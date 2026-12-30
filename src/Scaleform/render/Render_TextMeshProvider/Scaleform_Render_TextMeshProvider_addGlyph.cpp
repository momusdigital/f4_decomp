// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp, TextMeshProvider::addGlyph (GlyphParam from Render_GlyphParam.h)
// src: PC_PDB_2019 0x14246d960
#include "f4_common.h"
#include <math.h>

namespace Scaleform { namespace Render {

typedef unsigned short UInt16;
typedef unsigned int UInt32;

struct RectF { float x1, y1, x2, y2; };

struct GlyphParam
{
    void*   pFont;
    UInt16  GlyphIndex;
    UInt16  FontSize;
    UInt16  Flags;
    UInt16  BlurX;
    UInt16  BlurY;
    UInt16  BlurStrength;

    enum FlagsType
    {
        OptRead = 0x0001, AutoFit = 0x0002, Stretch = 0x0004, FauxBold = 0x0008, FauxItalic = 0x0010,
        KnockOut = 0x0020, BitmapFont = 0x0100, UseRaster = 0x0200, OutlineMask = 0xF000
    };

    float    GetStretch()      const { return (Flags & Stretch) ? 2.5f : 1.0f; }
    bool     IsOptRead()       const { return (Flags & OptRead) != 0; }
    bool     IsAutoFit()       const { return (Flags & AutoFit) != 0; }
    bool     IsBitmapFont()    const { return (Flags & BitmapFont) != 0; }
    bool     IsFauxBold()      const { return (Flags & FauxBold) != 0; }
    bool     IsFauxItalic()    const { return (Flags & FauxItalic) != 0; }
    bool     IsKnockOut()      const { return (Flags & KnockOut) != 0; }
    float    GetBlurX()        const { return float(BlurX) / 16.0f; }
    float    GetBlurY()        const { return float(BlurY) / 16.0f; }
    unsigned GetOutline()      const { return Flags >> 12; }

    void SetFontSize(float s)     { FontSize = UInt16(floor(s * 16.0)); }
    void SetOptRead(bool f)       { if(f) Flags |= OptRead;    else Flags &= ~OptRead; }
    void SetAutoFit(bool f)       { if(f) Flags |= AutoFit;    else Flags &= ~AutoFit; }
    void SetStretch(bool f)       { if(f) Flags |= Stretch;    else Flags &= ~Stretch; }
    void SetUseRaster(bool f)     { if(f) Flags |= UseRaster;  else Flags &= ~UseRaster; }
    void SetFauxBold(bool f)      { if(f) Flags |= FauxBold;   else Flags &= ~FauxBold; }
    void SetFauxItalic(bool f)    { if(f) Flags |= FauxItalic; else Flags &= ~FauxItalic; }
};

struct TextFieldParam
{
    GlyphParam  TextParam;
    GlyphParam  ShadowParam;
    UInt32      ShadowColor;
    float       ShadowOffsetX;
    float       ShadowOffsetY;
};

struct TextureGlyph
{
    void*    vt;
    unsigned refCount;
    void*    pImage;
};

class Font
{
public:
    virtual ~Font();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual float GetGlyphWidth(unsigned glyphIndex) const;
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual TextureGlyph* GetTextureGlyph(unsigned glyphIndex) const;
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
    virtual float GetNominalGlyphHeight() const;

    bool GlyphShapesStripped() const { return (Flags & 0x1000) != 0; }
    bool IsRasterOnly() const { return (Flags & 0x80) != 0; }
    bool IsDeviceFont() const { return (Flags & 0x10) != 0; }
    bool HasLayout() const { return (Flags & 0x2000) != 0; }
    char     pad[0x14];
    unsigned Flags;
};

struct FontCacheHandle
{
    char  pad[0x18];
    Font* pFont;
};

class ShapeCheck
{
public:
    virtual void v0();
    virtual bool IsEmpty() const;
};

struct GlyphRunData
{
    TextFieldParam      Param;
    char                pad0[0x50 - sizeof(TextFieldParam)];
    Font*               pFont;
    FontCacheHandle*    pFontHandle;
    float               FontSize;
    unsigned            VectorSize;
    unsigned            RasterSize;
    char                pad1[8];
    float               TexHeight;
    UInt32              mColor;
    float               NewLineX;
    float               NewLineY;
    char                pad2[0xe0 - 0x84];
    float               HeightRatio;
    char                pad3[4];
    ShapeCheck*         pShape;
    void*               pRaster;
};

struct GlyphNode;
struct TmpTextStorage;

class ReleaseIface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Release();
};

struct VectorGlyphShape
{
    void*        vt;
    void*        pad;
    ReleaseIface Rel;
};

struct VGPtr
{
    VectorGlyphShape* p;
    explicit VGPtr(VectorGlyphShape* q) : p(q) {}
    ~VGPtr() { if (p) p->Rel.Release(); }
};

struct GlyphCacheParams
{
    char pad[0x34];
    bool UseAutoFit;
    bool UseVectorOnFullCache;
};

class ParamIface
{
public:
    virtual void v0();
    virtual void v1();
    virtual const GlyphCacheParams& GetParams() const;
};

class TextMeshProvider;

class GlyphCache
{
public:
    enum RasResult { Res_ShapeIsEmpty = 1, Res_ShapeNotFound = 2, Res_ShapeIsTooBig = 3, Res_NoRasterCache = 4, Res_CacheFull = 5 };
    VectorGlyphShape* CreateGlyphShape(GlyphRunData& data, unsigned glyphIndex, float screenSize,
                                    bool fauxBold, bool fauxItalic, unsigned outline, bool extra);
    GlyphNode* FindGlyph(TextMeshProvider* prov, const GlyphParam& gp);
    float GetCachedFontSize(const GlyphParam& gp, float screenSize, bool raster) const;
    float GetCachedShadowSize(float screenSize, const void* raster) const;
    GlyphNode* RasterizeGlyph(GlyphRunData& data, TextMeshProvider* prov, const GlyphParam& gp);
    GlyphNode* RasterizeShadow(GlyphRunData& data, TextMeshProvider* prov, const GlyphParam& gp,
                             float screenSize, const void* raster);

    const GlyphCacheParams& GetParams() const { return Iface.GetParams(); }
    float GetMaxRasterScale() const { return MaxRasterScale; }
    unsigned GetMaxGlyphHeight() const { return MaxSlotHeight; }
    RasResult GetRasResult() const { return Result; }

    char       pad0[0x18];
    ParamIface Iface;
    char       pad1[0x3c - 0x18 - sizeof(ParamIface)];
    float      MaxRasterScale;
    char       pad2[0x10ac - 0x40];
    unsigned   MaxSlotHeight;
    char       pad3[0x13b0 - 0x10b0];
    RasResult  Result;
};

enum TextLayerType { TextLayer_Shadow = 2, TextLayer_RasterText = 4 };
enum { BF_HasVectorGlyphs = 0x40, Mesh_Mask = 2 };

class TextMeshProvider
{
public:
    bool addGlyph(TmpTextStorage& storage, GlyphRunData& data, unsigned glyphIndex,
                  bool fauxBold, bool fauxItalic, bool snap, unsigned meshGenFlags);
private:
    void addRasterGlyph(TmpTextStorage& storage, TextLayerType layer, GlyphRunData& data, UInt32 color,
                       GlyphNode* node, float screenSize, bool snap, float stretch);
    void addSelection(TmpTextStorage& storage, UInt32 color, const RectF& bounds);
    void addTextureGlyph(TmpTextStorage& storage, const TextureGlyph* tgl, GlyphRunData& data, UInt32 color);
    void addVectorGlyph(TmpTextStorage& storage, UInt32 color, FontCacheHandle* font, UInt16 glyphIndex,
                       UInt16 flags, float fontSize, float x, float y);

    char        pad0[0x18];
    GlyphCache* pCache;
    UInt32      Flags;
};

bool TextMeshProvider::addGlyph(TmpTextStorage& storage, GlyphRunData& data, unsigned glyphIndex,
                                bool fauxBold, bool fauxItalic, bool snap, unsigned meshGenFlags)
{
    bool needVector = false;
    bool drawShadow = true;
    float screenSize = data.FontSize * data.HeightRatio;
    GlyphParam gp;
    GlyphNode* node;

    const TextureGlyph* tgl = data.pFont->GetTextureGlyph(glyphIndex);
    if (tgl)
    {
        if (data.pFont->GlyphShapesStripped() || screenSize <= data.TexHeight * pCache->GetMaxRasterScale())
        {
            if (tgl->pImage)
                addTextureGlyph(storage, tgl, data, data.mColor);
            return true;
        }
        if (!data.pFont->GlyphShapesStripped())
        {
            needVector = true;
            drawShadow = false;
        }
    }

    if (meshGenFlags & Mesh_Mask)
        needVector = true;

    VGPtr sh(pCache->CreateGlyphShape(data, glyphIndex, screenSize,
                                   data.Param.TextParam.IsFauxBold() | fauxBold,
                                   data.Param.TextParam.IsFauxItalic() | fauxItalic,
                                   data.Param.TextParam.GetOutline(), false));

    gp = data.Param.TextParam;
    gp.pFont = data.pFontHandle;
    gp.GlyphIndex = (UInt16)glyphIndex;
    gp.SetFauxBold(data.Param.TextParam.IsFauxBold() | fauxBold);
    gp.SetFauxItalic(data.Param.TextParam.IsFauxItalic() | fauxItalic);
    gp.SetFontSize(pCache->GetCachedFontSize(gp, screenSize, data.pRaster != 0));
    gp.SetUseRaster(data.RasterSize > 0);
    gp.SetStretch(false);

    if ( gp.IsOptRead() &&
        !gp.IsBitmapFont() &&
         data.VectorSize == 0 &&
         data.RasterSize == 0 &&
        !((FontCacheHandle*)gp.pFont)->pFont->IsRasterOnly() &&
         gp.GetBlurX() == 0 && gp.GetBlurY() == 0)
    {
        float w = ((FontCacheHandle*)gp.pFont)->pFont->GetGlyphWidth(gp.GlyphIndex) * screenSize / ((FontCacheHandle*)gp.pFont)->pFont->GetNominalGlyphHeight();
        if (3*w < pCache->GetMaxGlyphHeight())
            gp.SetStretch(true);
    }

    bool autoFit =
       pCache->GetParams().UseAutoFit && snap && gp.GetOutline() == 0 &&
       gp.IsOptRead() && gp.IsAutoFit() && screenSize > 6 &&
       (((FontCacheHandle*)gp.pFont)->pFont->HasLayout() || ((FontCacheHandle*)gp.pFont)->pFont->IsDeviceFont());

    gp.SetAutoFit(autoFit);

    if (!data.Param.ShadowParam.IsKnockOut() && !needVector)
    {
        float stretch = gp.GetStretch();
        node = pCache->FindGlyph(this, gp);
        if (node)
        {
            addRasterGlyph(storage, TextLayer_RasterText, data, data.mColor, node, screenSize, snap, stretch);
        }
        else
        {
            if (gp.BlurX || gp.BlurY)
                node = pCache->RasterizeShadow(data, this, gp, screenSize, data.pRaster);
            else
                node = pCache->RasterizeGlyph(data, this, gp);

            if (node)
            {
                addRasterGlyph(storage, TextLayer_RasterText, data, data.mColor, node, screenSize, snap, stretch);
            }
            else
            {
                GlyphCache::RasResult res = pCache->GetRasResult();

                if (res == GlyphCache::Res_ShapeNotFound)
                {
                    float w = data.FontSize / 4;
                    float h = data.FontSize / 2;
                    RectF bounds;
                    bounds.x1 = data.NewLineX+w/2; bounds.y1 = data.NewLineY-h-h/4;
                    bounds.x2 = data.NewLineX+w+w/2; bounds.y2 = data.NewLineY-h/4;
                    addSelection(storage, data.mColor, bounds);
                    return true;
                }

                if (res == GlyphCache::Res_ShapeIsEmpty)
                    return true;

                if (res == GlyphCache::Res_CacheFull)
                {
                    if (pCache->GetParams().UseVectorOnFullCache)
                        needVector = true;
                    else
                        return false;
                }

                if (res == GlyphCache::Res_ShapeIsTooBig || res == GlyphCache::Res_NoRasterCache)
                    needVector = true;
            }
        }
    }

    if (needVector && data.pShape && !data.pShape->IsEmpty())
    {
        addVectorGlyph(storage, data.mColor, data.pFontHandle, (UInt16)glyphIndex, gp.Flags,
                      data.FontSize, data.NewLineX, data.NewLineY);
        Flags |= BF_HasVectorGlyphs;
    }

    if (data.Param.ShadowColor && drawShadow)
    {
        UInt32 color = data.Param.ShadowColor;
        gp = data.Param.ShadowParam;

        gp.SetOptRead(false);
        gp.SetAutoFit(false);

        gp.pFont = data.pFontHandle;
        gp.SetFauxBold(data.Param.TextParam.IsFauxBold() | fauxBold);
        gp.SetFauxItalic(data.Param.TextParam.IsFauxItalic() | fauxItalic);
        gp.SetFontSize(pCache->GetCachedShadowSize(screenSize, data.pRaster));
        gp.GlyphIndex = (UInt16)glyphIndex;

        node = pCache->FindGlyph(this, gp);
        if (node)
        {
            addRasterGlyph(storage, TextLayer_Shadow, data, color, node, screenSize, snap, 1);
        }
        else
        {
            node = pCache->RasterizeShadow(data, this, gp, screenSize, data.pRaster);
            if (node)
            {
                addRasterGlyph(storage, TextLayer_Shadow, data, color, node, screenSize, snap, 1);
            }
            else
            {
                if (pCache->GetRasResult() == GlyphCache::Res_CacheFull)
                    return false;
            }
        }
    }

    return true;
}

}}
