// src: Scaleform GFx 4.3.28 Src/Render/D3D1x/D3D1x_Texture.cpp:462 (MappedTexture::Map), Src/Render/D3D1x/D3D1x_Texture.h:65,128,145;
//      Src/Render/Render_Image.h:251 (ImagePlane), :471 (ImageData), :746 (MappedTextureBase), :788 (Texture), :1810;
//      Src/Kernel/SF_RefCount.h (Ptr), Src/Kernel/SF_Alg.h (Max), Src/Kernel/SF_Debug.h:105 (SF_DEBUG_WARNONCE)
// src: PC_PDB_2019 0x1421443e0

#include <string.h>
#include "types/D3D11_TEXTURE2D_DESC.h"
#include "types/D3D11_MAPPED_SUBRESOURCE.h"
#include "types/IUnknown.h"

// Direct3D 11 interfaces, declared locally with their vtable slot order.
// Q14: methods this function does not call are VirtualSlotNN placeholders; IUnknown's QueryInterface is one of them.
struct ID3D11Resource;
struct ID3D11Texture2D;



enum D3D11_USAGE      { D3D11_USAGE_STAGING = 3 };
enum D3D11_CPU_ACCESS { D3D11_CPU_ACCESS_WRITE = 0x10000 };
enum D3D11_MAP        { D3D11_MAP_WRITE = 2 };
enum D3D_FEATURE_LEVEL { D3D_FEATURE_LEVEL_10_0 = 0xa000 };


struct ID3D11DeviceChild : public IUnknown
{
    virtual void VirtualSlot03() = 0;
    virtual long VirtualSlot04() = 0;
    virtual long VirtualSlot05() = 0;
    virtual long VirtualSlot06() = 0;
};

struct ID3D11Resource : public ID3D11DeviceChild
{
    virtual void     VirtualSlot07() = 0;
    virtual void     VirtualSlot08() = 0;
    virtual unsigned VirtualSlot09() = 0;
};

struct ID3D11Texture2D : public ID3D11Resource
{
    virtual void GetDesc(D3D11_TEXTURE2D_DESC* pDesc) = 0;
};

struct ID3D11Device : public IUnknown
{
    virtual long VirtualSlot03() = 0;
    virtual long VirtualSlot04() = 0;
    virtual long CreateTexture2D(const D3D11_TEXTURE2D_DESC* pDesc, const void* pInitialData, ID3D11Texture2D** ppTexture2D) = 0;
    virtual long VirtualSlot06() = 0;
    virtual long VirtualSlot07() = 0;
    virtual long VirtualSlot08() = 0;
    virtual long VirtualSlot09() = 0;
    virtual long VirtualSlot10() = 0;
    virtual long VirtualSlot11() = 0;
    virtual long VirtualSlot12() = 0;
    virtual long VirtualSlot13() = 0;
    virtual long VirtualSlot14() = 0;
    virtual long VirtualSlot15() = 0;
    virtual long VirtualSlot16() = 0;
    virtual long VirtualSlot17() = 0;
    virtual long VirtualSlot18() = 0;
    virtual long VirtualSlot19() = 0;
    virtual long VirtualSlot20() = 0;
    virtual long VirtualSlot21() = 0;
    virtual long VirtualSlot22() = 0;
    virtual long VirtualSlot23() = 0;
    virtual long VirtualSlot24() = 0;
    virtual long VirtualSlot25() = 0;
    virtual long VirtualSlot26() = 0;
    virtual long VirtualSlot27() = 0;
    virtual long VirtualSlot28() = 0;
    virtual long VirtualSlot29() = 0;
    virtual long VirtualSlot30() = 0;
    virtual long VirtualSlot31() = 0;
    virtual long VirtualSlot32() = 0;
    virtual long VirtualSlot33() = 0;
    virtual long VirtualSlot34() = 0;
    virtual long VirtualSlot35() = 0;
    virtual long VirtualSlot36() = 0;
    virtual D3D_FEATURE_LEVEL GetFeatureLevel() = 0;
};

struct ID3D11DeviceContext : public ID3D11DeviceChild
{
    virtual void VirtualSlot07() = 0;
    virtual void VirtualSlot08() = 0;
    virtual void VirtualSlot09() = 0;
    virtual void VirtualSlot10() = 0;
    virtual void VirtualSlot11() = 0;
    virtual void VirtualSlot12() = 0;
    virtual void VirtualSlot13() = 0;
    virtual long Map(ID3D11Resource* pResource, unsigned Subresource, D3D11_MAP MapType, unsigned MapFlags,
                     D3D11_MAPPED_SUBRESOURCE* pMappedResource) = 0;
    virtual void VirtualSlot15() = 0;
    virtual void VirtualSlot16() = 0;
    virtual void VirtualSlot17() = 0;
    virtual void VirtualSlot18() = 0;
    virtual void VirtualSlot19() = 0;
    virtual void VirtualSlot20() = 0;
    virtual void VirtualSlot21() = 0;
    virtual void VirtualSlot22() = 0;
    virtual void VirtualSlot23() = 0;
    virtual void VirtualSlot24() = 0;
    virtual void VirtualSlot25() = 0;
    virtual void VirtualSlot26() = 0;
    virtual void VirtualSlot27() = 0;
    virtual void VirtualSlot28() = 0;
    virtual void VirtualSlot29() = 0;
    virtual void VirtualSlot30() = 0;
    virtual void VirtualSlot31() = 0;
    virtual void VirtualSlot32() = 0;
    virtual void VirtualSlot33() = 0;
    virtual void VirtualSlot34() = 0;
    virtual void VirtualSlot35() = 0;
    virtual void VirtualSlot36() = 0;
    virtual void VirtualSlot37() = 0;
    virtual void VirtualSlot38() = 0;
    virtual void VirtualSlot39() = 0;
    virtual void VirtualSlot40() = 0;
    virtual void VirtualSlot41() = 0;
    virtual void VirtualSlot42() = 0;
    virtual void VirtualSlot43() = 0;
    virtual void VirtualSlot44() = 0;
    virtual void VirtualSlot45() = 0;
    virtual void VirtualSlot46() = 0;
    virtual void CopyResource(ID3D11Resource* pDstResource, ID3D11Resource* pSrcResource) = 0;
};

// MappedTexture::Map's function-local statics (constant-initialised, no guard in the game):
// Q14: written as file-scope placeholders; the PDB names them checkHandleCopyResource, canHandleCopyResource
//      and SF_DEBUG_WARNONCE's warned.
extern bool checkHandleCopyResource;  // checkHandleCopyResource = false
extern bool canHandleCopyResource;  // canHandleCopyResource = true
extern bool warned_D3D1x_Texture;  // warned = false

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char    UByte;
typedef unsigned short   UInt16;
typedef unsigned long    UInt32;

namespace Alg {
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
}

template<class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

class RefCountImplCore
{
protected:
    int RefCount;
public:
    virtual ~RefCountImplCore();
};

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    C* operator -> () const { return pObject; }
};

namespace Render {

enum ImageFormat { Image_None = 0 };

enum ImageUse
{
    ImageUse_GenMipmaps      = 0x0002,
    ImageUse_MapRenderThread = 0x0080,
    ImageUse_RenderTarget    = 0x0400
};

template <class T>
class Size
{
public:
    T Width;
    T Height;
    Size(T width, T height) : Width(width), Height(height) { }
};
typedef Size<UInt32> ImageSize;

struct ImagePlane
{
    UInt32  Width, Height;
    UPInt   Pitch;
    UPInt   DataSize;
    UByte*  pData;

    ImagePlane(const ImageSize& sz, UPInt pitch, UPInt dataSize = 0, UByte* pdata = 0)
        : Width(sz.Width), Height(sz.Height), Pitch(pitch), DataSize(dataSize), pData(pdata) { }

    ImageSize GetSize() const
    {
        return ImageSize(Width, Height);
    }
    void SetNextMipSize()
    {
        Width  = Alg::Max<UInt32>(1, Width/2);
        Height = Alg::Max<UInt32>(1, Height/2);
    }
    void operator = (const ImagePlane& src)
    {
        Width   = src.Width;
        Height  = src.Height;
        Pitch   = src.Pitch;
        DataSize= src.DataSize;
        pData   = src.pData;
    }
};

class Palette;

class ImageData
{
public:
    ImageFormat   Format;
    unsigned      Use;
    UByte         Flags;
    UByte         LevelCount;
    UInt16        RawPlaneCount;
    ImagePlane*   pPlanes;
    Palette*      pPalette;     // Q14: Ptr<Palette> in the library; a plain pointer here, this function never touches it

    enum { Flag_SeparateMipmaps = 0x01 };

private:
    ImagePlane    Plane0;

    bool allocPlanes(ImageFormat format, unsigned mipLevelCount, bool separateMipmaps = false);

public:
    void Clear();

    bool Initialize(ImageFormat format, unsigned mipLevels, bool separateMipmaps = false)
    {
        Clear();
        return allocPlanes(format, mipLevels, separateMipmaps);
    }
    void Initialize(ImageFormat format, unsigned mipLevels,
                    ImagePlane* pplanes, unsigned planeCount, bool separateMipmaps = false)
    {
        Clear();
        Format        = format;
        LevelCount    = (UByte)mipLevels;
        pPlanes       = pplanes;
        RawPlaneCount = (UInt16)planeCount;
        if (separateMipmaps)
            Flags |= Flag_SeparateMipmaps;
        if (pplanes && planeCount == 1)
            Plane0 = pplanes[0];
    }
    void SetPlane(unsigned plane, const ImagePlane& src)
    {
        pPlanes[plane] = src;
    }
    ImageFormat GetFormat() const { return Format; }

    static unsigned GetFormatPlaneCount(ImageFormat fmt);
    static UPInt    GetMipLevelSize(ImageFormat format, const ImageSize& sz, unsigned plane = 0);
};

class Texture;
class TextureManager;

class TextureManagerLocks : public RefCountImplCore
{
public:
    TextureManager* pManager;
};

class MappedTextureBase
{
public:
    virtual ~MappedTextureBase();
    virtual bool Map(Texture* ptexture, unsigned mipLevel, unsigned levelCount) = 0;

    Texture*    pTexture;
    unsigned    StartMipLevel;
    int         LevelCount;
    ImageData   Data;

    enum { PlaneReserveSize = 4 };
    ImagePlane  Planes[PlaneReserveSize];
};

class Texture : public RefCountImplCore, public ListNode<Texture>
{
public:
    virtual bool        Initialize() = 0;
    virtual bool        IsValid() const = 0;
    virtual void*       GetImage() const = 0;   // Q14: returns Image* in the library; not called here
    virtual ImageFormat GetFormat() const = 0;
    virtual ImageFormat GetImageFormat() const;

    unsigned GetMipmapCount() const { return (Use & ImageUse_GenMipmaps) ? 1 : MipLevels; }
    unsigned GetPlaneCount() const
    {
        return ImageData::GetFormatPlaneCount(GetFormat()) * GetMipmapCount();
    }

    TextureManagerLocks*  pManagerLocks;   // Q14: Ptr<TextureManagerLocks> in the library; only read through here
    void*                 pImage;
    ImageSize             ImgSize;
    int                   State;
    UByte                 MipLevels;
    UByte                 TextureCount;
    UInt16                Use;
    UByte                 TextureFlags;
    MappedTextureBase*    pMap;
    const void*           pFormat;
};

class TextureManager : public RefCountImplCore
{
    UByte  BaseFields[0xa0];   // ImageUpdateSync base, service command, queues and lists: not used here
};

namespace D3D1x {

class TextureManager;

class Texture : public Render::Texture
{
public:
    struct HWTextureDesc
    {
        ImageSize           Size;
        ID3D11Texture2D*    pTexture;
        void*               pView;
        ID3D11Texture2D*    pStagingTexture;
    };

    HWTextureDesc*  pTextures;

    TextureManager* GetManager() const { return (TextureManager*)pManagerLocks->pManager; }
};

class TextureManager : public Render::TextureManager
{
    ID3D11Device*         pDevice;
    ID3D11DeviceContext*  pDeviceContext;
public:
    ID3D11Device*         GetDevice() const        { return pDevice; }
    ID3D11DeviceContext*  GetDeviceContext() const { return pDeviceContext; }
};

class MappedTexture : public MappedTextureBase
{
public:
    virtual bool Map(Render::Texture* ptexture, unsigned mipLevel, unsigned levelCount);
};

// src: Scaleform GFx 4.3.28 Src/Render/D3D1x/D3D1x_Texture.cpp:462
bool MappedTexture::Map(Render::Texture* ptexture, unsigned mipLevel, unsigned levelCount)
{
    if (levelCount <= PlaneReserveSize)
        Data.Initialize(ptexture->GetImageFormat(), levelCount, Planes, ptexture->GetPlaneCount(), true);
    else if (!Data.Initialize(ptexture->GetImageFormat(), levelCount, true))
        return false;

    // Q14: the library writes reinterpret_cast; D3D1x::Texture derives from Render::Texture at offset 0, so static_cast is the same conversion.
    D3D1x::Texture* d3dTexture                = static_cast<Texture*>(ptexture);
    TextureManager* pmgr                      = d3dTexture->GetManager();
    Ptr<ID3D11Device> pdevice                 = pmgr->GetDevice();
    Ptr<ID3D11DeviceContext> pdeviceContext   = pmgr->GetDeviceContext();
    pTexture                                  = ptexture;
    StartMipLevel                             = mipLevel;
    LevelCount                                = levelCount;

    unsigned textureCount = ptexture->TextureCount;

    for (unsigned itex = 0; itex < textureCount; itex++)
    {
        Texture::HWTextureDesc& tdesc = d3dTexture->pTextures[itex];
        ImagePlane              plane(tdesc.Size, 0);

        for (unsigned i = 0; i < StartMipLevel; i++)
            plane.SetNextMipSize();

        D3D11_TEXTURE2D_DESC inputDesc;
        tdesc.pTexture->GetDesc(&inputDesc);
        D3D11_TEXTURE2D_DESC stagingDesc;
        memcpy(&stagingDesc, &inputDesc, sizeof inputDesc);
        stagingDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        stagingDesc.Usage          = D3D11_USAGE_STAGING;
        stagingDesc.BindFlags      = 0;

        if (!tdesc.pStagingTexture)
        {
            if (pdevice->CreateTexture2D(&stagingDesc, 0, &tdesc.pStagingTexture) < 0)
                return false;
        }

        // Render targets are updated by the GPU, so their contents are copied back to the staging texture
        // when the device's feature level supports it.
        if ((ptexture->Use & (ImageUse_MapRenderThread|ImageUse_RenderTarget)) == (ImageUse_MapRenderThread|ImageUse_RenderTarget))
        {
            if (!checkHandleCopyResource)
            {
                canHandleCopyResource = pdevice->GetFeatureLevel() >= D3D_FEATURE_LEVEL_10_0;
                checkHandleCopyResource = true;
            }

            // SF_DEBUG_WARNONCE(!canHandleCopyResource, ...): the shipping build keeps only the flag.
            if (!warned_D3D1x_Texture)
                warned_D3D1x_Texture = !canHandleCopyResource;

            if (canHandleCopyResource)
                pdeviceContext->CopyResource(tdesc.pStagingTexture, tdesc.pTexture);
        }

        for (unsigned level = 0; level < levelCount; level++)
        {
            D3D11_MAPPED_SUBRESOURCE mappedResource;
            if (pdeviceContext->Map(tdesc.pStagingTexture, level, D3D11_MAP_WRITE, 0, &mappedResource) >= 0)
            {
                plane.Pitch    = mappedResource.RowPitch;
                plane.pData    = (UByte*)mappedResource.pData;
                plane.DataSize = ImageData::GetMipLevelSize(Data.GetFormat(), plane.GetSize(), itex);
            }
            else
            {
                plane.Pitch    = 0;
                plane.pData    = 0;
                plane.DataSize = 0;
                return false;
            }

            Data.SetPlane(level * textureCount + itex, plane);
            plane.SetNextMipSize();
        }
    }

    pTexture->pMap = this;
    return true;
}

}}}
