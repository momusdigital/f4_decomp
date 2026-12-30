// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TagLoaders.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171), ExchangeAdd_NoSync (Kernel/SF_Atomic.h:713), RefCount (Kernel/SF_RefCount.h:70).
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on ReadU32 (GFx/GFx_Stream.h:95).
// src: PC_PDB_2019 0x1421320f0
#include <windows.h>
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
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
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(volatile T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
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
    inline static C     ExchangeAdd_NoSync(volatile C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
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
    AllocInfo(unsigned statId, const char*, unsigned) ;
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
    static void* __stdcall Alloc(UPInt size, const AllocInfo& info)                ;
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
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
    RefCountImplCore(const RefCountImplCore &) : RefCount(1) { }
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
    inline void    AddRef() const { RefCount++; }
     void    Release() const;
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    void* operator new(UPInt sz) ; void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }         void operator delete(void *p) ;   void operator delete(void *p, Scaleform::MemoryHeap*) ;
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
    inline Ptr(C &robj) ;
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
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
    static void Free(void *p);
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
public:
    enum { StatId = SID };
    static void*   Alloc(const void*, UPInt size, const char*, unsigned)
    {
        return Memory::Alloc(size, AllocInfo(StatId, 0, 0));
    }
    static void*   Realloc(void *p, UPInt newSize, const char*, unsigned);
    static void Free(void *p)
    {
        if (p)
            Memory::Free(p);
    }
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
    static void Destruct(T* p);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() ;
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "c:\\users\\chaosen3\\f4decomp\\ready\\sflayout\\shadow_kept\\src\\kernel\\SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "c:\\users\\chaosen3\\f4decomp\\ready\\sflayout\\shadow_kept\\src\\kernel\\SF_Array.h", 142);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "c:\\users\\chaosen3\\f4decomp\\ready\\sflayout\\shadow_kept\\src\\kernel\\SF_Array.h", 161);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize);
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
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
        void    Release()
        {
            if ((AtomicOps<SInt32>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Scaleform::Memory::Free(this);
        }
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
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
    String();
    String(const char* data);
    ~String()
    {
        GetData()->Release();
    }
    const char* ToCStr() const          { return GetData()->Data; }
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};
}
namespace Scaleform {
class   File;
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline Point(const Point<T> &pt)   { SetPoint(pt); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
};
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
class Log : public RefCountBase<Log, Stat_Default_Mem>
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
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    HashSetBase() : pTable(0)                       {   }
private:
    struct TableType
    {
    };
    TableType*  pTable;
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
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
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
public:
    Container   mHash;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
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
    enum IdType
    {
        IdType_None             = 0,
        IdType_InternalConstant = (0 << IdType_Bit_TypeShift) | IdType_Bit_Static,
        IdType_GradientImage    = (1 << IdType_Bit_TypeShift) | IdType_Bit_Static,
        IdType_DynFontImage     = (2 << IdType_Bit_TypeShift) | IdType_Bit_Static,
        IdType_FontImage        = (1 << IdType_Bit_TypeShift) | IdType_Bit_Export
    };
    inline explicit ResourceId(UInt32 resId)                  { Id = resId; }
    inline ResourceId(const ResourceId &src)               { Id = src.Id; }
    inline  IdType          GetIdType() const   ;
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
struct ResourceFileInfo : public RefCountBaseNTS<ResourceFileInfo, Stat_Default_Mem>
{
    FileTypeConstants::FileFormatType   Format;
    const struct ExporterInfo*          pExporterInfo;
    String                              FileName;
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
namespace GFx {
using Render::RectF;
}}
namespace Scaleform {
namespace GFx {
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
namespace Scaleform { namespace Render {
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType> class ShapeDataPacked : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
struct TextureGlyph;
class GlyphRaster : public RefCountBaseNTS<GlyphRaster, StatRender_Font_Mem>
{
};
class GlyphShape : public ShapeDataPacked<ArrayLH_POD<UByte> >
{
};
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
public:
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
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class FileOpenerBase : public State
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
class FontPackParams : public State
{
public:
    struct TextureConfig
    {
        int     NominalSize;
        int     PadPixels;
        int     TextureWidth, TextureHeight;
        TextureConfig() :
            NominalSize(48),
            PadPixels(3),
            TextureWidth(1024),
            TextureHeight(1024)
        {}
    };
};
class StateBag : public FileTypeConstants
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
struct ImageFileInfo : public ResourceFileInfo
{
    UInt16                  TargetWidth;
    UInt16                  TargetHeight;
    Resource::ResourceUse   Use;
    String                  ExportName;
};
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
namespace Scaleform { namespace Render {
struct TextureGlyph : public RefCountBase<TextureGlyph, Stat_Default_Mem>
{
    Ptr<Image>  pImage;
    RectF       UvBounds;
    PointF      UvOrigin;
    unsigned    BindIndex;
    TextureGlyph() : BindIndex(~0u) {}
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
namespace Scaleform { namespace Render {
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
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
class ResourceData
{
public:
    class DataInterface
    {
    };
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
    GFx::TagType TagType;
};
class Stream : public LogBase<Stream>
{
public:
    void            Align()  { UnusedBits = 0; }
    inline UByte   ReadU8();
    inline UInt16  ReadU16();
    __forceinline UInt32  ReadU32();
    inline float   ReadFloat();
    bool            ReadStringWithLength(String* pstr);
    bool            IsVerboseParse() const;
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
UInt32      Stream::ReadU32()
{
    EnsureBufferSize(sizeof(UInt32));
    UInt32 val = (UInt32(pBuffer[Pos])) | (UInt32(pBuffer[Pos+1])<<8) |
                 (UInt32(pBuffer[Pos+2])<<16) | (UInt32(pBuffer[Pos+3])<<24);
    Pos += sizeof(UInt32);
    return val;
}
float       Stream::ReadFloat()
{
    EnsureBufferSize(sizeof(float));
    typedef char assertion_failed___FILE___288[2*!!(sizeof(float) == sizeof(UInt32))-1];
    union {
        UInt32 ival;
        float  fval;
    };
    ival = (UInt32(pBuffer[Pos])) | (UInt32(pBuffer[Pos+1])<<8) |
           (UInt32(pBuffer[Pos+2])<<16) | (UInt32(pBuffer[Pos+3])<<24);
    Pos += sizeof(float);
    return fval;
}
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
class MovieBindProcess;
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
namespace Scaleform {
namespace GFx {
using Render::Font;
using Render::TextureGlyph;
class TextureGlyphData : public RefCountBaseNTS<TextureGlyphData, StatMD_Fonts_Mem>
{
public:
    typedef FontPackParams::TextureConfig TextureConfig;
private:
    typedef HashLH<ResourceId, ResourcePtr<ImageResource>,
        FixedSizeHash<ResourceId>, StatMD_Fonts_Mem >  ImageResourceHash;
    TextureConfig           PackTextureConfig;
    ArrayLH<TextureGlyph, StatMD_Fonts_Mem>   TextureGlyphs;
    ImageResourceHash       GlyphsTextures;
    bool                    FileCreation;
public:
    TextureGlyphData(unsigned glyphCount = 0, bool isLoadedFromFile = false)
    {
        FileCreation = isLoadedFromFile;
        TextureGlyphs.Resize(glyphCount);
    }
    void    SetTextureConfig(const TextureConfig& config)  { PackTextureConfig   = config; }
    void                    AddTextureGlyph(unsigned glyphIndex, const TextureGlyph& glyph);
    void                    AddTexture(ResourceId textureId, const ResourceHandle &rh);
};
}}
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
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    class LoadTaskData : public LoadTaskDataBase
    {
        MemoryHeap*         pHeap;
    public:
        MemoryHeap*         GetHeap() const             { return pHeap; }
        Font*               GetFontData(ResourceId rid);
    };
};
class ExecuteTag
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class ShapeDataBase : public ShapeDataInterface
{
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
    const ExporterInfo*     GetExporterInfo() const     ;
    inline  Stream* GetStream()          { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
    MemoryHeap*     GetLoadHeap() const             { return pLoadData->GetHeap(); }
    ResourceHandle      AddDataResource(ResourceId rid, const ResourceData &resData);
    inline Font*        GetFontData(ResourceId rid) { return pLoadData->GetFontData(rid); }
};
class ImageFileResourceCreator : public ResourceData::DataInterface
{
public:
    static  ResourceData CreateImageFileResourceData(ImageFileInfo * prfi);
};
}}
namespace Scaleform { namespace GFx {
// src: Scaleform GFx 4.3.28 Src/GFx/GFx_TagLoaders.cpp:1230 (static GFx_CreateImageFileResourceHandle; the game keeps it out of line at 0x142135d60, called here, not defined)
ResourceHandle GFx_CreateImageFileResourceHandle(
                            LoadProcess* p, ResourceId rid,
                            const char* pimageFileName, const char* pimageExportName,
                            UInt16 bitmapFormat,
                            UInt16 targetWidth, UInt16 targetHeight);
void    __stdcall GFx_FontTextureInfoLoader(LoadProcess* p, const TagInfo& tagInfo)
{
    (p);(tagInfo);
    Stream*      pin = p->GetStream();
    MemoryHeap*    pheap = p->GetLoadHeap();
    unsigned    textureId       = pin->ReadU32();
    UInt16  bitmapFormat    = pin->ReadU16();
    String imageFileName;
    pin->ReadStringWithLength(&imageFileName);
    FontPackParams::TextureConfig  tgc;
    tgc.TextureWidth   = pin->ReadU16();
    tgc.TextureHeight  = pin->ReadU16();
    tgc.PadPixels      = pin->ReadU8();
    tgc.NominalSize    = pin->ReadU16();
    if (pin->IsVerboseParse())
    {
        pin->LogParse("  FontTextureInfo: tagInfo.TagType = %d, id = 0x%X, fmt = %d, name = '%s', w = %d, h = %d\n",
                      tagInfo.TagType, textureId,
                      bitmapFormat, imageFileName.ToCStr(),
                      tgc.TextureWidth, tgc.TextureHeight);
    }
    ResourceHandle rh = GFx_CreateImageFileResourceHandle(
                                p, ResourceId(textureId),
                                imageFileName.ToCStr(), "", bitmapFormat,
                                (UInt16) tgc.TextureWidth, (UInt16) tgc.TextureHeight);
    Array<TextureGlyph> texGlyphsInTexture;
    unsigned numTexGlyphs = pin->ReadU16();
    unsigned i;
    if (pin->IsVerboseParse())
    {
        pin->LogParse("  PadPixels = %d, nominal glyph size = %d, numTexGlyphs = %d\n",
            tgc.PadPixels, tgc.NominalSize, numTexGlyphs);
    }
    for (i = 0; i < numTexGlyphs; ++i)
    {
        float uvBoundsLeft      = pin->ReadFloat();
        float uvBoundsTop       = pin->ReadFloat();
        float uvBoundsRight     = pin->ReadFloat();
        float uvBoundsBottom    = pin->ReadFloat();
        float uvOriginX         = pin->ReadFloat();
        float uvOriginY         = pin->ReadFloat();
        if (pin->IsVerboseParse())
        {
            pin->LogParse("  TEXGLYPH[%d]: uvBnd.x1 = %f, uvBnd.y1 = %f,"
                " uvBnd.x2 = %f, uvBnd.y2 = %f\n",
                i, uvBoundsLeft, uvBoundsTop, uvBoundsRight, uvBoundsBottom);
            pin->LogParse("                uvOrigin.x = %f, uvOrigin.y = %f\n",
                uvOriginX, uvOriginY);
        }
        TextureGlyph texGlyph;
        if (rh.IsIndex())
        {
            texGlyph.BindIndex = rh.GetBindIndex();
        }
        else
        {
            if (rh.GetResourcePtr() && rh.GetResourcePtr()->GetResourceType() == Resource::RT_Image)
            {
                Image* pimage = static_cast<Image*>(static_cast<ImageResource*>(rh.GetResourcePtr())->GetImage());
                texGlyph.pImage = pimage;
            }
        }
        texGlyph.UvBounds = RectF(uvBoundsLeft, uvBoundsTop,
                                  uvBoundsRight, uvBoundsBottom);
        texGlyph.UvOrigin = PointF(uvOriginX, uvOriginY);
        texGlyphsInTexture.PushBack(texGlyph);
    }
    unsigned numFonts = pin->ReadU16();
    if (pin->IsVerboseParse())
    {
        pin->LogParse("  NumFonts = %d\n", numFonts);
    }
    for (i = 0; i < numFonts; ++i)
    {
        UInt16  fontId = pin->ReadU16();
        Font*   pfd    = p->GetFontData(ResourceId(fontId));
        if (!pfd)
        {
            continue;
        }
        Ptr<TextureGlyphData> ptextureGlyphData = static_cast<TextureGlyphData*>(pfd->GetTextureGlyphData());
        if (!ptextureGlyphData)
        {
            if ((ptextureGlyphData = *new(pheap) TextureGlyphData(pfd->GetGlyphShapeCount(), true)))
            {
                ptextureGlyphData->SetTextureConfig(tgc);
                pfd->SetTextureGlyphData(ptextureGlyphData);
            }
        }
        if (ptextureGlyphData)
            ptextureGlyphData->AddTexture(ResourceId(textureId), rh);
        unsigned numGlyphsInFont = pin->ReadU16();
        for (unsigned i = 0; i < numGlyphsInFont; ++i)
        {
            unsigned indexInFont    = pin->ReadU16();
            unsigned indexInTexture = pin->ReadU16();
            if (ptextureGlyphData)
                ptextureGlyphData->AddTextureGlyph(
                    indexInFont, texGlyphsInTexture[indexInTexture]);
        }
    }
    pin->LogParse("\n");
}
}}

