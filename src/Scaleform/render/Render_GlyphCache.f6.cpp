// Functions of Scaleform/render/Render_GlyphCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142433e00  Scaleform/render/Render_GlyphCache.cpp:83
namespace ns_Scaleform_Render_GlyphTextureMapper_Create {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142433e00
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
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
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap*  __stdcall GetGlobalHeap()                 ;
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
class RefCountImplCore
{
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void      AddRef();
    virtual void      Release();
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
     void    Release() const;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) ;            void operator delete(void *p, Scaleform::MemoryHeap*) ;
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
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    inline C* GetPtr() const               { return pObject; }
    inline C* operator -> ()  const        { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color(UInt32 raw32)                                                { SetColor(raw32); }
    inline void            SetColor(UInt32 raw)                                { Raw = raw; }
};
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
typedef Rect<UInt32> ImageRect;
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
};
enum ImageUse
{
    ImageUse_Wrap            = 0x0001,
    ImageUse_GenMipmaps      = 0x0002,
    ImageUse_Update          = 0x0010,
    ImageUse_PartialUpdate   = 0x0020,
    ImageUse_MapSimThread    = 0x0040,
    ImageUse_MapRenderThread = 0x0080,
    ImageUse_Map_Mask        = ImageUse_MapSimThread | ImageUse_MapRenderThread,
    ImageUse_ReadOnly_Mask   = (ImageUse_Update|ImageUse_PartialUpdate|ImageUse_Map_Mask),
    ImageUse_InitOnly       = 0x0100,
    ImageUse_NoDataLoss     = ImageUse_InitOnly,
    ImageUse_RenderTarget    = 0x0400
};
class Palette
{
};
class ImageData
{
public:
    ImageFormat Scaleform_Render_RasterGlyphVertex_Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
};
class ImageBase;
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageUpdate;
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
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
public:
    enum ImageType
    {
        Type_ImageBase,
        Type_Image,
        Type_RawImage,
        Type_GradientImage,
        Type_TextureImage,
        Type_SubImage,
        Type_DrawableImage,
        Type_Other
    };
    virtual ImageType       GetImageType() const  ;
    virtual ImageFormat     GetFormat() const   = 0;
    virtual ImageSize       GetSize() const     = 0;
    virtual ImageRect       GetRect() const ;
    virtual unsigned        GetMipmapCount() const = 0;
    typedef void (__stdcall *  CopyScanlineFunc)(UByte* pd, const UByte* ps, UPInt size,
                                                  Palette* psrcColorMap, void* arg);
    static void __stdcall  CopyScanlineDefault(UByte* pd, const UByte* ps,
                                                UPInt size, Palette*, void*);
    virtual bool    Decode(ImageData* pdest, CopyScanlineFunc copyScanline = CopyScanlineDefault,
                           void* arg = 0) const;
    virtual Image* GetAsImage() = 0;
    virtual bool IsDelegate() const ;
};
class Image : public ImageBase
{
protected:
    void    initTexture_NoAddRef(Texture* ptexture);
public:
    virtual Image*          CreateSubImage(const ImageRect& rect,
                                           MemoryHeap* pheap = Memory::GetGlobalHeap());
    virtual unsigned        GetUse() const = 0;
    virtual void            SetMatrix(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual void            GetMatrix(Matrix2F* mat) const;
    virtual void            SetMatrixInverse(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual bool            GetMatrixInverse(Matrix2F* mat) const;
    virtual bool            Map(ImageData* pdata, unsigned levelIndex = 0, unsigned levelCount = 0);
    virtual bool            Unmap() ;
    virtual bool    Update();
    virtual bool   Update(ImageUpdate* pupdate);
    virtual Texture*        GetTexture(TextureManager* pmanager);
};
class RawImage : public Image
{
public:
    static RawImage* __stdcall    Create(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size, unsigned use,
                                          MemoryHeap* pheap = 0,
                                          ImageUpdateSync* pupdateSync = 0);
};
class TextureImage : public Image
{
public:
    TextureImage(ImageFormat format, const ImageSize& size, unsigned use,
                 Texture* ptexture = 0, ImageUpdateSync* psync = 0);
    virtual ImageFormat     GetFormat() const       ;
    virtual unsigned        GetUse() const          ;
    virtual ImageSize       GetSize() const         ;
    virtual unsigned        GetMipmapCount() const  ;
    virtual Image* GetAsImage() ;
};
enum WrapMode
{
    Wrap_Repeat  = 0x00,
    Wrap_Clamp   = 0x01,
    Wrap_Mask    = 0x01,
    Wrap_Count   = 2
};
enum SampleMode
{
    Sample_Point = 0x00,
    Sample_Linear= 0x02,
    Sample_Mask  = 0x02,
    Sample_Count = 2,
    Sample_Shift = 1
};
struct ImageFillMode
{
    UByte Fill;
    ImageFillMode() : Fill(Wrap_Repeat|Sample_Point) { }
    ImageFillMode(WrapMode wrap, SampleMode sample) : Fill ((UByte)(wrap|sample)) { }
};
}}
namespace Scaleform { namespace Render {
struct VertexFormat
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
enum PrimitiveFillType
{
    PrimFill_None,
    PrimFill_Mask,
    PrimFill_SolidColor,
    PrimFill_VColor,
    PrimFill_VColor_EAlpha,
    PrimFill_Texture,
    PrimFill_Texture_EAlpha,
    PrimFill_Texture_VColor,
    PrimFill_Texture_VColor_EAlpha,
    PrimFill_2Texture,
    PrimFill_2Texture_EAlpha,
    PrimFill_UVTexture,
    PrimFill_UVTextureAlpha_VColor,
    PrimFill_UVTextureDFAlpha_VColor,
    PrimFill_Type_Count
};
struct PrimitiveFillData
{
    PrimitiveFillType Type;
    Color             SolidColor;
    ImageFillMode     FillModes[2];
    Ptr<Texture>      Textures[2];
    const VertexFormat* pFormat;
    PrimitiveFillData(PrimitiveFillType type, const VertexFormat* format,
                      Texture* texture0, ImageFillMode fm0 = ImageFillMode(),
                      Texture* texture1 = 0, ImageFillMode fm1 = ImageFillMode())
        : Type(type), SolidColor(0), pFormat(format)
    {
        FillModes[0] = fm0;
        FillModes[1] = fm1;
        Textures[0]  = texture0;
        Textures[1]  = texture1;
    }
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class PrimitiveFillManager : public RefCountBase<PrimitiveFillManager, StatRender_TreeCache_Mem>
{
public:
    PrimitiveFill* CreateFill(const PrimitiveFillData& initdata);
};
class CacheBase
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
}}
namespace Scaleform { namespace Render {
class GlyphCacheConfig
{
};
}}
namespace Scaleform { namespace Render {
struct RasterGlyphVertex
{
    static VertexFormat  Scaleform_Render_RasterGlyphVertex_Format;
};
class GlyphTextureImage : public TextureImage
{
public:
    GlyphTextureImage(GlyphCache* cache, unsigned textureId,
                      const ImageSize& size, unsigned use);
    static GlyphTextureImage* Create(MemoryHeap* heap, TextureManager* texMan, GlyphCache* cache,
                                     unsigned textureId, const ImageSize& size, unsigned use);
private:
    GlyphCache*         pCache;
    unsigned            TextureId;
};
class GlyphTextureMapper
{
public:
    bool Create(unsigned method, MemoryHeap* heap,
                TextureManager* texMan, PrimitiveFillManager* fillMan, GlyphCache* cache,
                unsigned textureId, const ImageSize& size);
private:
    bool                    Valid;
    unsigned                Method;
    TextureManager*         pTexMan;
    GlyphCache*             pCache;
    unsigned                TextureId;
    ImageData               Data;
    Ptr<RawImage>           pRawImg;
    Ptr<GlyphTextureImage>  pTexImg;
    Ptr<PrimitiveFill>      pFill;
};
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
public:
    enum TextureUpdateMethod
    {
        TU_DirectMap,
        TU_MultipleUpdate,
        TU_WholeImage
    };
};
}}
namespace Scaleform { namespace Render {
GlyphTextureImage::GlyphTextureImage(GlyphCache* cache, unsigned textureId,
                                     const ImageSize& size, unsigned use) :
    TextureImage(Image_A8, size, use), pCache(cache), TextureId(textureId)
{}
// @f4-second-body 0x142433d00
GlyphTextureImage* GlyphTextureImage::Create(MemoryHeap* heap, TextureManager* texMan, GlyphCache* cache,
                                             unsigned textureId, const ImageSize& size, unsigned use)
{
    GlyphTextureImage* img = new(heap) GlyphTextureImage(cache, textureId, size, use);
    Texture* tex = texMan->CreateTexture(Image_A8, 1, size, use, img);
    if (!tex)
    {
        img->Release();
        return 0;
    }
    img->initTexture_NoAddRef(tex);
    return img;
}
bool GlyphTextureMapper::Create(unsigned method, MemoryHeap* heap,
                                TextureManager* texMan, PrimitiveFillManager* fillMan, GlyphCache* cache,
                                unsigned textureId, const ImageSize& size)
{;
    pTexMan = texMan;
    unsigned use = 0;
    bool ret = false;
    Method = method;
    if (method == GlyphCache::TU_WholeImage)
    {
        pTexImg = 0;
        use |= ImageUse_Update;
        pRawImg = *RawImage::Create(Image_A8, 1, size, use, heap);
        ret = pRawImg.GetPtr() != 0;
        if (ret)
        {
            PrimitiveFillData fillData(PrimFill_UVTextureAlpha_VColor, &RasterGlyphVertex::Scaleform_Render_RasterGlyphVertex_Format,
                                       pRawImg->GetTexture(texMan), ImageFillMode(Wrap_Clamp, Sample_Linear));
            pFill = *fillMan->CreateFill(fillData);
        }
    }
    else
    {
        pRawImg = 0;
        if (method == GlyphCache::TU_MultipleUpdate)
            use |= ImageUse_PartialUpdate;
        else
            use |= ImageUse_MapSimThread | ImageUse_MapRenderThread;
        pTexImg = *GlyphTextureImage::Create(heap, texMan, cache, textureId, size, use);
        ret = pTexImg.GetPtr() != 0;
        if (ret)
        {
            PrimitiveFillData fillData(PrimFill_UVTextureAlpha_VColor, &RasterGlyphVertex::Scaleform_Render_RasterGlyphVertex_Format,
                                       pTexImg->GetTexture(texMan), ImageFillMode(Wrap_Clamp, Sample_Linear));
            pFill = *fillMan->CreateFill(fillData);
        }
    }
    return Valid = ret;
}
}}
}   // namespace ns_Scaleform_Render_GlyphTextureMapper_Create

// @f4 0x142438000  Scaleform/render/Render_GlyphCache.cpp:944
namespace ns_Scaleform_Render_GlyphCache_copyAndTransformShape {
// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphCache.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142438000
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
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
template<class T, class B = T> class List
{
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
public:
    static void Construct(void *p, const T& source)
    {
        *(T*)p = source;
    }
    static void DestructArray(T*, UPInt) {}
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    UPInt GetCapacity()    const      { return Capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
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
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
};
template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
private:
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};
template<class T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedLH_POD :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};
}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};
template<class T, int SID=Stat_Default_Mem>
class ArrayUnsafe :
    public ArrayUnsafeBase<T, AllocatorGH<T, SID> >
{
};
template<class T, int SID=Stat_Default_Mem>
class ArrayUnsafeLH_POD :
    public ArrayUnsafeBase<T, AllocatorLH_POD<T, SID> >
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
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
class LinearHeap
{
    struct PageType
    {
    };
public:
    void ClearAndRelease();
private:
    MemoryHeap*     pHeap;
    UPInt           Granularity;
    PageType*       pPagePool;
    PageType*       pLastPage;
    UPInt           MaxPages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
    inline Matrix2x4(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
    inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
     void     SetIdentity();
     Matrix2x4&  Append        (const Matrix2x4& m);
    inline Matrix2x4&  AppendShearing (T sh, T sv);
    inline Matrix2x4&  AppendTranslation (T sx, T sy);
    inline void			Transform(T* x, T* y) const;
    inline static Matrix2x4        Shearing(T sh, T sv);
private:
	static float _tan(float arg)
	{
		return tanf(arg);
	}
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Matrix2x4<T>::Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5, T v6, T v7)
{
    SetMatrix(v0,v1,v2,v3,v4,v5,v6,v7);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty)
{
    M[0][0] = v0_Sx;
    M[0][1] = v1_ShX;
    M[0][2] = v2_0;
    M[0][3] = v3_Tx;
    M[1][0] = v4_Shy;
    M[1][1] = v5_Sy;
    M[1][2] = v6_0;
    M[1][3] = v7_Ty;
}
template<typename T>
inline void Matrix2x4<T>::Transform(T* x, T* y) const
{
    T tx = *x;
    T ty = *y;
    *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
    *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
}
template<typename T>
inline Matrix2x4<T>       Matrix2x4<T>::Shearing(T sh, T sv)
{
    return Matrix2x4<T>(1.0,      _tan(sv), 0.0, 0.0,
                        tan(sh), 1.0,       0.0, 0.0);
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::AppendShearing (T sh, T sv)
{
    return Append (Shearing(sh, sv));
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::AppendTranslation (T dx, T dy)
{
    M[0][3] += dx;
    M[1][3] += dy;
    return *this;
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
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
class TextureManager;
class HAL;
}}
namespace Scaleform { namespace Render {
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
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
};
class Palette
{
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
public:
    struct UpdateDesc
    {
    };
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
class RawImage : public Image
{
};
class TextureImage : public Image
{
};
}}
namespace Scaleform { namespace Render {
class FontCacheHandle;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
private:
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform { namespace Render {
class PrimitiveFillManager;
}}
namespace Scaleform { namespace Render {
struct ToleranceParams
{
    float      Epsilon;
    float      CurveTolerance;
    float      CollinearityTolerance;
    float      IntersectionEpsilon;
    float      FillLowerScale;
    float      FillUpperScale;
    float      FillAliasedLowerScale;
    float      FillAliasedUpperScale;
    float      StrokeLowerScale;
    float      StrokeUpperScale;
    float      HintedStrokeLowerScale;
    float      HintedStrokeUpperScale;
    float      Scale9LowerScale;
    float      Scale9UpperScale;
    float      EdgeAAScale;
    float      MorphTolerance;
    float      MinDet3D;
    float      MinScale3D;
    ToleranceParams() :
        Epsilon(1e-5f),
        CurveTolerance(1.0f),
        CollinearityTolerance(1.0f),
        IntersectionEpsilon(1e-3f),
        FillLowerScale(0.7071f),
        FillUpperScale(1.4142f),
        FillAliasedLowerScale(0.5f),
        FillAliasedUpperScale(2.0f),
        StrokeLowerScale(0.99f),
        StrokeUpperScale(1.01f),
        HintedStrokeLowerScale(0.999f),
        HintedStrokeUpperScale(1.001f),
        Scale9LowerScale(0.995f),
        Scale9UpperScale(1.005f),
        EdgeAAScale(0.95f),
        MorphTolerance(0.0001f),
        MinDet3D(0.001f),
        MinScale3D(0.05f)
    {}
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform { namespace Render {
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
        LastX(0), LastY(0),         FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
};
enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};
enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0,
    Edge_MaxCoord = 6
};
struct FillStyleType
{
};
struct StrokeStyleType
{
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
public:
    virtual bool     IsEmpty() const ;
    virtual unsigned GetFillStyleCount()   const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
    virtual unsigned GetStartingPos() const = 0;
    virtual void Rewind() const ;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const = 0;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};
}}
namespace Scaleform {
template<class T, int PageSize, class Allocator> class ListAllocBase
{
private:
    struct PageType
    {
    };
    struct NodeType
    {
    };
private:
    PageType*   FirstPage;
    PageType*   LastPage;
    unsigned    NumElementsInPage;
    NodeType*   FirstEmptySlot;
    void*       pHeapOrPtr;
};
template<class T, int PageSize=127, int SID=Stat_Default_Mem>
class ListAllocLH_POD :
    public ListAllocBase<T, PageSize, AllocatorLH_POD<T, SID> >
{
};
}
namespace Scaleform { namespace Render {
class Fence
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
public:
    virtual ~MeshProvider() ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
public:
    virtual ~CacheBase() ;
};
class RQCacheInterface
{
};
}}
namespace Scaleform { namespace Render {
struct PathDataPackerTypes
{
    enum RawEdgeType
    {
        Edge_H12 = 0,
        Edge_H28 = 1,
        Edge_V12 = 2,
        Edge_V28 = 3,
        Edge_L6  = 4,
        Edge_L10 = 5,
        Edge_L14 = 6,
        Edge_L30 = 7,
        Edge_C5  = 8,
        Edge_C7  = 9,
        Edge_C9  = 10,
        Edge_C11 = 11,
        Edge_C13 = 12,
        Edge_C15 = 13,
        Edge_C31 = 14,
        EndPath  = 15
    };
    enum RangeType
    {
        MaxUInt6  =  (1 << 6)  - 1,
        MaxUInt7  =  (1 << 7)  - 1,
        MaxUInt14 =  (1 << 14) - 1,
        MaxUInt22 =  (1 << 22) - 1,
        MaxUInt30 =  (1 << 30) - 1,
        MinSInt5  = -(1 << 4),
        MaxSInt5  =  (1 << 4)  - 1,
        MinSInt6  = -(1 << 5),
        MaxSInt6  =  (1 << 5)  - 1,
        MinSInt7  = -(1 << 6),
        MaxSInt7  =  (1 << 6)  - 1,
        MinSInt8  = -(1 << 7),
        MaxSInt8  =  (1 << 7)  - 1,
        MinSInt9  = -(1 << 8),
        MaxSInt9  =  (1 << 8)  - 1,
        MinSInt10 = -(1 << 9),
        MaxSInt10 =  (1 << 9)  - 1,
        MinSInt11 = -(1 << 10),
        MaxSInt11 =  (1 << 10) - 1,
        MinSInt12 = -(1 << 11),
        MaxSInt12 =  (1 << 11) - 1,
        MinSInt13 = -(1 << 12),
        MaxSInt13 =  (1 << 12) - 1,
        MinSInt14 = -(1 << 13),
        MaxSInt14 =  (1 << 13) - 1,
        MinSInt15 = -(1 << 14),
        MaxSInt15 =  (1 << 14) - 1,
        MinSInt17 = -(1 << 16),
        MaxSInt17 =  (1 << 16) - 1,
        MinSInt18 = -(1 << 17),
        MaxSInt18 =  (1 << 17) - 1,
        MinSInt19 = -(1 << 18),
        MaxSInt19 =  (1 << 18) - 1,
        MinSInt20 = -(1 << 19),
        MaxSInt20 =  (1 << 19) - 1,
        MinSInt21 = -(1 << 20),
        MaxSInt21 =  (1 << 20) - 1,
        MinSInt22 = -(1 << 21),
        MaxSInt22 =  (1 << 21) - 1,
        MinSInt23 = -(1 << 22),
        MaxSInt23 =  (1 << 22) - 1,
        MinSInt24 = -(1 << 23),
        MaxSInt24 =  (1 << 23) - 1,
        MinSInt25 = -(1 << 24),
        MaxSInt25 =  (1 << 24) - 1,
        MinSInt26 = -(1 << 25),
        MaxSInt26 =  (1 << 25) - 1,
        MinSInt27 = -(1 << 26),
        MaxSInt27 =  (1 << 26) - 1,
        MinSInt28 = -(1 << 28),
        MaxSInt28 =  (1 << 28) - 1,
        MinSInt29 = -(1 << 28),
        MaxSInt29 =  (1 << 28) - 1,
        MinSInt30 = -(1 << 29),
        MaxSInt30 =  (1 << 29) - 1,
        MinSInt31 = -(1 << 30),
        MaxSInt31 =  (1 << 30) - 1
    };
};
template<class ContainerType> class PathDataEncoder : public PathDataPackerTypes
{
public:
    PathDataEncoder(ContainerType& data);
    unsigned WriteUInt15(unsigned v);
    unsigned WriteUInt30(unsigned v);
    unsigned WriteSInt30(int v);
    unsigned WriteHLine(int x);
    unsigned WriteVLine(int y);
    unsigned WriteLine (int x, int y);
    unsigned WriteQuad (int cx, int cy, int ax, int ay);
    unsigned WriteEndPath();
private:
    ContainerType*  Data;
};
template<class ContainerType> class PathDataDecoder : public PathDataPackerTypes
{
private:
    const ContainerType*    Data;
};
template<class ContainerType>
PathDataEncoder<ContainerType>::PathDataEncoder(ContainerType& data) :
    Data(&data)
{
}
template<class ContainerType>
inline unsigned PathDataEncoder<ContainerType>::WriteUInt15(unsigned v)
{
    if (v <= MaxUInt7)
    {
        Data->PushBack(UInt8(v << 1));
        return 1;
    }
    Data->PushBack(UInt8((v << 1) | 1));
    Data->PushBack(UInt8 (v >> 7));
    return 2;
}
template<class ContainerType>
unsigned PathDataEncoder<ContainerType>::WriteUInt30(unsigned v)
{
    if (v <= MaxUInt6)
    {
        Data->PushBack(UInt8(v << 2));
        return 1;
    }
    if (v <= MaxUInt14)
    {
        Data->PushBack(UInt8((v << 2) | 1));
        Data->PushBack(UInt8 (v >> 6));
        return 2;
    }
    if (v <= MaxUInt22)
    {
        Data->PushBack(UInt8((v << 2) | 2));
        Data->PushBack(UInt8 (v >> 6));
        Data->PushBack(UInt8 (v >> 14));
        return 3;
    }
    Data->PushBack(UInt8((v << 2) | 3));
    Data->PushBack(UInt8 (v >> 6));
    Data->PushBack(UInt8 (v >> 14));
    Data->PushBack(UInt8 (v >> 22));
    return 4;
}
template<class ContainerType>
unsigned PathDataEncoder<ContainerType>::WriteSInt30(int v)
{
    if (v >= MinSInt6 && v <= MaxSInt6)
    {
        Data->PushBack(UInt8(v << 2));
        return 1;
    }
    if (v >= MinSInt14 && v <= MaxSInt14)
    {
        Data->PushBack(UInt8((v << 2) | 1));
        Data->PushBack(UInt8 (v >> 6));
        return 2;
    }
    if (v >= MinSInt22 && v <= MaxSInt22)
    {
        Data->PushBack(UInt8((v << 2) | 2));
        Data->PushBack(UInt8 (v >> 6));
        Data->PushBack(UInt8 (v >> 14));
        return 3;
    }
    Data->PushBack(UInt8((v << 2) | 3));
    Data->PushBack(UInt8 (v >> 6));
    Data->PushBack(UInt8 (v >> 14));
    Data->PushBack(UInt8 (v >> 22));
    return 4;
}
template<class ContainerType>
unsigned PathDataEncoder<ContainerType>::WriteEndPath()
{
    Data->PushBack(EndPath);
    return 1;
}
}}
namespace Scaleform { namespace Render {
template<class ContainerType> class ShapeDataPackedDecoder
{
private:
    PathDataDecoder<ContainerType> Decoder;
    float OneOverMultiplier;
};
template<class ContainerType> class ShapeDataPackedEncoder
{
public:
    ShapeDataPackedEncoder(ContainerType* c, float multiplier) :
        Encoder(*c), Multiplier(multiplier) {}
    void StartPath(ShapePosInfo* pos, ShapePathType type,
                   unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle,
                   float startX, float startY)
    {
        Encoder.WriteUInt15(type);
        Encoder.WriteUInt30(leftStyle);
        Encoder.WriteUInt30(rightStyle);
        Encoder.WriteUInt30(strokeStyle);
        Encoder.WriteSInt30(pos->StartX = pos->LastX = int(startX * Multiplier));
        Encoder.WriteSInt30(pos->StartY = pos->LastY = int(startY * Multiplier));
    }
    void LineTo(ShapePosInfo* pos, float x, float y)
    {
        int dx = int(x * Multiplier) - pos->LastX;
        int dy = int(y * Multiplier) - pos->LastY;
             if(dy == 0) { Encoder.WriteHLine(dx); }
        else if(dx == 0) { Encoder.WriteVLine(dy); }
        else             { Encoder.WriteLine(dx, dy); }
        pos->LastX += dx;
        pos->LastY += dy;
    }
    void QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay)
    {
        int dcx = int(cx * Multiplier) - pos->LastX;
        int dcy = int(cy * Multiplier) - pos->LastY;
        int dax = int(ax * Multiplier) - pos->LastX;
        int day = int(ay * Multiplier) - pos->LastY;
        Encoder.WriteQuad(dcx, dcy, dax, day);
        pos->LastX += dax;
        pos->LastY += day;
    }
    void ClosePath(ShapePosInfo* pos)
    {
        if (pos->LastX != pos->StartX || pos->LastY != pos->StartY)
        {
            int dx = pos->StartX - pos->LastX;
            int dy = pos->StartY - pos->LastY;
                 if(dy == 0) { Encoder.WriteHLine(dx); }
            else if(dx == 0) { Encoder.WriteVLine(dy); }
            else             { Encoder.WriteLine(dx, dy); }
            pos->LastX += dx;
            pos->LastY += dy;
        }
    }
    void EndPath()
    {
        Encoder.WriteEndPath();
    }
private:
    PathDataEncoder<ContainerType> Encoder;
    float Multiplier;
};
template<class ContainerType> class ShapeDataPacked : public ShapeDataInterface
{
public:
    void StartPath(ShapePosInfo* pos, ShapePathType type,
                   unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle,
                   float startX, float startY)
    {
        ShapeDataPackedEncoder<ContainerType> encoder(pContainer, Multiplier);
        encoder.StartPath(pos, type, leftStyle, rightStyle, strokeStyle, startX, startY);
    }
    void LineTo(ShapePosInfo* pos, float x, float y)
    {
        ShapeDataPackedEncoder<ContainerType> encoder(pContainer, Multiplier);
        encoder.LineTo(pos, x, y);
    }
    void QuadTo(ShapePosInfo* pos, float cx, float cy, float ax, float ay)
    {
        ShapeDataPackedEncoder<ContainerType> encoder(pContainer, Multiplier);
        encoder.QuadTo(pos, cx, cy, ax, ay);
    }
    void ClosePath(ShapePosInfo* pos)
    {
        ShapeDataPackedEncoder<ContainerType> encoder(pContainer, Multiplier);
        encoder.ClosePath(pos);
    }
    void EndPath()
    {
        ShapeDataPackedEncoder<ContainerType> encoder(pContainer, Multiplier);
        encoder.EndPath();
    }
    void EndShape();
private:
    ContainerType*                          pContainer;
    ShapeDataPackedDecoder<ContainerType>   Decoder;
    unsigned                                StartingPos;
    float                                   Multiplier;
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
class GlyphShape : public ShapeDataPacked<ArrayLH_POD<UByte> >
{
};
class FontCacheHandleRef
{
    friend class FontCacheHandleManager;
};
}}
namespace Scaleform { namespace Render {
struct VertexBasic
{
    float x,y;
};
struct PathBasic
{
    unsigned Start, Count;
};
class TessBase
{
public:
    virtual ~TessBase() {}
    virtual void        Clear() = 0;
};
class VertexPath : public TessBase
{
public:
    typedef VertexBasic VertexType;
    virtual void        Clear();
    UPInt             GetNumPaths()           const { return Paths.GetSize(); }
    const PathBasic&  GetPath(unsigned idx)   const { return Paths[idx]; }
    const VertexType& GetVertex(unsigned idx) const { return Vertices[idx]; }
    void Scale(float sx, float sy)
    {
        for(UPInt i = 0; i < Vertices.GetSize(); ++i)
        {
            Vertices[i].x *= sx;
            Vertices[i].y *= sy;
        }
    }
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
    ArrayPaged<PathBasic, 2, 4>     Paths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
class MeshKeySet;
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
};
}}
namespace Scaleform { namespace Render {
struct GlyphNode;
struct TextNotifier;
struct VectorGlyphKey
{
    FontCacheHandle* pFont;
    UInt16           GlyphIndex;
};
struct VectorGlyphShape : public MeshProvider_KeySupport, public ListNode<VectorGlyphShape>
{
    VectorGlyphKey      Key;
    Ptr<GlyphShape>     pShape;
    struct PtrHashFunctor
    {
    };
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphBand;
class GlyphEvictNotifier
{
};
struct GlyphSlot : ListNode<GlyphSlot>
{
    GlyphNode*          pRoot;
    GlyphSlot*          pPrevInBand;
    GlyphSlot*          pNextInBand;
    GlyphSlot*          pPrevActive;
    GlyphSlot*          pNextActive;
    GlyphBand*          pBand;
    UInt16              TextureId;
    UInt16              x,w;
    unsigned            PinCount;
    List<TextNotifier>  TextFields;
    Ptr<Fence>          SlotFence;
};
struct GlyphSlot_Active
{
};
struct GlyphParamHash
{
};
class GlyphQueue
{
public:
    enum { SID = StatRender_Font_Mem };
private:
    typedef HashLH<GlyphParamHash, GlyphNode*, GlyphParamHash, SID> CachedGlyphsType;
    typedef List2<GlyphSlot, GlyphSlot_Active>                      ActiveSlotsType;
    unsigned                                    FirstTexture;
    unsigned                                    NumTextures;
    unsigned                                    TextureWidth;
    unsigned                                    TextureHeight;
    unsigned                                    MaxSlotHeight;
    unsigned                                    NumBandsInTexture;
    bool                                        FenceWaitOnFullCache;
    ListAllocLH_POD<GlyphSlot, 127, SID>        Slots;
    List<GlyphSlot>                             SlotQueue;
    unsigned                                    SlotQueueSize;
    ActiveSlotsType                             ActiveSlots;
    ListAllocLH_POD<GlyphNode, 127, SID>        Glyphs;
    ArrayUnsafeLH_POD<GlyphBand, SID>           Bands;
    CachedGlyphsType                            GlyphHTable;
    unsigned                                    NumUsedBands;
    ListAllocLH_POD<TextNotifier, 127, SID>     Notifiers;
    GlyphEvictNotifier*                         pEvictNotifier;
};
}}
namespace Scaleform { namespace Render {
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
};
class GlyphCacheConfig
{
public:
    virtual ~GlyphCacheConfig() ;
};
}}
namespace Scaleform { namespace Render {
    class GlyphFitter : public TessBase
{
    enum DirType
    {
        DirCW  = 1,
        DirCCW = 2
    };
public:
    struct VertexType
    {
    };
    struct ContourType
    {
    };
    virtual void        Clear();
private:
    int                             NominalFontHeight;
    LinearHeap                      LHeap;
    ArrayPaged<ContourType, 2, 4>   Contours;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayUnsafe<UByte>              Events;
    ArrayPaged<VertexType, 4, 16>   LerpPairs;
    ArrayUnsafe<SInt16>             LerpRampX;
    ArrayUnsafe<SInt16>             LerpRampY;
    SInt16                          MinX;
    SInt16                          MinY;
    SInt16                          MaxX;
    DirType                         Direction;
    int                             UnitsPerPixelX;
    int                             UnitsPerPixelY;
    int                             SnappedHeight;
    float                           StartX;
    float                           LastXf;
    float                           LastYf;
};
}}
namespace Scaleform { namespace Render {
class Rasterizer : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd
    };
    virtual void        Clear();
private:
    struct Cell
    {
        int x, y, Cover, Area;
    };
    struct SortedY
    {
    };
    LinearHeap                  LHeap;
    FillRuleType                FillRule;
    float                       Gamma1;
    float                       Gamma2;
    UByte                       GammaLut[2][256];
    ArrayPaged<Cell, 4, 16>     Cells;
    ArrayUnsafe<Cell*>          SortedCells;
    ArrayUnsafe<SortedY>        SortedYs;
    Cell                        CurrCell;
    int                         MinX;
    int                         MinY;
    int                         MaxX;
    int                         MaxY;
    int                         StartX;
    int                         StartY;
    int                         LastX;
    float                       LastXf;
    float                       LastYf;
};
}}
namespace Scaleform { namespace Render {
struct StrokeVertex
{
};
class StrokePath
{
public:
    typedef ArrayPaged<StrokeVertex, 4, 16> ContainerType;
private:
    ContainerType Path;
};
class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };
    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };
    enum EquidistantDir
    {
        DirForward,
        DirBackward
    };
};
class Stroker : public StrokerTypes, public TessBase
{
public:
    void    SetWidth(CoordType v)           { Width = v/2;  }
    void    SetLineJoin(LineJoinType v)     { LineJoin = v; }
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    void                GenerateStroke(TessBase* tess);
    void        CalcEquidistant(TessBase* tess, EquidistantDir dir);
private:
    LinearHeap*     pHeap;
    StrokePath      Path;
    CoordType       Width;
    LineJoinType    LineJoin;
    LineCapType     StartLineCap;
    LineCapType     EndLineCap;
    CoordType       MiterLimit;
    CoordType       CurveTolerance;
    CoordType       IntersectionEpsilon;
};
class StrokeScaler : public TessBase
{
    Stroker &Str;
    float ScaleX, ScaleY;
    float LastX, LastY;
public:
    StrokeScaler(Stroker& str, float scaleX, float scaleY) :
      Str(str), ScaleX(scaleX), ScaleY(scaleY), LastX(0), LastY(0) {}
    virtual void        Clear() ;
    virtual void        AddVertex(CoordType x, CoordType y)
    {
        LastX = x;
        LastY = y;
        Str.AddVertex(x * ScaleX, y * ScaleY);
    }
};
}}
namespace Scaleform { namespace Render {
class GlyphTextureImage : public TextureImage
{
};
class GlyphTextureMapper
{
private:
    unsigned                Method;
    TextureManager*         pTexMan;
    GlyphCache*             pCache;
    unsigned                TextureId;
    ImageData               Data;
    Ptr<RawImage>           pRawImg;
    Ptr<GlyphTextureImage>  pTexImg;
    Ptr<PrimitiveFill>      pFill;
    bool                    Mapped;
};
class GlyphScanlineFilter
{
private:
    UByte Primary[256];
    UByte Secondary[256];
    UByte Tertiary[256];
};
class TextureUpdatePacker
{
private:
    unsigned Width, Height, LastX, LastY, LastMaxHeight;
};
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
    enum
    {
        SID = Stat_Default_Mem
    };
    enum
    {
        TexturePoolSize = 32
    };
    class EvictNotifier : public GlyphEvictNotifier
    {
    public:
        GlyphCache* pCache;
        virtual void Evict(TextMeshProvider* p) ;
    };
public:
    enum RasResult
    {
        Res_Success,
        Res_ShapeIsEmpty,
        Res_ShapeNotFound,
        Res_ShapeIsTooBig,
        Res_NoRasterCache,
        Res_CacheFull
    };
private:
    struct UpdateRect
    {
    };
    typedef Texture::UpdateDesc UpdateDesc;
    bool isOuterContourCW(const ShapeDataInterface* shape) const;
    void copyAndTransformShape(VectorGlyphShape* glyphShape, const ShapeDataInterface* srcShape,
                               bool fauxBold, bool fauxItalic, unsigned outline,
                               float italicOffset, float nominalSize);
private:
    typedef HashSetLH<Ptr<VectorGlyphShape>, VectorGlyphShape::PtrHashFunctor> VectorGlyphHashSet;
    GlyphCacheParams        Param;
    MemoryHeap*             pHeap;
    HAL*                    pRenderer;
    PrimitiveFillManager*   pFillMan;
    TextureManager*         pTexMan;
    unsigned                TextureWidth;
    unsigned                TextureHeight;
    unsigned                MaxNumTextures;
    unsigned                MaxSlotHeight;
    unsigned                SlotPadding;
    float                   ScaleU;
    float                   ScaleV;
    GlyphTextureMapper      Textures[TexturePoolSize];
    GlyphQueue              Queue;
    TextureUpdatePacker     UpdatePacker;
    Ptr<RawImage>           UpdateBuffer;
    ArrayPagedLH_POD<UpdateRect, 6, 16, SID>    GlyphsToUpdate;
    ArrayUnsafeLH_POD<UpdateDesc, SID>          RectsToUpdate;
    List<TextMeshProvider>                      TextInUse;
    List<TextMeshProvider>                      TextInPin;
    EvictNotifier                               Notifier;
    Ptr<FontCacheHandleManager>                 pFontHandleManager;
    RQCacheInterface*                           pRQCaches;
    Log*                                        pLog;
    List<VectorGlyphShape>  VectorGlyphShapeList;
    VectorGlyphHashSet      VectorGlyphCache;
    Ptr<PrimitiveFill>      pSolidFill;
    Ptr<PrimitiveFill>      pMaskFill;
    UByte                   FontSizeMap[256];
    RasResult               Result;
    GlyphFitter             Fitter;
    Rasterizer              Ras;
    GlyphScanlineFilter     ScanlineFilter;
    ArrayLH_POD<UByte, SID> RasterData;
    ArrayLH_POD<UByte, SID> RasterDataSrc;
    ArrayLH_POD<UByte, SID> KnockOutCopy;
    unsigned                RasterPitch;
    ArrayLH_POD<UByte, SID> BlurStack;
    ArrayLH_POD<float, SID> BlurSum;
    LinearHeap              LHeap1;
    LinearHeap              LHeap2;
    Stroker                 mStroker;
    VertexPath              TmpPath1;
    VertexPath              TmpPath2;
};
}}
namespace Scaleform { namespace Render {
void TessellateQuadCurve(TessBase* con, const ToleranceParams& param,
                         CoordType x2, CoordType y2,
                         CoordType x3, CoordType y3);
}}
namespace Scaleform { namespace Render {
void GlyphCache::copyAndTransformShape(VectorGlyphShape* glyphShape, const ShapeDataInterface* srcShape,
                                       bool fauxBold, bool fauxItalic, unsigned outline,
                                       float italicOffset, float nominalSize)
{
    if (srcShape->IsEmpty())
        return;
    float tolerance = nominalSize / 64;
    ToleranceParams param;
    param.CurveTolerance *= tolerance;
    param.CollinearityTolerance *= tolerance;
    Matrix2F italic;
    if (fauxItalic)
    {
        italic.AppendTranslation(0, +italicOffset);
        italic.AppendShearing(0, -Param.FauxItalicAngle);
        italic.AppendTranslation(0, -italicOffset);
    }
    ShapePosInfo srcPos(srcShape->GetStartingPos());
    ShapePosInfo dstPos(0);
    ShapePathType pathType;
    PathEdgeType pathEdge;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    if (fauxBold || outline)
    {
        const float verScale = 1000;
        bool cw = isOuterContourCW(srcShape);
        mStroker.Clear();
        TmpPath1.Clear();
        float fauxBoldWidth = fauxBold ? Param.FauxBoldRatio * nominalSize : 0.0f;
        mStroker.SetWidth(fauxBoldWidth);
        StrokeScaler scaler(mStroker, 1, verScale);
        while((pathType = srcShape->ReadPathInfo(&srcPos, coord, styles)) != Shape_EndShape)
        {
            if (!first && pathType == Shape_NewLayer)
                break;
            first = false;
            if (styles[0] != styles[1])
            {
                italic.Transform(&coord[0], &coord[1]);
                scaler.AddVertex(coord[0], coord[1]);
                while((pathEdge = srcShape->ReadEdge(&srcPos, coord)) != Edge_EndPath)
                {
                    if (pathEdge == Edge_LineTo)
                    {
                        italic.Transform(&coord[0], &coord[1]);
                        scaler.AddVertex(coord[0], coord[1]);
                    }
                    else
                    {
                        italic.Transform(&coord[0], &coord[1]);
                        italic.Transform(&coord[2], &coord[3]);
                        TessellateQuadCurve(&scaler, param, coord[0], coord[1], coord[2], coord[3]);
                    }
                }
                mStroker.ClosePath();
                mStroker.CalcEquidistant(&TmpPath1, cw ? Stroker::DirForward : Stroker::DirBackward);
            }
            else
            {
                srcShape->SkipPathData(&srcPos);
            }
        }
        TmpPath1.Scale(1, 1/verScale);
        const VertexPath* vp = &TmpPath1;
        unsigned i, j;
        if (outline)
        {
            TmpPath2.Clear();
            mStroker.Clear();
            mStroker.SetWidth(float(outline) * Param.OutlineRatio * nominalSize);
            mStroker.SetLineJoin(StrokerTypes::MiterJoin);
            for (i = 0; i < TmpPath1.GetNumPaths(); ++i)
            {
                const PathBasic& path = TmpPath1.GetPath(i);
                if (path.Count > 2)
                {
                    for (j = 0; j < path.Count; ++j)
                    {
                        const VertexBasic& v2 = TmpPath1.GetVertex(path.Start + j);
                        mStroker.AddVertex(v2.x, v2.y);
                    }
                    mStroker.ClosePath();
                    mStroker.GenerateStroke(&TmpPath2);
                }
            }
            vp = &TmpPath2;
        }
        unsigned np = 0;
        for (i = 0; i < vp->GetNumPaths(); ++i)
        {
            const PathBasic& path = vp->GetPath(i);
            if (path.Count > 2)
            {
                const VertexBasic& start = vp->GetVertex(path.Start);
                glyphShape->pShape->StartPath(&dstPos, (np == 0) ? Shape_NewLayer : Shape_NewPath, 1, 0, 0, start.x, start.y);
                for (j = 1; j < path.Count; ++j)
                {
                    const VertexBasic& v2 = vp->GetVertex(path.Start + j);
                    glyphShape->pShape->LineTo(&dstPos, v2.x, v2.y);
                }
                glyphShape->pShape->ClosePath(&dstPos);
                glyphShape->pShape->EndPath();
                ++np;
            }
        }
        glyphShape->pShape->EndShape();
        mStroker.Clear();
        TmpPath1.Clear();
        TmpPath2.Clear();
        LHeap1.ClearAndRelease();
        LHeap2.ClearAndRelease();
        return;
    }
    while((pathType = srcShape->ReadPathInfo(&srcPos, coord, styles)) != Shape_EndShape)
    {
        if (!first && pathType == Shape_NewLayer)
            break;
        first = false;
        if (styles[0] != styles[1])
        {
            italic.Transform(&coord[0], &coord[1]);
            glyphShape->pShape->StartPath(&dstPos, pathType, styles[0], styles[1], styles[2], coord[0], coord[1]);
            while((pathEdge = srcShape->ReadEdge(&srcPos, coord)) != Edge_EndPath)
            {
                if (pathEdge == Edge_LineTo)
                {
                    italic.Transform(&coord[0], &coord[1]);
                    glyphShape->pShape->LineTo(&dstPos, coord[0], coord[1]);
                }
                else
                {
                    italic.Transform(&coord[0], &coord[1]);
                    italic.Transform(&coord[2], &coord[3]);
                    glyphShape->pShape->QuadTo(&dstPos, coord[0], coord[1], coord[2], coord[3]);
                }
            }
            glyphShape->pShape->ClosePath(&dstPos);
            glyphShape->pShape->EndPath();
        }
        else
        {
            srcShape->SkipPathData(&srcPos);
        }
    }
    glyphShape->pShape->EndShape();
}
}}
}   // namespace ns_Scaleform_Render_GlyphCache_copyAndTransformShape
