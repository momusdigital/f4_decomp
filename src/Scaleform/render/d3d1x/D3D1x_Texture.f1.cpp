// Functions of Scaleform/render/d3d1x/D3D1x_Texture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <d3d11.h>
#include <string.h>

// @f4 0x142143db0  Scaleform/render/d3d1x/D3D1x_Texture.cpp:449
namespace ns_Scaleform_Render_D3D1x_DepthStencilSurface_Initialize {
namespace Scaleform {
namespace Render {
namespace D3D1x {
class TextureManager {
    uint64_t managerState[0xb0 / sizeof(uint64_t)];

public:
    ID3D11Device* pDevice;
};

class DepthStencilSurface {
public:
    virtual ~DepthStencilSurface();
    virtual TextureManager* GetTextureManager() const;
    virtual bool Initialize();

private:
    enum SurfaceState { kUninitialized, kInitFailed, kValid };
    uint64_t surfaceState[4];
    SurfaceState State;
    struct {
        unsigned long Width;
        unsigned long Height;
    } Size;
    ID3D11Texture2D* pTexture;
    ID3D11DepthStencilView* pView;
};
static_assert(sizeof(DepthStencilSurface) == 0x48, "depth stencil surface allocation size");

// src: PC_PDB_2019 0x142143db0
bool DepthStencilSurface::Initialize() {
    TextureManager* manager = GetTextureManager();
    D3D11_TEXTURE2D_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.Width = Size.Width;
    desc.Height = Size.Height;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    desc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    desc.CPUAccessFlags = 0;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_DEFAULT;

    // The surface owns any texture returned by the device, even if view creation fails.
    if (SUCCEEDED(manager->pDevice->CreateTexture2D(&desc, nullptr, &pTexture)) &&
        SUCCEEDED(manager->pDevice->CreateDepthStencilView(pTexture, nullptr, &pView))) {
        State = kValid;
    } else {
        State = kInitFailed;
    }
    return State == kValid;
}
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_DepthStencilSurface_Initialize

// @f4 0x142143eb0  Scaleform/render/d3d1x/D3D1x_Texture.cpp:274
namespace ns_Scaleform_Render_D3D1x_Texture_Initialize_ID3D11Texture2D {
struct ID3D11Texture2D;

namespace Scaleform { namespace Render {

class Texture
{
public:
    virtual ~Texture();
    virtual bool Initialize();
};

namespace D3D1x {

struct HWTextureDesc
{
    uint32_t Width;
    uint32_t Height;
    ID3D11Texture2D* pTexture;
    char surface[0x10];
};

struct TextureDesc
{
    uint32_t Width;
    uint32_t Height;
    uint8_t Format;
    char pad09[7];
    uint32_t field10;
    char pad14[0x1c];
};

struct Texture2DVTable
{
    char pad00[8];
    void (*Release)(ID3D11Texture2D*);
    char pad10[0x40];
    void (*GetDesc)(ID3D11Texture2D*, TextureDesc*);
};

struct Texture2DLayout
{
    Texture2DVTable* vtable;
};

struct ThisVTable
{
    char pad00[0x58];
    void (*ReleaseHWTexture)(void*, bool);
};

struct ThisLayout
{
    ThisVTable* vtable;
};

struct RenderTargetImpl;

struct RenderTargetVTable
{
    char pad00[0x90];
    HWTextureDesc* (*GetTexture)(void*, uint32_t);
};

struct RenderTargetImpl
{
    RenderTargetVTable* vtable;
    char pad08[0xa8];
    void* pManager;
};

struct RendererData
{
    char pad00[0x10];
    RenderTargetImpl* pTarget;
};

struct ManagerVTable
{
    char pad00[0x38];
    int (*CreateTexture)(void*, ID3D11Texture2D*, void*, void*);
};

struct TextureManagerLayout
{
    ManagerVTable* vtable;
};

struct FormatSourceVTable
{
    char pad00[0x20];
    uint32_t (*GetFormat)(void*);
};

struct FormatSource
{
    FormatSourceVTable* vtable;
};

struct FormatEntry
{
    uint32_t field0;
    uint32_t field4;
    char pad08[0x18];
};

extern FormatEntry Scaleform_Render_D3D1x_TextureFormatMapping;

class Texture : public Scaleform::Render::Texture
{
public:
    char pad08[0x18];
    RendererData* pRendererData;
    FormatSource* pFormatSource;
    uint32_t field30;
    uint32_t field34;
    uint32_t state;
    uint8_t Format;
    char pad3d[0x13];
    HWTextureDesc* pHWTexture;
    HWTextureDesc* pTextures;
    char pad60[0x20];

    bool Initialize(ID3D11Texture2D* ptexture);
};

} // namespace D3D1x
} // namespace Render
} // namespace Scaleform

// src: PC_PDB_2019 0x142143eb0
bool Scaleform::Render::D3D1x::Texture::Initialize(ID3D11Texture2D* ptexture)
{
    if (!ptexture)
        return false;

    if (pTextures->pTexture != ptexture)
    {
        ((ThisLayout*)this)->vtable->ReleaseHWTexture(this, true);
        pTextures->pTexture = ptexture;
        ID3D11Texture2D* stored = pTextures->pTexture;
        ((Texture2DLayout*)stored)->vtable->Release(stored);
    }

    TextureDesc texDesc;
    ((Texture2DLayout*)ptexture)->vtable->GetDesc(ptexture, &texDesc);
    Format = texDesc.Format;
    pHWTexture = 0;

    RenderTargetImpl* target = pRendererData->pTarget;
    if (pFormatSource)
    {
        uint32_t fmt = (pFormatSource)->vtable->GetFormat(pFormatSource);
        fmt &= 0xffefffff;
        pHWTexture = (target)->vtable->GetTexture(target, fmt);
    }

    if (!pHWTexture)
    {
        FormatEntry* entry = &Scaleform_Render_D3D1x_TextureFormatMapping;
        if (entry->field0)
        {
            for (; entry->field0; ++entry)
            {
                if (entry->field4 == texDesc.field10)
                {
                    pHWTexture = (target)->vtable->GetTexture(target, entry->field0);
                    break;
                }
            }
        }
    }

    if (!pHWTexture)
    {
        state = 1;
        return false;
    }

    uint32_t w = texDesc.Width;
    uint32_t h = texDesc.Height;
    HWTextureDesc* tex = pTextures;
    tex->Width = w;
    tex->Height = h;
    if (!field30 && !field34)
    {
        uint32_t w2 = pTextures->Width;
        uint32_t h2 = pTextures->Height;
        field30 = w2;
        field34 = h2;
    }

    void* manager = pRendererData->pTarget->pManager;
    int err = ((TextureManagerLayout*)manager)->vtable->CreateTexture(manager, pTextures->pTexture, 0, pTextures->surface);
    if (err < 0)
    {
        state = 1;
        return false;
    }
    state = 2;
    return (this)->Scaleform::Render::Texture::Initialize();
}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_Initialize_ID3D11Texture2D

// @f4 0x142144020  Scaleform/render/d3d1x/D3D1x_Texture.cpp:155
namespace ns_Scaleform_Render_D3D1x_Texture_Initialize {
bool Scaleform_Render_D3D1x_IsD3DFormatMipGenCompatible(DXGI_FORMAT format);   // true when the format can have generated mipmaps (guess)

namespace Scaleform {
namespace Render {

enum ImageFormat { ImageFormat_None = 0 };

template<class T> class Size
{
public:
    T Width;
    T Height;

    Size(const Size& sz) { SetSize(sz.Width, sz.Height); }

    void SetSize(T w, T h) { Width = w; Height = h; }
    const Size& operator=(const Size& sz) { SetSize(sz.Width, sz.Height); return *this; }
};
typedef Size<unsigned long> ImageSize;

class Image;
class TextureManagerLocks;

class TextureManager
{
public:
    virtual ~TextureManager();
    uint64_t uiUnknown08;                 // meaning unknown
    uint64_t uiUnknown10;                 // meaning unknown
    uint64_t uiUnknown18;                 // meaning unknown
    uint64_t uiUnknown20;                 // meaning unknown
    uint64_t uiUnknown28;                 // meaning unknown
    uint64_t uiUnknown30;                 // meaning unknown
    uint64_t uiUnknown38;                 // meaning unknown
    uint64_t uiUnknown40;                 // meaning unknown
    TextureManagerLocks* pLocks;          // inferred name
    uint64_t uiUnknown50;                 // meaning unknown
    uint64_t uiUnknown58;                 // meaning unknown
    uint64_t uiUnknown60;                 // meaning unknown
    uint64_t uiUnknown68;                 // meaning unknown
    uint64_t uiUnknown70;                 // meaning unknown
    uint64_t uiUnknown78;                 // meaning unknown
    uint64_t uiUnknown80;                 // meaning unknown
    uint64_t uiUnknown88;                 // meaning unknown
    uint64_t uiUnknown90;                 // meaning unknown
    uint64_t uiUnknown98;                 // meaning unknown
    uint64_t uiUnknownA0;                 // meaning unknown
    uint64_t uiUnknownA8;                 // meaning unknown
};

class TextureFormat
{
public:
    virtual ~TextureFormat();
};

unsigned ImageSize_MipLevelCount(Size<unsigned long> sz);

class ImageData
{
public:
    static Size<unsigned long> GetFormatPlaneSize(ImageFormat format, const Size<unsigned long>& sz, unsigned plane);
};

class TextureManagerLocks
{
public:
    virtual ~TextureManagerLocks();
    int RefCount;                 // inferred name
    TextureManager* pManager;     // inferred name
};

class Texture
{
public:
    enum TextureState                      // inferred names
    {
        TS_Pending,
        TS_Failed,
        TS_Valid,
        TS_Lost
    };

    virtual ~Texture();
    virtual bool Initialize();
    virtual bool IsValid() const;
    virtual Image* GetImage() const;
    virtual ImageFormat GetFormat() const;
    virtual ImageFormat GetImageFormat() const;
    virtual Size<unsigned long> GetTextureSize(unsigned plane) const;
    virtual void UnknownVirtual38();      // not used here
    virtual void ImageLost();
    virtual void LoseManager();
    virtual void LoseTextureData();
    virtual void ReleaseHWTextures(bool all);   // parameter meaning guessed
    virtual bool Update();

    int RefCount;                         // inferred name
    Texture* pPrev;                       // inferred name
    Texture* pNext;                       // inferred name
    TextureManagerLocks* pLocks;   // inferred name
    Image* pImage;                        // inferred name
    ImageSize SourceSize;                    // inferred name
    TextureState State;                    // inferred name
    unsigned char MipLevels;              // inferred name
    unsigned char TextureCount;           // inferred name
    unsigned short UseFlags;                   // usage bits, inferred name
    unsigned char Flags;           // inferred name
    uint8_t uiUnknown41;                  // meaning unknown
    uint16_t uiUnknown42;                 // meaning unknown
    uint32_t uiUnknown44;                 // meaning unknown
    uint64_t uiUnknown48;                 // meaning unknown
    const TextureFormat* pFormat;         // inferred name
};

namespace D3D1x {

class TextureManager;

struct TextureFormat : public Render::TextureFormat
{
    struct FormatEntry
    {
        ImageFormat Format;               // inferred name
        DXGI_FORMAT DxgiFormat;            // inferred name
    };

    const FormatEntry* pEntry;              // inferred name
};

class Texture : public Render::Texture
{
public:
    struct HWTextureDesc
    {
        ImageSize Size;                   // inferred name
        ID3D11Texture2D* pTexture;        // inferred name
        ID3D11ShaderResourceView* pView;  // inferred name
        uint64_t uiUnknown18;             // meaning unknown
    };

    virtual bool Initialize();
    bool Initialize(ID3D11Texture2D* ptexture);

    TextureManager* GetManager() const;
    const TextureFormat* GetTextureFormat() const { return static_cast<const TextureFormat*>(pFormat); }

    HWTextureDesc* pTextures;
    HWTextureDesc Texture0;
};

class TextureManager : public Render::TextureManager
{
public:
    ID3D11Device* pDevice;                // inferred name
};

inline TextureManager* Texture::GetManager() const
{
    return static_cast<TextureManager*>(pLocks->pManager);
}

// src: PC_PDB_2019 0x142144020
bool Texture::Initialize()
{
    if (Flags & 4)
        return Initialize(pTextures[0].pTexture);

    ImageFormat format = GetImageFormat();
    TextureManager* pmanager = GetManager();

    if (State != TS_Lost)
    {
        for (unsigned itex = 0; itex < TextureCount; itex++)
        {
            HWTextureDesc& tdesc = pTextures[itex];
            tdesc.Size = ImageData::GetFormatPlaneSize(format, SourceSize, itex);
        }
    }

    if ((UseFlags & 2) && Scaleform_Render_D3D1x_IsD3DFormatMipGenCompatible(GetTextureFormat()->pEntry->DxgiFormat))
    {
        Flags |= 2;
        unsigned mipLevels = 31;
        for (unsigned itex = 0; itex < TextureCount; itex++)
        {
            unsigned levels = ImageSize_MipLevelCount(pTextures[itex].Size);
            mipLevels = (mipLevels < levels) ? mipLevels : levels;
        }
        MipLevels = (unsigned char)mipLevels;
    }

    bool dynamic = (UseFlags & 0x100) && (UseFlags & 0xe0);
    bool renderTarget = (UseFlags & 0x400) != 0;
    D3D11_USAGE usage = D3D11_USAGE_DEFAULT;
    unsigned cpuAccess = 0;
    unsigned bindFlags = D3D11_BIND_SHADER_RESOURCE;
    if (dynamic)
    {
        usage = D3D11_USAGE_DYNAMIC;
        cpuAccess = D3D11_CPU_ACCESS_WRITE;
    }
    if (renderTarget)
        bindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;

    for (unsigned itex = 0; itex < TextureCount; itex++)
    {
        HWTextureDesc& tdesc = pTextures[itex];
        D3D11_TEXTURE2D_DESC desc;
        memset(&desc, 0, sizeof desc);
        desc.Width = tdesc.Size.Width;
        desc.Height = tdesc.Size.Height;
        desc.MipLevels = MipLevels;
        desc.ArraySize = 1;
        desc.Format = GetTextureFormat()->pEntry->DxgiFormat;
        desc.Usage = usage;
        desc.BindFlags = bindFlags;
        desc.CPUAccessFlags = cpuAccess;
        desc.SampleDesc.Count = 1;

        if (FAILED(pmanager->pDevice->CreateTexture2D(&desc, 0, &tdesc.pTexture)) ||
            FAILED(pmanager->pDevice->CreateShaderResourceView(tdesc.pTexture, 0, &tdesc.pView)))
            goto failed;
    }

    if (pImage && !Render::Texture::Update())
        goto failed;

    State = TS_Valid;
    return Render::Texture::Initialize();

failed:
    ReleaseHWTextures(true);
    if (State != TS_Lost)
        State = TS_Failed;
    return false;
}

}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_Initialize
