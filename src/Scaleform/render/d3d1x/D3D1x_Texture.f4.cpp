// Functions of Scaleform/render/d3d1x/D3D1x_Texture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/ID3D11Resource.h"
#include "types/ID3D11Texture2D.h"
#include "types/ID3D11DeviceContext.h"

// @f4 0x1421426f0  Scaleform/render/Render_Image.h:1016
namespace ns_Scaleform_Render_DepthStencilSurface_ctor {
// src: PC_PDB_2019 0x1421426f0

// The map names the reference-counting table but not this class's table, so the
// second one is stored through its data placeholder.
extern char Scaleform_RefCountImplCore_vftable;
extern char Scaleform_Render_DepthStencilSurface_vftable;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl
    {
    public:
        void AddRef();
    };

    template <class T>
    class ListNode
    {
    public:
        // Runs after the count is set and before the members are built, which is
        // where the class's own table belongs.
        ListNode(void* owner) { *(void**)owner = (void*)&Scaleform_Render_DepthStencilSurface_vftable; }

        T* pPrev;
        T* pNext;
    };

    template <class T>
    class Ptr
    {
    public:
        explicit Ptr(T* p = 0)
        {
            if (p)
                p->AddRef();
            pObject = p;
        }

        T* pObject;
    };

    template <class T>
    class Size
    {
    public:
        Size(T w, T h) : Width(w), Height(h) {}

        T Width;
        T Height;
    };

    namespace Render
    {
        class TextureManagerLocks : public RefCountVImpl
        {
        };

        class Texture
        {
        public:
            typedef unsigned CreateState;
        };

        class __declspec(novtable) DepthStencilSurface
            : public RefCountImplCore,
              public ListNode<DepthStencilSurface>
        {
        public:
            DepthStencilSurface(TextureManagerLocks* pmanagerLocks,
                                const Scaleform::Size<unsigned long>& size);

            Ptr<TextureManagerLocks> pManagerLocks;
            Texture::CreateState State;
            Size<unsigned long> Size;
        };

        DepthStencilSurface::DepthStencilSurface(TextureManagerLocks* pmanagerLocks,
                                                 const Scaleform::Size<unsigned long>& size)
            : RefCountImplCore()
            , ListNode<DepthStencilSurface>(this)
            , pManagerLocks(pmanagerLocks)
            , State(0)
            , Size(size.Width, size.Height)
        {
        }
    }
}
}   // namespace ns_Scaleform_Render_DepthStencilSurface_ctor

// @f4 0x142142850  Scaleform/render/d3d1x/D3D1x_Texture.cpp:28
namespace ns_Scaleform_Render_D3D1x_Texture_ctor_TextureFormat {
namespace Scaleform {
class AllocInfo;
class MemoryHeap {
public:
    void* AllocAutoHeap(const void* owner,size_t size,const AllocInfo* info) {
        typedef void* (*Allocate)(MemoryHeap*,const void*,size_t,const AllocInfo*);
        const void* const* methods=*reinterpret_cast<const void* const* const*>(this);
        return reinterpret_cast<Allocate>(methods[14])(this,owner,size,info);
    }
};
template<class T,int Stat> class RefCountBase {
public: virtual ~RefCountBase(); unsigned int RefCount;
};
template<class T> class ListNode { public: T* pPrev;T* pNext; };
namespace Render {
template<class T> class Size { public:T Width,Height; };
enum ImageFormat { Image_None=0 };
class ImageBase;
class TextureManagerLocks;
class MappedTextureBase;
struct TextureFormat {
    virtual ~TextureFormat();
    virtual ImageFormat GetImageFormat() const;
};
class ImageData { public:static unsigned int GetFormatPlaneCount(ImageFormat); };
class Texture : public RefCountBase<Texture,72>,public ListNode<Texture> {
public:
    TextureManagerLocks* pManagerLocks;
    ImageBase* pImage;
    Size<unsigned long> ImgSize;
    int State;
    unsigned char MipLevels,TextureCount;
    unsigned short Use;
    unsigned char TextureFlags;
    MappedTextureBase* pMap;
    const TextureFormat* pFormat;
    Texture(TextureManagerLocks*,const Size<unsigned long>&,unsigned char,unsigned short,ImageBase*,const TextureFormat*);
    virtual ~Texture();
};
namespace D3D1x {
struct TextureFormat : public Render::TextureFormat {};
class Texture : public Render::Texture {
public:
    struct HWTextureDesc {
        Render::Size<unsigned long> Size;
        void* pTexture;
        void* pView;
        void* pStagingTexture;
    };
    HWTextureDesc* pTextures;
    HWTextureDesc Texture0;
    Texture(TextureManagerLocks* pmanagerLocks,const TextureFormat* pformat,unsigned int mipLevels,
        const Size<unsigned long>& size,unsigned int use,ImageBase* pimage);
    virtual ~Texture();
};
}
}
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const void* const Scaleform_Render_D3D1x_Texture_vftable[];
extern "C" void Scaleform_Render_Texture_BGS_OnTextureConstructed(Scaleform::Render::Texture*,const char*);

// src: PC_PDB_2019 0x142142850
Scaleform::Render::D3D1x::Texture::Texture(TextureManagerLocks* pmanagerLocks,
    const TextureFormat* pformat,unsigned int mipLevels,const Size<unsigned long>& size,
    unsigned int use,ImageBase* pimage)
    :Render::Texture(pmanagerLocks,size,static_cast<unsigned char>(mipLevels),static_cast<unsigned short>(use),pimage,pformat) {
    *reinterpret_cast<const void* const**>(this)=Scaleform_Render_D3D1x_Texture_vftable;
    Scaleform_Render_Texture_BGS_OnTextureConstructed(this,"Texture CTOR (scaleform alloc)");
    TextureCount=static_cast<unsigned char>(ImageData::GetFormatPlaneCount(pformat->GetImageFormat()));
    if(TextureCount>1)
        pTextures=static_cast<HWTextureDesc*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this,TextureCount*sizeof(HWTextureDesc),0));
    else pTextures=&Texture0;
    memset(pTextures,0,TextureCount*sizeof(HWTextureDesc));
}
}   // namespace ns_Scaleform_Render_D3D1x_Texture_ctor_TextureFormat

// @f4 0x142142900  Scaleform/render/Render_Image.h:855
namespace ns_Scaleform_Render_Texture_ctor {
// Scaleform::Render::Texture vftable
extern const void* const Scaleform_Render_Texture_vftable[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    // (RefCountImpl::AddRef/Release are folded into RefCountVImpl's in the game's symbol map)
    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C* p) { if (p) p->AddRef(); pObject = p; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        class ImageBase;
        class MappedTextureBase;
        struct TextureFormat;

        class TextureManagerLocks : public RefCountBase<TextureManagerLocks, 72>
        {
        };

        template <class T>
        class Size
        {
        public:
            Size(const Size& sz) { SetSize(sz.Width, sz.Height); }
            void SetSize(T w, T h) { Width = w; Height = h; }

            T Width, Height;
        };

        // The game's Texture vftable (Scaleform_Render_Texture_vftable) has no symbol-map name, so the ctor stores it by hand.
        class __declspec(novtable) Texture : public RefCountBase<Texture, 72>, public ListNode<Texture>
        {
        public:
            enum CreateState
            {
                State_InitPending
            };

            Texture(TextureManagerLocks* pmanagerLocks, const Size<unsigned long>& size, unsigned char mipLevels, unsigned short use, ImageBase* pimage, const TextureFormat* pformat);

            Ptr<TextureManagerLocks> pManagerLocks;
            ImageBase* pImage;
            Size<unsigned long> ImgSize;
            CreateState State;
            unsigned char MipLevels;
            unsigned char TextureCount;
            unsigned short Use;
            unsigned char TextureFlags;
            MappedTextureBase* pMap;
            const TextureFormat* pFormat;
            unsigned long textureID;
        };

        // src: PC_PDB_2019 0x142142900
        Texture::Texture(TextureManagerLocks* pmanagerLocks, const Size<unsigned long>& size, unsigned char mipLevels, unsigned short use, ImageBase* pimage, const TextureFormat* pformat)
            : ListNode<Texture>(), pManagerLocks((*reinterpret_cast<const void* const**>(this) = Scaleform_Render_Texture_vftable, pmanagerLocks)), pImage(pimage), ImgSize(size),
              State(State_InitPending), MipLevels(mipLevels), TextureCount(1), Use(use), TextureFlags(0), pMap(0), pFormat(pformat)
        {
        }
    }
}
}   // namespace ns_Scaleform_Render_Texture_ctor

// @f4 0x142143800  Scaleform/render/d3d1x/D3D1x_Texture.cpp:915
namespace ns_Scaleform_Render_D3D1x_TextureManager_CreateTexture_ID3D11Texture2D {
// src: PC_PDB_2019 0x142143800
struct ID3D11Texture2D;

namespace Scaleform {

struct AllocInfo
{
    unsigned int StatId;
    AllocInfo(unsigned int statId) : StatId(statId) {}
};

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void* AllocAutoHeap(const void* paddr, unsigned __int64 size, const AllocInfo& info); // slot 14 (+0x70)
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Memory::pGlobalHeap

namespace Scaleform { namespace Render {

template <class T> class Size
{
public:
    T Width, Height;
    Size(const Size& s) : Width(s.Width), Height(s.Height) {}
};

class ImageBase;
class TextureManagerLocks;

class Texture
{
public:
    static void* operator new(size_t size, const void* paddr, unsigned int statId)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(paddr, size, AllocInfo(statId));
    }
    static void operator delete(void*, const void*, unsigned int) {}
};

class TextureManager
{
public:
    virtual ~TextureManager();
protected:
    Texture* postCreateTexture(Texture* ptexture, unsigned int use);
};

namespace D3D1x {

class Texture : public Render::Texture
{
public:
    Texture(TextureManagerLocks* pmanagerLocks, ID3D11Texture2D* ptexture, Size<unsigned long> size, ImageBase* image);
    char data[0x80];
};

class TextureManager : public Render::TextureManager
{
public:
    virtual Render::Texture* CreateTexture(ID3D11Texture2D* pd3dtexture, Size<unsigned long> imgSize, ImageBase* image);
    char pad08[0x40];
    TextureManagerLocks* pLocks; // +0x48
};

Render::Texture* TextureManager::CreateTexture(ID3D11Texture2D* pd3dtexture, Size<unsigned long> imgSize, ImageBase* image)
{
    if (!pd3dtexture)
        return 0;
    Render::Texture* ptexture = new (this, 0x48) D3D1x::Texture(pLocks, pd3dtexture, imgSize, image);
    return postCreateTexture(ptexture, 0);
}

} } }
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_CreateTexture_ID3D11Texture2D

// @f4 0x142144d50  Scaleform/render/d3d1x/D3D1x_Texture.cpp:666
namespace ns_Scaleform_Render_D3D1x_TextureManager_Reset {
struct ID3D11Device;
struct ID3D11DeviceContext;
struct ID3D11View;
struct ID3D11SamplerState {
    virtual long QueryInterface(const struct _GUID&, void**) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

namespace Scaleform {
class Mutex {
public:
    void DoLock();
    void Unlock();
    class Locker {
        Mutex* pMutex;
    public:
        explicit Locker(Mutex* mutex) : pMutex(mutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };
};

template<class T> struct ListNode {
    T* pPrev;
    T* pNext;
};

template<class T> struct List {
    ListNode<T> Root;
    bool IsEmpty() const { return Root.pNext == static_cast<const T*>(&Root); }
    T* GetFirst() const { return Root.pNext; }
};

namespace Render {
enum WrapMode { Wrap_Repeat, Wrap_Clamp, Wrap_Count };
enum SampleMode { Sample_Point, Sample_Linear, Sample_Count };

struct ImageFillMode {
    uint8_t Fill;
    ImageFillMode(WrapMode wrap, SampleMode sample)
        : Fill(uint8_t(wrap) | uint8_t(sample << 1)) {}
};

struct TextureManagerLocks {
    char storage[0x40];
    Mutex TextureMutex;
};

struct TextureRefCount {
    virtual ~TextureRefCount();
    unsigned RefCount;
};

class Texture : public TextureRefCount, public ListNode<Texture> {
public:
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void ImageLost();
    virtual void LoseManager();
};

class TextureManager {
protected:
    virtual ~TextureManager();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void ProcessQueues();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void processTextureKillList();

    char baseData[0x40];
    TextureManagerLocks* pLocks;
    char queueData[0x30];
    List<Texture> Textures;
    char otherLists[0x20];
};

namespace D3D1x {
class TextureManager : public Render::TextureManager {
public:
    void Reset();

private:
    ID3D11Device* pDevice;
    ID3D11DeviceContext* pDeviceContext;
    char mappedTextureAndKillLists[0x108];
    ID3D11SamplerState* SamplerStates[4];
    ID3D11SamplerState* CurrentSamplers[4];
    ID3D11View* CurrentTextures[4];
};

// src: PC_PDB_2019 0x142144d50
void TextureManager::Reset()
{
    Mutex::Locker lock(&pLocks->TextureMutex);
    while (!Textures.IsEmpty())
        Textures.GetFirst()->LoseManager();
    processTextureKillList();

    for (unsigned wrap = 0; wrap < Wrap_Count; ++wrap) {
        for (unsigned sample = 0; sample < Sample_Count; ++sample) {
            ImageFillMode mode(static_cast<WrapMode>(wrap), static_cast<SampleMode>(sample));
            if (SamplerStates[mode.Fill])
                SamplerStates[mode.Fill]->Release();
        }
    }
    memset(SamplerStates, 0, sizeof(SamplerStates));
    pDevice = nullptr;
}
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_Reset

// @f4 0x142145180  Scaleform/render/d3d1x/D3D1x_Texture.cpp:577
namespace ns_Scaleform_Render_D3D1x_MappedTexture_Unmap {
// src: PC_PDB_2019 0x142145180 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots)
// src: Microsoft Direct3D 11 API (public: ID3D11Resource, ID3D11Texture2D, ID3D11DeviceContext::Unmap and
//      CopySubresourceRegion, IUnknown::AddRef and Release)
struct D3D11_BOX;




namespace Scaleform
{
    // src: PDB 1.10.155 (member, constructor, destructor, operator->)
    template <class T>
    class Ptr
    {
    public:
        Ptr(T* object) : pObject(object)
        {
            if (object)
            {
                object->AddRef();
            }
        }
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        class Texture;

        // src: PDB 1.10.155 (members)
        template <class T>
        class Size
        {
        public:
            T Width;
            T Height;
        };

        // src: PDB 1.10.155 (members, constructor)
        struct ImagePlane
        {
            ImagePlane() : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) {}

            unsigned long Width;
            unsigned long Height;
            unsigned __int64 Pitch;
            unsigned __int64 DataSize;
            unsigned char* pData;
        };

        // src: PDB 1.10.155 (GetPlane, layout)
        class ImageData
        {
        public:
            void GetPlane(unsigned int index, ImagePlane* plane) const;

            uint8_t unknown000[0x40];
        };

        // src: PDB 1.10.155 (slots, members)
        class MappedTextureBase
        {
        public:
            virtual ~MappedTextureBase();
            virtual bool Map(Texture* target, unsigned int firstLevel, unsigned int levels) = 0;
            virtual void Unmap(bool applyUpdate);

            Texture* pTexture;
            unsigned int StartMipLevel;
            int LevelCount;
            ImageData Data;
            ImagePlane Planes[4];
        };

        // src: PDB 1.10.155 (slot 0, size)
        class TextureManager
        {
        public:
            virtual ~TextureManager();

            uint8_t unknown008[0xa8];
        };

        // src: PDB 1.10.155 (members)
        class TextureManagerLocks
        {
        public:
            uint8_t unknown000[0x10];
            TextureManager* pManager;
        };

        // src: PDB 1.10.155 (slot 0, members)
        class Texture
        {
        public:
            virtual ~Texture();

            uint8_t unknown008[0x18];
            Ptr<TextureManagerLocks> pManagerLocks;
            uint8_t SetPrivateData[0x15];
            unsigned char TextureCount;
            uint8_t unknown03e[0xa];
            MappedTextureBase* pMap;
            uint8_t PSSetSamplers[0x8];
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (base, members, GetDeviceContext)
            class TextureManager : public Render::TextureManager
            {
            public:
                ID3D11DeviceContext* GetDeviceContext() const { return pDeviceContext; }

                void* pDevice;
                ID3D11DeviceContext* pDeviceContext;
            };

            // src: PDB 1.10.155 (base, members, HWTextureDesc, GetManager)
            class Texture : public Render::Texture
            {
            public:
                // src: PDB 1.10.155 (members)
                struct HWTextureDesc
                {
                    Size<unsigned long> Size;
                    ID3D11Texture2D* pTexture;
                    void* pView;
                    ID3D11Texture2D* pStagingTexture;
                };

                TextureManager* GetManager() const { return static_cast<TextureManager*>(pManagerLocks->pManager); }

                HWTextureDesc* pTextures;
            };

            // src: PDB 1.10.155 (base, Map, Unmap)
            class MappedTexture : public MappedTextureBase
            {
            public:
                virtual bool Map(Render::Texture* target, unsigned int firstLevel, unsigned int levels);
                virtual void Unmap(bool applyUpdate);
            };

            void MappedTexture::Unmap(bool applyUpdate)
            {
                Texture* texture = static_cast<Texture*>(pTexture);
                Ptr<ID3D11DeviceContext> context = texture->GetManager()->GetDeviceContext();

                unsigned int count = pTexture->TextureCount;
                for (unsigned int index = 0; index < count; index++)
                {
                    Texture::HWTextureDesc& desc = texture->pTextures[index];
                    ImagePlane plane;

                    // release every mapped level of the staging copy
                    for (int mip = 0; mip < LevelCount; mip++)
                    {
                        context->Unmap(desc.pStagingTexture, mip);
                    }

                    if (applyUpdate)
                    {
                        // copy the levels that were mapped back into the real texture
                        for (int mip = 0; mip < LevelCount; mip++)
                        {
                            Data.GetPlane(mip * count + index, &plane);
                            if (plane.pData)
                            {
                                context->CopySubresourceRegion(desc.pTexture, mip + StartMipLevel, 0, 0, 0,
                                                               desc.pStagingTexture, mip, 0);
                                plane.pData = 0;
                            }
                        }
                    }
                }

                pTexture->pMap = 0;
                pTexture = 0;
                StartMipLevel = 0;
                LevelCount = 0;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_MappedTexture_Unmap
