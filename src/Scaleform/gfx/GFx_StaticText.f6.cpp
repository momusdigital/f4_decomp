// Functions of Scaleform/gfx/GFx_StaticText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1422fd690  Scaleform/gfx/GFx_StaticText.cpp:244
namespace ns_Scaleform_GFx_StaticTextCharacter_ctor {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_StaticText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70), ResourceCount (GFx/GFx_ResourceHandle.h:222), pResources (GFx/GFx_ResourceHandle.h:223), Frozen (GFx/GFx_ResourceHandle.h:232).
// src: PC_PDB_2019 0x1422fd690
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
    typedef double  Double;
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
template <typename T> inline int     IRound(const T a)
    { return (a > 0.0) ? (int)(a + 0.5) : (int)(a - 0.5); }
template <typename T>   inline const T Abs(const T v)
    { return (v>=0) ? v : -v; }
}}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
public:
    T  Value;
    inline operator T() const { return Value; }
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
    CRITICAL_SECTION cs;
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
    enum MemReportType
    {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed
    };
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
class   WeakPtrProxy;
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
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    void* operator new(UPInt sz) { void *p = Scaleform::Memory::Alloc(sz); return p; }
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
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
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
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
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
    inline C* GetPtr() const               { return pObject; }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline Point(const Point<T> &pt)   { SetPoint(pt); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline Point<T>& Offset(T x2, T y2)          { x+=x2; y+=y2; return *this; }
    inline const Point<T>& operator -= (const Point<T> &pt)  { return Offset(-pt.x, -pt.y); }
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    enum NoInitType { NoInit };
    inline Rect(NoInitType)                                { }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline Point<T> TopLeft() const       { return Point<T>(x1, y1); }
    inline Rect<T>& ExpandToPoint(const Point<T> &pt)    { return ExpandToPoint(pt.x, pt.y); }
    inline Rect<T>& ExpandToPoint(T x, T y);
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
};
// src: Scaleform GFx 4.3.28 Src/Render/Render_Types2D.h:634 (Rect<T>::ExpandToPoint)
template <class T>
inline Rect<T>& Rect<T>::ExpandToPoint(T x, T y)
{
    x1 = Alg::Min<T>(x1, x);
    y1 = Alg::Min<T>(y1, y);
    x2 = Alg::Max<T>(x2, x);
    y2 = Alg::Max<T>(y2, y);
    return *this;
}
typedef Point<float> PointF;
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
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
    inline Matrix2x4&      Invert();
     void     EncloseTransform(Rect<T> *pr, const Rect<T>& r) const;
    Rect<T>            EncloseTransform(const Rect<T>& r) const;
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
inline Matrix2x4<T>&      Matrix2x4<T>::Invert()
{
    SetInverse( Matrix2x4<T>(*this) );
    return *this;
}
template<typename T>
inline Rect<T>  Matrix2x4<T>::EncloseTransform(const Rect<T>& r) const
{
    Rect<T> d(Rect<T>::NoInit);
    EncloseTransform(&d, r);
    return d;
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
        UByte   Blue;
        UByte   Green;
        UByte   Red;
        UByte   Alpha;
    };
    // src: Scaleform GFx 4.3.28 Src/Render/Render_Color.h (Color: Rgb32 Channels / UInt32 Raw)
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
    inline Color()                                                            { }
    inline Color(const Color &c)                                              { SetColor(c); }
    inline void            SetColor(const Color &c)                            { Raw = c.Raw; }
    inline UInt32          ToColor32       () const                 { return Raw; }
    inline void            SetRGB (UByte r, UByte g, UByte b);
    inline void            SetRGBA(UByte r, UByte g, UByte b, UByte a);
    inline void            SetAlpha(UByte a)       { Channels.Alpha = a; }
    inline void            SetRed  (UByte r)       { Channels.Red   = r; }
    inline void            SetGreen(UByte g)       { Channels.Green = g; }
    inline void            SetBlue (UByte b)       { Channels.Blue  = b; }
};
inline void        Color::SetRGB(UByte r, UByte g, UByte b)
{
    SetRed(r);
    SetGreen(g);
    SetBlue(b);
}
inline void        Color::SetRGBA(UByte r, UByte g, UByte b, UByte a)
{
    SetRGB(r, g, b);
    SetAlpha(a);
}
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
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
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
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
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
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    // src: Scaleform GFx 4.3.28 Src/Kernel/SF_String.h (String: pData / HeapTypeBits)
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    // src: Scaleform GFx 4.3.28 Src/Kernel/SF_String.h (DataDescUnion)
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    const char* ToCStr() const          { return GetData()->Data; }
    static int __stdcall   CompareNoCase(const char* a, const char* b);
};
class StringLH : public String
{
public:
    StringLH();
    StringLH(const char* data);
};
}
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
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
    template <typename T>
    class Matrix4x4;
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
template <typename T> T TwipsToPixels(T x) ;
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
template <typename T>
int RoundTwips(T v)
{
    return Alg::IRound(v);
}
}}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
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
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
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
    void        AddRef();
    void        Release();
    virtual ResourceKey  GetKey()                        ;
};
class ResourceReport
{
public:
    virtual ~ResourceReport() ;
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
public:
    inline void LogError(const char* fmt, ...);
    inline void LogWarning(const char* fmt, ...);
};
}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
public:
    inline void         Release()     ;
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class Image;
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform { namespace Render {
struct BlurFilterParams
{
    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];
    BlurFilterParams()
        : Mode(0), Passes(1), BlurX(100), BlurY(100), Offset(0,0), Strength(1)
    {
        Colors[0].SetRGBA(0,0,0,0xFF);
        Colors[1].SetRGBA(0,0,0,0);
    }
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceBinding;
using namespace Render;
}}
namespace Scaleform { namespace Render {
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
public:
    enum FontFlags
    {
        FF_Italic               = 0x0001,
        FF_Bold                 = 0x0002,
        FF_BoldItalic           = FF_Bold | FF_Italic,
        FF_Style_Mask           = FF_BoldItalic,
        FF_DeviceFont           = 0x0010,
        FF_NativeHinting        = 0x0020,
        FF_NotResolved          = 0x0040,
        FF_RasterOnly           = 0x0080,
        FF_CodePage_Mask        = 0x0300,
        FF_CodePage_Unicode     = 0x0000,
        FF_CodePage_Ansi        = 0x0100,
        FF_CodePage_ShiftJis    = 0x0200,
        FF_CreateFont_Mask     = FF_Style_Mask | FF_CodePage_Mask,
        FF_GlyphShapesStripped  = 0x1000,
        FF_HasLayout            = 0x2000,
        FF_WideCodes            = 0x4000,
        FF_PixelAligned         = 0x8000,
        FF_DistanceFieldAlpha   = 0x10000
    };
    virtual const char* GetName() const = 0;
    float       GetDescent() const  { return Descent; }
    bool        HasLayout() const           { return (Flags & FF_HasLayout) != 0; }
protected:
    float    Ascent;
    float    Descent;
    float    Leading;
    unsigned Flags;
};
}}
namespace Scaleform {
namespace GFx {
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
public:
    Ptr<Log>                    GetLog() const;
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
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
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
    // src: Scaleform GFx 4.3.28 Src/GFx/GFx_ResourceHandle.h (ResourceHandle: BindIndex / pResource)
    union
    {
        unsigned    BindIndex;
        Resource*   pResource;
    };
public:
    inline bool         IsIndex() const         { return (HType == RH_Index); }
    inline unsigned     GetBindIndex() const    { ((void)0); return BindIndex; }
    inline Resource*    GetResourcePtr() const { return (HType == RH_Pointer) ? pResource : 0; }
};
template<class C>
class ResourcePtr : public ResourceHandle
{
};
struct ResourceBindData
{
    Ptr<Resource>       pResource;
    ResourceBinding*    pBinding;
    ResourceBindData()
    {
        pBinding = 0;
    }
};
class ResourceBinding
{
    friend class MovieDefImpl;
private:
    MemoryHeap*                     pHeap;
    volatile unsigned               ResourceCount;
    ResourceBindData* volatile      pResources;
    mutable Lock                    ResourceLock;
    volatile bool                   Frozen;
public:
    void            GetResourceData_Locked(ResourceBindData *pdata, unsigned index) const;
    inline void     GetResourceData(ResourceBindData *pdata, unsigned index) const
    {
        if (Frozen && (index < ResourceCount))
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }
    ResourceBindData    GetResourceData(const ResourceHandle &h)
    {
        ResourceBindData bd;
        if (h.IsIndex())
            GetResourceData(&bd, h.GetBindIndex());
        else
        {
            bd.pBinding = this;
            bd.pResource= h.GetResourcePtr();
        }
        return bd;
    }
};
}}
namespace Scaleform {
namespace GFx {
class FontResource : public Resource
{
public:
    Font*               GetFont()    const { return pFont; }
private:
    Ptr<Font>               pFont;
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
public:
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    // src: Scaleform GFx 4.3.28 Src/GFx/GFx_DisplayObject.h (DisplayObjectBase: pParent / pParentChar)
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt16                  ClipDepth;
};
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
public:
    inline void              Release(unsigned flags=0);
};
class DisplayObject : public DisplayObjectBase
{
protected:
    mutable Ptr<CharacterHandle>    pNameHandle;
    // src: Scaleform GFx 4.3.28 Src/GFx/GFx_DisplayObject.h (DisplayObject: pMaskCharacter / pMaskOwner)
    union
    {
        DisplayObject*              pMaskCharacter;
        DisplayObject*              pMaskOwner;
    };
    struct ScrollRectInfo : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    ScrollRectInfo*                 pScrollRect;
    UInt16                          Flags;
public:
    DisplayObject(ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id);
};
}}
namespace Scaleform {
namespace GFx {
class StaticTextRecord : public NewOverrideBase<StatMD_CharDefs_Mem>
{
public:
    class GlyphEntry
    {
    public:
        unsigned    GlyphIndex;
        float   GlyphAdvance;
    };
    ArrayLH<GlyphEntry, StatMD_CharDefs_Mem>  Glyphs;
    ResourcePtr<FontResource>   pFont;
    Color                       ColorV;
    Render::PointF              Offset;
    float                       TextHeight;
    UInt16                      FontId;
};
class StaticTextRecordList
{
public:
    ArrayLH<StaticTextRecord*, StatMD_CharDefs_Mem> Records;
    unsigned GetSize() const
    {
        return (unsigned)Records.GetSize();
    }
};
class StaticTextDef : public CharacterDef
{
public:
    RectF                   TextRect;
    Matrix2F                MatrixPriv;
    StaticTextRecordList    TextRecords;
    enum
    {
        Flags_AAReadability       = 0x01,
        Flags_HasInstances        = 0x02
    };
    UByte                   Flags;
    void SetHasInstances(bool v = true) { (v) ? Flags |= Flags_HasInstances : Flags &= (~Flags_HasInstances); }
    bool HasInstances() const           { return (Flags & Flags_HasInstances) != 0; }
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
protected:
    friend class FontManagerBase;
    FontManagerBase*    pFontManager;
    unsigned            OverridenFontFlags;
    StringLH            FontName;
    float               FontScaleFactor;
    Ptr<Font>           pFont;
public:
    FontHandle(FontManagerBase *pmanager, Font* pfont,
               const char* pfontName = 0, unsigned overridenFontFlags = 0)
        : pFontManager(pmanager), OverridenFontFlags(overridenFontFlags),
          FontScaleFactor(1.0f), pFont(pfont)
    {
        if (pfontName && (String::CompareNoCase(pfont->GetName(), pfontName) != 0))
            FontName = pfontName;
    }
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class Highlighter : public NewOverrideBase<StatRender_Text_Mem>
{
};
}}}
namespace Scaleform { namespace Render { namespace Text {
struct TextFilter : public RefCountBaseNTS<TextFilter, StatRender_Text_Mem>
{
    float            BlurX, BlurY;
    float            BlurStrength;
    BlurFilterParams ShadowParams;
    unsigned         ShadowFlags;
    float            ShadowAngle, ShadowDistance;
    TextFilter()
    {
        SetDefaultShadow();
    }
    void SetDefaultShadow();
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    unsigned    HScrollOffset;
    enum
    {
        Flag_InvalidCache       = 0x01,
        Flag_BatchHasUnderline  = 0x02,
        Flag_StaticText         = 0x04,
        Flag_Readability        = 0x08,
        Flag_CheckPreciseScale  = 0x10,
        Flag_NoClipping         = 0x20
    };
    UInt8    Flags;
    void SetStaticText()            { Flags |= Flag_StaticText; }
};
class LineBuffer
{
public:
    enum LineType
    {
        Line8,
        Line32
    };
    class GlyphEntry
    {
    protected:
        UInt16  Index;
        UInt16  Advance;
        UInt16  LenAndFontSize;
        enum
        {
            Mask_Length     = 0xF,
            Shift_Length    = 12,
            Mask_FontSize   = 0xFFF,
            Shift_FontSize  = 0,
            Flags_NextFormat    = 0x4000,
            Flags_FmtHasFont    = 0x2000,
            Flags_FmtHasColor   = 0x1000,
            Flags_FmtHasImage   = 0x0800,
            Flags_Underline     = 0x0400,
            Flags_InvisibleChar = 0x0200,
            Flags_NewLineChar   = 0x0100,
            Flags_Url           = 0x0080,
            Flags_NegAdvance    = 0x0040,
            Flags_FractionalFontSize = 0x0010,
            Flags_WordWrapSeparator  = 0x0008,
            Flags_ComposStrGlyph = 0x0004,
            Flags_SpaceChar      = 0x0002
        };
        UInt16  Flags;
        void SetNegAdvance()      { Flags |= Flags_NegAdvance; }
        void ClearNegAdvance()    { Flags &= ~Flags_NegAdvance; }
    public:
        void Init() { Index = 0; Advance = 0; LenAndFontSize = 0; Flags = 0; }
        void SetIndex(unsigned index)
        {
            Index = (UInt16)index;
        }
        void SetLength(unsigned len)
        {
            LenAndFontSize = (UInt16)
                ((LenAndFontSize & (~(Mask_Length << Shift_Length))) |
                 ((len & Mask_Length) << Shift_Length));
        }
        void SetFontSize(unsigned fs)
        {
            LenAndFontSize = (UInt16)
                ((LenAndFontSize & (~(Mask_FontSize << Shift_FontSize))) |
                 ((fs & Mask_FontSize) << Shift_FontSize));
        }
        void SetFontSize(float fs)
        {
            if (fs < 256.f)
            {
                unsigned fxpSize = (unsigned)(fs * 16.f);
                if (fxpSize & 0xF)
                {
                    Flags |= Flags_FractionalFontSize;
                    SetFontSize((unsigned)fxpSize);
                    return;
                }
            }
            Flags &= ~Flags_FractionalFontSize;
            SetFontSize((unsigned)fs);
        }
        void SetNextFormat()       { Flags |= Flags_NextFormat; }
        void SetFmtHasFont()       { Flags |= Flags_FmtHasFont; }
        void SetFmtHasColor()       { Flags |= Flags_FmtHasColor; }
        void SetAdvance(int v)
        {
            if (v >= 0)
            {
                Advance = (UInt16)v;
                ClearNegAdvance();
            }
            else
            {
                Advance = (UInt16)Alg::Abs(v);
                SetNegAdvance();
            }
        }
    };
    // src: Scaleform GFx 4.3.28 Src/Render/Text/Text_LineBuffer.h (FormatDataEntry)
    union FormatDataEntry
    {
        FontHandle*             pFont;
        ImageDesc*              pImage;
        UInt32                  ColorV;
    };
    class GlyphInserter
    {
        GlyphEntry*         pGlyphs;
        FormatDataEntry*    pNextFormatData;
        unsigned            GlyphIndex;
        unsigned            GlyphsCount;
        unsigned            FormatDataIndex;
    public:
        GlyphInserter(GlyphEntry* pglyphs, unsigned glyphsCount, FormatDataEntry* pfmtData) :
            pGlyphs(pglyphs), pNextFormatData(pfmtData),
            GlyphIndex(0), GlyphsCount(glyphsCount), FormatDataIndex(0)
        {}
        bool IsFinished() const { return !pGlyphs || GlyphIndex >= GlyphsCount; }
        void operator++()
        {
            if (!IsFinished())
            {
                ++GlyphIndex;
            }
        }
        GlyphEntry& GetGlyph()
        {
            GlyphEntry& pg = pGlyphs[GlyphIndex];
            pg.Init();
            return pg;
        }
        void AddFont(FontHandle* pfont)
        {
            pGlyphs[GlyphIndex].SetNextFormat();
            pGlyphs[GlyphIndex].SetFmtHasFont();
            pNextFormatData[FormatDataIndex++].pFont = pfont;
            pfont->AddRef();
        }
        void AddColor(Color color)
        {
            pGlyphs[GlyphIndex].SetNextFormat();
            pGlyphs[GlyphIndex].SetFmtHasColor();
            pNextFormatData[FormatDataIndex++].ColorV = color.ToColor32();
        }
    };
    struct LineData32
    {
        UInt32                  GlyphsCount;
        UInt32                  TextPos;
        SInt32                  OffsetX, OffsetY;
        UInt32                  Width, Height;
        UInt32                  ParagraphId;
        UInt32                  TextLength;
        UInt16                  ParagraphModId;
        UInt16                  BaseLineOffset;
        SInt16                  Leading;
        static unsigned GetLineStructSize()
        {
            struct _a { UInt32 b; UInt16 a; };
            return sizeof(LineData32) - (sizeof(_a) - (sizeof(UInt32) + sizeof(UInt16)));
        }
        void     SetTextPos(unsigned tp)    { TextPos = tp; }
        GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((UByte*)this) + GetLineStructSize()); }
        void SetTextLength(unsigned len)
        {
            TextLength = (UInt32)len;
        }
        void  SetBaseLineOffset(float baseLine) { BaseLineOffset = (UInt16)baseLine; }
        void SetDimensions(int w, int h)
        {
            Width = UInt32(w);
            Height = UInt32(h);
        }
        int  GetWidth() const  { return int(Width);  }
        int  GetHeight() const { return int(Height); }
        void    SetOffset(int x, int y) { OffsetX = x; OffsetY = y; }
        int  GetOffsetX() const { return OffsetX; }
        int  GetOffsetY() const { return OffsetY; }
    };
    struct LineData8
    {
        UInt32  ParagraphId;
        UInt32  TextPosAndLength;
        SInt32  OffsetX, OffsetY;
        UInt16  Width, Height;
        UInt16  ParagraphModId;
        UInt16  BaseLineOffset;
        UInt8   GlyphsCount;
        enum
        {
            Mask_TextPos = 0xFFFFFFu,
            Shift_TextPos = 0,
            Mask_TextLength = 0xFF,
            Shift_TextLength = 24
        };
        static unsigned GetLineStructSize()
        {
            struct _a { UInt32 b; UInt16 a; };
            return sizeof(LineData8) - (sizeof(_a) - (sizeof(UInt32) + sizeof(UInt16)));
        }
        void SetTextPos(unsigned tp)
        {
            TextPosAndLength =
                (TextPosAndLength & (~(Mask_TextPos << Shift_TextPos))) |
                ((tp & Mask_TextPos) << Shift_TextPos);
        }
        GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((UByte*)this) + GetLineStructSize()); }
        void SetTextLength(unsigned len)
        {
            TextPosAndLength =
                (TextPosAndLength & (~(unsigned(Mask_TextLength) << Shift_TextLength))) |
                ((len & Mask_TextLength) << Shift_TextLength);
        }
        void  SetBaseLineOffset(float baseLine) { BaseLineOffset = (UInt16)baseLine; }
        void SetDimensions(int w, int h)
        {
            Width = UInt16(w);
            Height = UInt16(h);
        }
        int  GetWidth() const  { return int(Width);  }
        int  GetHeight() const { return int(Height); }
        void SetOffset(int x, int y)
        {
            OffsetX = x; OffsetY = y;
        }
        int  GetOffsetX() const { return OffsetX; }
        int  GetOffsetY() const { return OffsetY; }
    };
    class Line
    {
        UInt32 MemSize;
        enum Flags
        {
            Flags_Data8         = 0x80000000u,
            Flags_Initialized   = 0x40000000u,
            Flags_RightToLeft   = 0x20000000u,
            Mask_MemSize        = 0x07FFFFFFu,
            Shift_MemSize       = 0,
            Mask_Alignment      = 0x3,
            Shift_Alignment     = 27
        };
        // src: Scaleform GFx 4.3.28 Src/Render/Text/Text_LineBuffer.h:627 (Line: Data32 / Data8)
        union
        {
            LineData32  Data32;
            LineData8   Data8;
        };
    public:
        inline bool IsData8() const  { return (MemSize & Flags_Data8) != 0; }
        void     SetTextPos(unsigned tp) { (IsData8()) ? Data8.SetTextPos(tp) : Data32.SetTextPos(tp); }
        GlyphEntry* GetGlyphs() const { return (IsData8()) ? Data8.GetGlyphs() : Data32.GetGlyphs(); }
        FormatDataEntry* GetFormatData() const;
        void SetTextLength(unsigned len) { (IsData8()) ? Data8.SetTextLength(len) : Data32.SetTextLength(len); }
        void  SetBaseLineOffset(float baseLine) { (IsData8()) ? Data8.SetBaseLineOffset(baseLine) : Data32.SetBaseLineOffset(baseLine); }
        void SetDimensions(int w, int h)   { (IsData8()) ? Data8.SetDimensions(w, h) : Data32.SetDimensions(w, h); }
        int  GetWidth() const  { return (IsData8()) ? Data8.GetWidth() : Data32.GetWidth(); }
        int  GetHeight() const { return (IsData8()) ? Data8.GetHeight() : Data32.GetHeight(); }
        void SetOffset(int x, int y) { (IsData8()) ? Data8.SetOffset(x, y) : Data32.SetOffset(x, y); }
        int  GetOffsetX() const { return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
        int  GetOffsetY() const { return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY(); }
    };
public:
    LineBuffer();
    void     SetVisibleRect(const RectF& bnd) { Geom.VisibleRect = bnd; }
    Line*           InsertNewLine(unsigned lineIdx, unsigned glyphCount, unsigned formatDataElementsCount, LineType lineType);
    void SetStaticText()            { Geom.SetStaticText(); }
public:
    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;
    class TextLineAllocator
    {
    public:
    } LineAllocator;
};
}}}
namespace Scaleform {
namespace GFx {
using Render::Text::TextFilter;
class StaticTextCharacter : public DisplayObject
{
    Ptr<StaticTextDef>  pDef;
    Matrix2F            OrigMatrix;
public:
    typedef Render::Text::LineBuffer    LineBuffer;
    LineBuffer      TextGlyphRecords;
    TextFilter      Filter;
    class HighlightDesc : public NewOverrideBase<StatMV_Text_Mem>
    {
    public:
    } *pHighlight;
    UInt8                   Flags;
    StaticTextCharacter(StaticTextDef* pdef, MovieDefImpl *pbindingDefImpl,
        ASMovieRootBase* pasRoot, InteractiveObject* parent, ResourceId id);
protected:
    void                            RecreateVisibleTextLayout();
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
    int                 Version;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
public:
    struct Symbol
    {
        String   SymbolName;
        int      CharacterId;
        unsigned BindIndex;
    };
    ArrayLH<Symbol> Imports;
    StringLH        SourceUrl;
    unsigned        Frame;
    AtomicPtr<ImportData> pNext;
};
struct FrameBindData
{
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    ResourceKey         mResourceKey;
    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };
    MovieDataType       MovieType;
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
        AtomicPtr<ImportData>       pImports;
    };
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
        MemoryHeap*         pHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
        UByte*              pMetadata;
        unsigned            MetadataSize;
        MovieLoadState      LoadState;
        unsigned            LoadingFrame;
        bool       LoadingCanceled;
        unsigned            TagCount;
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData      BindData;
    public:
        ImportData*         GetFirstImport() const          { return BindData.pImports; }
    };
    Ptr<LoadTaskData>  pData;
    ImportData*         GetFirstImport() const   { return pData->GetFirstImport(); }
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        friend class MovieDefImpl;
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
        MovieDefImpl*               pDefImpl_Unsafe;
        unsigned                    LoadFlags;
	    GFx::ResourceBinding        ResourceBinding;
    public:
        MovieDataDef*       GetDataDef() const { return pDataDef; }
    };
    Ptr<BindTaskData>  pBindData;
    MovieDataDef*       GetDataDef() const          { return pBindData->GetDataDef(); }
    ResourceBinding&        GetResourceBinding()       { return pBindData->ResourceBinding; }
};
}}
namespace Scaleform { namespace GFx {
class FontHandle : public Render::Text::FontHandle
{
public:
    Ptr<MovieDef>   pSourceMovieDef;
    FontHandle(Render::Text::FontManagerBase *pmanager, Font *pfont,
               const char* pfontName = 0, unsigned overridenFontFlags = 0,
               MovieDef* pdefImpl = 0)
        : Render::Text::FontHandle(pmanager, pfont, pfontName, overridenFontFlags),
          pSourceMovieDef(pdefImpl)
    {
    }
};
}}
namespace Scaleform {
namespace GFx {
StaticTextCharacter::StaticTextCharacter(StaticTextDef* pdef,
                                         MovieDefImpl *pbindingDefImpl,
                                         ASMovieRootBase* pasRoot,
                                         InteractiveObject* parent,
                                         ResourceId id)
 : DisplayObject(pasRoot, parent, id), pDef(pdef), pHighlight(0), Flags(0)
{
    Matrix invm = pdef->MatrixPriv;
    invm.Invert();
    RectF r = invm.EncloseTransform(pdef->TextRect);
    unsigned glyphAccum = 0;
    r.ExpandToPoint(Render::PointF(0,0));
    for (unsigned i = 0, n = pdef->TextRecords.GetSize(); i < n; ++i)
    {
        const StaticTextRecord* prec = pdef->TextRecords.Records[i];
        ResourceBindData fontData = pbindingDefImpl->GetResourceBinding().GetResourceData(prec->pFont);
        FontResource* pfont = (FontResource*)fontData.pResource.GetPtr();
        if (!pfont)
        {
            Log* plog = pbindingDefImpl->GetLog();
            if (plog)
                plog->LogError("Text style with undefined font; FontId = %d", prec->FontId);
            return;
        }
        if (!pdef->HasInstances())
        {
            MovieDataDef* pdataDef = pbindingDefImpl->GetDataDef();
            ImportData* pimport = pdataDef->GetFirstImport();
            for(; pimport != 0; pimport = pimport->pNext)
            {
                for (unsigned j = 0; j<pimport->Imports.GetSize(); j++)
                {
                    if (pimport->Imports[j].BindIndex == prec->pFont.GetBindIndex())
                    {
                        Log* plog = pbindingDefImpl->GetLog();
                        if (plog)
                            plog->LogWarning("Static text uses imported font! FontId = %d, import name = %s",
                            prec->FontId, pimport->Imports[j].SymbolName.ToCStr());
                    }
                }
            }
        }
        Ptr<FontHandle> pfontHandle = *new FontHandle(0, pfont->GetFont());
        LineBuffer::Line* pline;
        unsigned glyphsCount = (unsigned)prec->Glyphs.GetSize();
        if (glyphsCount <= 255 && !pfont->GetFont()->HasLayout())
        {
            pline = TextGlyphRecords.InsertNewLine(i, glyphsCount, 2, LineBuffer::Line8);
        }
        else
        {
            pline = TextGlyphRecords.InsertNewLine(i, glyphsCount, 2, LineBuffer::Line32);
        }
        pline->SetTextPos(glyphAccum);
        glyphAccum += glyphsCount;
        Render::PointF offset = prec->Offset;
        float lineHeight = prec->TextHeight;
        if (pfont->GetFont()->HasLayout())
        {
            Double fontScale = prec->TextHeight / 1024;
            offset.y -= prec->TextHeight;
            offset -= r.TopLeft();
            float baseLine = prec->TextHeight;
            pline->SetBaseLineOffset(baseLine);
            lineHeight = float(prec->TextHeight + pfont->GetFont()->GetDescent()* fontScale);
        }
        else
        {
            offset -= r.TopLeft();
            lineHeight = 0;
        }
        pline->SetOffset(Render::RoundTwips(offset.x), Render::RoundTwips(offset.y));
        pline->SetDimensions(0, 0);
        LineBuffer::GlyphInserter gins(pline->GetGlyphs(), glyphsCount, pline->GetFormatData());
        int  advanceAccum = 0;
        for (unsigned i = 0; i < glyphsCount; ++i, ++gins)
        {
            LineBuffer::GlyphEntry& glyph = gins.GetGlyph();
            glyph.SetLength(1);
            glyph.SetIndex(prec->Glyphs[i].GlyphIndex);
            glyph.SetAdvance((int)prec->Glyphs[i].GlyphAdvance);
            advanceAccum += (int)prec->Glyphs[i].GlyphAdvance;
            glyph.SetFontSize((float)TwipsToPixels(prec->TextHeight));
            if (i == 0)
            {
                gins.AddFont(pfontHandle);
                gins.AddColor(prec->ColorV);
            }
        }
        if (pfont->GetFont()->HasLayout())
        {
            pline->SetDimensions(Alg::Max(0, advanceAccum), Alg::IRound(lineHeight));
            pline->SetTextLength(glyphsCount);
            r.ExpandToPoint(Render::PointF(float(pline->GetOffsetX() + pline->GetWidth()),
                                    float(pline->GetOffsetY() + pline->GetHeight())));
        }
    }
    TextGlyphRecords.SetVisibleRect(r);
    TextGlyphRecords.SetStaticText();
    Filter.SetDefaultShadow();
    pdef->SetHasInstances();
    RecreateVisibleTextLayout();
}
}}
}   // namespace ns_Scaleform_GFx_StaticTextCharacter_ctor

// @f4 0x1423016b0  Scaleform/gfx/GFx_StaticText.cpp:491
namespace ns_Scaleform_GFx_StaticTextSnapshotData_Visit {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_StaticText.cpp, StaticTextSnapshotData::Visit
// src: PC_PDB_2019 0x1423016b0

extern "C" float atan2f(float, float);
extern "C" float cosf(float);
extern "C" float sinf(float);

namespace Scaleform {

typedef size_t       UPInt;
typedef unsigned int UInt32;
typedef unsigned short UInt16;
typedef unsigned char UByte;

class RefCountNTSImpl {
public:
    void Release() const;
};
class RefCountVImpl {
public:
    void Release();
};

class Color {
public:
    UInt32 Raw;
    Color() {}
    Color(UInt32 c) { Raw = c; }
    Color(const Color& c) { Raw = c.Raw; }
    Color& operator=(const Color& c) { Raw = c.Raw; return *this; }
};

template<class T> class Ptr {
public:
    T* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

namespace Render {

template<class T> class __declspec(align(16)) Rect {
public:
    T c[4];
    enum NoInitType { NoInit };
    Rect() { c[0] = 0; c[1] = 0; c[2] = 0; c[3] = 0; }
    Rect(NoInitType) {}
    Rect(const Rect<T>& r) { c[0] = r.c[0]; c[1] = r.c[1]; c[2] = r.c[2]; c[3] = r.c[3]; }
    Rect<T>& operator=(const Rect<T>& r) { c[0] = r.c[0]; c[1] = r.c[1]; c[2] = r.c[2]; c[3] = r.c[3]; return *this; }
};
typedef Rect<float> RectF;

template<class T> class Matrix2x4;
template<class T> class __declspec(align(16)) Matrix2x4Data {
public:
    T M[2][4];
};

template<class T> class Matrix2x4 : public Matrix2x4Data<T> {
public:
    Matrix2x4() { SetIdentity(); }
    Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }
    void SetIdentity()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
    void SetMatrix(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
    Matrix2x4& operator=(const Matrix2x4& m) { SetMatrix(m); return *this; }
    Matrix2x4& Append(const Matrix2x4& m);
    T GetRotation() const { return (T)atan2f(M[1][0], M[0][0]); }
    void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const;
    Matrix2x4& AppendRotation(T radians) { return Append(Rotation(radians)); }
    Matrix2x4& AppendTranslation(T dx, T dy) { M[0][3] += dx; M[1][3] += dy; return *this; }
    void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }
    Rect<T> EncloseTransform(const Rect<T>& r) const
    {
        Rect<T> d(Rect<T>::NoInit);
        EncloseTransform(&d, r);
        return d;
    }
    static Matrix2x4 Rotation(T radians)
    {
        Matrix2x4 m;
        T c = cosf(radians);
        T s = sinf(radians);
        m.M[0][0] = c;  m.M[0][1] = -s; m.M[0][2] = 0; m.M[0][3] = 0;
        m.M[1][0] = s;  m.M[1][1] = c;  m.M[1][2] = 0; m.M[1][3] = 0;
        return m;
    }
};
typedef Matrix2x4<float> Matrix2F;

class Font {
public:
    virtual ~Font();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool GetGlyphBounds(unsigned glyphIndex, RectF* prect) const;   // +0x38
};

namespace Text {

class Highlighter;

struct HighlightInfo {
    unsigned BackgroundColor;
    unsigned TextColor;
    unsigned UnderlineColor;
    UByte    Flags;
    HighlightInfo() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }
};

struct HighlightDesc {
    UPInt         StartPos;
    UPInt         Length;
    ptrdiff_t     Offset;
    UPInt         AdjStartPos;
    UPInt         GlyphNum;
    unsigned      Id;
    HighlightInfo Info;
    HighlightDesc() : StartPos((UPInt)-1), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0), Id(0) {}
};

class HighlighterPosIterator {
    const Highlighter* pManager;
    UPInt              CurAdjStartPos;
    UPInt              NumGlyphs;
    HighlightDesc      CurDesc;
public:
    HighlighterPosIterator() { CurAdjStartPos = NumGlyphs = 0; }
};

class FontHandle : public RefCountVImpl {
public:
    char    pad[0x30];
    Font*   pFont;
    Font* GetFont() const { return pFont; }
};
class ImageDesc : public RefCountNTSImpl {
};

class LineBuffer
{
public:
    class GlyphEntry
    {
        UInt16 Index;
        UInt16 Advance;
        UInt16 LenAndFontSize;
        UInt16 Flags;
    public:
        unsigned GetIndex() const { return (Index < 65535) ? Index : ~0u; }
        float GetFontSize() const
        {
            unsigned fsz = LenAndFontSize & 0xFFF;
            if (!(Flags & 0x10))
                return float(fsz);
            return float(fsz) / 16.f;
        }
        bool IsNegAdvance() const { return (Flags & 0x40) != 0; }
        int GetAdvance() const { return (!IsNegAdvance()) ? Advance : -(int)(Advance); }
    };

    union FormatDataEntry
    {
        void*    pFont;
        unsigned ColorV;
    };

    class GlyphIterator
    {
        GlyphEntry*             pGlyphs;
        GlyphEntry*             pEndGlyphs;
        FormatDataEntry*        pNextFormatData;
        HighlighterPosIterator  HighlighterIter;
        UInt32                  ColorV, OrigColor, UnderlineColor, SelectionColor;
        Ptr<FontHandle>         pFontHandle;
        Ptr<ImageDesc>          pImage;
        unsigned                UnderlineStyle;
        unsigned                Delta;

        void UpdateDesc();
    public:
        GlyphIterator(void* pglyphs, unsigned glyphsCount, FormatDataEntry* pfmtData) :
            ColorV(0), OrigColor(0), UnderlineColor(0), SelectionColor(0), UnderlineStyle(0),
            Delta(0)
        {
            pGlyphs         = reinterpret_cast<GlyphEntry*>(pglyphs);
            pEndGlyphs      = pGlyphs + glyphsCount;
            pNextFormatData = pfmtData;
            UpdateDesc();
        }

        bool         IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }
        void         operator++();
        Font*        GetFont() const { return (pFontHandle) ? pFontHandle->GetFont() : 0; }
        Color        GetColor() const { return Color(ColorV); }
        GlyphEntry&  GetGlyph() const { return *pGlyphs; }
    };

    struct LineData32
    {
        UInt32 GlyphsCount;
        UInt32 TextPos;
        int    OffsetX, OffsetY;
        UInt32 Width, Height;
        UInt32 ParagraphId;
        UInt32 TextLength;
        UInt16 ParagraphModId;
        UInt16 BaseLineOffset;
        short  Leading;
        int GetOffsetX() const { return OffsetX; }
        int GetOffsetY() const { return OffsetY; }
        int GetLeading() const { return int(Leading); }
        unsigned GetNumGlyphs() const { return GlyphsCount; }
        static unsigned GetLineStructSize() { return 38; }
        GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((UByte*)this) + GetLineStructSize()); }
    };
    struct LineData8
    {
        UInt32 ParagraphId;
        UInt32 TextPosAndLength;
        int    OffsetX, OffsetY;
        UInt16 Width, Height;
        UInt16 ParagraphModId;
        UInt16 BaseLineOffset;
        UByte  GlyphsCount;
        signed char Leading;
        int GetOffsetX() const { return OffsetX; }
        int GetOffsetY() const { return OffsetY; }
        int GetLeading() const { return int(Leading); }
        unsigned GetNumGlyphs() const { return GlyphsCount; }
        static unsigned GetLineStructSize() { return 26; }
        GlyphEntry* GetGlyphs() const { return reinterpret_cast<GlyphEntry*>(((UByte*)this) + GetLineStructSize()); }
    };

    class Line
    {
        UInt32 MemSize;
        union
        {
            LineData32 Data32;
            LineData8  Data8;
        };
    public:
        bool IsData8() const { return (MemSize & 0x80000000u) != 0; }
        int GetOffsetX() const { return (IsData8()) ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
        int GetOffsetY() const { return (IsData8()) ? Data8.GetOffsetY() : Data32.GetOffsetY(); }
        int GetLeading() const { return (IsData8()) ? Data8.GetLeading() : Data32.GetLeading(); }
        unsigned GetNumGlyphs() const { return (IsData8()) ? Data8.GetNumGlyphs() : Data32.GetNumGlyphs(); }
        GlyphEntry* GetGlyphs() const { return (IsData8()) ? Data8.GetGlyphs() : Data32.GetGlyphs(); }
        FormatDataEntry* GetFormatData() const;
        GlyphIterator Begin() const { return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData()); }
    };

    class Iterator
    {
        friend class LineBuffer;
        LineBuffer* pLineBuffer;
        const Highlighter* pHighlight;
        unsigned    CurrentPos;
        float       YOffset;
        bool        StaticText;
        Iterator(LineBuffer& lb) :
            pLineBuffer(&lb), pHighlight(0), CurrentPos(0), YOffset(0), StaticText(false) {}
    public:
        bool IsFinished() const
        {
            return !pLineBuffer || CurrentPos >= pLineBuffer->LinesSize || (int)CurrentPos < 0;
        }
        Iterator& operator++()
        {
            if (CurrentPos < pLineBuffer->LinesSize)
                ++CurrentPos;
            return *this;
        }
        Line& operator*() const { return *pLineBuffer->pLines[CurrentPos]; }
    };

    Line**  pLines;
    UPInt   LinesSize;

    Iterator Begin() { return Iterator(*this); }
};

} // Text
} // Render

namespace GFx {

class StaticTextCharacter
{
public:
    virtual ~StaticTextCharacter();
    virtual void v1();
    virtual const Render::Matrix2F& GetMatrix() const;   // +0x10
    char pad[0xb8];
    Render::Text::LineBuffer TextGlyphRecords;           // +0xc0
};

class StaticTextSnapshotData
{
public:
    struct CharRef
    {
        StaticTextCharacter* pChar;
        UPInt                CharCount;
    };

    class GlyphVisitor
    {
    public:
        virtual ~GlyphVisitor();
        virtual void OnVisit();
        Render::Matrix2F                   Matrix;
        Render::RectF                      Corners;
        Render::Text::LineBuffer::GlyphEntry* pGlyph;
        Render::Font*                      pFont;
        UPInt                              RunIdx;
        float                              Height;
        Color                              ColorValue;
        bool                               bSelected;
    };

    CharRef* pRefs;
    UPInt    RefCount;

    bool IsSelected(UPInt start, UPInt end) const;
    void Visit(GlyphVisitor* pvisitor, UPInt start, UPInt end) const;
};

void StaticTextSnapshotData::Visit(GlyphVisitor* pvisitor, UPInt start, UPInt end) const
{
    using namespace Render;
    using namespace Render::Text;
    if (!pvisitor) return;
    UPInt glyphIdx = 0;
    for (UPInt i = 0, n = RefCount; i < n; ++i)
    {
        float glyphX = 0;
        float glyphY = 0;
        StaticTextCharacter* pstchar = pRefs[i].pChar;
        float charX = 0, charY = 0;
        const Matrix2F& matChar = pstchar->GetMatrix();
        matChar.Transform(&charX, &charY);
        for (LineBuffer::Iterator iter = pstchar->TextGlyphRecords.Begin(); !iter.IsFinished(); ++iter)
        {
            LineBuffer::Line& line = (*iter);
            UPInt runIdx = 0;
            float xoff = (float)line.GetOffsetX();
            if (xoff < glyphX)
                glyphX = xoff;
            glyphY = float(line.GetOffsetY() + line.GetLeading());
            LineBuffer::GlyphIterator glyphIt = line.Begin();
            Font* pfont = glyphIt.GetFont();
            pvisitor->pFont = pfont;
            pvisitor->ColorValue = glyphIt.GetColor();
            for (; !glyphIt.IsFinished(); ++glyphIt)
            {
                LineBuffer::GlyphEntry& glyph = glyphIt.GetGlyph();
                if (glyphIdx >= start && glyphIdx < end)
                {
                    pvisitor->RunIdx = runIdx;
                    pvisitor->Height = glyph.GetFontSize();
                    Matrix2F mat;
                    mat.AppendRotation(matChar.GetRotation());
                    mat.AppendTranslation(charX + glyphX, charY + glyphY);
                    pvisitor->Matrix = mat;
                    RectF corners;
                    pfont->GetGlyphBounds(glyph.GetIndex(), &corners);
                    pvisitor->Corners = mat.EncloseTransform(corners);
                    pvisitor->bSelected = IsSelected(glyphIdx, glyphIdx + 1);
                    pvisitor->OnVisit();

                    ++runIdx;
                }
                glyphX += glyph.GetAdvance();
                ++glyphIdx;
            }
        }
    }
}

}}
}   // namespace ns_Scaleform_GFx_StaticTextSnapshotData_Visit
