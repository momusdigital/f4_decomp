// Functions of Scaleform/render/Render_DrawableImage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <type_traits>
#include "shared/Rect.h"
#include "shared/Size.h"

// @f4 0x1422d8400  Scaleform/render/Render_DrawableImage.cpp:682
namespace ns_Scaleform_Render_DrawableImage_Compare {
extern "C" {
extern void* Scaleform_Render_DICommand_vftable[];
extern void* Scaleform_Render_DICommand_SourceRect_vftable[];
extern void* Scaleform_Render_DICommand_Compare_vftable[];
bool __fastcall Scaleform_Render_DICommand_ExecuteSWOnAddCommand(const void* cmd, void* img);
void* __fastcall Scaleform_Render_DICommandQueue_allocCommandFromPage(void* queue, size_t size, void* queueField);
void __fastcall Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void* queue);

}

struct RefCounted {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void GetImageType() = 0;
    virtual void GetFormat() = 0;
    virtual Size GetSize() const = 0;
};

struct Point {
    int32_t x;
    int32_t y;
    __forceinline Point(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point(const Point& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct DrawableImageContext {
    uint8_t pad00[0x148];
    ContextNotify* pControlContext;
};

struct DrawableImage : public RefCounted {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    DrawableImageContext* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->pControlContext) {
            pContext->pControlContext->flag93 = 1;
        }
        if (!Scaleform_Render_DICommand_ExecuteSWOnAddCommand(&cmd, this)) {
            void* mem = Scaleform_Render_DICommandQueue_allocCommandFromPage(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(pCmdQueue);
            }
        }
    }

    // Queues or executes a Compare drawable image command comparing two source drawable images.
    // src: PC_PDB_2019 0x1422d8400
    void Compare(DrawableImage* src0, DrawableImage* src1);
};

struct Ptr {
    DrawableImage* p;
    __forceinline Ptr(DrawableImage* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr(const Ptr& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr() {
        if (p) p->Release();
    }
};

struct DICommand {
    void** vtable;
    Ptr pImage;
    __forceinline DICommand(DrawableImage* img) : vtable(Scaleform_Render_DICommand_vftable), pImage(img) {}
    __forceinline DICommand(const DICommand& o) : vtable(Scaleform_Render_DICommand_vftable), pImage(o.pImage) {}
    __forceinline ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
};

struct DICommand_SourceRectBase : public DICommand {
    __forceinline DICommand_SourceRectBase(DrawableImage* img) : DICommand(img) {
        vtable = Scaleform_Render_DICommand_SourceRect_vftable;
    }
    __forceinline DICommand_SourceRectBase(const DICommand_SourceRectBase& o) : DICommand(o) {
        vtable = Scaleform_Render_DICommand_SourceRect_vftable;
    }
};

struct DICommand_SourceRect : public DICommand_SourceRectBase {
    Ptr pSource;
    Rect SourceRect;
    Point DestPoint;
    __forceinline DICommand_SourceRect(DrawableImage* img, DrawableImage* src,
                                           const Rect& r, const Point& pt)
        : DICommand_SourceRectBase(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect(const DICommand_SourceRect& o)
        : DICommand_SourceRectBase(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase : public DICommand_SourceRect {
    __forceinline DICommand_DerivedBase(DrawableImage* img, DrawableImage* src,
                                            const Rect& r, const Point& pt)
        : DICommand_SourceRect(img, src, r, pt) {
        vtable = Scaleform_Render_DICommand_Compare_vftable;
    }
    __forceinline DICommand_DerivedBase(const DICommand_DerivedBase& o)
        : DICommand_SourceRect(o) {
        vtable = Scaleform_Render_DICommand_Compare_vftable;
    }
};

struct DICommand_Compare : public DICommand_DerivedBase {
    Ptr pSource1;

    __forceinline DICommand_Compare(DrawableImage* img, DrawableImage* src0, DrawableImage* src1,
                                        const Rect& r, const Point& pt)
        : DICommand_DerivedBase(img, src0, r, pt), pSource1(src1) {}
    __forceinline DICommand_Compare(const DICommand_Compare& o)
        : DICommand_DerivedBase(o), pSource1(o.pSource1) {}
};

void DrawableImage::Compare(DrawableImage* image0, DrawableImage* image1) {
    addCommand(DICommand_Compare(this, image0, image1, Rect(GetSize()), Point(0, 0)));
}
}   // namespace ns_Scaleform_Render_DrawableImage_Compare

// @f4 0x1422d8660  Scaleform/render/Render_DrawableImage.cpp:692
namespace ns_Scaleform_Render_DrawableImage_CopyChannel {
extern "C" {
extern void* Scaleform_Render_DICommand_vftable[];
extern void* Scaleform_Render_DICommand_SourceRect_vftable[];
extern void* Scaleform_Render_DICommand_CopyChannel_vftable[];
bool __fastcall Scaleform_Render_DICommand_ExecuteSWOnAddCommand(const void* cmd, void* img);
void* __fastcall Scaleform_Render_DICommandQueue_allocCommandFromPage(void* queue, size_t size, void* queueField);
void __fastcall Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void* queue);

}

struct RefCounted {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void GetImageType() = 0;
    virtual void GetFormat() = 0;
    virtual Size GetSize() const = 0;
};

struct Point {
    int32_t x;
    int32_t y;
    __forceinline Point(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point(const Point& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct DrawableImageContext {
    uint8_t pad00[0x148];
    ContextNotify* pControlContext;
};

struct DrawableImage : public RefCounted {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    DrawableImageContext* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->pControlContext) {
            pContext->pControlContext->flag93 = 1;
        }
        if (!Scaleform_Render_DICommand_ExecuteSWOnAddCommand(&cmd, this)) {
            void* mem = Scaleform_Render_DICommandQueue_allocCommandFromPage(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(pCmdQueue);
            }
        }
    }

    // Queues or executes a CopyChannel drawable image command copying one color channel from source to destination.
    // src: PC_PDB_2019 0x1422d8660
    void CopyChannel(DrawableImage* src, const Rect& srcRect, const Point& dstPt, uint32_t srcCh, uint32_t dstCh);
};

struct Ptr {
    DrawableImage* p;
    __forceinline Ptr(DrawableImage* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr(const Ptr& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr() {
        if (p) p->Release();
    }
};

struct DICommand {
    void** vtable;
    Ptr pImage;
    __forceinline DICommand(DrawableImage* img) : vtable(Scaleform_Render_DICommand_vftable), pImage(img) {}
    __forceinline DICommand(const DICommand& o) : vtable(Scaleform_Render_DICommand_vftable), pImage(o.pImage) {}
    __forceinline ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
};

struct DICommand_SourceRectBase : public DICommand {
    __forceinline DICommand_SourceRectBase(DrawableImage* img) : DICommand(img) {
        vtable = Scaleform_Render_DICommand_SourceRect_vftable;
    }
    __forceinline DICommand_SourceRectBase(const DICommand_SourceRectBase& o) : DICommand(o) {
        vtable = Scaleform_Render_DICommand_SourceRect_vftable;
    }
};

struct DICommand_SourceRect : public DICommand_SourceRectBase {
    Ptr pSource;
    Rect SourceRect;
    Point DestPoint;
    __forceinline DICommand_SourceRect(DrawableImage* img, DrawableImage* src,
                                           const Rect& r, const Point& pt)
        : DICommand_SourceRectBase(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect(const DICommand_SourceRect& o)
        : DICommand_SourceRectBase(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase : public DICommand_SourceRect {
    __forceinline DICommand_DerivedBase(DrawableImage* img, DrawableImage* src,
                                            const Rect& r, const Point& pt)
        : DICommand_SourceRect(img, src, r, pt) {
        vtable = Scaleform_Render_DICommand_CopyChannel_vftable;
    }
    __forceinline DICommand_DerivedBase(const DICommand_DerivedBase& o)
        : DICommand_SourceRect(o) {
        vtable = Scaleform_Render_DICommand_CopyChannel_vftable;
    }
};

struct DICommand_CopyChannel : public DICommand_DerivedBase {
    uint32_t SourceChannel;
    uint32_t DestChannel;

    __forceinline DICommand_CopyChannel(DrawableImage* img, DrawableImage* src,
                                            const Rect& r, const Point& pt,
                                            uint32_t sc, uint32_t dc)
        : DICommand_DerivedBase(img, src, r, pt), SourceChannel(sc), DestChannel(dc) {}
    __forceinline DICommand_CopyChannel(const DICommand_CopyChannel& o)
        : DICommand_DerivedBase(o), SourceChannel(o.SourceChannel), DestChannel(o.DestChannel) {}
};

void DrawableImage::CopyChannel(DrawableImage* source, const Rect& sourceRect, const Point& destPoint,
                                    uint32_t sourceChannel, uint32_t destChannel) {
    addCommand(DICommand_CopyChannel(this, source, sourceRect, destPoint, sourceChannel, destChannel));
}
}   // namespace ns_Scaleform_Render_DrawableImage_CopyChannel

// @f4 0x1422d8820  Scaleform/render/Render_DrawableImage.cpp:701
namespace ns_Scaleform_Render_DrawableImage_CopyPixels {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: DIChangesRequired (Render/Render_Context.h:839).
// src: PC_PDB_2019 0x1422d8820
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
class Lock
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
class MemoryHeap;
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
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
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
class Point
{
public:
    T   x;
    T   y;
    inline explicit Point(T value)     { SetPoint(value); }
    inline Point(const Point<T> &pt)   { SetPoint(pt); }
    inline void SetPoint(T val)                { x=y=val; }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
};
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
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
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
template <class T>
inline T*  Construct(void *p, const T& source)
{
    return ::new(p) T(source);
}
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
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
class Event : public Waitable, public AcquireInterface
{
};
typedef void* ThreadId;
}
namespace Scaleform { namespace Render {
class ThreadCommandQueue
{
};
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
typedef Size<UInt32> ImageSize;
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
class MappedTextureBase : public NewOverrideBase<StatRender_TextureManager_Mem>
{
    friend class Texture;
};
class Image;
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RTHandle
{
    friend class Context;
    struct HandleData : public RefCountBase<HandleData, StatRender_Context_Mem>,
                        public ListNode<HandleData>
    {
    };
};
class Entry
{
protected:
    friend struct EntryListAccessor;
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
};
typedef List2<Entry, EntryListAccessor> EntryList;
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
};
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    Context* pOwnedContext;
public:
    virtual ~ContextCaptureNotify();
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};
class Context
{
public:
    void    SetDIChangesRequired() { DIChangesRequired = true; }
private:
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool            MultiThreadedUse;
    bool            NextCaptureCalledInFrame;
    bool   CaptureCalled;
    volatile bool   DIChangesRequired;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
};
}}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DICommandQueue;
public:
    Context*            GetControlContext() const { return pControlContext; }
protected:
    Context*     RContext;
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
    friend class  DICommandSet;
public:
    void        CopyPixels(DrawableImage* source,
                           const Rect<SInt32>& sourceRect, const Point<SInt32>& destPoint,
                           DrawableImage* alphaSource = 0, const Point<SInt32>* alphaPoint = 0,
                           bool mergeAlpha = false);
protected:
    template<class C>
    void addCommand(const C& cmd);
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    unsigned           DrawableImageState;
    bool                        Transparent;
    Ptr<DICommandQueue>         pQueue;
    ImageData                   MappedData;
    Ptr<DrawableImage>          pCPUModifiedNext;
    Ptr<DrawableImage>          pGPUModifiedNext;
    Ptr<ImageBase>              pDelegateImage;
    Ptr<DrawableImageContext>   pContext;
};
}}
namespace Scaleform { namespace Render {
enum DICommandType
{
    DICommandType_Map,
    DICommandType_Unmap,
    DICommandType_CreateTexture,
    DICommandType_Clear,
    DICommandType_ApplyFilter,
    DICommandType_Draw,
    DICommandType_CopyChannel,
    DICommandType_CopyPixels,
    DICommandType_ColorTransform,
    DICommandType_Compare,
    DICommandType_FillRect,
    DICommandType_FloodFill,
    DICommandType_GetColorBoundsRect,
    DICommandType_GetPixel32,
    DICommandType_GetPixels,
    DICommandType_Histogram,
    DICommandType_HitTest,
    DICommandType_Merge,
    DICommandType_Noise,
    DICommandType_PaletteMap,
    DICommandType_PerlinNoise,
    DICommandType_PixelDissolve,
    DICommandType_SetPixel32,
    DICommandType_SetPixels,
    DICommandType_Scroll,
    DICommandType_Threshold,
    DICommandType_Count
};
struct DICommand
{
    enum RenderCaps
    {
        RC_CPU           = 0x01,
        RC_GPU           = 0x02,
        RC_GPUPreference = 0x04,
        RC_GPU_NoRT      = 0x08,
        RC_CPU_Return    = 0x10,
        RC_CPU_NoModify  = 0x20,
    };
    DICommand(DrawableImage* image = 0) : pImage(image) { }
    virtual ~DICommand() { }
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    bool             ExecuteSWOnAddCommand(DrawableImage* i) const;
protected:
    Ptr<DrawableImage> pImage;
};
template <class D, class B = DICommand>
struct DICommandImpl : public B
{
};
struct DIQueuePage : public ListNode<DIQueuePage>, public NewOverrideBase<Stat_Default_Mem>
{
    enum { BufferSize = 512 - 16 };
};
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand_NTS(const C& src)
    {
        typedef char assertion_failed___FILE___298[2*!!(sizeof(C) < DIQueuePage::BufferSize)-1] ;;
        void* buffer = allocCommandFromPage(sizeof(C), &QueueLock);
        if (buffer)
        {
            Construct(buffer, src);
            return true;
        }
        return false;
    }
    template<class C>
    bool AddCommand(const C& src)
    {
        return AddCommand_NTS(src);
    }
    void ExecuteCommandsAndWait();
protected:
    void*           allocCommandFromPage(unsigned size, Lock* locked);
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
struct DICommand_SourceRect : public DICommand
{
    Ptr<DrawableImage>  pSource;
    Rect<SInt32>        SourceRect;
    Point<SInt32>       DestPoint;
    DICommand_SourceRect(DrawableImage* image, DrawableImage* source,
                         const Rect<SInt32>& sr, const Point<SInt32>& dp)
        : DICommand(image), pSource(source), SourceRect(sr), DestPoint(dp)
    {
    }
};
template<class D>
struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
    DICommand_SourceRectImpl(DrawableImage* image, DrawableImage* source,
                             const Rect<SInt32>& sr, const Point<SInt32>& dp)
        : DICommand_SourceRect(image, source, sr, dp)
    { }
};
struct DICommand_CopyPixels : public DICommand_SourceRectImpl<DICommand_CopyPixels>
{
    Ptr<DrawableImage>  pAlphaSource;
    Point<SInt32>       AlphaPoint;
    bool                MergeAlpha;
    DICommand_CopyPixels(DrawableImage* image, DrawableImage* source,
                         const Rect<SInt32>& sourceRect, const Point<SInt32>& destPoint,
                         DrawableImage* alphaSource, const Point<SInt32>* alphaPoint,
                         bool mergeAlpha)
    : DICommand_SourceRectImpl<DICommand_CopyPixels>(image, source, sourceRect, destPoint),
      pAlphaSource(alphaSource),
      AlphaPoint(alphaPoint ? *alphaPoint : Point<SInt32>(0)),
      MergeAlpha(mergeAlpha)
    { }
    virtual DICommandType GetType() const ;
    virtual unsigned GetCPUCaps() const ;
};
}}
namespace Scaleform { namespace Render {
template<class C>
void DrawableImage::addCommand(const C& cmd)
{
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    if (cmd.ExecuteSWOnAddCommand(this))
        return;
    pQueue->AddCommand(cmd);
    if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
        pQueue->ExecuteCommandsAndWait();
}
void DrawableImage::CopyPixels(DrawableImage* source,
                               const Rect<SInt32>& sourceRect, const Point<SInt32>& destPoint,
					           DrawableImage* alphaSource, const Point<SInt32>* alphaPoint,
                               bool mergeAlpha)
{
    addCommand(
        DICommand_CopyPixels(this, source, sourceRect, destPoint, alphaSource, alphaPoint, mergeAlpha));
}
}}
}   // namespace ns_Scaleform_Render_DrawableImage_CopyPixels

// @f4 0x1422d8a90  Scaleform/render/Render_DrawableImage.cpp:761
namespace ns_Scaleform_Render_DrawableImage_Draw_Image {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp:760, DrawableImage::Draw (Image overload)
// src: PC_PDB_2019 0x1422d8a90

namespace Scaleform {
typedef size_t              UPInt;
typedef unsigned char       UInt8;
typedef unsigned char       UByte;
typedef unsigned short      UInt16;
typedef unsigned int        UInt32;
typedef unsigned __int64    UInt64;
typedef long                LONG;
typedef long                SInt32;
typedef __int64             LONG64;
typedef void*               ThreadId;
}

inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { (void)n; return ptr; }
inline void    operator delete     (void *ptr, void *ptr2)           { (void)ptr; (void)ptr2; }

namespace Scaleform {

struct AtomicOpsRawBase
{
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::ReleaseSync O_ReleaseSync;
    inline static void  Store_Release(volatile O_T* p, O_T val)  { O_ReleaseSync sync; (sync); *p = val; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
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
    inline static void  Store_Release(volatile C* p, C val)             { C2T_union u; u.c = val; Ops::Store_Release((PT)p, u.t); }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    volatile T  Value;  // src: Kernel/SF_Atomic.h:733
    explicit inline AtomicValueBase(T val)    { Ops::Store_Release(&Value, val); }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    explicit inline AtomicPtr(T* val) : AtomicValueBase<T*>(val)   { }
};
class Lock
{
};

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

class RefCountImplCore
{
protected:
    volatile int    RefCount;  // src: Kernel/SF_RefCount.h:70
public:
    inline RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
    inline RefCountNTSImplCore() : RefCount(1) { }
    virtual ~RefCountNTSImplCore();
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
    void    AddRef();
    void    Release();
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    void* operator new(UPInt sz);
    void operator delete(void* p);
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat> { };

template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0) { }
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline Ptr(C &robj) : pObject(&robj) { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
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
    inline C& operator * ()  const         { return *pObject; }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};

template<int Stat>
class NewOverrideBase { };

class Waitable { };
class AcquireInterface { };
class MutexImpl;
class WaitConditionImpl;
class Mutex : public Waitable, public AcquireInterface
{
    MutexImpl*  pImpl;
public:
    Mutex(bool recursive = 1, bool multiWait = 0);
};
class WaitCondition
{
    WaitConditionImpl* pImpl;
public:
    WaitCondition() { }
};
class Event : public Waitable, public AcquireInterface
{
    Event*      pImpl;
public:
    Event(bool initiallySet = 0, bool multiWait = 0, bool manualReset = 0);
};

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

template <class T>
inline T*  Construct(void *p)
{
    return ::new(p) T;
}
template <class T>
inline T*  Construct(void *p, const T& source)
{
    return ::new(p) T(source);
}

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
public:
    List() { Root.pNext = (B*)&Root; Root.pPrev = (B*)&Root; }
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};

struct AllocInfo;
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    virtual void R0(); virtual void R1(); virtual void R2(); virtual void R3();
    virtual void R4(); virtual void R5(); virtual void R6(); virtual void R7();
    virtual void R8(); virtual void R9();
    virtual void* Alloc(UPInt size, const AllocInfo* pinfo = 0);
};
class Memory
{
public:
    static MemoryHeap* pGlobalHeap;
    static void* Alloc(UPInt size) { return pGlobalHeap->Alloc(size); }
};
template<class Base, int StatType>
void* RefCountBaseStatImpl<Base, StatType>::operator new(UPInt sz)
{
    return Memory::Alloc(sz);
}
template<class Base, int StatType>
void RefCountBaseStatImpl<Base, StatType>::operator delete(void* p)
{
    (void)p;
}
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
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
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
    UPInt   GetSize()       const       { return Data.Size;  }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}

namespace Scaleform { namespace Render {

class Color
{
public:
    union
    {
        UInt32  Raw;
    };
    inline Color() { Raw = 0; }
};

struct __declspec(align(16)) Cxform
{
    float M[2][4];
};

enum ImageFormat
{
    Image_None          = 0,
};

template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size()                      { }
    inline Size(const Size<T> &sz)     ;
    inline Size(T w, T h)              { SetSize(w, h); }
    inline void SetSize(T w, T h)      { Width = w; Height = h; }
    template<class S>
    inline operator Size<S>() const    { return Size<S>((S)Width, (S)Height); }
};
typedef Size<UInt32> ImageSize;

template <class T>
class Point
{
public:
    T   x, y;
};

template <class T>
class RectData
{
public:
    T   x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    inline Rect()                                          { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T>& r)                          { SetRect(r); }
    inline Rect(const Size<T>& sz)                         { SetRect(sz); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T left, T top, T right, T bottom)
    { x1 = left; y1 = top; x2 = right; y2 = bottom; }
    inline void SetRect(const Size<T>& sz)                 { SetRect(0, 0, sz.Width, sz.Height); }
    inline void SetRect(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
    inline const Rect<T>& operator = (const Rect<T>& r)
    { SetRect(r); return *this; }
    template<class S>
    inline operator Rect<S>() const                          { return Rect<S>((S)x1, (S)y1, (S)x2, (S)y2); }
};

template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    using Matrix2x4Data<T>::M;
    inline Matrix2x4();
    void     SetIdentity();
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
void Matrix2x4<T>::SetIdentity()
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
extern const Matrix2F Scaleform_Render_Matrix2x4_float_Identity;
template <typename T>
class Matrix3x4Data
{
public:
    static const unsigned Rows = 3;
    T   M[Rows][4];
};
template <typename T>
class Matrix3x4 : public Matrix3x4Data<T>
{
};
typedef Matrix3x4<float> Matrix3F;

enum BlendMode
{
    Blend_None,
    Blend_Normal
};

class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;

    enum
    {
        View_IsRenderTexture    = 1,
    };

    Viewport()
    {
        BufferWidth = 0; BufferHeight = 0;
        Left = Top = 0; Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0; Flags = 0;
    }
    Viewport(Size<int> bufferSize, Rect<int> view, unsigned flags = 0)
    {
        BufferWidth = bufferSize.Width;
        BufferHeight = bufferSize.Height;
        Left = view.x1;
        Top = view.y1;
        Width = view.x2-view.x1;
        Height = view.y2-view.y1;
        Flags = flags;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
    }
};

struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
};
class Palette
{
public:
    void Release();
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    UByte       LevelCount;
    UInt16      RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
public:
    ImageData()
        : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
          pPlanes(&Plane0) { }
};

class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
public:
    Image(Texture* ptexture = 0, ImageUpdateSync* psync = 0)
        : pTexture(ptexture), pUpdateSync(psync), pInverseMatrix(0)
    {
        if (ptexture)
            ptexture->AddRef();
    }
    virtual ImageFormat     GetFormat() const = 0;
    virtual unsigned        GetUse() const = 0;
    virtual ImageSize       GetSize() const = 0;
};

typedef Rect<float>  RectF;
class GradientData : public RefCountBase<GradientData, StatGroup_GFxMovieData+1>
{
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
};
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
    Ptr<Image>          pImage;
    Ptr<GradientData>   pGradient;
    Matrix2F            ImageMatrix;
    ImageFillMode       FillMode;
    unsigned            BindIndex;
    ComplexFill():BindIndex(~0u) {}
};
struct FillStyleType
{
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
};
struct StrokeStyleType
{
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
class MeshProvider
{
public:
    virtual ~MeshProvider() ;
    virtual void    AddRef() ;
    virtual void    Release() ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
public:
    virtual void AddRef() ;
    virtual void Release() ;
};
class MeshKeyManager;
class MeshKeySet;
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    friend class MeshKeySet;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
};
struct MorphShapeData : public RefCountBase<MorphShapeData, StatRender_TreeCache_Mem>
{
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    enum I9gType
    {
        I9gNone,
        I9gNormalSlice,
        I9gMergedSlice
    };
    struct DrawLayerType
    {
        unsigned StartPos;
        unsigned StartFill;
        unsigned FillCount;
        unsigned StrokeStyle;
        I9gType  Image9GridType;
    };
private:
    ArrayLH_POD<DrawLayerType>  DrawLayers;
    ArrayLH_POD<unsigned>       FillToStyleTable;
    Ptr<ShapeDataInterface>     pShapeData;
    Ptr<MorphShapeData>         pMorphData;
    UPInt                       pad_68;
    RectF                       IdentityBounds;
    bool                        GradientMorph;
    bool                        Strokes;
};
template<class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
    enum DataStatus
    {
        Status_Clean,
        Status_StartLayer,
        Status_StartPath,
        Status_MoveTo,
        Status_EdgeTo,
        Status_EndPath,
        Status_EndShape
    };
public:
    ShapeDataFloatTempl(ContainerType* c, unsigned staringPos) :
        Status(Status_Clean),
        Fills(),
        Strokes(),
        Data(c),
        StartingPos(staringPos),
        StartX(0), StartY(0),
        LastX(0), LastY(0)
    {}
    unsigned AddFillStyle(const FillStyleType& fill)
    {
        Fills.PushBack(fill);
        return (unsigned)Fills.GetSize();
    }
    void StartLayer();
    void StartPath(unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle);
private:
    DataStatus                  Status;
    ArrayLH<FillStyleType>      Fills;
    ArrayLH<StrokeStyleType>    Strokes;
    ContainerType*              Data;
    unsigned                    StartingPos;
    float                       StartX, StartY;
    float                       LastX, LastY;
};
class ShapeDataFloat : public ShapeDataFloatTempl<Array<UByte> >
{
    typedef ShapeDataFloatTempl<Array<UByte> > BaseType;
public:
    ShapeDataFloat() : BaseType(&Container, 0) {}
private:
    Array<UByte> Container;
};
class ShapeDataFloatMP : public ShapeMeshProvider
{
public:
    ShapeDataFloatMP();
    unsigned AddFillStyle(const FillStyleType& fill) { return pData->AddFillStyle(fill); }
    void StartLayer()
    {
        pData->StartLayer();
    }
    void StartPath(unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle)
    {
        pData->StartPath(leftStyle, rightStyle, strokeStyle);
    }
    void RectanglePath(float x1, float y1, float x2, float y2);
    void CountLayers();
private:
    Ptr<ShapeDataFloat> pData;
};

class TreeCacheNode;
class RenderTarget;
class Fence;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;

class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
public:
    virtual void Execute() = 0;
};
class ThreadCommandQueue;
class DICommandQueue;

namespace ContextImpl {

class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RenderNotify;
struct EntryListAccessor;
struct EntryPage;
class Entry;

class Entry
{
protected:
    friend struct EntryListAccessor;
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    void AddRef() { RefCount++; }
    void Release() { if (--RefCount == 0) destroyHelper(); }
protected:
    void destroyHelper();
    EntryData* getWritableData(unsigned changeBits);
};
struct EntryListAccessor
{
};
typedef List2<Entry, EntryListAccessor> EntryList;

class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
    virtual ~EntryData();
    UInt16      Type;
    UInt16      Flags;
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    Context* pOwnedContext;
public:
    virtual ~ContextCaptureNotify();
    virtual void OnCapture() { }
};

struct EntryPageBase : public ListNode<EntryPageBase>
{
};
struct EntryPage : public EntryPageBase
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};

class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;

    template<class T>
    T*      CreateEntry()
    {
        EntryData* pdata = (EntryData*)pHeap->Alloc(sizeof(typename T::NodeData), 0);
        if (pdata)
            new (pdata) typename T::NodeData();
        return (T*)createEntryHelper(pdata);
    }

    void    SetDIChangesRequired() { DIChangesRequired = true; }

    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*     pRenderer;
    bool              MultiThreadedUse;
    bool              NextCaptureCalledInFrame;
    volatile bool     CaptureCalled;
    volatile bool     DIChangesRequired;
    Event* volatile   pShutdownEvent;
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
    ContextNode       RenderNode;
    List<void>        RTHandleList;
    Snapshot*         pSnapshots[SS_Total_States];
    UInt64            SnapshotFrameIds[SS_Total_States];
    UInt64            FinalizedFrameId;
private:
    Entry*      createEntryHelper(EntryData* pdata);
};

template <class C, class B>
class ContextData_ImplMixin : public B
{
public:
    ContextData_ImplMixin(Context::EntryData::EntryType type = Context::EntryData::ET_Base)
        : B(type) { }
};

} // namespace Scaleform::Render::ContextImpl

class TreeNode;
class TreeContainer;

class TreeNodeArray
{
public:
    struct ArrayData
    {
        int RefCount;
        UPInt Size;
        TreeNode* pNodes[2];
    };
    union {
        TreeNode* pNodes[2];
        UPInt pData[2];
    };
    TreeNodeArray() { pNodes[0] = pNodes[1] = 0; }
    bool hasArrayData() const { return (pData[0] & 1) != 0; }
    ArrayData* getArrayData() const { return (ArrayData*)(pData[0] & ~(UPInt)1); }
    TreeNode* GetAt(UPInt index) const
    {
        TreeNode* const* nodes;
        if (hasArrayData())
        {
            ArrayData* data = getArrayData();
            nodes = data->pNodes;
        }
        else
        {
            nodes = pNodes;
        }
        return nodes[index];
    }
};

class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        Matrix3F    M34;
        char        States[0x10];
        Cxform      Cx;
        float       AproxLocalBounds[4];
        float       AproxParentBounds[4];
        NodeData(ContextImpl::EntryData::EntryType type);
        bool  HasProjectionMatrix3D() const  { return (Flags & 0x1000) != 0; }
        bool  HasViewMatrix3D() const        { return (Flags & 0x0800) != 0; }
    };
public:
    inline NodeData* GetWritableData(unsigned cb)   { return (NodeData*)ContextImpl::Entry::getWritableData(cb); }

    TreeNode* Clone(Context* context) const;

    void            SetMatrix(const Matrix2F& m);
    void            SetVisible(bool visible);
    void            SetCxform(const Cxform& cx)
    {
        NodeData* pdata = GetWritableData(2);
        pdata->Cx = cx;
    }
    void            SetBlendMode(BlendMode mode);
};

class TreeContainer : public TreeNode
{
public:
    class NodeData : public TreeNode::NodeData
    {
    public:
        NodeData();
        TreeNodeArray Children;
        virtual ~NodeData();
    };
public:
    bool        Add(TreeNode* node);
};

class TreeRoot : public TreeContainer
{
public:
    class NodeData : public TreeContainer::NodeData
    {
    public:
        NodeData();
        Viewport VP;
        Color    BGColor;
    };
public:
    void SetViewport(const Viewport& vp);
};

class TreeShape : public TreeNode
{
public:
    class NodeData : public ContextImpl::ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
        typedef ContextImpl::ContextData_ImplMixin<NodeData, TreeNode::NodeData> BaseClass;
    public:
        NodeData() : BaseClass(ET_Shape), MorphRatio(0)
        {
        }
        Ptr<ShapeMeshProvider> pMeshProvider;
        float                  MorphRatio;
    };
    void SetShape(ShapeMeshProvider* pshape);
};

class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DICommandQueue;
    friend class DrawableImage;
public:
    Context*            GetControlContext() const { return pControlContext; }
    virtual void        OnCapture();
    Context*     RContext;
protected:
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
    ThreadCommandQueue* pRTCommandQueue;
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    void Draw(TreeNode* subtree,
              const Matrix2F& matrix, const Cxform& cform,
              BlendMode blendMode, const Rect<SInt32>* clipRect);
    void Draw(Image* source,
              const Matrix2F& matrix, const Cxform& cform,
              BlendMode blendMode, const Rect<SInt32>* clipRect,
              bool smoothing);
protected:
    template<class C>
    void addCommand(const C& cmd);
    void setViewProj3DHelper( TreeNode* subtree, TreeRoot* root );
public:
    virtual ImageSize     GetSize() const;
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
    Ptr<DrawableImageContext>   pContext;
    Ptr<RenderTarget>           pRT;
    Ptr<Fence>                  pFence;
};

enum DICommandType
{
    DICommandType_Map,
    DICommandType_Unmap,
    DICommandType_CreateTexture,
    DICommandType_Clear,
    DICommandType_ApplyFilter,
    DICommandType_Draw,
    DICommandType_CopyChannel,
    DICommandType_CopyPixels,
    DICommandType_ColorTransform,
    DICommandType_Compare,
    DICommandType_FillRect,
    DICommandType_FloodFill,
    DICommandType_GetColorBoundsRect,
    DICommandType_GetPixel32,
    DICommandType_GetPixels,
    DICommandType_Histogram,
    DICommandType_HitTest,
    DICommandType_Merge,
    DICommandType_Noise,
    DICommandType_PaletteMap,
    DICommandType_PerlinNoise,
    DICommandType_PixelDissolve,
    DICommandType_SetPixel32,
    DICommandType_SetPixels,
    DICommandType_Scroll,
    DICommandType_Threshold,
    DICommandType_Count
};
struct DICommand
{
    friend class DICommandSet;
    enum RenderCaps
    {
        RC_CPU           = 0x01,
        RC_GPU           = 0x02,
        RC_GPUPreference = 0x04,
        RC_GPU_NoRT      = 0x08,
        RC_CPU_Return    = 0x10,
        RC_CPU_NoModify  = 0x20,
    };
    DICommand(DrawableImage* image = 0) : pImage(image) { }
    virtual ~DICommand() { }
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    bool             ExecuteSWOnAddCommand(DrawableImage* i) const;
protected:
    Ptr<DrawableImage> pImage;
};
template <class D, class B = DICommand>
struct DICommandImpl : public B
{
    DICommandImpl(DrawableImage* image) : B(image) { }
    virtual unsigned GetSize() const { return sizeof(D); }
};
struct DIQueuePage : public ListNode<DIQueuePage>, public NewOverrideBase<Stat_Default_Mem>
{
    enum { BufferSize = 512 - 16 };
};
class DICommandSet;
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand_NTS(const C& src)
    {
        void* buffer = allocCommandFromPage(sizeof(C), &QueueLock);
        if (buffer)
        {
            Construct(buffer, src);
            return true;
        }
        return false;
    }
    template<class C>
    bool AddCommand(const C& src)
    {
        return AddCommand_NTS(src);
    }
    void ExecuteCommandsAndWait();
protected:
    void*               allocCommandFromPage(unsigned size, Lock* locked);
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
struct DICommand_Draw : public DICommandImpl<DICommand_Draw>
{
    TreeRoot*     pRoot;
    Rect<SInt32>  ClipRect;
    bool          HasClipRect;

    DICommand_Draw(DrawableImage* image, TreeRoot* root, const Rect<SInt32>* clipRect)
        : DICommandImpl<DICommand_Draw>(image),
          pRoot(root), HasClipRect(clipRect ? true : false)
    {
        if (clipRect)
            ClipRect = *clipRect;
    }

    virtual DICommandType GetType() const { return DICommandType_Draw; }
    virtual unsigned GetCPUCaps() const { return 0; }
};

template<class C>
void DrawableImage::addCommand(const C& cmd)
{
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    if (cmd.ExecuteSWOnAddCommand(this))
        return;
    pQueue->AddCommand(cmd);
    if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
        pQueue->ExecuteCommandsAndWait();
}

// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp:760
void DrawableImage::Draw(Image* source,
                         const Matrix2F& matrix, const Cxform& cform,
                         BlendMode blendMode, const Rect<SInt32>* clipRect,
                         bool smoothing)
{
    if (!pContext || !pContext->RContext)
        return;

    Ptr<TreeRoot> root = *pContext->RContext->CreateEntry<TreeRoot>();
    if (!root)
        return;
    Ptr<TreeShape> childSubtree = *pContext->RContext->CreateEntry<TreeShape>();
    root->Add(childSubtree);

    FillStyleType fill;
    fill.Color  = 0;
    fill.pFill  = *new ComplexFill;
    fill.pFill->pImage = source;
    (void)smoothing;

    Ptr<ShapeDataFloatMP> rectData = *new ShapeDataFloatMP();
    rectData->AddFillStyle(fill);
    rectData->StartLayer();
    rectData->StartPath(1, 0, 0);
    rectData->RectanglePath(0, 0, (float)source->GetSize().Width, (float)source->GetSize().Height);
    rectData->CountLayers();
    childSubtree->SetShape(rectData);

    Rect<SInt32> clip = clipRect ? *clipRect : Rect<SInt32>(GetSize());
    Viewport vp(GetSize(), clip);

    root->SetViewport(vp);
    root->SetMatrix(matrix);
    childSubtree->SetMatrix(Scaleform_Render_Matrix2x4_float_Identity);
    childSubtree->SetCxform(cform);
    childSubtree->SetBlendMode(blendMode);

    root->AddRef();

    if (pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    pContext->OnCapture();

    addCommand(DICommand_Draw(this, root, clipRect));
}

}} // namespace Scaleform::Render
}   // namespace ns_Scaleform_Render_DrawableImage_Draw_Image

// @f4 0x1422d8ee0  Scaleform/render/Render_DrawableImage.cpp:719
namespace ns_Scaleform_Render_DrawableImage_Draw_TreeNode {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp, DrawableImage::Draw
// src: PC_PDB_2019 0x1422d8ee0

namespace Scaleform {
typedef size_t              UPInt;
typedef unsigned char       UInt8;
typedef unsigned char       UByte;
typedef unsigned short      UInt16;
typedef unsigned int        UInt32;
typedef unsigned __int64    UInt64;
typedef long                LONG;
typedef long                SInt32;
typedef __int64             LONG64;
typedef void*               ThreadId;
}

inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { (void)n; return ptr; }
inline void    operator delete     (void *ptr, void *ptr2)           { (void)ptr; (void)ptr2; }

namespace Scaleform {

struct AtomicOpsRawBase
{
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::ReleaseSync O_ReleaseSync;
    inline static void  Store_Release(volatile O_T* p, O_T val)  { O_ReleaseSync sync; (sync); *p = val; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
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
    inline static void  Store_Release(volatile C* p, C val)             { C2T_union u; u.c = val; Ops::Store_Release((PT)p, u.t); }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    volatile T  Value;
    explicit inline AtomicValueBase(T val)    { Ops::Store_Release(&Value, val); }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    explicit inline AtomicPtr(T* val) : AtomicValueBase<T*>(val)   { }
};
class Lock
{
};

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

class RefCountImplCore
{
protected:
    volatile int    RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
    inline RefCountNTSImplCore() : RefCount(1) { }
    virtual ~RefCountNTSImplCore();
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
    void    AddRef();
    void    Release();
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base { };
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat> { };
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat> { };

template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0) { }
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline Ptr(C &robj) : pObject(&robj) { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C& operator * ()  const         { return *pObject; }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};

template<int Stat>
class NewOverrideBase { };

class Waitable { };
class AcquireInterface { };
class MutexImpl;
class WaitConditionImpl;
class Mutex : public Waitable, public AcquireInterface
{
    MutexImpl*  pImpl;
public:
    Mutex(bool recursive = 1, bool multiWait = 0);
};
class WaitCondition
{
    WaitConditionImpl* pImpl;
public:
    WaitCondition() { }
};
class Event : public Waitable, public AcquireInterface
{
    Event*      pImpl;
public:
    Event(bool initiallySet = 0, bool multiWait = 0, bool manualReset = 0);
};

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

template <class T>
inline T*  Construct(void *p)
{
    return ::new(p) T;
}
template <class T>
inline T*  Construct(void *p, const T& source)
{
    return ::new(p) T(source);
}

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
public:
    List() { Root.pNext = (B*)&Root; Root.pPrev = (B*)&Root; }
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};

struct AllocInfo;
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    virtual void R0(); virtual void R1(); virtual void R2(); virtual void R3();
    virtual void R4(); virtual void R5(); virtual void R6(); virtual void R7();
    virtual void R8(); virtual void R9();
    virtual void* Alloc(UPInt size, const AllocInfo* pinfo);
};
}

namespace Scaleform { namespace Render {

class Color
{
public:
    union
    {
        UInt32  Raw;
    };
    inline Color() { Raw = 0; }
};

struct __declspec(align(16)) Cxform
{
    float M[2][4];
};

enum ImageFormat
{
    Image_None          = 0,
};

template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size()                      { }
    inline Size(const Size<T> &sz)     ;
    inline Size(T w, T h)              { SetSize(w, h); }
    inline void SetSize(T w, T h)      { Width = w; Height = h; }
    template<class S>
    inline operator Size<S>() const    { return Size<S>((S)Width, (S)Height); }
};
typedef Size<UInt32> ImageSize;

template <class T>
class Point
{
public:
    T   x, y;
};

template <class T>
class RectData
{
public:
    T   x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    inline Rect()                                          { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T>& r)                          { SetRect(r); }
    inline Rect(const Size<T>& sz)                         { SetRect(sz); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T left, T top, T right, T bottom)
    { x1 = left; y1 = top; x2 = right; y2 = bottom; }
    inline void SetRect(const Size<T>& sz)                 { SetRect(0, 0, sz.Width, sz.Height); }
    inline void SetRect(const Rect<T>& r) { SetRect(r.x1, r.y1, r.x2, r.y2); }
    inline const Rect<T>& operator = (const Rect<T>& r)
    { SetRect(r); return *this; }
    template<class S>
    inline operator Rect<S>() const                          { return Rect<S>((S)x1, (S)y1, (S)x2, (S)y2); }
};

template <typename T>
class Matrix2x4Data
{
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    static Matrix2x4    Identity;
};
typedef Matrix2x4<float> Matrix2F;
extern const Matrix2F Scaleform_Render_Matrix2x4_float_Identity;
template <typename T>
class Matrix3x4Data
{
public:
    static const unsigned Rows = 3;
    T   M[Rows][4];
};
template <typename T>
class Matrix3x4 : public Matrix3x4Data<T>
{
};
typedef Matrix3x4<float> Matrix3F;

enum BlendMode
{
    Blend_None,
    Blend_Normal
};

class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;

    enum
    {
        View_IsRenderTexture    = 1,
    };

    Viewport()
    {
        BufferWidth = 0; BufferHeight = 0;
        Left = Top = 0; Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0; Flags = 0;
    }
    Viewport(Size<int> bufferSize, Rect<int> view, unsigned flags = 0)
    {
        BufferWidth = bufferSize.Width;
        BufferHeight = bufferSize.Height;
        Left = view.x1;
        Top = view.y1;
        Width = view.x2-view.x1;
        Height = view.y2-view.y1;
        Flags = flags;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
    }
};

struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
};
class Palette
{
public:
    void Release();
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    UByte       LevelCount;
    UInt16      RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
public:
    ImageData()
        : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
          pPlanes(&Plane0) { }
};

class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
public:
    Image(Texture* ptexture = 0, ImageUpdateSync* psync = 0)
        : pTexture(ptexture), pUpdateSync(psync), pInverseMatrix(0)
    {
        if (ptexture)
            ptexture->AddRef();
    }
    virtual ImageFormat     GetFormat() const = 0;
    virtual unsigned        GetUse() const = 0;
    virtual ImageSize       GetSize() const = 0;
};

class TreeCacheNode;
class RenderTarget;
class Fence;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;

class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
public:
    virtual void Execute() = 0;
};
class ThreadCommandQueue;
class DICommandQueue;

namespace ContextImpl {

class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RenderNotify;
struct EntryListAccessor;
struct EntryPage;
class Entry;

class Entry
{
protected:
    friend struct EntryListAccessor;
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    void AddRef() { RefCount++; }
    void Release() { if (--RefCount == 0) destroyHelper(); }
protected:
    void destroyHelper();
    EntryData* getWritableData(unsigned changeBits);
};
struct EntryListAccessor
{
};
typedef List2<Entry, EntryListAccessor> EntryList;

class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
    virtual ~EntryData();
    UInt16      Type;
    UInt16      Flags;
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    Context* pOwnedContext;
public:
    virtual ~ContextCaptureNotify();
    virtual void OnCapture() { }
};

struct EntryPageBase : public ListNode<EntryPageBase>
{
};
struct EntryPage : public EntryPageBase
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};

class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;

    template<class T>
    T*      CreateEntry()
    {
        EntryData* pdata = (EntryData*)pHeap->Alloc(sizeof(typename T::NodeData), 0);
        if (pdata)
            new (pdata) typename T::NodeData();
        return (T*)createEntryHelper(pdata);
    }

    void    SetDIChangesRequired() { DIChangesRequired = true; }

    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*     pRenderer;
    bool              MultiThreadedUse;
    bool              NextCaptureCalledInFrame;
    volatile bool     CaptureCalled;
    volatile bool     DIChangesRequired;
    Event* volatile   pShutdownEvent;
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
    ContextNode       RenderNode;
    List<void>        RTHandleList;
    Snapshot*         pSnapshots[SS_Total_States];
    UInt64            SnapshotFrameIds[SS_Total_States];
    UInt64            FinalizedFrameId;
private:
    Entry*      createEntryHelper(EntryData* pdata);
};

template <class C, class B>
class ContextData_ImplMixin : public B
{
public:
    ContextData_ImplMixin() { }
};

} // namespace Scaleform::Render::ContextImpl

class TreeNode;
class TreeContainer;

class TreeNodeArray
{
public:
    struct ArrayData
    {
        int RefCount;
        UPInt Size;
        TreeNode* pNodes[2];
    };
    union {
        TreeNode* pNodes[2];
        UPInt pData[2];
    };
    TreeNodeArray() { pNodes[0] = pNodes[1] = 0; }
    bool hasArrayData() const { return (pData[0] & 1) != 0; }
    ArrayData* getArrayData() const { return (ArrayData*)(pData[0] & ~(UPInt)1); }
    TreeNode* GetAt(UPInt index) const
    {
        TreeNode* const* nodes;
        if (hasArrayData())
        {
            ArrayData* data = getArrayData();
            nodes = data->pNodes;
        }
        else
        {
            nodes = pNodes;
        }
        return nodes[index];
    }
};

class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        Matrix3F    M34;
        char        States[0x10];
        Cxform      Cx;
        float       AproxLocalBounds[4];
        float       AproxParentBounds[4];
        NodeData(ContextImpl::EntryData::EntryType type);
        bool  HasProjectionMatrix3D() const  { return (Flags & 0x1000) != 0; }
        bool  HasViewMatrix3D() const        { return (Flags & 0x0800) != 0; }
    };
public:
    inline NodeData* GetWritableData(unsigned cb)   { return (NodeData*)ContextImpl::Entry::getWritableData(cb); }

    TreeNode* Clone(Context* context) const;

    void            SetMatrix(const Matrix2F& m);
    void            SetVisible(bool visible);
    void            SetCxform(const Cxform& cx)
    {
        NodeData* pdata = GetWritableData(2);
        pdata->Cx = cx;
    }
    void            SetBlendMode(BlendMode mode);
};

class TreeContainer : public TreeNode
{
public:
    class NodeData : public TreeNode::NodeData
    {
    public:
        NodeData();
        TreeNodeArray Children;
        virtual ~NodeData();
    };
public:
    bool        Add(TreeNode* node);
};

class TreeRoot : public TreeContainer
{
public:
    class NodeData : public TreeContainer::NodeData
    {
    public:
        NodeData();
        Viewport VP;
        Color    BGColor;
    };
public:
    void SetViewport(const Viewport& vp);
};

class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DICommandQueue;
    friend class DrawableImage;
public:
    Context*            GetControlContext() const { return pControlContext; }
    virtual void        OnCapture();
    Context*     RContext;
protected:
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
    ThreadCommandQueue* pRTCommandQueue;
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    void Draw(TreeNode* subtree,
              const Matrix2F& matrix, const Cxform& cform,
              BlendMode blendMode, const Rect<SInt32>* clipRect);
protected:
    template<class C>
    void addCommand(const C& cmd);
    void setViewProj3DHelper( TreeNode* subtree, TreeRoot* root );
public:
    virtual ImageSize     GetSize() const;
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
    Ptr<DrawableImageContext>   pContext;
    Ptr<RenderTarget>           pRT;
    Ptr<Fence>                  pFence;
};

enum DICommandType
{
    DICommandType_Map,
    DICommandType_Unmap,
    DICommandType_CreateTexture,
    DICommandType_Clear,
    DICommandType_ApplyFilter,
    DICommandType_Draw,
    DICommandType_CopyChannel,
    DICommandType_CopyPixels,
    DICommandType_ColorTransform,
    DICommandType_Compare,
    DICommandType_FillRect,
    DICommandType_FloodFill,
    DICommandType_GetColorBoundsRect,
    DICommandType_GetPixel32,
    DICommandType_GetPixels,
    DICommandType_Histogram,
    DICommandType_HitTest,
    DICommandType_Merge,
    DICommandType_Noise,
    DICommandType_PaletteMap,
    DICommandType_PerlinNoise,
    DICommandType_PixelDissolve,
    DICommandType_SetPixel32,
    DICommandType_SetPixels,
    DICommandType_Scroll,
    DICommandType_Threshold,
    DICommandType_Count
};
struct DICommand
{
    friend class DICommandSet;
    enum RenderCaps
    {
        RC_CPU           = 0x01,
        RC_GPU           = 0x02,
        RC_GPUPreference = 0x04,
        RC_GPU_NoRT      = 0x08,
        RC_CPU_Return    = 0x10,
        RC_CPU_NoModify  = 0x20,
    };
    DICommand(DrawableImage* image = 0) : pImage(image) { }
    virtual ~DICommand() { }
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    bool             ExecuteSWOnAddCommand(DrawableImage* i) const;
protected:
    Ptr<DrawableImage> pImage;
};
template <class D, class B = DICommand>
struct DICommandImpl : public B
{
    DICommandImpl(DrawableImage* image) : B(image) { }
    virtual unsigned GetSize() const { return sizeof(D); }
};
struct DIQueuePage : public ListNode<DIQueuePage>, public NewOverrideBase<Stat_Default_Mem>
{
    enum { BufferSize = 512 - 16 };
};
class DICommandSet;
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand_NTS(const C& src)
    {
        void* buffer = allocCommandFromPage(sizeof(C), &QueueLock);
        if (buffer)
        {
            Construct(buffer, src);
            return true;
        }
        return false;
    }
    template<class C>
    bool AddCommand(const C& src)
    {
        return AddCommand_NTS(src);
    }
    void ExecuteCommandsAndWait();
protected:
    void*               allocCommandFromPage(unsigned size, Lock* locked);
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
struct DICommand_Draw : public DICommandImpl<DICommand_Draw>
{
    TreeRoot*     pRoot;
    Rect<SInt32>  ClipRect;
    bool          HasClipRect;

    DICommand_Draw(DrawableImage* image, TreeRoot* root, const Rect<SInt32>* clipRect)
        : DICommandImpl<DICommand_Draw>(image),
          pRoot(root), HasClipRect(clipRect ? true : false)
    {
        if (clipRect)
            ClipRect = *clipRect;
    }

    virtual DICommandType GetType() const { return DICommandType_Draw; }
    virtual unsigned GetCPUCaps() const { return 0; }
};

template<class C>
void DrawableImage::addCommand(const C& cmd)
{
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    if (cmd.ExecuteSWOnAddCommand(this))
        return;
    pQueue->AddCommand(cmd);
    if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
        pQueue->ExecuteCommandsAndWait();
}

void DrawableImage::Draw(TreeNode* subtree,
                         const Matrix2F& matrix, const Cxform& cform,
                         BlendMode blendMode, const Rect<SInt32>* clipRect)
{
    if (!pContext || !pContext->RContext)
        return;

    Ptr<TreeRoot> root = *pContext->RContext->CreateEntry<TreeRoot>();
    if (!root)
        return;
    Ptr<TreeNode> childSubtree = *subtree->Clone(pContext->RContext);
    root->Add(childSubtree);

    Rect<SInt32> clip = clipRect ? *clipRect : Rect<SInt32>(GetSize());
    Viewport vp(GetSize(), clip, Viewport::View_IsRenderTexture);

    root->SetViewport(vp);
    root->SetMatrix(matrix);

    setViewProj3DHelper(subtree, root);

    childSubtree->SetMatrix(Scaleform_Render_Matrix2x4_float_Identity);
    childSubtree->SetVisible(true);
    childSubtree->SetCxform(cform);
    childSubtree->SetBlendMode(blendMode);

    root->AddRef();

    if (pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    pContext->OnCapture();

    addCommand(DICommand_Draw(this, root, clipRect));
}

}} // namespace Scaleform::Render
}   // namespace ns_Scaleform_Render_DrawableImage_Draw_TreeNode

// @f4 0x1422d97b0  Scaleform/render/Render_DrawableImage.cpp:810
namespace ns_Scaleform_Render_DrawableImage_FillRect {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp, DrawableImage::FillRect (and addCommand)
// src: PC_PDB_2019 0x1422d97b0
// Note: volatile is copied from the library's own declaration: DIChangesRequired (Render/Render_Context.h:839).

namespace Scaleform {

class Lock { public: char pad[0x28]; };

template<class T> class Ptr
{
public:
    T* pObject;
    Ptr() : pObject(0) {}
    Ptr(T* p) { if (p) p->AddRef(); pObject = p; }
    Ptr(const Ptr<T>& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

namespace Render {

template<class T> class RectData
{
public:
    T x1, y1, x2, y2;
};

template<class T> class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    inline Rect() { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T>& rc) { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
};

class Color
{
public:
    unsigned long Raw;
    Color(const Color& c) : Raw(c.Raw) {}
};

class DrawableImage;
struct DICommandContext;
struct DISourceImages;
struct ImageData;

enum DICommandType { DICommandType_FillRect = 0 };

struct DICommand
{
    enum RenderCaps { RC_CPU_Return = 0x10 };

    DICommand(DrawableImage* image = 0) : pImage(image) { }
    virtual ~DICommand() { }
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const = 0;
    virtual unsigned GetSourceImages(DISourceImages*) const { return 0; }
    bool ExecuteSWOnAddCommand(DrawableImage* i) const;
    virtual void ExecuteHW(DICommandContext&) const { }
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** psrc = 0) const { }
    virtual void ExecuteDiscard() { }

protected:
    Ptr<DrawableImage> pImage;
};

template <class D, class B = DICommand>
struct DICommandImpl : public B
{
    DICommandImpl() {}
    DICommandImpl(DrawableImage* image) : B(image) { }
    virtual unsigned GetSize() const { return sizeof(D); }
};

struct DICommand_FillRect : public DICommandImpl<DICommand_FillRect>
{
    Rect<long> ApplyRect;
    Color      FillColor;

    DICommand_FillRect(DrawableImage* image, const Rect<long>& rect, Color color)
        : DICommandImpl<DICommand_FillRect>(image), ApplyRect(rect), FillColor(color)
    { }

    virtual DICommandType GetType() const { return DICommandType_FillRect; }
    virtual unsigned GetCPUCaps() const { return 1; }
    virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** src = 0) const;
    virtual void ExecuteHW(DICommandContext& context) const;
};

class DICommandQueue
{
public:
    char   pad0[0x70];
    Lock   QueueLock;

    template<class C>
    bool AddCommand_NTS(const C& src)
    {
        void* buffer = allocCommandFromPage(sizeof(C), &QueueLock);
        if (buffer)
        {
            ::new(buffer) C(src);
            return true;
        }
        return false;
    }
    template<class C>
    bool AddCommand(const C& src) { return AddCommand_NTS(src); }

    void ExecuteCommandsAndWait();
protected:
    void* allocCommandFromPage(unsigned size, Lock* locked);
};

class ControlContext
{
public:
    char pad[0x93];
    volatile bool DIChangesRequired;
    void SetDIChangesRequired() { DIChangesRequired = true; }
};

class DrawableImageContext
{
public:
    char pad[0x148];
    ControlContext* pControlContext;
    ControlContext* GetControlContext() const { return pControlContext; }
};

class Image
{
public:
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
    char pad[0x48];
};

class DrawableImage : public Image
{
public:
    Ptr<DICommandQueue>        pQueue;
    char                       pad2[0xb0 - 0x58];
    Ptr<DrawableImageContext>  pContext;

    void FillRect(const Rect<long>& rect, Color color);
    template<class C> void addCommand(const C& cmd);
};

template<class C>
void DrawableImage::addCommand(const C& cmd)
{
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();

    if (cmd.ExecuteSWOnAddCommand(this))
        return;

    pQueue->AddCommand(cmd);

    if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
        pQueue->ExecuteCommandsAndWait();
}

void DrawableImage::FillRect(const Rect<long>& rect, Color color)
{
    addCommand(DICommand_FillRect(this, rect, color));
}

}}
}   // namespace ns_Scaleform_Render_DrawableImage_FillRect

// @f4 0x1422d9f10  Scaleform/render/Render_DrawableImage.cpp:853
namespace ns_Scaleform_Render_DrawableImage_GetPixels {
// src: PC_PDB_2019 0x1422d9f10 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps are named by offset)
// Written after the Scaleform GFx 4.3 source (DrawableImage::GetPixels, addCommand), in our own words.
namespace Scaleform
{
    // src: PDB 1.10.155 (class template, the smart pointer: the constructor from a pointer and the copy
    // constructor count a reference)
    template <class Pointee>
    class Ptr
    {
    public:
        Ptr(Pointee* pobj)
        {
            if (pobj)
                pobj->AddRef();
            pObject = pobj;
        }
        Ptr(const Ptr<Pointee>& other)
        {
            if (other.pObject)
                other.pObject->AddRef();
            pObject = other.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        Pointee* operator->() const { return pObject; }
        operator Pointee*() const { return pObject; }

        Pointee* pObject;
    };

    // src: PDB 1.10.155 (class, member cs, the size 0x28)
    class Lock
    {
        unsigned char unknown000[0x28];
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template Size, written after the Scaleform GFx 4.3 source)
        template <class Element>
        class Size
        {
        public:
            Size() {}
            Size(Element width, Element height) { Width = width; Height = height; }
            Size(const Size<Element>& sz) { Width = sz.Width; Height = sz.Height; }

            Element Width;
            Element Height;
        };

        // src: PDB 1.10.155 (class template Rect on its RectData base, written after the Scaleform GFx 4.3 source)
        template <class Element>
        class RectData
        {
        public:
            Element x1, y1, x2, y2;
        };

        // src: PDB 1.10.155 (class template Rect, derived from RectData)
        template <class Element>
        class Rect : public RectData<Element>
        {
        public:
            using RectData<Element>::x1;
            using RectData<Element>::y1;
            using RectData<Element>::x2;
            using RectData<Element>::y2;

            Rect() { SetRect(0, 0, 0, 0); }
            Rect(const Rect<Element>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
            Rect(const Size<Element>& sz) { SetRect(0, 0, sz.Width, sz.Height); }
            Rect(Element left, Element top, Element right, Element bottom) { SetRect(left, top, right, bottom); }

            bool Contains(const Rect<Element>& r) const { return (x2 >= r.x2) && (y2 >= r.y2) && (x1 <= r.x1) && (y1 <= r.y1); }
            void SetRect(Element l, Element t, Element r, Element b) { x1 = l; y1 = t; x2 = r; y2 = b; }
        };

        class DIPixelProvider;
        class DrawableImage;
        class DICommandQueue;
        class DrawableImageContext;
        struct DICommandContext;
        struct DISourceImages;
        enum DICommandType
        {
            DICommandType_Unknown = 0
        };
        class ImageData;

        // src: PDB 1.10.155 (class: the fields used here; the virtual slots up to Release)
        class DrawableImage
        {
        public:
            virtual ~DrawableImage();
            virtual void AddRef();
            virtual void Release();

            bool GetPixels(DIPixelProvider& provider, const Rect<long>& sourceRect);

            unsigned char unknown008[0x34];
            Size<unsigned long> ISize;              // +0x3c
            unsigned char unknown044[0xc];
            Ptr<DICommandQueue> pQueue;             // +0x50
            unsigned char unknown058[0x58];
            Ptr<DrawableImageContext> pContext;     // +0xb0
            unsigned char unknown0b8[0x10];

        protected:
            template <class Command>
            void addCommand(const Command& cmd);
        };

        // src: PDB 1.10.155 (class: the first member of the reserve of command pages; named by offset)
        class DICommandQueue
        {
        public:
            template <class Command>
            bool AddCommand(const Command& command)
            {
                void* slot = allocCommandFromPage(sizeof(Command), &QueueLock);
                if (slot)
                {
                    ::new (slot) Command(command);
                    return true;
                }
                return false;
            }

            void ExecuteCommandsAndWait();

            unsigned char unknown000[0x70];
            Lock QueueLock;                         // +0x70

        protected:
            void* allocCommandFromPage(unsigned size, Lock* locked);
        };

        // src: PDB 1.10.155 (class, the render context: the flag is volatile in the PDB)
        namespace ContextImpl
        {
            // src: PDB 1.10.155 (class, the render context)
            class Context
            {
            public:
                void SetDIChangesRequired() { DIChangesRequired = true; }

                unsigned char unknown000[0x93];
                volatile bool DIChangesRequired;    // +0x93
            };
        }

        // src: PDB 1.10.155 (class, the drawable image context: its control context)
        class DrawableImageContext
        {
        public:
            ContextImpl::Context* GetControlContext() const { return pControlContext; }

            unsigned char unknown000[0x148];
            ContextImpl::Context* pControlContext;
        };

        // src: PDB 1.10.155 (struct, the base of the queued commands)
        struct DICommand
        {
            enum RenderCaps
            {
                RC_CPU_Return = 0x10
            };

            explicit DICommand(DrawableImage* image) : pImage(image) {}
            virtual ~DICommand() {}
            virtual DICommandType GetType() const = 0;
            virtual unsigned GetCPUCaps() const = 0;
            virtual unsigned GetRenderCaps() const;
            virtual unsigned GetSize() const = 0;
            virtual unsigned GetSourceImages(DISourceImages* images) const;
            virtual void ExecuteHW(DICommandContext& context) const;
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** sources) const;
            virtual void ExecuteDiscard();

            bool ExecuteSWOnAddCommand(DrawableImage* image) const;

            Ptr<DrawableImage> pImage;
        };

        // src: PDB 1.10.155 (struct template, the size slot of each command)
        template <class Self, class Parent>
        struct DICommandImpl : public Parent
        {
            DICommandImpl(DrawableImage* image) : Parent(image) {}
            virtual unsigned GetSize() const { return sizeof(Self); }
        };

        // src: PDB 1.10.155 (struct, members SourceRect, Provider, Result)
        struct DICommand_GetPixels : public DICommandImpl<DICommand_GetPixels, DICommand>
        {
            DICommand_GetPixels(DrawableImage* image, Rect<long> srcRect, DIPixelProvider& provider, bool* result)
                : DICommandImpl<DICommand_GetPixels, DICommand>(image), SourceRect(srcRect), Provider(provider),
                  Result(result)
            {
            }
            virtual DICommandType GetType() const;
            virtual unsigned GetCPUCaps() const;
            virtual void ExecuteSW(DICommandContext& context, ImageData& dest, ImageData** sources) const;

            Rect<long> SourceRect;
            DIPixelProvider& Provider;
            bool* Result;
        };

        template <class Command>
        void DrawableImage::addCommand(const Command& cmd)
        {
            if (pContext && pContext->GetControlContext())
                pContext->GetControlContext()->SetDIChangesRequired();

            if (cmd.ExecuteSWOnAddCommand(this))
                return;

            pQueue->AddCommand(cmd);

            if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
                pQueue->ExecuteCommandsAndWait();
        }

        // src: PC_PDB_2019 0x1422d9f10
        bool DrawableImage::GetPixels(DIPixelProvider& provider, const Rect<long>& sourceRect)
        {
            if (!Rect<long>(Size<long>(ISize.Width, ISize.Height)).Contains(sourceRect))
                return false;

            bool result;
            DICommand_GetPixels cmd(this, sourceRect, provider, &result);
            addCommand(cmd);

            return result;
        }
    }
}
}   // namespace ns_Scaleform_Render_DrawableImage_GetPixels

// @f4 0x1422da6b0  Scaleform/render/Render_DrawableImage.cpp:870
namespace ns_Scaleform_Render_DrawableImage_Histogram {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: DIChangesRequired (Render/Render_Context.h:839).
// src: PC_PDB_2019 0x1422da6b0
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class C>
class AtomicOps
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
class Lock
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
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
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
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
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
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
    template<class S>
    inline operator Size<S>() const            { return Size<S>((S)Width, (S)Height); }
};
template <class T>
class Point
{
};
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
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline Rect(const Size<T> &sz)                         { SetRect(sz); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Size<T> &sz)                       { SetRect(0, 0, sz.Width, sz.Height); }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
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
template <class T>
inline T*  Construct(void *p, const T& source)
{
    return ::new(p) T(source);
}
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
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
class Event : public Waitable, public AcquireInterface
{
};
typedef void* ThreadId;
}
namespace Scaleform { namespace Render {
class ThreadCommandQueue
{
};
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
typedef Size<UInt32> ImageSize;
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
    UInt16      RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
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
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
}}
namespace Scaleform { namespace Render {
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RTHandle
{
    friend class Context;
    struct HandleData : public RefCountBase<HandleData, StatRender_Context_Mem>,
                        public ListNode<HandleData>
    {
    };
};
class Entry
{
protected:
    friend struct EntryListAccessor;
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
};
typedef List2<Entry, EntryListAccessor> EntryList;
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
};
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    Context* pOwnedContext;
public:
    virtual ~ContextCaptureNotify();
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
struct EntryPage : public EntryPageBase
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};
class Context
{
public:
    void    SetDIChangesRequired() { DIChangesRequired = true; }
private:
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool            MultiThreadedUse;
    bool            NextCaptureCalledInFrame;
    bool   CaptureCalled;
    volatile bool   DIChangesRequired;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
};
}}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DICommandQueue;
public:
    Context*            GetControlContext() const { return pControlContext; }
protected:
    Context*     RContext;
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    void        Histogram(Rect<SInt32>* rect, unsigned colors[4][256]);
protected:
    template<class C>
    void addCommand(const C& cmd);
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    unsigned           DrawableImageState;
    bool                        Transparent;
    Ptr<DICommandQueue>         pQueue;
    ImageData                   MappedData;
    Ptr<DrawableImage>          pCPUModifiedNext;
    Ptr<DrawableImage>          pGPUModifiedNext;
    Ptr<ImageBase>              pDelegateImage;
    Ptr<DrawableImageContext>   pContext;
};
}}
namespace Scaleform { namespace Render {
enum DICommandType
{
    DICommandType_Map,
    DICommandType_Unmap,
    DICommandType_CreateTexture,
    DICommandType_Clear,
    DICommandType_ApplyFilter,
    DICommandType_Draw,
    DICommandType_CopyChannel,
    DICommandType_CopyPixels,
    DICommandType_ColorTransform,
    DICommandType_Compare,
    DICommandType_FillRect,
    DICommandType_FloodFill,
    DICommandType_GetColorBoundsRect,
    DICommandType_GetPixel32,
    DICommandType_GetPixels,
    DICommandType_Histogram,
    DICommandType_HitTest,
    DICommandType_Merge,
    DICommandType_Noise,
    DICommandType_PaletteMap,
    DICommandType_PerlinNoise,
    DICommandType_PixelDissolve,
    DICommandType_SetPixel32,
    DICommandType_SetPixels,
    DICommandType_Scroll,
    DICommandType_Threshold,
    DICommandType_Count
};
struct DICommand
{
    friend class DICommandSet;
    enum RenderCaps
    {
        RC_CPU           = 0x01,
        RC_GPU           = 0x02,
        RC_GPUPreference = 0x04,
        RC_GPU_NoRT      = 0x08,
        RC_CPU_Return    = 0x10,
        RC_CPU_NoModify  = 0x20,
    };
    DICommand(DrawableImage* image = 0) : pImage(image) { }
    virtual ~DICommand() { }
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    bool             ExecuteSWOnAddCommand(DrawableImage* i) const;
protected:
    Ptr<DrawableImage> pImage;
};
template <class D, class B = DICommand>
struct DICommandImpl : public B
{
    DICommandImpl(DrawableImage* image) : B(image) { }
};
struct DIQueuePage : public ListNode<DIQueuePage>, public NewOverrideBase<Stat_Default_Mem>
{
    enum { BufferSize = 512 - 16 };
};
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand_NTS(const C& src)
    {
        typedef char assertion_failed___FILE___298[2*!!(sizeof(C) < DIQueuePage::BufferSize)-1] ;;
        void* buffer = allocCommandFromPage(sizeof(C), &QueueLock);
        if (buffer)
        {
            Construct(buffer, src);
            return true;
        }
        return false;
    }
    template<class C>
    bool AddCommand(const C& src)
    {
        return AddCommand_NTS(src);
    }
    void ExecuteCommandsAndWait();
protected:
    void*           allocCommandFromPage(unsigned size, Lock* locked);
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
struct DICommand_Histogram : public DICommandImpl<DICommand_Histogram>
{
    Rect<SInt32>        SourceRect;
    mutable unsigned*   Result;
    DICommand_Histogram(DrawableImage* image, Rect<SInt32> srcRect, unsigned* result)
        : DICommandImpl<DICommand_Histogram>(image), SourceRect(srcRect), Result(result)
    {
    }
    virtual DICommandType GetType() const ;
    virtual unsigned GetCPUCaps() const ;
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
template<class C>
void DrawableImage::addCommand(const C& cmd)
{
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    if (cmd.ExecuteSWOnAddCommand(this))
        return;
    pQueue->AddCommand(cmd);
    if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
        pQueue->ExecuteCommandsAndWait();
}
void DrawableImage::Histogram(Rect<SInt32>* rect, unsigned colors[4][256])
{
    for ( unsigned i = 0; i <4; ++i )
        memset(colors[i], 0, sizeof(colors[i]));
    Rect<SInt32> hrect;
    if ( rect )
        hrect = *rect;
    else
        hrect = Rect<SInt32>(GetSize());
    DICommand_Histogram cmd(this, hrect, (unsigned*)colors);
    addCommand(cmd);
}
}}
}   // namespace ns_Scaleform_Render_DrawableImage_Histogram

// @f4 0x1422da850  Scaleform/render/Render_DrawableImage.cpp:890
namespace ns_Scaleform_Render_DrawableImage_HitTest_Rect {
extern "C" {
extern void* Scaleform_Render_DICommand_vftable[];
bool __fastcall Scaleform_Render_DICommand_ExecuteSWOnAddCommand(const void* cmd, void* img);
void* __fastcall Scaleform_Render_DICommandQueue_allocCommandFromPage(void* queue, size_t size, void* queueField);
void __fastcall Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void* queue);
extern void* Scaleform_Render_DICommand_HitTest_vftable[];
void __fastcall Scaleform_Render_DICommand_HitTest_ctor_DICommand_HitTest(void* dst, const void* src);
}

struct RefCounted {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void GetImageType() = 0;
    virtual void GetFormat() = 0;
    virtual Size GetSize() const = 0;
};


struct Point {
    int32_t x;
    int32_t y;
    __forceinline Point() {}
    __forceinline Point(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point(const Point& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct DrawableImageContext {
    uint8_t pad00[0x148];
    ContextNotify* notify;
};

struct DrawableImage : public RefCounted {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    DrawableImageContext* pContext;
};

struct Ptr {
    RefCounted* p;
    __forceinline Ptr(RefCounted* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr(const Ptr& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr() {
        if (p) p->Release();
    }
};

struct DICommand {
    void** vtable;
    Ptr pImage;
    __forceinline DICommand(DrawableImage* img) : vtable(Scaleform_Render_DICommand_vftable), pImage(img) {}
    __forceinline DICommand(const DICommand& o) : vtable(Scaleform_Render_DICommand_vftable), pImage(o.pImage) {}
    __forceinline ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
};

struct DICommand_HitTestBase : public DICommand {
    __forceinline DICommand_HitTestBase(DrawableImage* img) : DICommand(img) {
        vtable = Scaleform_Render_DICommand_HitTest_vftable;
    }
};

struct DICommand_HitTest : public DICommand_HitTestBase {
    Ptr pSecondImage;
    Rect SecondArea;
    Point FirstPoint;
    Point SecondPoint;
    uint32_t FirstAlpha;
    uint32_t SecondAlpha;
    bool* pResult;

    __forceinline DICommand_HitTest(DrawableImage* img, const Point& p1,
                                          const Rect& secondRect, uint32_t a1, bool* pRes)
        : DICommand_HitTestBase(img),
          pSecondImage(0),
          SecondArea(secondRect),
          FirstPoint(p1),
          SecondPoint(),
          FirstAlpha(a1),
          SecondAlpha(0),
          pResult(pRes) {}
};

// Queues or executes a HitTest drawable image command against a rectangle and alpha threshold.
// src: PC_PDB_2019 0x1422da850
bool LocalHitTest(DrawableImage* self, const Point& firstPoint, Rect& secondImage, uint32_t alphaThreshold) {
    bool result;
    DICommand_HitTest cmd(self, firstPoint, secondImage, alphaThreshold, &result);
    if (self->pContext && self->pContext->notify) {
        self->pContext->notify->flag93 = 1;
    }
    if (!Scaleform_Render_DICommand_ExecuteSWOnAddCommand(&cmd, self)) {
        void* mem = Scaleform_Render_DICommandQueue_allocCommandFromPage(self->pCmdQueue, sizeof(DICommand_HitTest), self->pCmdQueue + 0x70);
        if (mem) {
            Scaleform_Render_DICommand_HitTest_ctor_DICommand_HitTest(mem, &cmd);
        }
        typedef uint8_t (__fastcall *GetCapsFn)(const void*);
        if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(self->pCmdQueue);
        }
    }
    return result;
}
}   // namespace ns_Scaleform_Render_DrawableImage_HitTest_Rect

// @f4 0x1422da9b0  Scaleform/render/Render_DrawableImage.cpp:903
namespace ns_Scaleform_Render_DrawableImage_HitTest_ImageBase {
extern "C" {
extern void* Scaleform_Render_DICommand_vftable[];
bool __fastcall Scaleform_Render_DICommand_ExecuteSWOnAddCommand(const void* cmd, void* img);
void* __fastcall Scaleform_Render_DICommandQueue_allocCommandFromPage(void* queue, size_t size, void* queueField);
void __fastcall Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void* queue);
extern void* Scaleform_Render_DICommand_HitTest_vftable[];
void __fastcall Scaleform_Render_DICommand_HitTest_ctor_DICommand_HitTest(void* dst, const void* src);
}

struct ImageBase {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual Size GetSize() const = 0;
};


struct Point {
    int32_t x;
    int32_t y;
    __forceinline Point() : x(0), y(0) {}
    __forceinline Point(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point(const Point& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context {
    uint8_t pad00[0x148];
    ContextNotify* notify;
};

struct DrawableImage : public ImageBase {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->notify) {
            pContext->notify->flag93 = 1;
        }
        if (!Scaleform_Render_DICommand_ExecuteSWOnAddCommand(&cmd, this)) {
            void* mem = Scaleform_Render_DICommandQueue_allocCommandFromPage(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(pCmdQueue);
            }
        }
    }
};

struct Ptr {
    ImageBase* p;
    __forceinline Ptr(ImageBase* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr(const Ptr& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr() {
        if (p) p->Release();
    }
};

struct DICommand {
    void** vtable;
    Ptr pImage;
    __forceinline DICommand(DrawableImage* img) : vtable(Scaleform_Render_DICommand_vftable), pImage(img) {}
    __forceinline DICommand(const DICommand& o) : vtable(Scaleform_Render_DICommand_vftable), pImage(o.pImage) {}
    __forceinline ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
};

struct DICommand_HitTestBase : public DICommand {
    __forceinline DICommand_HitTestBase(DrawableImage* img) : DICommand(img) {
        vtable = Scaleform_Render_DICommand_HitTest_vftable;
    }
};

struct DICommand_HitTest : public DICommand_HitTestBase {
    Ptr pSecondImage;
    Rect RectPad;
    Point FirstPoint;
    Point SecondPoint;
    uint32_t FirstAlpha;
    uint32_t SecondAlpha;
    bool* pResult;

    __forceinline DICommand_HitTest(DrawableImage* img, ImageBase* secondImg,
                                        const Point& p1, const Point& p2,
                                        uint32_t a1, uint32_t a2, bool* pRes)
        : DICommand_HitTestBase(img),
          pSecondImage(secondImg),
          RectPad(0, 0, 0, 0),
          FirstPoint(p1), SecondPoint(p2),
          FirstAlpha(a1), SecondAlpha(a2), pResult(pRes) {}
};

// Queues or executes a HitTest drawable image command against another image and returns the hit result.
// src: PC_PDB_2019 0x1422da9b0
bool LocalHitTest(DrawableImage* self, ImageBase* secondImage,
                 const Point& firstPoint, const Point& secondPoint,
                 uint32_t firstThreshold, uint32_t secondThreshold) {
    bool result;
    DICommand_HitTest cmd(self, secondImage, firstPoint, secondPoint, firstThreshold, secondThreshold, &result);
    if (self->pContext && self->pContext->notify) {
        self->pContext->notify->flag93 = 1;
    }
    if (!Scaleform_Render_DICommand_ExecuteSWOnAddCommand(&cmd, self)) {
        void* mem = Scaleform_Render_DICommandQueue_allocCommandFromPage(self->pCmdQueue, sizeof(DICommand_HitTest), self->pCmdQueue + 0x70);
        if (mem) {
            Scaleform_Render_DICommand_HitTest_ctor_DICommand_HitTest(mem, &cmd);
        }
        typedef uint8_t (__fastcall *GetCapsFn)(const void*);
        if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
            Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(self->pCmdQueue);
        }
    }
    return result;
}
}   // namespace ns_Scaleform_Render_DrawableImage_HitTest_ImageBase

// @f4 0x1422dad40  Scaleform/render/Render_DrawableImage.cpp:917
namespace ns_Scaleform_Render_DrawableImage_Merge {
extern "C" {
extern void* Scaleform_Render_DICommand_vftable[];
extern void* Scaleform_Render_DICommand_SourceRect_vftable[];
extern void* Scaleform_Render_DICommand_Merge_vftable[];
bool __fastcall Scaleform_Render_DICommand_ExecuteSWOnAddCommand(const void* cmd, void* img);
void* __fastcall Scaleform_Render_DICommandQueue_allocCommandFromPage(void* queue, size_t size, void* queueField);
void __fastcall Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void* queue);

}

struct RefCounted {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void GetImageType() = 0;
    virtual void GetFormat() = 0;
    virtual Size GetSize() const = 0;
};

struct Point {
    int32_t x;
    int32_t y;
    __forceinline Point(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point(const Point& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct DrawableImageContext {
    uint8_t pad00[0x148];
    ContextNotify* notify;
};

struct DrawableImage : public RefCounted {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    DrawableImageContext* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->notify) {
            pContext->notify->flag93 = 1;
        }
        if (!Scaleform_Render_DICommand_ExecuteSWOnAddCommand(&cmd, this)) {
            void* mem = Scaleform_Render_DICommandQueue_allocCommandFromPage(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(pCmdQueue);
            }
        }
    }

    // Queues or executes a Merge drawable image command blending channel multipliers from a source image.
    // src: PC_PDB_2019 0x1422dad40
    void Merge(DrawableImage* src, const Rect& srcRect, const Point& dstPt, uint32_t rmul, uint32_t gmul, uint32_t bmul, uint32_t amul);
};

struct Ptr {
    DrawableImage* p;
    __forceinline Ptr(DrawableImage* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr(const Ptr& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr() {
        if (p) p->Release();
    }
};

struct DICommand {
    void** vtable;
    Ptr pImage;
    __forceinline DICommand(DrawableImage* img) : vtable(Scaleform_Render_DICommand_vftable), pImage(img) {}
    __forceinline DICommand(const DICommand& o) : vtable(Scaleform_Render_DICommand_vftable), pImage(o.pImage) {}
    __forceinline ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
};

struct DICommand_SourceRectBase : public DICommand {
    __forceinline DICommand_SourceRectBase(DrawableImage* img) : DICommand(img) {
        vtable = Scaleform_Render_DICommand_SourceRect_vftable;
    }
    __forceinline DICommand_SourceRectBase(const DICommand_SourceRectBase& o) : DICommand(o) {
        vtable = Scaleform_Render_DICommand_SourceRect_vftable;
    }
};

struct DICommand_SourceRect : public DICommand_SourceRectBase {
    Ptr pSource;
    Rect SourceRect;
    Point DestPoint;
    __forceinline DICommand_SourceRect(DrawableImage* img, DrawableImage* src,
                                           const Rect& r, const Point& pt)
        : DICommand_SourceRectBase(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect(const DICommand_SourceRect& o)
        : DICommand_SourceRectBase(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase : public DICommand_SourceRect {
    __forceinline DICommand_DerivedBase(DrawableImage* img, DrawableImage* src,
                                            const Rect& r, const Point& pt)
        : DICommand_SourceRect(img, src, r, pt) {
        vtable = Scaleform_Render_DICommand_Merge_vftable;
    }
    __forceinline DICommand_DerivedBase(const DICommand_DerivedBase& o)
        : DICommand_SourceRect(o) {
        vtable = Scaleform_Render_DICommand_Merge_vftable;
    }
};

struct DICommand_Merge : public DICommand_DerivedBase {
    uint32_t RedMultiplier;
    uint32_t GreenMultiplier;
    uint32_t BlueMultiplier;
    uint32_t AlphaMultiplier;

    __forceinline DICommand_Merge(DrawableImage* img, DrawableImage* src,
                                      const Rect& r, const Point& pt,
                                      uint32_t rm, uint32_t gm, uint32_t bm, uint32_t am)
        : DICommand_DerivedBase(img, src, r, pt),
          RedMultiplier(rm), GreenMultiplier(gm), BlueMultiplier(bm), AlphaMultiplier(am) {}
    __forceinline DICommand_Merge(const DICommand_Merge& o)
        : DICommand_DerivedBase(o),
          RedMultiplier(o.RedMultiplier), GreenMultiplier(o.GreenMultiplier),
          BlueMultiplier(o.BlueMultiplier), AlphaMultiplier(o.AlphaMultiplier) {}
};

void DrawableImage::Merge(DrawableImage* source, const Rect& sourceRect, const Point& destPoint,
                              uint32_t redMult, uint32_t greenMult, uint32_t blueMult, uint32_t alphaMult) {
    addCommand(DICommand_Merge(this, source, sourceRect, destPoint, redMult, greenMult, blueMult, alphaMult));
}
}   // namespace ns_Scaleform_Render_DrawableImage_Merge

// @f4 0x1422db250  Scaleform/render/Render_DrawableImage.cpp:941
namespace ns_Scaleform_Render_DrawableImage_PerlinNoise {
namespace Scaleform
{
class Lock;
template <class T>
class Ptr
{
public:
    Ptr(T* ptr)
    {
        if (ptr)
            ptr->AddRef();
        pObject = ptr;
    }

    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

namespace Render
{
class DrawableImage;
class DICommandQueue;
class ImageBase;
class DrawableImageContext;
class RenderTarget;
class Fence;
class Texture;
class ImageUpdateSync;
class Palette;

enum ImageFormat { Image_None };
template <class T>
struct Size
{
    T Width;
    T Height;
};

// src: PC_PDB_2019 0x14213acf0
struct ImagePlane
{
    unsigned long Width;
    unsigned long Height;
    size_t Pitch;
    size_t DataSize;
    unsigned char* pData;
};

class ImageData
{
    ImageFormat Format;
    unsigned int Use;
    unsigned int Flags;
    unsigned int LevelCount;
    ImagePlane* pPlanes;
    Palette* pPalette;
    ImagePlane Plane0;
};

class Image
{
public:
    virtual ~Image();
    virtual void AddRef() throw();
    virtual void Release() throw();

private:
    unsigned int RefCount;
    Texture* pTexture;
    ImageUpdateSync* pUpdateSync;
    ImageBase* pImageSource;
};

namespace ContextImpl
{
class Context
{
public:
    std::aligned_storage<0x93, 1>::type CaptureState;
    bool DrawableImageChanges;
};
}

class DrawableImageContext
{
public:
    std::aligned_storage<0x148, 8>::type CaptureState;
    ContextImpl::Context* pControlContext;
};

class DICommandQueue
{
    friend class DrawableImage;

public:
    void ExecuteCommandsAndWait() throw();

protected:
    void* allocCommandFromPage(unsigned int size, Lock* lock) throw();

private:
    std::aligned_storage<0x70, 8>::type QueueState;
    Lock* QueueLockStorage;
};

class DrawableImage : public Image
{
public:
    void PerlinNoise(float frequencyX, float frequencyY, unsigned int numOctaves,
                     unsigned int randomSeed, bool stitch, bool fractal,
                     unsigned int channelMask, bool grayScale, float* offsets,
                     unsigned int offsetCount);

private:
    DrawableImage* pPrev;
    DrawableImage* pNext;
    ImageFormat Format;
    Size<unsigned long> ISize;
    volatile unsigned int DrawableImageState;
    bool Transparent;
    Ptr<DICommandQueue> pQueue;
    ImageData MappedData;
    Ptr<DrawableImage> pCPUModifiedNext;
    Ptr<DrawableImage> pGPUModifiedNext;
    Ptr<ImageBase> pDelegateImage;
    Ptr<DrawableImageContext> pContext;
    Ptr<RenderTarget> pRT;
    Ptr<Fence> pFence;
};

enum DICommandType { DICommandType_None };

struct DICommand;
struct DICommandVTable
{
    void* (*Destroy)(DICommand*, unsigned int);
    DICommandType (*GetType)(const DICommand*);
    unsigned int (*GetSize)(const DICommand*);
    unsigned int (*GetCPUCaps)(const DICommand*);
};

extern "C" const DICommandVTable Scaleform_Render_DICommand_vftable;
extern "C" const DICommandVTable Scaleform_Render_DICommand_PerlinNoise_vftable;

struct DICommand
{
    DICommand(DrawableImage* image) : pVTable(&Scaleform_Render_DICommand_vftable), pImage(image) {}
    bool ExecuteSWOnAddCommand(DrawableImage* image) const throw();

    ~DICommand()
    {
        pVTable = &Scaleform_Render_DICommand_vftable;
    }

    enum { CPUCaps_Synchronous = 0x10 };
    const DICommandVTable* pVTable;
    Ptr<DrawableImage> pImage;
};

struct DICommand_PerlinNoise : DICommand
{
    DICommand_PerlinNoise(DrawableImage* image, float frequencyX, float frequencyY,
                          unsigned int numOctaves, unsigned int randomSeed, bool stitch,
                          bool fractal, unsigned int channelMask, bool grayScale,
                          float* offsets, unsigned int offsetCount)
        : DICommand(image)
    {
        pVTable = &Scaleform_Render_DICommand_PerlinNoise_vftable;
        FrequencyX = frequencyX;
        FrequencyY = frequencyY;
        NumOctaves = numOctaves;
        RandomSeed = randomSeed;
        Stitch = stitch;
        Fractal = fractal;
        ChannelMask = channelMask;
        GrayScale = grayScale;
        OffsetCount = offsetCount < MaxOffsets ? offsetCount : MaxOffsets;
        if (offsetCount)
            memcpy(Offsets, offsets, sizeof(*offsets) * offsetCount);
    }

    enum { MaxOffsets = 16 };
    float FrequencyX;
    float FrequencyY;
    unsigned int NumOctaves;
    unsigned int RandomSeed;
    bool Stitch;
    bool Fractal;
    unsigned int ChannelMask;
    bool GrayScale;
    float Offsets[MaxOffsets * 2];
    unsigned int OffsetCount;
};

extern "C" void Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise(void* storage, const DICommand_PerlinNoise& command);

// src: PC_PDB_2019 0x1422db250
void DrawableImage::PerlinNoise(float frequencyX, float frequencyY, unsigned int numOctaves,
                                unsigned int randomSeed, bool stitch, bool fractal,
                                unsigned int channelMask, bool grayScale, float* offsets,
                                unsigned int offsetCount)
{
    DICommand_PerlinNoise command(this, frequencyX, frequencyY, numOctaves, randomSeed, stitch,
                                  fractal, channelMask, grayScale, offsets, offsetCount);
    DrawableImageContext* context = pContext.GetPtr();
    if (context)
    {
        ContextImpl::Context* controlContext = context->pControlContext;
        if (controlContext)
            controlContext->DrawableImageChanges = true;
    }

    if (!command.ExecuteSWOnAddCommand(this))
    {
        DICommandQueue* queue = pQueue.GetPtr();
        void* storage = queue->allocCommandFromPage(sizeof(command),
                                                    reinterpret_cast<Lock*>(&queue->QueueLockStorage));
        if (storage)
            Scaleform_Render_DICommand_PerlinNoise_ctor_DICommand_PerlinNoise(storage, command);
        const DICommand& queuedCommand = command;
        if (queuedCommand.pVTable->GetCPUCaps(&queuedCommand) & DICommand::CPUCaps_Synchronous)
            pQueue->ExecuteCommandsAndWait();
    }
}
}
}
}   // namespace ns_Scaleform_Render_DrawableImage_PerlinNoise

// @f4 0x1422dba10  Scaleform/render/Render_DrawableImage.cpp:960
namespace ns_Scaleform_Render_DrawableImage_Scroll {
extern "C" {
extern void* Scaleform_Render_DICommand_vftable[];
extern void* Scaleform_Render_DICommand_SourceRect_vftable[];
extern void* Scaleform_Render_DICommand_Scroll_vftable[];
bool __fastcall Scaleform_Render_DICommand_ExecuteSWOnAddCommand(const void* cmd, void* img);
void* __fastcall Scaleform_Render_DICommandQueue_allocCommandFromPage(void* queue, size_t size, void* queueField);
void __fastcall Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(void* queue);

}

struct RefCounted {
    virtual void v0() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void GetImageType() = 0;
    virtual void GetFormat() = 0;
    virtual Size GetSize() const = 0;
};

struct Point {
    int32_t x;
    int32_t y;
    __forceinline Point(int32_t a, int32_t b) : x(a), y(b) {}
    __forceinline void SetPoint(int32_t a, int32_t b) { x = a; y = b; }
    __forceinline Point(const Point& o) { SetPoint(o.x, o.y); }
};

struct ContextNotify {
    uint8_t pad00[0x93];
    uint8_t flag93;
};

struct Context {
    uint8_t pad00[0x148];
    ContextNotify* notify;
};

struct DrawableImage : public RefCounted {
    uint8_t pad08[0x34];
    int32_t Width;
    int32_t Height;
    uint8_t pad44[0x0c];
    uint8_t* pCmdQueue;
    uint8_t pad58[0x58];
    Context* pContext;

    template <class C>
    __forceinline void addCommand(const C& cmd) {
        if (pContext && pContext->notify) {
            pContext->notify->flag93 = 1;
        }
        if (!Scaleform_Render_DICommand_ExecuteSWOnAddCommand(&cmd, this)) {
            void* mem = Scaleform_Render_DICommandQueue_allocCommandFromPage(pCmdQueue, sizeof(C), pCmdQueue + 0x70);
            if (mem) {
                new (mem) C(cmd);
            }
            typedef uint8_t (__fastcall *GetCapsFn)(const void*);
            if ((((GetCapsFn)cmd.vtable[3])(&cmd) & 0x10) != 0) {
                Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(pCmdQueue);
            }
        }
    }

    // Queues or executes a Scroll drawable image command offsetting image pixels by (x, y).
    // src: PC_PDB_2019 0x1422dba10
    void Scroll(int32_t x, int32_t y);
};

struct Ptr {
    DrawableImage* p;
    __forceinline Ptr(DrawableImage* o) {
        if (o) o->AddRef();
        p = o;
    }
    __forceinline Ptr(const Ptr& other) {
        if (other.p) other.p->AddRef();
        p = other.p;
    }
    __forceinline ~Ptr() {
        if (p) p->Release();
    }
};

struct DICommand {
    void** vtable;
    Ptr pImage;
    __forceinline DICommand(DrawableImage* img) : vtable(Scaleform_Render_DICommand_vftable), pImage(img) {}
    __forceinline DICommand(const DICommand& o) : vtable(Scaleform_Render_DICommand_vftable), pImage(o.pImage) {}
    __forceinline ~DICommand() { vtable = Scaleform_Render_DICommand_vftable; }
};

struct DICommand_SourceRectBase : public DICommand {
    __forceinline DICommand_SourceRectBase(DrawableImage* img) : DICommand(img) {
        vtable = Scaleform_Render_DICommand_SourceRect_vftable;
    }
    __forceinline DICommand_SourceRectBase(const DICommand_SourceRectBase& o) : DICommand(o) {
        vtable = Scaleform_Render_DICommand_SourceRect_vftable;
    }
};

struct DICommand_SourceRect : public DICommand_SourceRectBase {
    Ptr pSource;
    Rect SourceRect;
    Point DestPoint;
    __forceinline DICommand_SourceRect(DrawableImage* img, DrawableImage* src,
                                           const Rect& r, const Point& pt)
        : DICommand_SourceRectBase(img), pSource(src), SourceRect(r), DestPoint(pt) {}
    __forceinline DICommand_SourceRect(const DICommand_SourceRect& o)
        : DICommand_SourceRectBase(o), pSource(o.pSource), SourceRect(o.SourceRect), DestPoint(o.DestPoint) {}
};

struct DICommand_DerivedBase : public DICommand_SourceRect {
    __forceinline DICommand_DerivedBase(DrawableImage* img, DrawableImage* src,
                                            const Rect& r, const Point& pt)
        : DICommand_SourceRect(img, src, r, pt) {
        vtable = Scaleform_Render_DICommand_Scroll_vftable;
    }
    __forceinline DICommand_DerivedBase(const DICommand_DerivedBase& o)
        : DICommand_SourceRect(o) {
        vtable = Scaleform_Render_DICommand_Scroll_vftable;
    }
};

struct DICommand_Scroll : public DICommand_DerivedBase {
    int32_t X;
    int32_t Y;

    __forceinline DICommand_Scroll(DrawableImage* img, int32_t x, int32_t y)
        : DICommand_DerivedBase(img, img, Rect(0, 0, (int32_t)img->GetSize().Width, (int32_t)img->GetSize().Height), Point(x, y)),
          X(x), Y(y) {}
    __forceinline DICommand_Scroll(const DICommand_Scroll& o)
        : DICommand_DerivedBase(o), X(o.X), Y(o.Y) {}
};

void DrawableImage::Scroll(int32_t x, int32_t y) {
    addCommand(DICommand_Scroll(this, x, y));
}
}   // namespace ns_Scaleform_Render_DrawableImage_Scroll

// @f4 0x1422dbec0  Scaleform/render/Render_DrawableImage.cpp:980
namespace ns_Scaleform_Render_DrawableImage_SetPixels {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: DIChangesRequired (Render/Render_Context.h:839).
// src: PC_PDB_2019 0x1422dbec0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class C>
class AtomicOps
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
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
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
class SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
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
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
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
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
};
template <class T>
class Point
{
};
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
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline Rect(const Size<T> &sz)                         { SetRect(sz); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Size<T> &sz)                       { SetRect(0, 0, sz.Width, sz.Height); }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline bool Intersects(const Rect<T> &r) const;
    inline bool IntersectRect(Rect<T> *pdest, const Rect<T> &r) const;
};
template <class T>
inline bool    Rect<T>::Intersects(const Rect<T> &r) const
{
    if ( (y2>=r.y1)&&(r.y2>=y1) )
        if ( (r.x2>=x1)&&(x2>=r.x1) )
            return 1;
    return 0;
}
template <class T>
inline bool    Rect<T>::IntersectRect(Rect<T> *pdest, const Rect<T> &r) const
{
    if (!Intersects(r)) return 0;
    pdest->x1 = (x1>r.x1) ? x1   : r.x1;
    pdest->x2 = (x2>r.x2) ? r.x2 : x2;
    pdest->y1 = (y1>r.y1) ? y1   : r.y1;
    pdest->y2 = (y2>r.y2) ? r.y2 : y2;
    return 1;
}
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
template <class T>
inline T*  Construct(void *p, const T& source)
{
    return ::new(p) T(source);
}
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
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
class Event : public Waitable, public AcquireInterface
{
};
typedef void* ThreadId;
}
namespace Scaleform { namespace Render {
class ThreadCommandQueue
{
};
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
typedef Size<UInt32> ImageSize;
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
};
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RTHandle
{
    friend class Context;
    struct HandleData : public RefCountBase<HandleData, StatRender_Context_Mem>,
                        public ListNode<HandleData>
    {
    };
};
class Entry
{
protected:
    friend struct EntryListAccessor;
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
};
typedef List2<Entry, EntryListAccessor> EntryList;
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
};
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    Context* pOwnedContext;
public:
    virtual ~ContextCaptureNotify();
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
struct EntryPage : public EntryPageBase
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};
class Context
{
public:
    void    SetDIChangesRequired() { DIChangesRequired = true; }
private:
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool            MultiThreadedUse;
    bool            NextCaptureCalledInFrame;
    bool   CaptureCalled;
    volatile bool   DIChangesRequired;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
};
}}}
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
namespace Scaleform { namespace Render {
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
    friend class DICommandQueue;
public:
    Context*            GetControlContext() const { return pControlContext; }
protected:
    Context*     RContext;
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
};
class DIPixelProvider;
class DrawableImage : public Image, public ListNode<DrawableImage>
{
public:
    bool        SetPixels(const Rect<SInt32>& destRect, DIPixelProvider& provider);
protected:
    template<class C>
    void addCommand(const C& cmd);
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    unsigned           DrawableImageState;
    bool                        Transparent;
    Ptr<DICommandQueue>         pQueue;
    ImageData                   MappedData;
    Ptr<DrawableImage>          pCPUModifiedNext;
    Ptr<DrawableImage>          pGPUModifiedNext;
    Ptr<ImageBase>              pDelegateImage;
    Ptr<DrawableImageContext>   pContext;
};
}}
namespace Scaleform { namespace Render {
enum DICommandType
{
    DICommandType_Map,
    DICommandType_Unmap,
    DICommandType_CreateTexture,
    DICommandType_Clear,
    DICommandType_ApplyFilter,
    DICommandType_Draw,
    DICommandType_CopyChannel,
    DICommandType_CopyPixels,
    DICommandType_ColorTransform,
    DICommandType_Compare,
    DICommandType_FillRect,
    DICommandType_FloodFill,
    DICommandType_GetColorBoundsRect,
    DICommandType_GetPixel32,
    DICommandType_GetPixels,
    DICommandType_Histogram,
    DICommandType_HitTest,
    DICommandType_Merge,
    DICommandType_Noise,
    DICommandType_PaletteMap,
    DICommandType_PerlinNoise,
    DICommandType_PixelDissolve,
    DICommandType_SetPixel32,
    DICommandType_SetPixels,
    DICommandType_Scroll,
    DICommandType_Threshold,
    DICommandType_Count
};
struct DICommand
{
    friend class DICommandSet;
    enum RenderCaps
    {
        RC_CPU           = 0x01,
        RC_GPU           = 0x02,
        RC_GPUPreference = 0x04,
        RC_GPU_NoRT      = 0x08,
        RC_CPU_Return    = 0x10,
        RC_CPU_NoModify  = 0x20,
    };
    DICommand(DrawableImage* image = 0) : pImage(image) { }
    virtual ~DICommand() { }
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    bool             ExecuteSWOnAddCommand(DrawableImage* i) const;
protected:
    Ptr<DrawableImage> pImage;
};
template <class D, class B = DICommand>
struct DICommandImpl : public B
{
    DICommandImpl(DrawableImage* image) : B(image) { }
};
struct DIQueuePage : public ListNode<DIQueuePage>, public NewOverrideBase<Stat_Default_Mem>
{
    enum { BufferSize = 512 - 16 };
};
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
{
public:
    template<class C>
    bool AddCommand_NTS(const C& src)
    {
        typedef char assertion_failed___FILE___298[2*!!(sizeof(C) < DIQueuePage::BufferSize)-1] ;;
        void* buffer = allocCommandFromPage(sizeof(C), &QueueLock);
        if (buffer)
        {
            Construct(buffer, src);
            return true;
        }
        return false;
    }
    template<class C>
    bool AddCommand(const C& src)
    {
        return AddCommand_NTS(src);
    }
    void ExecuteCommandsAndWait();
protected:
    void*           allocCommandFromPage(unsigned size, Lock* locked);
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
};
struct DICommand_SourceRect : public DICommand
{
};
template<class D>
struct DICommand_SourceRectImpl : public DICommand_SourceRect
{
};
struct DICommand_SetPixels : public DICommandImpl<DICommand_SetPixels>
{
    Rect<SInt32>        DestRect;
    DIPixelProvider&    Provider;
    mutable bool*       Result;
    DICommand_SetPixels(DrawableImage* image, Rect<SInt32> destRect, DIPixelProvider& provider, bool* result)
        : DICommandImpl<DICommand_SetPixels>(image), DestRect(destRect), Provider(provider), Result(result)
    {
    }
    virtual DICommandType GetType() const ;
    virtual unsigned GetCPUCaps() const ;
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
template<class C>
void DrawableImage::addCommand(const C& cmd)
{
    if (pContext && pContext->GetControlContext())
        pContext->GetControlContext()->SetDIChangesRequired();
    if (cmd.ExecuteSWOnAddCommand(this))
        return;
    pQueue->AddCommand(cmd);
    if (cmd.GetRenderCaps() & DICommand::RC_CPU_Return)
        pQueue->ExecuteCommandsAndWait();
}
bool DrawableImage::SetPixels(const Rect<SInt32>& inputRect, DIPixelProvider& provider)
{
    Rect<SInt32> destRect;
    if (!Rect<SInt32>(Size<SInt32>(ISize.Width, ISize.Height)).IntersectRect(&destRect, inputRect))
        return false;
    bool result;
    DICommand_SetPixels cmd(this, destRect, provider, &result);
    addCommand(cmd);
    return result;
}
}}
}   // namespace ns_Scaleform_Render_DrawableImage_SetPixels
