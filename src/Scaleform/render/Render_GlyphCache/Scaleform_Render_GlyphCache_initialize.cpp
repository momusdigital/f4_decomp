// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp, GlyphCache::initialize
// src: PC_PDB_2019 0x142439a60
#include "f4_common.h"

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) { }

namespace Scaleform {

class MemoryHeap;
class RefCountVImpl { public: virtual ~RefCountVImpl(); void Release(); int RefCount; };
class RefCountNTSImpl { public: void Release() const; int RefCount; };

template<class C> class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) { }
    Ptr(C* p) : pObject(p) { }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr<C>& operator = (C* p)
    {
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C& operator * () const { return *pObject; }
};

class IHeap { public: virtual ~IHeap(); virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4(); virtual void h5(); virtual void h6(); virtual void h7(); virtual void h8(); virtual void h9();  virtual void* Alloc(size_t size, const void* info); };

extern IHeap* Scaleform_Memory_pGlobalHeap;

namespace Render {

template<class T> class Size
{
public:
    T Width, Height;
    Size() : Width(0), Height(0) { }
    Size(T w, T h) : Width(w), Height(h) { }
};
typedef Size<unsigned long> ImageSize;

enum ImageFormat { Image_A8 = 9 };
enum ImageUse { ImageUse_PartialUpdate = 0x20, ImageUse_MapRenderThread = 0x80 };
enum PrimitiveFillType { PrimFill_None, PrimFill_Mask, PrimFill_SolidColor, PrimFill_VColor, PrimFill_VColor_EAlpha };

class Texture : public RefCountVImpl { };
class ImageUpdateSync;
class VertexFormat;
extern const VertexFormat Scaleform_Render_VertexXY16iCF32_Format;
extern const VertexFormat Scaleform_Render_VertexXY16i_Format;

class RawImage
{
public:
    virtual ~RawImage();
    virtual void i1();
    virtual void Release();
    static RawImage* Create(ImageFormat format, unsigned mipLevels, const ImageSize& size,
                            unsigned use, MemoryHeap* heap, ImageUpdateSync* sync = 0);
};

class PrimitiveFill : public RefCountNTSImpl { };

struct Color { unsigned Raw; Color(unsigned c) : Raw(c) { } };

struct ImageFillMode
{
    unsigned char Fill;
    ImageFillMode() : Fill(0) { }
    ImageFillMode(const ImageFillMode& s) : Fill(s.Fill) { }
};

struct PrimitiveFillData
{
    PrimitiveFillType   Type;
    Color               SolidColor;
    ImageFillMode       FillModes[2];
    Ptr<Texture>        Textures[2];
    const VertexFormat* pFormat;
    PrimitiveFillData(PrimitiveFillType type, const VertexFormat* format)
        : Type(type), SolidColor(0), pFormat(format) { }
};

class PrimitiveFillManager
{
public:
    PrimitiveFill* CreateFill(const PrimitiveFillData& data);
};

class TextureManager
{
public:
    virtual ~TextureManager();
    virtual void t1();
    virtual void t2();
    virtual unsigned GetTextureUseCaps(ImageFormat fmt);
};

class RQCacheInterface
{
public:
    void* pCaches[8];
    void SetCache(int type, void* cache) { pCaches[type] = cache; }
};

enum { Cache_Glyph = 1 };

class HAL
{
public:
    virtual ~HAL();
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
    virtual TextureManager* GetTextureManager() const;
    virtual void v62();
    virtual RQCacheInterface& GetRQCacheInterface();
};

class GlyphCache;

class GlyphEvictNotifier
{
public:
    virtual ~GlyphEvictNotifier();
};

class GlyphQueue
{
public:
    void Init(GlyphEvictNotifier* notifier, unsigned firstTexture, unsigned numTextures,
              unsigned textureWidth, unsigned textureHeight, unsigned maxSlotHeight, bool fenceWaitOnFull);
    char data[0x148];
};

class GlyphTextureMapper
{
public:
    bool Create(unsigned method, MemoryHeap* heap, TextureManager* texMan, PrimitiveFillManager* fillMan,
                GlyphCache* cache, unsigned id, const ImageSize& size);
    char data[128];
};

class FontCacheHandleManager : public RefCountVImpl
{
public:
    FontCacheHandleManager(MemoryHeap* renderHeap, GlyphCache* q = 0);
    char pad[0x68 - sizeof(RefCountVImpl)];
};

class TextureUpdatePacker
{
public:
    TextureUpdatePacker(unsigned width, unsigned height) :
        Width(width), Height(height), LastX(0), LastY(0), LastMaxHeight(0) { }
    unsigned Width, Height, LastX, LastY, LastMaxHeight;
};

class CacheBase { public: void* pad; };

struct GlyphCacheParams
{
    unsigned TextureWidth;
    unsigned TextureHeight;
    unsigned NumTextures;
    unsigned MaxSlotHeight;
    unsigned SlotPadding;
    unsigned TexUpdWidth;
    unsigned TexUpdHeight;
    float    MaxRasterScale;
    unsigned MaxVectorCacheSize;
    float    FauxItalicAngle;
    float    FauxBoldRatio;
    float    OutlineRatio;
    float    ShadowQuality;
    bool     UseAutoFit;
    bool     UseVectorOnFullCache;
    bool     FenceWaitOnFullCache;
};

class GlyphCache
{
public:
    enum { TexturePoolSize = 32 };
    enum TextureUpdateMethod { TU_DirectMap, TU_MultipleUpdate, TU_WholeImage };
    class EvictNotifier : public GlyphEvictNotifier
    {
    public:
        GlyphCache* pCache;
    };

    void Destroy();
    void initialize();

    char                       pad0[0x10];
    CacheBase                  Cache;
    char                       pad1[0x20 - 0x18];
    GlyphCacheParams           Param;
    MemoryHeap*                pHeap;
    HAL*                       pRenderer;
    PrimitiveFillManager*      pFillMan;
    TextureManager*            pTexMan;
    unsigned                   TextureWidth;
    unsigned                   TextureHeight;
    unsigned                   MaxNumTextures;
    unsigned                   MaxSlotHeight;
    unsigned                   SlotPadding;
    float                      ScaleU;
    float                      ScaleV;
    float                      ShadowQuality;
    GlyphTextureMapper         Textures[32];
    GlyphQueue                 Queue;
    TextureUpdateMethod        Method;
    TextureUpdatePacker        UpdatePacker;
    Ptr<RawImage>              UpdateBuffer;
    char                       pad3[0x1260 - 0x1200];
    EvictNotifier              Notifier;
    Ptr<FontCacheHandleManager> pFontHandleManager;
    RQCacheInterface*          pRQCaches;
    char                       pad4[0x12a0 - 0x1280];
    Ptr<PrimitiveFill>         pSolidFill;
    Ptr<PrimitiveFill>         pMaskFill;
};

void GlyphCache::initialize()
{
    Destroy();

    pTexMan = pRenderer->GetTextureManager();

    unsigned texWidth        = Param.TextureWidth;
    unsigned texHeight       = Param.TextureHeight;
    unsigned maxNumTextures  = Param.NumTextures;
    unsigned maxSlotHeight   = Param.MaxSlotHeight;
    unsigned slotPadding     = Param.SlotPadding;
    unsigned texUpdWidth     = Param.TexUpdWidth;
    unsigned texUpdHeight    = Param.TexUpdHeight;
    bool     fenceWaitOnFull = Param.FenceWaitOnFullCache;

    unsigned w  = (texWidth  < 64) ? 63 : texWidth  - 1;
    unsigned h  = (texHeight < 64) ? 63 : texHeight - 1;
    unsigned sw = 0;
    unsigned sh = 0;

    while(w) { ++sw; w >>= 1; }
    while(h) { ++sh; h >>= 1; }

    if (maxNumTextures > TexturePoolSize)
        maxNumTextures = TexturePoolSize;

    TextureWidth         = 1 << sw;
    TextureHeight        = 1 << sh;
    MaxNumTextures       = maxNumTextures;
    MaxSlotHeight        = maxSlotHeight;
    SlotPadding          = slotPadding;
    ScaleU               = 1.0f / (float)TextureWidth;
    ScaleV               = 1.0f / (float)TextureHeight;
    ShadowQuality        = Param.ShadowQuality;

    if (MaxNumTextures)
    {
        Queue.Init(&Notifier, 0, maxNumTextures, texWidth, texHeight, maxSlotHeight, fenceWaitOnFull);
        unsigned caps = pTexMan->GetTextureUseCaps(Image_A8);

        if (caps & ImageUse_MapRenderThread)
        {
            Method = TU_DirectMap;
        }
        else
        if (caps & ImageUse_PartialUpdate)
        {
            Method = TU_MultipleUpdate;
            UpdatePacker = TextureUpdatePacker(texUpdWidth, texUpdHeight);
            UpdateBuffer = RawImage::Create(Image_A8, 1, ImageSize(texUpdWidth, texUpdHeight), 0, pHeap);
        }
        else
        {
            Method = TU_WholeImage;
        }

        unsigned i;
        for(i = 0; i < MaxNumTextures; ++i)
        {
            Textures[i].Create(Method, pHeap, pTexMan, pFillMan, this, i,
                               ImageSize(TextureWidth, TextureHeight));
        }
    }

    if (!pFontHandleManager.GetPtr())
    {
        void* mem = Scaleform_Memory_pGlobalHeap->Alloc(sizeof(FontCacheHandleManager), 0);
        pFontHandleManager = mem ? new(mem) FontCacheHandleManager(pHeap, this) : 0;
    }

    PrimitiveFillData fillDataSolid(PrimFill_VColor_EAlpha, &Scaleform_Render_VertexXY16iCF32_Format);
    PrimitiveFillData fillDataMask(PrimFill_Mask, &Scaleform_Render_VertexXY16i_Format);
    pSolidFill = pFillMan->CreateFill(fillDataSolid);
    pMaskFill  = pFillMan->CreateFill(fillDataMask);

    pRQCaches  = &pRenderer->GetRQCacheInterface();
    pRQCaches->SetCache(Cache_Glyph, &Cache);
}

} }
