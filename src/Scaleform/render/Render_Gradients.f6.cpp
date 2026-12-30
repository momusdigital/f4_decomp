// Functions of Scaleform/render/Render_Gradients in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142367800  Scaleform/render/Render_Gradients.cpp:437
// src: Scaleform GFx 4.3.28, Src/Render/Render_Gradients.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x142367800
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b);
}}
namespace Scaleform {
struct AtomicOpsRawBase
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
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall Alloc(UPInt size)                                       ;
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size)                                     ;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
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
};
class RefCountVImpl : public RefCountImplCore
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
    inline C* GetPtr() const               { return pObject; }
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
typedef Size<UInt32> ImageSize;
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
};
class ImageData
{
public:
    void            GetPlane(unsigned index, ImagePlane* pplane) const;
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
    typedef void (__stdcall *  CopyScanlineFunc)(UByte* pd, const UByte* ps, UPInt size,
                                                  Palette* psrcColorMap, void* arg);
    static void __stdcall  CopyScanlineDefault(UByte* pd, const UByte* ps,
                                                UPInt size, Palette*, void*);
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
class GradientRecord
{
};
enum GradientType
{
    GradientLinear,
    GradientRadial,
    GradientFocalPoint
};
class GradientData : public RefCountBase<GradientData, StatGroup_GFxMovieData+1>
{
public:
    GradientData(GradientType type, UInt16 recordCount = 0, bool linearRgb = 0);
    ~GradientData();
    const GradientData* GetMorphTo() const { return pMorphTo; }
    bool            SetRecordCount(UInt16 count, bool tmpHeap=false);
    UInt16          GetRecordCount() const      { return RecordCount; }
    const GradientRecord* GetRecords() const    { return pRecords; }
    float           GetFocalRatio() const       { return FocalRatio; }
    bool            IsLinearRGB() const         { return LinearRGB; }
    GradientType    GetGradientType() const     { return (GradientType)Type; }
    void            SetLerp(const GradientData* data1, const GradientData* data2, float morphRatio);
private:
    bool                LinearRGB;
    UByte               Type;
    UInt16              RecordCount;
    GradientRecord*     pRecords;
    float               FocalRatio;
    const GradientData* pMorphTo;
};
class PrimitiveFillManager;
class GradientImage : public Image
{
    enum { MaxImageSize = 256 };
public:
    virtual bool            Decode(ImageData* pdest,
                                   CopyScanlineFunc copyScanline = CopyScanlineDefault,
                                   void* arg = 0) const;
private:
    PrimitiveFillManager*   pManager;
    Ptr<GradientData>       pData;
    ImageSize               Size;
    float                   MorphRatio;
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform { namespace Render {
GradientData::GradientData(GradientType type, UInt16 recordCount, bool linearRgb) :
    LinearRGB(linearRgb),
    Type(UByte(type)),
    RecordCount(0),
    pRecords(0),
    FocalRatio(0),
    pMorphTo(0)
{
    SetRecordCount(recordCount);
}
GradientData::~GradientData()
{
    if (pRecords)
        Scaleform::Memory::Free(pRecords);
}
bool GradientData::SetRecordCount(UInt16 count, bool tmpHeap)
{
    if (count == RecordCount)
        return 1;
    GradientRecord* newRecs = tmpHeap ? (GradientRecord*)Scaleform::Memory::Alloc((sizeof(GradientRecord)*count)) :
                                        (GradientRecord*)Scaleform::Memory::AllocAutoHeap((this),(sizeof(GradientRecord)*count));
    if (newRecs == 0)
        return 0;
    if (pRecords)
    {
        unsigned copyCount = Alg::Min(count, RecordCount);
        for (unsigned i=0; i<copyCount; i++)
        {
            newRecs[i] = pRecords[i];
        }
        Scaleform::Memory::Free(pRecords);
    }
    pRecords    = newRecs;
    RecordCount = count;
    return 1;
}
class GradientRamp
{
public:
    enum
    {
        RampSize = 256,
        R=0, G=1, B=2, A=3
    };
    GradientRamp(const GradientRecord* records, unsigned recordCount, float gamma=1);
    void WriteRGBA(unsigned i, UByte* rgba) const
    {
        memcpy(rgba, Ramp + i*4, 4);
    }
    const UByte* GetRampBytes() const { return Ramp; }
private:
    UByte Ramp[RampSize*4];
};
class FocalRadialGradient
{
public:
    void  Init(float r, float fx, float fy);
    float Calculate(float x, float y) const;
private:
    float Radius;
    float FocusX;
    float FocusY;
    float Radius2;
    float Multiplier;
};
inline void FocalRadialGradient::Init(float r, float fx, float fy)
{
    Radius = r;
    FocusX = fx;
    FocusY = fy;
    float fx2 = FocusX * FocusX;
    float fy2 = FocusY * FocusY;
    Radius2   = Radius * Radius;
    float d   = Radius2 - (fx2 + fy2);
    if(d == 0)
    {
        if(FocusX != 0) { if(FocusX < 0) FocusX += 1; else FocusX -= 1; }
        if(FocusY != 0) { if(FocusY < 0) FocusY += 1; else FocusY -= 1; }
        fx2 = FocusX * FocusX;
        fy2 = FocusY * FocusY;
        d   = Radius2 - (fx2 + fy2);
    }
    Multiplier = Radius / d;
}
inline float FocalRadialGradient::Calculate(float x, float y) const
{
    float dx = x - FocusX;
    float dy = y - FocusY;
    float d2 = dx * FocusY - dy * FocusX;
    float d3 = Radius2 * (dx * dx + dy * dy) - d2 * d2;
    return (dx * FocusX + dy * FocusY + sqrtf(fabsf(d3))) * Multiplier;
}
bool GradientImage::Decode(ImageData* pdest, CopyScanlineFunc copyScanline, void* arg) const
{
    ImagePlane  dplane;
    pdest->GetPlane(0, &dplane);
    UByte* dst = dplane.pData;
    UByte  src[4*MaxImageSize];
    if (pData.GetPtr() == 0)
    {
        src[0] = src[1] = src[2] = src[3] = 0;
        copyScanline(dst, src, 4, 0, arg);
        return true;
    }
    const GradientData* data = pData;
    const GradientData* morph = pData->GetMorphTo();
    GradientData tmpData(GradientLinear);
    if (morph)
    {
        tmpData.SetLerp(data, morph, MorphRatio);
        data = &tmpData;
    }
    GradientRamp ramp(data->GetRecords(), data->GetRecordCount(),
                      data->IsLinearRGB() ? 2.17f : 1.0f);
    float center, radius, x, y;
    int   ratio;
    UByte last[4];
    UPInt toLast = dplane.Pitch * (Size.Height-1);
    unsigned i, j, size;
    if (data->GetGradientType() == GradientLinear)
    {
        for (i = 0; i < Size.Height; ++i)
        {
            copyScanline(dst, ramp.GetRampBytes(), 4 * Size.Width, 0, arg);
        }
    }
    else
    {
        ramp.WriteRGBA(255, last);
        for(i = 0; i < Size.Width; ++i)
        {
            memcpy(src + 4*i, last, 4);
        }
        copyScanline(dst,        src, 4 * Size.Width, 0, arg);
        copyScanline(dst+toLast, src, 4 * Size.Width, 0, arg);
        center = Size.Width / 2.0f;
        radius = center - 1;
        size   = Size.Width - 1;
        memcpy(src,                last, 4);
        memcpy(src+Size.Width*4-4, last, 4);
        FocalRadialGradient gr;
        if (data->GetGradientType() == GradientFocalPoint)
        {
            gr.Init(radius, data->GetFocalRatio() * radius, 0);
        }
        dst += dplane.Pitch;
        for (j = 1; j < size; j++)
        {
            if (data->GetGradientType() == GradientRadial)
            {
                for (i = 1; i < size; i++)
                {
                    y = j - center + 0.5f;
                    x = i - center + 0.5f;
                    ratio = (int)floorf((float)sqrt(x * x + y * y) * 256 / radius + 0.5f);
                    if (ratio > 255) ratio = 255;
                    ramp.WriteRGBA(ratio, src + i*4);
                }
            }
            else
            {
                for (i = 1; i < size; i++)
                {
                    y = j - center + 0.5f;
                    x = i - center + 0.5f;
                    ratio = (int)floorf(gr.Calculate(x, y) * 256 / radius + 0.5f);
                    if (ratio > 255) ratio = 255;
                    ramp.WriteRGBA(ratio, src + i*4);
                }
            }
            copyScanline(dst, src, 4 * Size.Width, 0, arg);
            dst += dplane.Pitch;
        }
    }
    return true;
}
}}
