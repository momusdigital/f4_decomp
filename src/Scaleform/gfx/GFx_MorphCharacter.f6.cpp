// Functions of Scaleform/gfx/GFx_MorphCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14231fef0  Scaleform/gfx/GFx_MorphCharacter.cpp:398
namespace ns_Scaleform_GFx_MorphCharacterDef_DefPointTestLocal {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MorphCharacter.cpp, MorphCharacterDef::DefPointTestLocal
// src: PC_PDB_2019 0x14231fef0

namespace Scaleform {

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Release();
    void Scaleform_RefCountImpl_Release();
};

template<class C>
class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
    const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
        pObject = &src;
        return *this;
    }
};

namespace Render {

template<class T> class Point { public: T x, y; };

template<class T> class RectData { public: T x1, y1, x2, y2; };
template<> class RectData<float> { public: __declspec(align(16)) float x1; float y1, x2, y2; };

template<class T> class Rect : public RectData<T>
{
public:
    using RectData<T>::x1; using RectData<T>::y1; using RectData<T>::x2; using RectData<T>::y2;
    Rect() { SetRect(0, 0, 0, 0); }
    Rect(const Rect<T>& rc) { SetRect(rc); }
    const Rect<T>& operator = (const Rect<T>& r) { SetRect(r); return *this; }
    void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    void SetRect(const Rect<T>& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    bool Contains(const Point<T>& pt) const { return ((pt.x <= x2) && (pt.x >= x1) && (pt.y <= y2) && (pt.y >= y1)); }
};
typedef Rect<float> RectF;
typedef Point<float> PointF;

template<class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];
    Matrix2x4()
    {
        M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
        M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0;
    }
};
typedef Matrix2x4<float> Matrix2F;

struct Scale9GridInfo : public RefCountVImpl
{
public:
    RectF AdjustBounds(const RectF& bounds) const;
};

struct StrokeGenerator;
struct ToleranceParams;

class MeshProviderBase0
{
public:
    virtual ~MeshProviderBase0();
    int RefCount;
};

class MeshProvider
{
public:
    virtual ~MeshProvider();
    virtual void AddRef();
    virtual void Release();
    virtual bool GetData();
    virtual void OnEvict();
    virtual RectF GetIdentityBounds() const;
    virtual RectF GetBounds(const Matrix2F& m) const;
    virtual RectF GetCorrectBounds(const Matrix2F& m, float morphRatio,
                                   StrokeGenerator* gen, const ToleranceParams* tol) const;
};

class ShapeMeshProvider : public MeshProviderBase0, public MeshProvider
{
public:
    bool HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                      StrokeGenerator* gen, const ToleranceParams* tol, Scale9GridInfo* s9g) const;
};

}

namespace GFx {

class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v0a(); virtual void v0b(); virtual void v0c();
    virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10();
    virtual float GetRatio() const;
    char pad[0x6a - 8];
    unsigned short Flags;
    bool DoesScale9GridExist() const { return (Flags & 1) != 0; }
    Render::Scale9GridInfo* CreateScale9Grid() const;
};

class ShapeBaseCharacterDef
{
public:
    virtual ~ShapeBaseCharacterDef();
    char pad[0x20 - 8];
    Ptr<Render::ShapeMeshProvider> pShapeMeshProvider;
};

class MorphCharacterDef : public ShapeBaseCharacterDef
{
public:
    virtual bool DefPointTestLocal(const Render::PointF& pt, bool testShape, const DisplayObjectBase* pinst) const;
};

bool MorphCharacterDef::DefPointTestLocal(const Render::PointF& pt, bool testShape, const DisplayObjectBase* pinst) const
{
    Ptr<Render::Scale9GridInfo> s9g;

    if (pinst && pinst->DoesScale9GridExist())
    {
        s9g = *pinst->CreateScale9Grid();
    }

    if (!testShape)
    {
        Render::RectF bnd = pShapeMeshProvider->GetCorrectBounds(Render::Matrix2F(), 0, 0, 0);

        if (s9g.GetPtr())
            bnd = s9g->AdjustBounds(bnd);
        return bnd.Contains(pt);
    }
    else
    {
        return pShapeMeshProvider->HitTestShape(Render::Matrix2F(), pt.x, pt.y, pinst->GetRatio(), 0, 0, s9g.GetPtr());
    }
}

}}
}   // namespace ns_Scaleform_GFx_MorphCharacterDef_DefPointTestLocal

// @f4 0x142320e30  Scaleform/gfx/GFx_MorphCharacter.cpp:42
namespace ns_Scaleform_GFx_MorphCharacterDef_ReadMorphFillStyle {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MorphCharacter.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on operator= (Kernel/SF_RefCount.h:442), operator= (Kernel/SF_RefCount.h:450), ReadU16 (GFx/GFx_Stream.h:93).
// src: PC_PDB_2019 0x142320e30
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef long                SInt32;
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
class Stat
{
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
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall Alloc(UPInt size)                                       { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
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
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    void* operator new(UPInt sz) { void *p = Scaleform::Memory::Alloc((sz)); return p; }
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
    __forceinline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    __forceinline const Ptr<C>& operator = (C *psrc)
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
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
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
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
    inline Matrix2x4    GetInverse() const;
     Matrix2x4&  Prepend       (const Matrix2x4& m);
    inline Matrix2x4&  AppendScaling (T scale);
    inline Matrix2x4&  AppendScaling (T sx, T sy);
    inline Matrix2x4&  AppendTranslation (T sx, T sy);
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
inline Matrix2x4<T>       Matrix2x4<T>::GetInverse() const
{
    Matrix2x4<T> m;
    m.SetInverse( *this );
    return m;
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
template<typename T>
Matrix2x4<T>&  Matrix2x4<T>::Prepend(const Matrix2x4<T>& m)
{
    Matrix2x4<T> t = *this;
    M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
    M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
    M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
    M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
    M[0][2] = M[1][2] = 0;
    M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
    M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
    return *this;
}
template<typename T>
void    Matrix2x4<T>::SetInverse(const Matrix2x4& m)
{
    T   det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0.0f)
    {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    }
    else
    {
        T   invDet = 1.0f / det;
        M[0][0] =  m.M[1][1] * invDet;
        M[1][1] =  m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;
        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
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
    inline UInt32          ToColor32       () const                 { return Raw; }
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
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
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringDH : public String
{
    MemoryHeap* pHeap;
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
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    inline explicit ResourceId(UInt32 resId)                  { Id = resId; }
    inline ResourceId(const ResourceId &src)               { Id = src.Id; }
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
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
    void        Release();
    virtual ~Resource();
    enum ResourceType
    {
        RT_CharacterDef_Bit = 0x0080,
        RT_None             = 0,
        RT_Image,
        RT_Font,
        RT_MovieDef,
        RT_SoundSample,
        RT_MovieDataDef     = RT_CharacterDef_Bit | 0,
        RT_ButtonDef,
        RT_TextDef,
        RT_EditTextDef,
        RT_SpriteDef,
        RT_ShapeDef,
        RT_VideoDef,
        RT_TypeCode_Mask    = 0xFF00,
        RT_TypeCode_Shift   = 8
    };
    virtual ResourceKey  GetKey()                        ;
    virtual unsigned        GetResourceTypeCode() const  ;
    inline ResourceType    GetResourceType() const
    {
        return (ResourceType)
            ((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
    }
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class ExecuteTag;
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
class TimelineIODef : public TimelineDef
{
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
    class File;
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform {
void LogDebugMessage(LogMessageId id, const char* fmt, ...) ;
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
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
class GradientRecord
{
public:
    UByte   Ratio;
    Color   ColorV;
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
    void            SetFocalRatio(float ratio)  { FocalRatio = ratio; }
    GradientRecord& At(unsigned index)
    {
        return pRecords[index];
    }
private:
    UInt16              RecordCount;
    GradientRecord*     pRecords;
    float               FocalRatio;
    const GradientData* pMorphTo;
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
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
class ShapeBaseCharacterDef : public GFx::CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
enum TagType
{
    Tag_End                      = 0,
    Tag_EndFrame                 = 1,
    Tag_DefineShape              = 2,
    Tag_PlaceObject              = 4,
    Tag_RemoveObject             = 5,
    Tag_DefineBitsJpeg           = 6,
    Tag_ButtonCharacter          = 7,
    Tag_JpegTables               = 8,
    Tag_SetBackgroundColor       = 9,
    Tag_DefineFont               = 10,
    Tag_DefineText               = 11,
    Tag_DoAction                 = 12,
    Tag_DefineFontInfo           = 13,
    Tag_DefineSound              = 14,
    Tag_StartSound               = 15,
    Tag_ButtonSound              = 17,
    Tag_SoundStreamHead          = 18,
    Tag_SoundStreamBlock         = 19,
    Tag_DefineBitsLossless       = 20,
    Tag_DefineBitsJpeg2          = 21,
    Tag_DefineShape2             = 22,
    Tag_Protect                  = 24,
    Tag_PlaceObject2             = 26,
    Tag_RemoveObject2            = 28,
    Tag_DefineShape3             = 32,
    Tag_DefineText2              = 33,
    Tag_DefineEditText           = 37,
    Tag_ButtonCharacter2         = 34,
    Tag_DefineBitsJpeg3          = 35,
    Tag_DefineBitsLossless2      = 36,
    Tag_Sprite                   = 39,
    Tag_FrameLabel               = 43,
    Tag_SoundStreamHead2         = 45,
    Tag_DefineShapeMorph         = 46,
    Tag_DefineFont2              = 48,
    Tag_Export                   = 56,
    Tag_Import                   = 57,
    Tag_DoInitAction             = 59,
    Tag_DefineVideoStream        = 60,
    Tag_DefineFontInfo2          = 62,
    Tag_DebugID					 = 63,
    Tag_SetTabIndex              = 66,
    Tag_FileAttributes           = 69,
    Tag_PlaceObject3             = 70,
    Tag_Import2                  = 71,
    Tag_CSMTextSettings          = 74,
    Tag_DefineFont3              = 75,
    Tag_SymbolClass              = 76,
    Tag_Metadata                 = 77,
    Tag_DefineScale9Grid         = 78,
    Tag_DoAbc                    = 82,
    Tag_DefineShape4             = 83,
    Tag_DefineShapeMorph2        = 84,
    Tag_DefineSceneAndFrameLabelData = 86,
    Tag_DefineBinaryData         = 87,
    Tag_DefineFontName           = 88,
    Tag_StartSound2              = 89,
    Tag_DefineBitsJpeg4          = 90,
    Tag_DefineFont4              = 91,
    Tag_SWF_TagTableEnd,
    Tag_ExporterInfo             = 1000,
    Tag_FontTextureInfo          = 1002,
    Tag_DefineExternalGradient   = 1003,
    Tag_DefineGradientMap        = 1004,
    Tag_DefineCompactedFont      = 1005,
    Tag_DefineExternalSound      = 1006,
    Tag_DefineExternalStreamSound = 1007,
    Tag_DefineSubImage           = 1008,
    Tag_DefineExternalImage      = 1009,
    Tag_GFX_TagTableEnd,
    Tag_GFX_TagTableBegin        = 1000,
};
}}
namespace Scaleform {
namespace GFx {
enum FillType
{
    Fill_Solid              = 0x00,
    Fill_LinearGradient     = 0x10,
    Fill_RadialGradient     = 0x12,
    Fill_FocalPointGradient = 0x13,
    Fill_TiledSmoothImage   = 0x40,
    Fill_ClippedSmoothImage = 0x41,
    Fill_TiledImage         = 0x42,
    Fill_ClippedImage       = 0x43,
    Fill_Gradient_TestBit   = 0x10,
    Fill_Image_TestBit      = 0x40,
};
}}
namespace Scaleform { namespace GFx {
class MorphCharacterDef : public ShapeBaseCharacterDef
{
private:
    void            ReadMorphFillStyle(LoadProcess* p, TagType tagType, FillStyleType& fs1, FillStyleType& fs2,
                                       bool* needResolve);
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class URLBuilder : public State
{
public:
    friend class LoadStates;
};
class ParseControl : public State
{
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
public:
    inline void LogParse(const char* pfmt, ...) const ;
};
}}
namespace Scaleform {
namespace GFx {
class Stream : public LogBase<Stream>
{
public:
    void            Align()  { UnusedBits = 0; }
    inline UByte   ReadU8();
    __forceinline UInt16  ReadU16();
    inline SInt16  ReadS16();
    void            ReadMatrix(Render::Matrix2F *pm);
    void            ReadRgba(Color *pc);
    void    LogParseClass(Color color) { (color); }
private:
    Log*            pLog;
    ParseControl*   pParseControl;
    unsigned        ParseFlags;
    Ptr<File>       pInput;
    UByte           CurrentByte;
    UByte           UnusedBits;
    StringDH        FileName;
    enum {
        Stream_TagStackSize = 2,
        Stream_BufferSize   = 512,
    };
    int             TagStack[Stream_TagStackSize];
    unsigned        TagStackEntryCount;
    unsigned        Pos;
    unsigned        DataSize;
    unsigned        FilePos;
    bool            ResyncFile;
    UByte*          pBuffer;
    unsigned        BufferSize;
    UByte           BuiltinBuffer[Stream_BufferSize];
    inline bool  EnsureBufferSize1();
    inline bool  EnsureBufferSize(int size);
    bool            PopulateBuffer(int size);
    bool            PopulateBuffer1();
};
bool    Stream::EnsureBufferSize1()
{
    Align();
    if (((int)DataSize-(int)Pos) < 1)
        return PopulateBuffer1();
    return true;
}
bool    Stream::EnsureBufferSize(int size)
{
    Align();
    if (((int)DataSize-(int)Pos) < size)
        return PopulateBuffer(size);
    return true;
}
UByte       Stream::ReadU8()
{
    EnsureBufferSize1();
    return pBuffer[Pos++];
}
UInt16      Stream::ReadU16()
{
    EnsureBufferSize(sizeof(UInt16));
    UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos+1]<<8));
    Pos += sizeof(UInt16);
    return val;
}
SInt16      Stream::ReadS16()
{
    return (SInt16) ReadU16();
}
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };
protected:
    HandleType  HType;
    union
    {
        unsigned    BindIndex;
        Resource*   pResource;
    };
public:
    ResourceHandle()
    {
        HType       = RH_Pointer;
        pResource   = 0;
    }
    ~ResourceHandle()
    {
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
    }
    inline bool         IsIndex() const         { return (HType == RH_Index); }
    inline unsigned     GetBindIndex() const    { ((void)0); return BindIndex; }
    inline Resource*    GetResourcePtr() const { return (HType == RH_Pointer) ? pResource : 0; }
};
template<class C>
class ResourcePtr : public ResourceHandle
{
};
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
{
public:
    enum TaskType
    {
        Type_Computation    = 0x00010000,
        Type_IO             = 0x00020000,
        Type_Mask           = 0x00FF0000,
    };
    enum TaskId
    {
        Id_Unknown          = Type_Computation | 1,
        Id_MovieDecoding    = Type_Computation | 2,
        Id_MovieDataLoad    = Type_IO | 1,
        Id_MovieImageLoad   = Type_IO | 2,
        Id_MovieBind        = Type_IO | 3,
    };
protected:
    TaskId               ThisTaskId;
};
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    UInt32              FileLength;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
struct SWFProcessInfo
{
    GFx::Stream      Stream;
    UInt32           FileStartPos;
    MovieHeaderData  Header;
    UInt16           FileAttributes;
};
class LoaderTask : public Task
{
protected:
    Ptr<LoadStates>         pLoadStates;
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
namespace Scaleform { namespace Render {
namespace JPEG {
struct ExtraData : public RefCountBase<ExtraData, Stat_Default_Mem>
{
};
struct TablesHeader : public ExtraData
{
};
}}}
namespace Scaleform {
namespace GFx {
struct TempBindData;
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    };
    class LoadTaskData : public LoadTaskDataBase
    {
    public:
        bool                GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
    };
};
class MovieDefImpl : public MovieDef
{
public:
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        friend class MovieBindProcess;
    };
};
}}
namespace Scaleform {
namespace GFx {
class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    typedef MovieDataDef::LoadTaskData LoadTaskData;
private:
    unsigned                ParseFlags;
    Ptr<MovieBindProcess>   pBindProcess;
    Ptr<LoadTaskData>       pLoadData;
    MovieDataDef*           pDataDef_Unsafe;
    SWFProcessInfo          ProcessInfo;
    Ptr<Render::JPEG::TablesHeader> pJpegTables;
    unsigned                LoadFlags;
    TempBindData*           pTempBindData;
    unsigned                ImportDataCount;
    unsigned                ResourceDataCount;
    unsigned                FontDataCount;
    ImportData*          pImportDataLast;
    ImportData*          pImportData;
    ResourceDataNode*    pResourceData;
    ResourceDataNode*    pResourceDataLast;
    FontDataUseNode*     pFontData;
    FontDataUseNode*     pFontDataLast;
    enum LoadStateType
    {
        LS_LoadingRoot      = 0,
        LS_LoadingSprite    = 1,
        LS_LoadState_Count
    };
    LoadStateType           LoadState;
    TimelineIODef*           pTimelineDef;
    typedef ArrayConstPolicy<32, 16, false> SizePolicyType;
    typedef Array<ExecuteTag*, Stat_Default_Mem, SizePolicyType> ExecuteTagArrayType;
    ExecuteTagArrayType     FrameTags[LS_LoadState_Count];
    ExecuteTagArrayType     InitActionTags;
    unsigned                ASInitActionTagsNum;
    Stream*                 pAltStream;
public:
    inline  Stream* GetStream()          { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
    inline UInt8    ReadU8()                { return GetStream()->ReadU8(); }
    void            ReadRgbaTag(Color *pc, TagType tagType);
    inline bool         GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
    {
        return pLoadData->GetResourceHandle(phandle, rid);
    }
};
}}
namespace Scaleform { namespace GFx {
void    MorphCharacterDef::ReadMorphFillStyle(LoadProcess* p, TagType tagType,
                                              FillStyleType& fs1, FillStyleType& fs2,
                                              bool* needResolve)
{
    Stream* in = p->GetStream();
    UInt8 type = in->ReadU8();
    in->LogParse("morph fill style type = 0x%X\n", type);
    if (type == Fill_Solid)
    {
        Color c1, c2;
        in->ReadRgba(&c1);
        in->ReadRgba(&c2);
        fs1.Color = c1.ToColor32();
        fs2.Color = c2.ToColor32();
        in->LogParse("morph fill style begin color: ");
        in->LogParseClass(c1);
        in->LogParse("morph fill style end color: ");
        in->LogParseClass(c2);
    }
    else if (type & Fill_Gradient_TestBit)
    {
        Matrix2F imageMatrix1, imageMatrix2;
        in->ReadMatrix(&imageMatrix1);
        in->ReadMatrix(&imageMatrix2);
        Matrix2F textureMatrix1, textureMatrix2;
        if (type == Fill_LinearGradient)
        {
            textureMatrix1.AppendScaling(1.0f / 32768.F);
            textureMatrix1.AppendTranslation(0.5F, 0.F);
            textureMatrix2.AppendScaling(1.0f / 32768.F);
            textureMatrix2.AppendTranslation(0.5F, 0.F);
        }
        else
        {
            textureMatrix1.AppendScaling(1.0f / 32768.F);
            textureMatrix1.AppendTranslation(0.5F, 0.5F);
            textureMatrix2.AppendScaling(1.0f / 32768.F);
            textureMatrix2.AppendTranslation(0.5F, 0.5F);
        }
        textureMatrix1.Prepend(imageMatrix1.GetInverse());
        textureMatrix2.Prepend(imageMatrix2.GetInverse());
        UByte  numGradients = in->ReadU8();
        bool   linearRGB    = 0;
        if ((tagType == Tag_DefineShapeMorph2) ||
            (type == Fill_FocalPointGradient))
        {
            if (numGradients & 0x10)
                linearRGB = 1;
            numGradients &= 0xF;
        }
        fs1.pFill = *new ComplexFill();
        fs2.pFill = *new ComplexFill();
        GradientType gradType;
        switch (type)
        {
        case Fill_LinearGradient: gradType = GradientLinear; break;
        case Fill_RadialGradient: gradType = GradientRadial; break;
        case Fill_FocalPointGradient: gradType = GradientFocalPoint; break;
        default: gradType = GradientLinear; ((void)0);
        }
        fs1.pFill->pGradient = *new GradientData(gradType, numGradients, linearRGB);
        fs2.pFill->pGradient = *new GradientData(gradType, numGradients, linearRGB);
        for (unsigned i = 0; i < numGradients; i++)
        {
            UInt8 ratio = p->ReadU8();
            Color color;
            p->ReadRgbaTag(&color, tagType);
            fs1.pFill->pGradient->At(i).ColorV = color;
            fs1.pFill->pGradient->At(i).Ratio  = ratio;
            ratio = p->ReadU8();
            p->ReadRgbaTag(&color, tagType);
            fs2.pFill->pGradient->At(i).ColorV = color;
            fs2.pFill->pGradient->At(i).Ratio  = ratio;
        }
        in->LogParse("morph fsr: numGradients = %d\n", numGradients);
        if (type == Fill_FocalPointGradient)
        {
            fs1.pFill->pGradient->SetFocalRatio((float) (in->ReadS16()) / 256.0f);
            fs2.pFill->pGradient->SetFocalRatio((float) (in->ReadS16()) / 256.0f);
        }
        fs1.pFill->ImageMatrix = textureMatrix1;
        fs2.pFill->ImageMatrix = textureMatrix2;
    }
    else if (type & Fill_Image_TestBit)
    {
        int bitmapCharId = in->ReadU16();
        in->LogParse("morph fsr BitmapChar = %d\n", bitmapCharId);
        Matrix2F imageMatrix1, imageMatrix2;
        in->ReadMatrix(&imageMatrix1);
        in->ReadMatrix(&imageMatrix2);
        ResourcePtr<ImageResource> imageRes;
        Matrix2F textureMatrix1(imageMatrix1.GetInverse());
        Matrix2F textureMatrix2(imageMatrix2.GetInverse());
        fs1.pFill = *new ComplexFill();
        fs1.pFill->ImageMatrix = textureMatrix1;
        switch( type )
        {
        case Fill_TiledImage:           fs1.pFill->FillMode.Fill = ( Wrap_Repeat | Sample_Point ); break;
        case Fill_TiledSmoothImage:     fs1.pFill->FillMode.Fill = ( Wrap_Repeat | Sample_Linear ); break;
        case Fill_ClippedImage:         fs1.pFill->FillMode.Fill = ( Wrap_Clamp | Sample_Point ); break;
        case Fill_ClippedSmoothImage:   fs1.pFill->FillMode.Fill = ( Wrap_Clamp | Sample_Linear ); break;
        }
        fs2.pFill = *new ComplexFill();
        fs2.pFill->ImageMatrix = textureMatrix2;
        fs2.pFill->FillMode.Fill = fs1.pFill->FillMode.Fill;
        if (!p->GetResourceHandle(&imageRes, ResourceId(bitmapCharId)) || !imageRes.GetResourcePtr())
        {
            fs1.Color = fs2.Color = 0xFFA7DD39;
            if (imageRes.IsIndex())
            {
                fs1.pFill->BindIndex = imageRes.GetBindIndex();
                fs2.pFill->BindIndex = imageRes.GetBindIndex();
                *needResolve = true;
            }
            else
            {
                fs1.pFill = fs2.pFill = 0;
                if (bitmapCharId != 0xFFFF)
                {
                    LogDebugMessage(Log_Warning, "An image with resource id %d is not found in resource table.",
                        bitmapCharId);
                }
            }
        }
        else
        {
            if (imageRes.GetResourcePtr() && imageRes.GetResourcePtr()->GetResourceType() == Resource::RT_Image)
            {
                Image* pimage = static_cast<Image*>(static_cast<ImageResource*>(imageRes.GetResourcePtr())->GetImage());
                fs1.pFill->pImage = pimage;
                fs2.pFill->pImage = pimage;
            }
        }
    }
}
}}
}   // namespace ns_Scaleform_GFx_MorphCharacterDef_ReadMorphFillStyle
