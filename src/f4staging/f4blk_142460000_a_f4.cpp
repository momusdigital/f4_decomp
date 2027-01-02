// src/f4staging/f4blk_142460000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14246a8f0
namespace f4m_14246a8f0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14246a8f0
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
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *DAT_146577eb0;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return DAT_146577eb0; }
    static void* __stdcall AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)              { return DAT_146577eb0->AllocAutoHeap(p, size, &info); }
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
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const { RefCount++; }
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
       void* operator new(UPInt sz, Scaleform::MemAddressPtr adr) { void *p = Scaleform::Memory::AllocAutoHeap(adr, sz, Scaleform::AllocInfo(StatType,"Src/Kernel/SF_RefCount.h",219)); return p; }              void operator delete(void *p, Scaleform::MemAddressPtr) ;
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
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
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (C &src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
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
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
};
template <class T>
class RectData
{
};
// src: Scaleform GFx 4.3.28, Src/Render/Render_Types2D.h (Rect)
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline void SetRect(T x, T y, const Size<T> &sz)             { SetRect(x, y, x+sz.Width, y+sz.Height); }
    inline void SetRect(const Point<T> &tl, const Size<T> &sz)   { SetRect(tl.x, tl.y, sz); }
    inline void Clear()    { SetRect(Point<T>(0,0),Size<T>(0,0)); }
    inline bool IsEmpty() const    { return (x1 >= x2) || (y1 >= y2); }
    inline Rect<T>& Union(T l, T t, T r, T b);
    inline Rect<T>& Union(const Rect<T> &r)      { return Union(r.x1,r.y1,r.x2,r.y2); }
    inline void UnionRect(Rect<T> *pdest, const Rect<T> &r) const;
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
};
template <class T>
inline Rect<T>& Rect<T>::Union(T left, T top, T right, T bottom)
{
    Rect<T> ur;
    UnionRect(&ur, Rect<T>(left, top, right, bottom));
    SetRect(ur);
    return *this;
}
template <class T>
inline void    Rect<T>::UnionRect(Rect<T> *pdest, const Rect<T> &r) const
{
    pdest->x1 = (x1>r.x1) ? r.x1 : x1;
    pdest->x2 = (x2>r.x2) ? x2   : r.x2;
    pdest->y1 = (y1>r.y1) ? r.y1 : y1;
    pdest->y2 = (y2>r.y2) ? y2   : r.y2;
}
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform { namespace Render {
class LinearHeap
{
    struct PageType
    {
        UByte* pStart;
        UByte* pEnd;
        UByte* pFree;
    };
public:
    LinearHeap(MemoryHeap* heap, UPInt granularity=8192) :
        pHeap(heap),
        Granularity(granularity),
        pPagePool(0),
        pLastPage(0),
        MaxPages(0)
    {}
    ~LinearHeap()
    {
        ClearAndRelease();
    }
    void ClearAndRelease()
    {
        if (MaxPages)
        {
            PageType* page = pPagePool + MaxPages - 1;
            while (MaxPages--)
            {
                if (page->pStart)
                {
                    pHeap->Free(page->pStart);
                }
                --page;
            }
            pHeap->Free(pPagePool);
        }
        pPagePool = pLastPage = 0;
        MaxPages  = 0;
    }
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
    ArrayPaged(LinearHeap* heap) :
        pHeap(heap),
        Size(0),
        NumPages(0),
        MaxPages(0),
        Pages(0)
    {}
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    UPInt GetSize() const
    {
        return Size;
    }
    T& operator [] (UPInt i)
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class C, int InternalSize = 2>
class ArrayReserveLH_Mov
{
    UPInt   Size;
    struct  AllocData
    {
    };
    union {
        AllocData AD;
        UByte     Raw[InternalSize * sizeof(C)];
    };
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix2x4.h (Matrix2x4)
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
    inline bool        IsFreeRotation(T epsilon=1e-6f) const;
     void		Transform(Point<T>* result, const Point<T>& p) const;
    inline Point<T>		Transform(const Point<T>& p) const;
    inline void			Transform(T* x, T* y) const;
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
private:
	static float _abs(float arg)
	{
		return fabsf(arg);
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
inline Point<T> Matrix2x4<T>::Transform(const Point<T>& p) const
{
    Point<T> pt;
    Transform(&pt, p);
    return pt;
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
inline bool Matrix2x4<T>::IsFreeRotation(T epsilon) const
{
    Matrix2x4<T> mat2(*this);
    mat2.M[0][3] = 0;
    mat2.M[1][3] = 0;
    Point<T> p10 = mat2.Transform(Point<T>(1,0));
    return _abs(p10.x) > epsilon && _abs(p10.y) > epsilon;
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
void    Matrix2x4<T>::Transform(Point<T>* result, const Point<T>& p) const
{
    result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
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
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<T, AllocatorDH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class String
{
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
class Image;
}}
namespace Scaleform { namespace Render {
class FontCacheHandle;
enum TextLayerType
{
    TextLayer_Background,
    TextLayer_Selection,
    TextLayer_Shadow,
    TextLayer_ShadowText,
    TextLayer_RasterText,
    TextLayer_PackedText,
    TextLayer_PackedDFAText,
    TextLayer_Images,
    TextLayer_Shapes,
    TextLayer_Underline,
    TextLayer_Cursor,
    TextLayer_Mask,
    TextLayer_Shapes_Masked,
    TextLayer_Underline_Masked
};
enum TextUnderlineStyle
{
    TextUnderline_Single,
    TextUnderline_Thick,
    TextUnderline_Dotted,
    TextUnderline_DottedThick,
    TextUnderline_Dithered,
    TextUnderline_DitheredThick
};
struct TextureGlyph : public RefCountBase<TextureGlyph, Stat_Default_Mem>
{
};
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
    UInt16              BlurStrength;
    enum FlagsType
    {
        OptRead    = 0x0001,
        AutoFit    = 0x0002,
        Stretch    = 0x0004,
        FauxBold   = 0x0008,
        FauxItalic = 0x0010,
        KnockOut   = 0x0020,
        HideObject = 0x0040,
        FineBlur   = 0x0080,
        BitmapFont = 0x0100,
        UseRaster  = 0x0200,
        ForceVector = 0x0400,
        OutlineMask= 0xF000
    };
    void Clear()
    {
        pFont=0; GlyphIndex=0; FontSize=0; Flags=0;
        BlurX=0; BlurY=0; BlurStrength=16;
    }
    bool     IsOptRead()       const { return (Flags & OptRead) != 0; }
    void SetOptRead(bool f)       { if(f) Flags |= OptRead;    else Flags &= ~OptRead; }
    void SetAutoFit(bool f)       { if(f) Flags |= AutoFit;    else Flags &= ~AutoFit; }
};
struct TextFieldParam
{
    GlyphParam  TextParam;
    GlyphParam  ShadowParam;
    UInt32      ShadowColor;
    float       ShadowOffsetX;
    float       ShadowOffsetY;
    void Clear()
    {
        TextParam.Clear();
        ShadowParam.Clear();
        ShadowColor = 0; ShadowOffsetX = 0; ShadowOffsetY = 0;
    }
    TextFieldParam() { Clear(); }
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
    class MatrixPool;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class  DataHeader;
enum {
    Pool_DataUnitSize   = 16,
    Pool_DataUnitAlign  = 16,
    Pool_DataUnitMask   = Pool_DataUnitAlign - 1,
    Pool_UserDataUnits  = 4,
    Pool_UserDataSize   = Pool_DataUnitSize * Pool_UserDataUnits
};
class HMatrixConstants
{
public:
    enum ElementIndex
    {
        Element_Cxform      = 0,
        Element_T0          = 1,
        Element_T1          = 2,
        Element_UserData    = 3,
        Element_Matrix      = 4,
        Element_Last_Index  = Element_Matrix
    };
    enum FormatBits
    {
        Has_Cxform          = 1 << Element_Cxform,
        Has_T0              = 1 << Element_T0,
        Has_T1              = 1 << Element_T1,
        Has_UserData        = 1 << Element_UserData,
        Has_3D              = 1 << Element_Matrix,
        Has_2D              = 0,
        Has_T0_T1           = Has_T0 | Has_T1,
        Has_Cxform_T0       = Has_Cxform | Has_T0,
        Has_Cxform_T0_T1    = Has_Cxform | Has_T0 | Has_T1,
        Has_Cxform_3D       = Has_Cxform | Has_3D,
        Has_Cxform_T0_3D    = Has_Cxform | Has_T0 | Has_3D,
        Has_Cxform_T0_T1_3D = Has_Cxform | Has_T0 | Has_T1 | Has_3D,
    };
    enum {
        Has_TableSize = 1 << Element_Last_Index,
        Has_TableMask = Has_TableSize - 1
    };
    struct ElementsInfo
    {
        UByte Offsets[Element_Last_Index+1];
    };
    static ElementsInfo DAT_143872fd0[Has_TableSize];   // src: PC_PDB_2019 (table binding as in verified 0x14246f270)
};
struct EntryHandle
{
    union {
        DataHeader*  pHeader;
        EntryHandle* pNext;
    };
    inline Matrix2F* GetMatrixPtr();
    inline unsigned  GetFormatBits() const;
};
class DataHeader : public HMatrixConstants
{
public:
    EntryHandle* pHandle;
    UInt32       RefCount;
    SInt16       DataPageOffset;
    UByte        UnitSize;
    UByte        Format;
    UByte*       GetDataStart()
    { return ((UByte*)this + Pool_DataUnitSize); }
    void*       GetData(ElementIndex index)
    { return (GetDataStart() + GetElementInfo().Offsets[index] * Pool_DataUnitSize); }
    Matrix2F*   GetMatrixPtr()      { return (Matrix2F*)GetData(Element_Matrix); }
    const ElementsInfo& GetElementInfo() const
    { return DAT_143872fd0[Format & Has_TableMask]; }
    unsigned GetFormatBits() const { return (unsigned)Format; }
};
inline Matrix2F* EntryHandle::GetMatrixPtr()        { return pHeader->GetMatrixPtr(); }
inline unsigned  EntryHandle::GetFormatBits() const
{ return pHeader->GetFormatBits(); }
class HMatrix : public HMatrixConstants
{
    EntryHandle *pHandle;
public:
    void operator = (const HMatrix& other);
    const Matrix2F& GetMatrix2D() const
    {
        return *pHandle->GetMatrixPtr();
    }
    unsigned  GetFormatBits() const
    {
        return pHandle->GetFormatBits();
    }
    bool Has3D() const { return (GetFormatBits() & Has_3D) != 0; }
};
}}}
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
}
namespace Scaleform { namespace Render {
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class RenderNotify
{
};
}}}
namespace Scaleform { namespace Render {
class Viewport
{
};
}}
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
class FenceImpl
{
    friend class RenderSync;
};
class Fence
{
public:
    void AddRef() { RefCount++; }
    void Release();
private:
    union
    {
        FenceImpl* Data;
        RenderSync*  RSContext;
    };
    UInt16 RefCount;
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
class MeshCacheItem;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
    UPInt       StagingBufferSize;
    UPInt       StagingBufferOffset;
    UPInt       StagingBufferIndexOffset;
    unsigned    PinCount;
    unsigned    VertexCount;
    unsigned    IndexCount;
    virtual ~MeshStagingNode() ;
};
struct Scale9GridData : public RefCountBase<Scale9GridData, Stat_Default_Mem>
{
};
class MeshProvider
{
public:
    virtual ~MeshProvider() ;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
    Renderer2DImpl* pRenderer2D;
    Ptr<MeshProvider>   pProvider;
    Ptr<Scale9GridData> pScale9Grid;
    Matrix2F    ViewMatrix;
    float       MorphRatio;
    unsigned    Layer;
    unsigned    MGFlags;
};
class Mesh : public MeshBase
{
public:
    ArrayReserveLH_Mov<MeshCacheItem*> CacheItems;
    Matrix2F VertexMatrix;
    bool     LargeMesh;
    Mesh(Renderer2DImpl* prenderer, MeshProvider *pdataProvider,
         const Matrix2F& viewMatrix, float morphRatio=0,
         unsigned layer=0, unsigned meshGenFlags = 0);
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
};
}}
namespace Scaleform { namespace Render {
class Font;
class TextLayout : public RefCountBase<TextLayout, StatRender_Text_Mem>
{
public:
    enum RecordType
    {
        Record_Char         = 0,
        Record_Color        = 1,
        Record_Background   = 2,
        Record_NewLine      = 3,
        Record_Font         = 4,
        Record_Selection    = 5,
        Record_Underline    = 6,
        Record_Cursor       = 7,
        Record_Image        = 8,
        Record_RefCntData   = 9
    };
    enum CharFlags
    {
        Flag_Invisible  = 0x01,
        Flag_FauxBold   = 0x02,
        Flag_FauxItalic = 0x04
    };
    struct CharRecord
    {
        UByte   Tag;
        UByte   Flags;
        UInt16  GlyphIndex;
        float   Advance;
    };
    struct ColorRecord
    {
        UInt16  Filler;
        UInt32  mColor;
    };
    struct BackgroundRecord
    {
        UByte  Tag;
        UInt32 BackgroundColor;
        UInt32 BorderColor;
    };
    struct FontRecord
    {
        UByte   Tag;
        float   mSize;
        Font*   pFont;
    };
    struct LineRecord
    {
        UByte   Tag;
        float   x, y;
    };
    struct SelectionRecord
    {
        UInt16  Filler;
        UInt32  mColor;
        float   x1,y1,x2,y2;
    };
    struct UnderlineRecord
    {
        UByte   Tag;
        UInt16  Style;
        float   x, y;
        float   Len;
        UInt32  mColor;
    };
    struct CursorRecord
    {
        UByte   Tag;
        UInt32  mColor;
        float   x1,y1,x2,y2;
    };
    struct ImageRecord
    {
        UByte   Tag;
        Image*  pImage;
        float   ScaleX;
        float   ScaleY;
        float   BaseLine;
        float   Advance;
    };
    struct RefCntDataRecord
    {
    };
    union Record
    {
        CharRecord              mChar;
        BackgroundRecord        mBackground;
        FontRecord              mFont;
        ColorRecord             mColor;
        LineRecord              mLine;
        SelectionRecord         mSelection;
        UnderlineRecord         mUnderline;
        CursorRecord            mCursor;
        ImageRecord             mImage;
        RefCntDataRecord        mRefCntData;
    };
    const RectF& GetBounds()         const { return Bounds; }
    const RectF& GetClipBox()        const { return ClipBox; }
    const TextFieldParam& GetParam() const { return Param; }
    RecordType GetRecordType(const Record& rec) const
    {
        return RecordType(rec.mChar.Tag);
    }
    UPInt ReadNext(UPInt pos, Record* rec) const;
private:
    TextFieldParam                          Param;
    RectF                                   Bounds;
    RectF                                   ClipBox;
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType> class ShapeDataPacked : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache;
class GlyphRaster : public RefCountBaseNTS<GlyphRaster, StatRender_Font_Mem>
{
};
class GlyphShape : public ShapeDataPacked<ArrayLH_POD<UByte> >
{
};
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
    virtual int    GetGlyphIndex(UInt16 code) = 0;
    virtual float  GetAdvance(unsigned glyphIndex) const = 0;
    virtual float  GetKerningAdjustment(unsigned lastCode, unsigned thisCode) const = 0;
    virtual float  GetGlyphWidth(unsigned glyphIndex) const = 0;
    virtual float  GetGlyphHeight(unsigned glyphIndex) const = 0;
    virtual RectF& GetGlyphBounds(unsigned glyphIndex, RectF* prect) const = 0;
    virtual bool IsHintedVectorGlyph(unsigned glyphIndex, unsigned hintedSize) const;
    virtual bool IsHintedRasterGlyph(unsigned glyphIndex, unsigned hintedSize) const;
    virtual const TextureGlyph* GetTextureGlyph(unsigned glyphIndex) const ;
    virtual void*       GetTextureGlyphData() const ;
    virtual void        SetTextureGlyphData(void*) ;
    virtual float GetTextureGlyphHeight() const ;
    virtual const ShapeDataInterface* GetPermanentGlyphShape(unsigned glyphIndex) const = 0;
    virtual bool GetTemporaryGlyphShape(unsigned glyphIndex, unsigned hintedSize, GlyphShape* shape);
    virtual bool GetGlyphRaster(unsigned glyphIndex, unsigned hintedSize, GlyphRaster* raster);
    virtual int         GetCharValue(unsigned glyphIndex) const ;
    virtual unsigned    GetGlyphShapeCount() const ;
    virtual bool        HasVectorOrRasterGlyphs() const ;
    virtual String      GetCharRanges() const ;
    virtual float       GetNominalGlyphWidth() const  ;
    virtual float       GetNominalGlyphHeight() const ;
    bool        IsRasterOnly() const        { return (Flags & FF_RasterOnly) != 0; }
protected:
    float    Ascent;
    float    Descent;
    float    Leading;
    unsigned Flags;
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class MeshKey : public ListNode<MeshKey>
{
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
class TextPrimitiveBundle;
class BundleEntry;
struct TextNotifier;
struct VectorGlyphShape : public MeshProvider_KeySupport, public ListNode<VectorGlyphShape>
{
};
struct GlyphRasterEnt
{
    float            Coord[4];
};
struct GlyphTextureEnt
{
    float               Coord[4];
};
struct GlyphVectorEnt
{
    Font*   pFont;
    UInt16  GlyphIndex;
    float   FontSize;
    float   x, y;
};
struct BackgroundEnt
{
};
struct SelectionEnt
{
    float   Coord[4];
};
struct UnderlineEnt
{
};
struct TextImageEnt
{
    float   Coord[4];
};
struct MaskEnt
{
};
union TextEntryUnion
{
    GlyphRasterEnt  RasterData;
    GlyphTextureEnt PackedData;
    GlyphVectorEnt  VectorData;
    BackgroundEnt   BackgroundData;
    SelectionEnt    SelectionData;
    UnderlineEnt    UnderlineData;
    TextImageEnt    ImageData;
    MaskEnt         MaskData;
};
struct TmpTextMeshEntry
{
    UInt16              LayerType;
    UInt16              TextureId;
    unsigned            EntryIdx;
    UInt32              mColor;
    PrimitiveFill*      pFill;
    TextEntryUnion      EntryData;
};
struct TmpTextMeshLayer
{
};
struct TextMeshEntry
{
};
struct TmpTextStorage
{
    Render::LinearHeap                         LHeap;
    Render::ArrayPaged<TmpTextMeshEntry, 6, 4> Entries;
    Render::ArrayPaged<TmpTextMeshLayer, 4, 4> Layers;
    TmpTextStorage(MemoryHeap* heap) :
        LHeap(heap),
        Entries(&LHeap),
        Layers(&LHeap)
    {}
};
struct TextMeshLayer
{
    TextLayerType           Type;
    unsigned                Start;
    unsigned                Count;
    Ptr<Mesh>               pMesh;
    Ptr<MeshKey>            pMeshKey;
    Ptr<VectorGlyphShape>   pShape;
    HMatrix                 M;
    Ptr<PrimitiveFill>      pFill;
    float                   SizeScale;
};
struct GlyphRunData
{
    TextFieldParam      Param;
    RectF               Bounds;
    Font*               pFont;
    FontCacheHandle*    pFontHandle;
    float               FontSize;
    unsigned            VectorSize;
    unsigned            RasterSize;
    float               NomWidth;
    float               NomHeight;
    float               TexHeight;
    UInt32              mColor;
    float               NewLineX;
    float               NewLineY;
    RectF               GlyphBounds;
    Matrix2F            DirMtx;
    Matrix2F            InvMtx;
    float               HeightRatio;
    unsigned            HintedNomHeight;
    const ShapeDataInterface* pShape;
    const GlyphRaster*        pRaster;
};
class TextMeshProvider : public ListNode<TextMeshProvider>, public MeshProvider
{
public:
    enum BatchFlags
    {
        BF_Valid           = 0x0001,
        BF_InUseList       = 0x0002,
        BF_InPinList       = 0x0004,
        BF_Clip            = 0x0008,
        BF_Creating        = 0x0010,
        BF_Created         = 0x0020,
        BF_HasVectorGlyphs = 0x0040,
        BF_HasUnderlines   = 0x0080,
        BF_HasMask         = 0x0100,
        BF_DistField       = 0x0200,
    };
    void UnpinSlots();
    Fence* GetLatestFence() const;
    bool CreateMeshData(const TextLayout* layout, Renderer2DImpl* ren,
                        const HMatrix& m, const Matrix4F& m4, const Viewport& vp,
                        unsigned meshGenFlags);
private:
    void addBackground(TmpTextStorage& storage, UInt32 color, UInt32 borderColor, const RectF& rect);
    void addSelection(TmpTextStorage& storage, UInt32 color, const RectF& rect);
    void addCursor(TmpTextStorage& storage, UInt32 color, const RectF& rect);
    void addUnderline(TmpTextStorage& storage, UInt32 color, TextUnderlineStyle style, float x, float y, float len);
    void addImage(TmpTextStorage& storage, const GlyphRunData& data, Image* img,
                  float scaleX, float scaleY, float baseLine, bool snap);
    void addMask(TmpTextStorage& storage);
    void sortEntries(TmpTextStorage& storage);
    static float calcHeightRatio(const HMatrix& m, const Matrix4F& m4, const Viewport& vp);
    bool addGlyph(TmpTextStorage& storage, GlyphRunData& data, unsigned glyphIndex,
                  bool fauxBold, bool fauxItalic, bool snap, unsigned meshGenFlags);
    void createVectorGlyph(unsigned layerIdx, Renderer2DImpl* ren, const HMatrix& m, unsigned meshGenFlags);
    float snapY(const GlyphRunData& data) const;
    GlyphCache*                 pCache;
    unsigned                    Flags;
    ArrayDH_POD<TextNotifier*>  Notifiers;
    ArrayDH    <TextMeshEntry>  Entries;
    ArrayDH    <TextMeshLayer>  Layers;
    UPInt                PinCount;
    TextPrimitiveBundle* pBundle;
    BundleEntry*         pBundleEntry;
    float                HeightRatio;
    RectF                ClipBox;
    RectF                ClearBox;
    RectF                Bounds;
    Renderer2DImpl*      pRenderer;
};
}}
namespace Scaleform { namespace Render {
class GlyphCacheConfig
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphSlot;
struct TextNotifier : public ListNode<TextNotifier>
{
    TextMeshProvider* pText;
    GlyphSlot*        pSlot;
};
class GlyphQueue
{
public:
    static void UnpinSlot(GlyphSlot* slot, Fence* fence);
};
}}
namespace Scaleform { namespace Render {
class StrokerTypes
{
};
}}
namespace Scaleform { namespace Render {
class GlyphCache : public RefCountBase<GlyphCache, Stat_Default_Mem>,
                   public CacheBase, public GlyphCacheConfig
{
public:
    void UnpinSlot(GlyphSlot* s, Fence*f) { Queue.UnpinSlot(s,f); }
    PrimitiveFill* FUN_142434db0(TextLayerType type, unsigned textureId);
    FontCacheHandle* RegisterFont(Font* font);
private:
    GlyphQueue              Queue;
};
}}
namespace Scaleform { namespace Render {
void TextMeshProvider::UnpinSlots()
{
    Ptr<Fence> fence = GetLatestFence();
    for(UPInt i = 0; i < Notifiers.GetSize(); ++i)
    {
        pCache->UnpinSlot(Notifiers[i]->pSlot, fence);
    }
}
void TextMeshProvider::addSelection(TmpTextStorage& storage, UInt32 color, const RectF& rect)
{
    TmpTextMeshEntry e;
    e.LayerType = TextLayer_Selection;
    e.TextureId = 0;
    e.EntryIdx  = (unsigned)storage.Entries.GetSize();
    e.mColor    = color;
    e.pFill     = pCache->FUN_142434db0(TextLayer_Selection, 0);
    e.pFill->AddRef();
    e.EntryData.SelectionData.Coord[0] = rect.x1;
    e.EntryData.SelectionData.Coord[1] = rect.y1;
    e.EntryData.SelectionData.Coord[2] = rect.x2;
    e.EntryData.SelectionData.Coord[3] = rect.y2;
    storage.Entries.PushBack(e);
}
void TextMeshProvider::addCursor(TmpTextStorage& storage, UInt32 color, const RectF& rect)
{
    TmpTextMeshEntry e;
    e.LayerType = TextLayer_Cursor;
    e.TextureId = 0;
    e.EntryIdx  = (unsigned)storage.Entries.GetSize();
    e.mColor    = color;
    e.pFill     = pCache->FUN_142434db0(TextLayer_Cursor, 0);
    e.pFill->AddRef();
    e.EntryData.SelectionData.Coord[0] = rect.x1;
    e.EntryData.SelectionData.Coord[1] = rect.y1;
    e.EntryData.SelectionData.Coord[2] = rect.x2;
    e.EntryData.SelectionData.Coord[3] = rect.y2;
    storage.Entries.PushBack(e);
}
float TextMeshProvider::snapY(const GlyphRunData& data) const
{
    float x = data.NewLineX;
    float y = data.NewLineY;
    data.DirMtx.Transform(&x, &y);
    y = floorf(y + 0.5f);
    data.InvMtx.Transform(&x, &y);
    return y;
}
bool TextMeshProvider::CreateMeshData(const TextLayout* layout, Renderer2DImpl* ren,
                                      const HMatrix& m, const Matrix4F& m4,
                                      const Viewport& vp, unsigned meshGenFlags)
{
    pRenderer = ren;
    TmpTextStorage storage(Memory::GetGlobalHeap());
    Flags &= ~(BF_Created | BF_HasVectorGlyphs | BF_HasUnderlines);
    Matrix2F viewMatrix = m.GetMatrix2D();
    bool snap = !(m.Has3D() || viewMatrix.IsFreeRotation());
    GlyphRunData data;
    data.Param      = layout->GetParam();
    data.Bounds     = layout->GetBounds();
    data.pFont      = 0;
    data.pFontHandle= 0;
    data.FontSize   = 0;
    data.VectorSize = 0;
    data.RasterSize = 0;
    data.NomWidth   = 0;
    data.NomHeight  = 0;
    data.TexHeight  = 0;
    data.mColor     = 0;
    data.NewLineX   = 0;
    data.NewLineY   = 0;
    data.GlyphBounds= RectF(0,0,0,0);
    data.DirMtx     = m.GetMatrix2D();
    data.InvMtx     = data.DirMtx.GetInverse();
    data.HeightRatio= calcHeightRatio(m, m4, vp);
    data.HintedNomHeight = 0;
    HeightRatio = data.HeightRatio;
    if (m.Has3D())
    {
        data.Param.TextParam.SetOptRead(false);
        data.Param.TextParam.SetAutoFit(false);
        data.Param.ShadowParam.SetOptRead(false);
        data.Param.ShadowParam.SetAutoFit(false);
    }
    Bounds = layout->GetBounds();
    Flags &= ~BF_Clip;
    ClipBox = layout->GetClipBox();
    if (!ClipBox.IsEmpty())
        Flags |= BF_Clip;
    Font* font = 0;
    Flags |= BF_Creating;
    TextLayout::Record rec;
    UPInt pos = 0;
    bool cacheIsOK = true;
    while(cacheIsOK && (pos = layout->ReadNext(pos, &rec)) != 0)
    {
        switch(layout->GetRecordType(rec))
        {
        case TextLayout::Record_Char:
            ((void)0);
            if ((rec.mChar.Flags & TextLayout::Flag_Invisible) == 0)
            {
                cacheIsOK = addGlyph(storage, data, rec.mChar.GlyphIndex,
                    (rec.mChar.Flags & TextLayout::Flag_FauxBold) != 0,
                    (rec.mChar.Flags & TextLayout::Flag_FauxItalic) != 0,
                    snap, meshGenFlags);
            }
            else
            {
                cacheIsOK = true;
            }
            data.NewLineX += rec.mChar.Advance;
            break;
        case TextLayout::Record_Color:
            data.mColor = rec.mColor.mColor;
            break;
        case TextLayout::Record_Background:
            addBackground(storage, rec.mBackground.BackgroundColor, rec.mBackground.BorderColor, data.Bounds);
            break;
        case TextLayout::Record_NewLine:
            data.NewLineX = rec.mLine.x;
            data.NewLineY = rec.mLine.y;
            if (snap &&
                ((data.pFont && data.pFont->IsRasterOnly()) ||
                 data.Param.TextParam.IsOptRead()))
            {
                data.NewLineY = snapY(data);
            }
            break;
        case TextLayout::Record_Font:
            font = rec.mFont.pFont;
            data.pFont = font;
            data.pFontHandle = pCache->RegisterFont(font);
            data.FontSize    = rec.mFont.mSize;
            data.TexHeight   = font->GetTextureGlyphHeight();
            if (snap && data.pFont && data.pFont->IsRasterOnly())
            {
                data.NewLineY = snapY(data);
            }
            break;
        case TextLayout::Record_Selection:
            addSelection(storage, rec.mSelection.mColor,
                RectF(rec.mSelection.x1, rec.mSelection.y1, rec.mSelection.x2, rec.mSelection.y2));
            break;
        case TextLayout::Record_Underline:
            addUnderline(storage, rec.mUnderline.mColor, (TextUnderlineStyle)rec.mUnderline.Style,
                rec.mUnderline.x, rec.mUnderline.y, rec.mUnderline.Len);
            Flags |= BF_HasUnderlines;
            break;
        case TextLayout::Record_Cursor:
            addCursor(storage, rec.mCursor.mColor,
                RectF(rec.mCursor.x1, rec.mCursor.y1, rec.mCursor.x2, rec.mCursor.y2));
            break;
        case TextLayout::Record_Image:
            addImage(storage, data, rec.mImage.pImage,
                rec.mImage.ScaleX, rec.mImage.ScaleY, rec.mImage.BaseLine, snap);
            data.NewLineX += rec.mImage.Advance;
            break;
        case TextLayout::Record_RefCntData:
            break;
        }
    }
    UPInt i;
    if ((Flags & BF_Clip) && (Flags & (BF_HasVectorGlyphs | BF_HasUnderlines)))
    {
        addMask(storage);
        bool first = true;
        ClearBox.Clear();
        for (i = 0; i < storage.Entries.GetSize(); ++i)
        {
            TmpTextMeshEntry& ent = storage.Entries[i];
            RectF bounds(0,0,0,0);
            switch(ent.LayerType)
            {
            case TextLayer_RasterText:
                bounds.x1 = ent.EntryData.RasterData.Coord[0];
                bounds.y1 = ent.EntryData.RasterData.Coord[1];
                bounds.x2 = ent.EntryData.RasterData.Coord[2];
                bounds.y2 = ent.EntryData.RasterData.Coord[3];
                break;
            case TextLayer_PackedText:
                bounds.x1 = ent.EntryData.PackedData.Coord[0];
                bounds.y1 = ent.EntryData.PackedData.Coord[1];
                bounds.x2 = ent.EntryData.PackedData.Coord[2];
                bounds.y2 = ent.EntryData.PackedData.Coord[3];
                break;
            case TextLayer_Images:
                bounds.x1 = ent.EntryData.ImageData.Coord[0];
                bounds.y1 = ent.EntryData.ImageData.Coord[1];
                bounds.x2 = ent.EntryData.ImageData.Coord[2];
                bounds.y2 = ent.EntryData.ImageData.Coord[3];
                break;
            case TextLayer_Shapes:
                {
                    const GlyphVectorEnt& vec = ent.EntryData.VectorData;
                    float sizeScale = vec.FontSize / vec.pFont->GetNominalGlyphHeight();
                    vec.pFont->GetGlyphBounds(vec.GlyphIndex, &bounds);
                    bounds.x1 = bounds.x1 * sizeScale + vec.x;
                    bounds.y1 = bounds.y1 * sizeScale + vec.y;
                    bounds.x2 = bounds.x2 * sizeScale + vec.x;
                    bounds.y2 = bounds.y2 * sizeScale + vec.y;
                    ent.LayerType = TextLayer_Shapes_Masked;
                }
                break;
            }
            if (!bounds.IsEmpty())
            {
                if (first)
                    ClearBox = bounds;
                else
                    ClearBox.Union(bounds);
                first = false;
            }
            if (ent.LayerType == TextLayer_Underline)
                ent.LayerType  = TextLayer_Underline_Masked;
        }
        float pad = 1/HeightRatio;
        ClearBox.x1 -= pad;
        ClearBox.y1 -= pad;
        ClearBox.x2 += pad;
        ClearBox.y2 += pad;
        Flags |= BF_HasMask;
    }
    UnpinSlots();
    Flags &= ~BF_Creating;
    sortEntries(storage);
    for(i = 0; i < Layers.GetSize(); ++i)
    {
        TextMeshLayer& layer = Layers[i];
        if (layer.Type == TextLayer_Shapes || layer.Type == TextLayer_Shapes_Masked)
        {
            createVectorGlyph((unsigned)i, ren, m, meshGenFlags);
            Flags |= BF_HasVectorGlyphs;
        }
        else
        {
            layer.M = m;
            layer.pMesh = *new((Scaleform::MemAddressPtr)((void*)this))
                Mesh(ren, this, viewMatrix, 0, (unsigned)i, meshGenFlags);
        }
    }
    Flags |= BF_Created;
    return true;
}
}}
}   // namespace f4m_14246a8f0
