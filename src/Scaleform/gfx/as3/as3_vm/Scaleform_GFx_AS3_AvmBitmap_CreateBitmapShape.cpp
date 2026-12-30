#include "f4_common.h"
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_AvmBitmap.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Value (Kernel/SF_Atomic.h:733), RefCount (Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x1420893d0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
template<class T>
class AtomicValueBase
{
public:
    volatile T  Value;
    inline AtomicValueBase()                  { }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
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
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
    virtual MemoryHeap* GetAllocHeap(const void *thisPtr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 ;
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)              { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info); }
    static MemoryHeap*  __stdcall GetHeapByAddress(const void* p)  { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(p); }
};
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
    volatile int    RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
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
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
       void* operator new(UPInt sz, Scaleform::MemAddressPtr adr) { void *p = Scaleform::Memory::AllocAutoHeap(adr, sz, Scaleform::AllocInfo(StatType,"C:\\Users\\CHAOSEN3\\f4decomp\\ext\\scaleform_gfx_4328\\Src\\Kernel/SF_RefCount.h",219)); return p; }              void operator delete(void *p, Scaleform::MemAddressPtr) ;
    void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { return heap->Alloc(sz); }
    void operator delete(void* p, Scaleform::MemoryHeap*) {}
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
    inline Ptr() : pObject(0)
    { }
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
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
    inline C* GetPtr() const               { return pObject; }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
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
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline T Width() const     { return x2-x1; }
    inline T Height() const    { return y2-y1; }
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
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
     void     SetIdentity();
    inline Matrix2x4&  AppendScaling (T scale);
    inline Matrix2x4&  AppendScaling (T sx, T sy);
     void     EncloseTransform(Rect<T> *pr, const Rect<T>& r) const;
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::AppendScaling (T sx, T sy)
{
    M[0][0] *= sx;
    M[0][1] *= sx;
    M[0][2] *= sx;
    M[0][3] *= sx;
    M[1][0] *= sy;
    M[1][1] *= sy;
    M[1][2] *= sy;
    M[1][3] *= sy;
    return *this;
}
template<typename T>
inline Matrix2x4<T>&      Matrix2x4<T>::AppendScaling (T scale)
{
    return AppendScaling (scale, scale);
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
namespace Scaleform {
class String
{
};
}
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
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask    = 0x0000FFFFu,
        IdType_Bit_TypeMask     = 0x0FFF0000u,
        IdType_Bit_SWF          = 0x00000,
        IdType_Bit_Static       = 0x10000,
        IdType_Bit_Export       = 0x20000,
        IdType_Bit_GenMask      = 0x30000,
        IdType_Bit_TypeShift    = 18,
        InvalidId               = (1 << IdType_Bit_TypeShift) | IdType_Bit_SWF
    };
    inline explicit ResourceId()                              { Id = InvalidId; }
};
class ResourceKey
{
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    Resource()
    {
        RefCount.Value = 1;
        pLib           = 0;
    }
    enum ResourceUse
    {
        Use_None        = 0,
        Use_Bitmap      = 1,
        Use_Gradient    = 2,
        Use_FontTexture = 3,
        Use_SoundSample = 4,
        Use_TypeCode_Mask = 0xFF
    };
    virtual ResourceKey  GetKey()                        ;
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
}}
namespace Scaleform {
enum LogMessageType
{
    LogMessage_Text    = 0x00000,
    LogMessage_Warning = 0x20000,
    LogMessage_Error   = 0x30000,
    LogMessage_Assert  = 0x40000,
    LogMessage_Report  = 0x50000,
    LogMessage_Mask    = 0xF0000
};
enum LogChannel
{
    LogChannel_General  = 0x1000,
    LogChannel_Debug    = 0x2000,
    LogChannel_Render   = 0x3000,
    LogChannel_Script   = 0x4000,
    LogChannel_Parse    = 0x5000,
    LogChannel_Action   = 0x6000,
    LogChannel_Memory   = 0x7000,
    LogChannel_Performance  = 0x8000,
    LogChannel_Mask     = 0xF000,
};
class LogMessageId
{
    int Id;
public:
    LogMessageId(int id = 0) : Id(id) { }
    LogMessageId(const LogMessageId& other) ;
};
enum LogConstants
{
    Log_Message      = LogChannel_General | LogMessage_Text,
    Log_Warning      = LogChannel_General | LogMessage_Warning,
    Log_Error        = LogChannel_General | LogMessage_Error,
    Log_DebugMessage = LogChannel_Debug | LogMessage_Text,
    Log_DebugWarning = LogChannel_Debug | LogMessage_Warning,
    Log_DebugError   = LogChannel_Debug | LogMessage_Error,
    Log_DebugAssert  = LogChannel_Debug | LogMessage_Assert
};
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
namespace GFx {
    class ImageResource;
}
}
namespace Scaleform {
void LogDebugMessage(LogMessageId id, const char* fmt, ...) ;
}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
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
};
class Image;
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
public:
    virtual Image*          CreateSubImage(const ImageRect& rect,
                                           MemoryHeap* pheap = Memory::GetGlobalHeap());
    virtual unsigned        GetUse() const = 0;
    virtual void            SetMatrix(const Matrix2F& mat, MemoryHeap* heap = 0);
    virtual void            GetMatrix(Matrix2F* mat) const;
};
class ImageSource : public ImageBase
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
}}
namespace Scaleform { namespace Render {
class GradientData : public RefCountBase<GradientData, StatGroup_GFxMovieData+1>
{
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class StateBag : private StateData
{
};
}}
namespace Scaleform { namespace Render {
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
}}
namespace Scaleform { namespace Render {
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
    virtual void Release() ;
};
}}
namespace Scaleform { namespace Render {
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
}}
namespace Scaleform { namespace Render {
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
    void StartPath(unsigned leftStyle, unsigned rightStyle, unsigned strokeStyle);
    void MoveTo(float x, float y);
    void LineTo(float x, float y);
    void ClosePath()
    {
        if (LastX != StartX || LastY != StartY)
            LineTo(StartX, StartY);
    }
    void EndPath();
    void EndShape();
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
}}
namespace Scaleform { namespace Render {
struct MorphShapeData : public RefCountBase<MorphShapeData, StatRender_TreeCache_Mem>
{
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    struct DrawLayerType
    {
    };
    ShapeMeshProvider(ShapeDataInterface* shape, ShapeDataInterface* shapeMorph = 0);
private:
    ArrayLH_POD<DrawLayerType>  DrawLayers;
    ArrayLH_POD<unsigned>       FillToStyleTable;
    Ptr<ShapeDataInterface>     pShapeData;
    Ptr<MorphShapeData>         pMorphData;
    RectF                       IdentityBounds;
    bool                        GradientMorph;
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
class ShapeBaseCharacterDef : public GFx::CharacterDef
{
protected:
    Ptr<Render::ShapeMeshProvider>  pShapeMeshProvider;
};
}}
namespace Scaleform {
namespace GFx {
class ImageCreator;
class ImageShapeCharacterDef : public ShapeBaseCharacterDef
{
public:
    ImageShapeCharacterDef(ImageResource* pimage, ImageCreator* imgCreator, bool bilinear);
protected:
    Ptr<ShapeDataInterface>         pShape;
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class UserEventHandler : public State
{
public:
    virtual void HandleEvent(class Movie* pmovie, const class Event& event) = 0;
};
class FileOpenerBase : public State
{
};
class FileOpener : public FileOpenerBase
{
};
}}
namespace Scaleform { namespace Render {
class ImageFileHandlerRegistry
{
};
}}
namespace Scaleform { namespace GFx {
class ImageResource : public Resource
{
protected:
    Render::ImageBase*  pImage;
public:
    inline Render::ImageBase*  GetImage()
    {
        return pImage;
    }
};
}}
namespace Scaleform { namespace GFx {
class ImageCreateInfo
{
public:
    enum CreateType
    {
        Create_Protocol,
        Create_FileImage,
        Create_ExportImage,
        Create_SourceImage
    };
    CreateType      Type;
    MemoryHeap*     pHeap;
    unsigned        Use;
    Resource::ResourceUse RUse;
    Log*            pLog;
    FileOpener*     pFileOpener;
    ImageFileHandlerRegistry* pIFHRegistry;
    Movie*          pMovie;
    ImageCreateInfo(CreateType type, MemoryHeap* heap = 0, unsigned imageUse = Render::ImageUse_Wrap,
                    Resource::ResourceUse resourceUse = Resource::Use_Bitmap)
    : Type(type), pHeap(heap), Use(imageUse), RUse(resourceUse),
      pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0)
    {
    }
};
struct ImageCreateExportInfo : public ImageCreateInfo
{
};
class ImageCreator : public State
{
public:
    virtual Image*  LoadProtocolImage(const ImageCreateInfo& info, const String& url);
    virtual Image*  LoadImageFile(const ImageCreateInfo& info, const String& url);
    virtual Image*  LoadExportedImage(const ImageCreateExportInfo& info, const String& url);
    virtual Image*  CreateImage(const ImageCreateInfo& info, ImageSource* source);
};
}}
namespace Scaleform { namespace Render {
class TreeNode;
class TreeShape
{
public:
    void SetShape(ShapeMeshProvider* p);
};
}}

namespace Scaleform { namespace GFx {
class StateBagV
{
public:
    virtual ~StateBagV();
    virtual void Slot1();
    virtual void Slot2();
    virtual State* GetStateAddRef(int state) const;
};

class MovieImplBase
{
public:
    virtual ~MovieImplBase();
    uint8_t pad_08[0x08];
};

class MovieImpl : public MovieImplBase, public StateBagV
{
public:
    Ptr<ImageCreator> GetImageCreator() const
    {
        return *reinterpret_cast<ImageCreator*>(GetStateAddRef(14));
    }
    MemoryHeap* GetMovieHeap() const { return pHeap; }

    uint8_t pad_18[0x28];
    MemoryHeap* pHeap;
};
}}

namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl_display {
class DisplayObject
{
};
class Bitmap : public DisplayObject
{
public:
    uint8_t pad_00[0x7c];
    bool Smoothing;
};
}}

class AvmBitmap
{
public:
    MovieImpl* GetMovieImpl() const { return *reinterpret_cast<MovieImpl* const*>(reinterpret_cast<const uint8_t*>(pDispObj) + 0x10); }
    Instances::fl_display::DisplayObject* GetAS3Obj() const
    {
        union
        {
            UPInt v;
            Instances::fl_display::DisplayObject* p;
        } u;
        u.p = (pAS3RawPtr) ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
        if (u.v & 1)
            u.v -= 1;
        return u.p;
    }
    Instances::fl_display::Bitmap* GetAS3Bitmap() const
    {
        return static_cast<Instances::fl_display::Bitmap*>(GetAS3Obj());
    }

    bool CreateBitmapShape() const;

    uint8_t pad_00[0x20];
    void* pDispObj;
    uint8_t pad_28[0x20];
    Ptr<Render::TreeNode> pRenNode;
    uint8_t pad_50[0x48];
    Ptr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;
    uint8_t pad_a8[0x28];
    Ptr<ImageResource> pImage;
};

bool AvmBitmap::CreateBitmapShape() const
{
    Render::TreeShape* tshp = reinterpret_cast<Render::TreeShape*>(pRenNode.GetPtr());
    MemoryHeap* renderHeap = Memory::GetHeapByAddress(tshp);
    Ptr<Render::ShapeDataFloat> shapeData = *new(renderHeap) Render::ShapeDataFloat();
    Render::FillStyleType fill;
    fill.Color = 0;
    fill.pFill = *new(renderHeap) Render::ComplexFill();
    if (pImage)
    {
        Ptr<Render::Image> img;
        if (pImage->GetImage()->GetImageType() != Render::ImageBase::Type_ImageBase)
            img = static_cast<Render::Image*>(pImage->GetImage());
        else
        {
            ImageCreator* imgCreator = GetMovieImpl()->GetImageCreator();
            if (imgCreator)
            {
                ImageCreateInfo cinfo(ImageCreateInfo::Create_SourceImage, GetMovieImpl()->GetMovieHeap());
                img = *imgCreator->CreateImage(cinfo, static_cast<Render::ImageSource*>(pImage->GetImage()));
            }
            else
            {
                LogDebugMessage(Log_Warning, "Image is not created: can't find ImageCreator.");
                return false;
            }
        }
        fill.pFill->pImage = img;
        if (!img)
        {
            LogDebugMessage(Log_Warning, "Image is not created.");
            return false;
        }
        fill.pFill->ImageMatrix.SetIdentity();
        fill.pFill->ImageMatrix.AppendScaling(0.05f);
        fill.pFill->FillMode.Fill = (Render::Wrap_Clamp | Render::Sample_Point);
        if (GetAS3Obj())
        {
            Instances::fl_display::Bitmap* as3bmp = GetAS3Bitmap();
            if (as3bmp->Smoothing)
                fill.pFill->FillMode.Fill = (Render::Wrap_Clamp | Render::Sample_Linear);
        }
        else
            fill.pFill->FillMode.Fill = (Render::Wrap_Clamp | Render::Sample_Linear);

        Render::ImageRect imgR = img->GetRect();
        Render::Matrix2F m;
        img->GetMatrix(&m);
        Render::RectF r;
        m.EncloseTransform(&r, Render::RectF(float(imgR.x1), float(imgR.y1), float(imgR.x2), float(imgR.y2)));

        shapeData->AddFillStyle(fill);
        shapeData->StartPath(1, 0, 0);
        shapeData->MoveTo(0, 0);
        shapeData->LineTo(float(PixelsToTwips(r.Width())), 0);
        shapeData->LineTo(float(PixelsToTwips(r.Width())), float(PixelsToTwips(r.Height())));
        shapeData->LineTo(0, float(PixelsToTwips(r.Height())));
        shapeData->ClosePath();
        shapeData->EndPath();
        shapeData->EndShape();
        Ptr<Render::ShapeMeshProvider> pr = *new(renderHeap) Render::ShapeMeshProvider(shapeData);
        tshp->SetShape(pr);
    }
    else
    {
        shapeData->StartPath(0, 0, 0);
        shapeData->MoveTo(0, 0);
        shapeData->LineTo(1, 1);
        shapeData->ClosePath();
        shapeData->EndPath();
        shapeData->EndShape();
        Ptr<Render::ShapeMeshProvider> pr = *new(renderHeap) Render::ShapeMeshProvider(shapeData);
        tshp->SetShape(pr);
    }
    return true;
}
}}}
