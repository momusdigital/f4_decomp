// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Load_Acquire (Kernel/SF_Atomic.h:666), Load_Acquire (Kernel/SF_Atomic.h:720), Value (Kernel/SF_Atomic.h:733), DrawableImageState (Render/Render_DrawableImage.h:349).
// src: PC_PDB_2019 0x1422dabe0
#include <windows.h>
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
    struct AcquireSync {  };
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::AcquireSync O_AcquireSync;
    inline static O_T   Load_Acquire(const volatile O_T* p)      { O_AcquireSync sync; (sync); return *p; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};
template<>
struct AtomicOpsRaw<8> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_8ByteImpl>
{
};
template<class C>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(C)>       Ops;
    typedef typename Ops::T               T;
    typedef typename Ops::T*     PT;
    union C2T_union { C c; T t; };
public:
    inline static C     Load_Acquire(const volatile C* p)               { C2T_union u; u.t = Ops::Load_Acquire((PT)p); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    volatile T  Value;
    inline operator T() const { return Value; }
    inline T     Load_Acquire() const               { return Ops::Load_Acquire(&Value);  }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    inline T* operator -> () const     { return this->Load_Acquire(); }
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
class SysAllocBase
{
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
public:
    virtual void      AddRef();
    virtual void      Release();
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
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
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual bool    CanAcquire();
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
protected:
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
    };
    HandlerArray*      pHandlers;
};
class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;
    MutexImpl  *pImpl;
};
class WaitCondition
{
};
}
namespace Scaleform { namespace Render {
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
class ThreadCommandQueue
{
};
}}
namespace Scaleform { namespace Render {
struct ImageFillMode;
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
public:
    ImageData& operator=(const ImageData& rhs);
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
public:
    virtual bool            Initialize() = 0;
    virtual bool            IsValid() const = 0;
    virtual Image*          GetImage() const = 0;
    virtual ImageFormat     GetFormat() const = 0;
    virtual ImageFormat     GetImageFormat() const;
    virtual ImageSize       GetTextureSize(unsigned plane =0) const = 0;
    virtual void            GetUVGenMatrix(Matrix2F* mat) const;
    virtual void            ImageLost();
    virtual void            LoseManager();
    virtual void            LoseTextureData();
    virtual void            ReleaseHWTextures(bool staging = true) = 0;
    virtual void            ApplyTexture(unsigned stageIndex, const ImageFillMode& fm) = 0;
    virtual bool            Map(ImageData* pdata, unsigned mipLevel = 0, unsigned levelCount = 0);
};
class ImageUpdateSync
{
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
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
class RawImage : public Image
{
public:
    bool                    GetImageData(ImageData* pdata);
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
}}}
namespace Scaleform { namespace Render {
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DICommandQueue;
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    enum DrawableImageStateFlags
    {
        DIState_Mapped      = 0x00000001,
        DIState_MappedRead  = 0x00000002,
        DIState_CPUDirty    = 0x00000008,
        DIState_GPUDirty    = 0x00000010,
    };
    static bool             MapImageSource(ImageData* data, ImageBase* i);
protected:
    bool mapTextureRT(bool readOnly);
    ImageData& getMappedData();
    bool isMapped() const;
    bool ensureRenderableRT();
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    volatile unsigned           DrawableImageState;
    bool                        Transparent;
    Ptr<DICommandQueue>         pQueue;
    ImageData                   MappedData;
    Ptr<DrawableImage>          pCPUModifiedNext;
    Ptr<DrawableImage>          pGPUModifiedNext;
    Ptr<ImageBase>              pDelegateImage;
};
}}
namespace Scaleform { namespace Render {
struct DICommand
{
    friend class DICommandSet;
};
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
protected:
    friend class DrawableImage;
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
}}
namespace Scaleform { namespace Render {
class RenderQueueItem
{
};
}}
namespace Scaleform { namespace Render {
bool DrawableImage::MapImageSource(ImageData* data, ImageBase* i)
{
    if (!data || !i)
        return false;
    if (i->GetImageType() == Image::Type_DrawableImage)
    {
        DrawableImage* pdi = (DrawableImage*)i;
        if (pdi->isMapped() || (pdi->mapTextureRT(true)))
        {
            *data = pdi->getMappedData();
            return true;
        }
    }
    else if (i->GetImageType() == Image::Type_RawImage)
    {
        RawImage* image = (RawImage*)(i->GetAsImage());
        if ((image->GetFormat() == Image_B8G8R8A8) ||
            (image->GetFormat() == Image_R8G8B8A8))
        {
            image->GetImageData(data);
            return true;
        }
    }
    return false;
}
// @f4-second-body 0x1422dcdd0
bool DrawableImage::isMapped() const
{
    return (AtomicOps<unsigned>::Load_Acquire(&DrawableImageState) & (DIState_Mapped|DIState_MappedRead)) != 0;
}
// @f4-second-body 0x1422dce50
bool DrawableImage::mapTextureRT(bool readOnly)
{
    Lock::Locker lock(&pQueue->QueueLock);
    if (readOnly && MapImageSource(&MappedData, pDelegateImage))
    {
        DrawableImageState |= DIState_MappedRead;
        return isMapped();
    }
    if (pDelegateImage)
    {
        if (!ensureRenderableRT())
            return false;
    }
    if (pTexture)
    {
        if (pTexture->Map(&MappedData))
        {
            DrawableImageState |= (DIState_Mapped|DIState_MappedRead);
        }
    }
    return isMapped();
}
}}
