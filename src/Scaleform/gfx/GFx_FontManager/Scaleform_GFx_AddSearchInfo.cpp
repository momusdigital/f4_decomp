// src: Scaleform GFx 4.3.28 Src/GFx/GFx_FontManager.cpp:304
// src: PC_PDB_2019 0x1422e07a0
// Scaleform::GFx::AddSearchInfo overloads are bound by FUN_<addr> in namespace Scaleform::GFx
// (0x1422df580 is COMDAT-folded with AppendFontDumpLine in f4decomp_symbols.json).
#include <windows.h>
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   ;
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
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
    inline static C     ExchangeAdd_NoSync(C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
template<class T>
class AtomicValueBase
{
public:
    T  Value;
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
    static MemoryHeap *pGlobalHeap;
    static MemoryHeap*  __stdcall GetGlobalHeap()                 { return pGlobalHeap; }
    static void* __stdcall Alloc(UPInt size)                                       { return pGlobalHeap->Alloc(size); }
    static void         __stdcall Free(void *p)                    { return pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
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
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
private:
    UPInt Capacity;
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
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
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    void* operator new(UPInt sz) { void *p = Scaleform::Memory::Alloc(sz); return p; }          void operator delete(void *p) ;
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
    inline C* GetPtr() const               { return pObject; }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
inline UPInt __cdecl SFstrlen(const char* str)
{
    return strlen(str);
}
}
namespace Scaleform {
class String
{
protected:
    enum FlagConstants
    {
        Flag_LengthIsSizeShift   = (sizeof(UPInt)*8 - 1)
    };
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
        static UPInt GetLengthFlagBit()     { return UPInt(1) << Flag_LengthIsSizeShift; }
        UPInt       GetSize() const         { return Size & ~GetLengthFlagBit() ; }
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
    struct InitStruct
    {
        virtual ~InitStruct();
    };
    String();
    String(const char* data);
    ~String()
    {
        GetData()->Release();
    }
    operator const char*() const        ;
    const char* ToCStr() const          { return GetData()->Data; }
    UPInt       GetSize() const         { return GetData()->GetSize() ; }
    bool        IsEmpty() const         { return GetSize() == 0; }
    static int __stdcall   CompareNoCase(const char* a, const char* b);
    static UPInt __stdcall BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
    void        AppendString(const char* putf8str, SPInt utf8StrSz = -1);
    void        operator += (const String& src);
    void        operator += (const char* psrc)       { AppendString(psrc); }
    String      operator +  (const String& str) const;
    String      operator +  (const char* str) const;
    struct NoCaseHashFunctor
    {
    };
};
class StringLH : public String
{
};
class StringBuffer
{
    char*           pData;
    UPInt           Size;
    UPInt           BufferSize;
    UPInt           GrowSize;
    mutable bool    LengthIsSize;
    MemoryHeap*    pHeap;
public:
    StringBuffer(MemoryHeap* pheap = Memory::GetGlobalHeap());
    ~StringBuffer();
    operator const char*() const        { return (pData) ? pData : ""; }
    void        AppendString(const char* putf8str, SPInt utf8StrSz = -1);
    void        operator += (const char* psrc)       { AppendString(psrc); }
};
class StringDataPtr
{
public:
    StringDataPtr(const char* pstr, UPInt sz)
        : pStr(pstr), Size(sz) {}
    const char* ToCStr() const { return pStr; }
    UPInt       GetSize() const { return Size; }
protected:
    const char* pStr;
    UPInt       Size;
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
public:
    SPInt       NextInChain;
    UPInt       HashValue;
    C           Value;
    HashsetCachedEntry(const C& key, SPInt next);
    bool    IsEmpty() const          { return NextInChain == -2; }
    UPInt   GetCachedHash(UPInt maskValue) const  ;
    void    SetCachedHash(UPInt hashValue)        ;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    HashSetBase() : pTable(0)                       {   }
    UPInt GetSize() const
    {
        return pTable == NULL ? 0 : (UPInt)pTable->EntryCount;
    }
    struct ConstIterator
    {
        const C&    operator * () const
        {
            return pHash->E(Index).Value;
        }
        const C*    operator -> () const
        {
            return &pHash->E(Index).Value;
        }
        void    operator ++ ()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask &&
                    pHash->E(Index).IsEmpty())
                {
                    Index++;
                }
            }
        }
        bool    operator == (const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
            {
                return true;
            }
            else
            {
                return (pHash == it.pHash) && (Index == it.Index);
            }
        }
        bool    operator != (const ConstIterator& it) const
        {
            return ! (*this == it);
        }
        bool    IsEnd() const
        {
            return (pHash == 0) ||
                (pHash->pTable == 0) ||
                (Index > (SPInt)pHash->pTable->SizeMask);
        }
    public:
        ConstIterator(const SelfType* h, SPInt index)
            : pHash(h), Index(index)
        { }
    protected:
        const SelfType* pHash;
        SPInt           Index;
    };
    struct Iterator : public ConstIterator
    {
    public:
        Iterator(const SelfType* h, SPInt index)
            : ConstIterator(h, index)
        { }
    };
    Iterator    Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt  i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
        {
            i0++;
        }
        return Iterator(this, i0);
    }
    Iterator        End()           { return Iterator(0, 0); }
    ConstIterator   Begin() const   { return const_cast<SelfType*>(this)->Begin(); }
    ConstIterator   End() const     { return const_cast<SelfType*>(this)->End(); }
private:
    Entry& E(UPInt index)
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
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
struct ASStringNodeHolder
{
};
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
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
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace Render {
class ThreadCommandQueue
{
};
}}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform { namespace Render {
class Image;
}}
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
class Viewport
{
};
}}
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
namespace Scaleform { namespace GFx {
class ResourceReport;
class FileTypeConstants
{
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
    void        AddRef();
    void        Release();
    virtual ~Resource();
    virtual ResourceKey  GetKey()                        ;
    virtual unsigned        GetResourceTypeCode() const  ;
    virtual ResourceReport* GetResourceReport()          ;
};
class ResourceWeakLib : public ResourceLibBase
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDataDef;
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
    unsigned    GetFontFlags() const { return Flags; }
    bool        IsResolved() const          { return (Flags & FF_NotResolved) == 0; }
    static bool __stdcall MatchFontFlags_Static(unsigned fontFlags, unsigned matchFlags);
protected:
    float    Ascent;
    float    Descent;
    float    Leading;
    unsigned Flags;
};
}}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
struct  MemoryParams;
class   MemoryContext;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class ActionControl : public State
{
};
class UserEventHandler : public State
{
public:
    virtual void HandleEvent(class Movie* pmovie, const class Event& event) = 0;
};
class FontProvider : public State
{
};
class FontMap : public State
{
public:
    enum MapFontFlags
    {
        MFF_Original        = 0x0010,
        MFF_NoAutoFit       = 0x0020,
        MFF_Normal          = 0x0000,
        MFF_Italic          = 0x0001,
        MFF_Bold            = 0x0002,
        MFF_BoldItalic      = MFF_Italic | MFF_Bold,
        MFF_FauxItalic      = 0x0004,
        MFF_FauxBold        = 0x0008,
        MFF_FauxBoldItalic  = MFF_FauxItalic | MFF_FauxBold
    };
    class MapEntry
    {
    public:
        String         Name;
        float           ScaleFactor;
        MapFontFlags    Flags;
        unsigned UpdateFontFlags(unsigned originalFlags)
        {
            return (Flags == MFF_Original) ? originalFlags :
                   ((originalFlags & ~MFF_BoldItalic) | (Flags & ~MFF_FauxBoldItalic));
        }
        unsigned GetOverridenFlags() const
        {
            return (((Flags & MFF_FauxBoldItalic) ? Flags >> 2 : 0) & MFF_BoldItalic) | (Flags & MFF_NoAutoFit);
        }
    };
    bool            GetFontMapping(MapEntry* pentry, const char *pfontName);
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
struct ExporterInfo
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
public:
    virtual unsigned    GetVersion() const = 0;
    virtual unsigned    GetLoadingFrame() const = 0;
    virtual float       GetWidth() const = 0;
    virtual float       GetHeight() const = 0;
    virtual unsigned    GetFrameCount() const = 0;
    virtual float       GetFrameRate() const = 0;
    virtual RectF       GetFrameRect() const = 0;
    virtual unsigned    GetSWFFlags() const = 0;
    virtual const char* GetFileURL() const = 0;
    virtual void        WaitForLoadFinish(bool cancel = false) const = 0;
    virtual void        WaitForFrame(unsigned frame) const = 0;
    virtual unsigned    GetFileAttributesA() const = 0;
    virtual unsigned    GetMetadata(char *pbuff, unsigned buffSize) const = 0;
    virtual MemoryHeap* GetLoadDataHeap() const = 0;
    virtual MemoryHeap* GetBindDataHeap() const = 0;
    virtual MemoryHeap* GetImageHeap() const = 0;
    virtual Resource* GetMovieDataResource() const = 0;
    virtual const ExporterInfo*  GetExporterInfo() const  = 0;
    virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams,
                                               bool debugHeap) = 0;
    virtual Movie*   CreateInstance(const MemoryParams& memParams, bool initFirstFrame,
                                    ActionControl* actionControl, Render::ThreadCommandQueue* queue = 0)  = 0;
    virtual Movie*   CreateInstance(MemoryContext* memContext, bool initFirstFrame,
                                    ActionControl* actionControl, Render::ThreadCommandQueue* queue = 0) = 0;
    struct ImportVisitor
    {
    };
    virtual void    VisitImportedMovies(ImportVisitor* pvisitor) = 0;
    struct ResourceVisitor : public FileTypeConstants
    {
    };
    enum VisitResourceMask
    {
        ResVisit_NestedMovies   = 0x8000,
        ResVisit_Fonts          = 0x01,
        ResVisit_Bitmaps        = 0x02,
        ResVisit_GradientImages = 0x04,
        ResVisit_EditTextFields = 0x08,
        ResVisit_Sounds         = 0x10,
        ResVisit_Sprite         = 0x20,
        ResVisit_AllLocalImages = (ResVisit_Bitmaps | ResVisit_GradientImages),
        ResVisit_AllImages      = (ResVisit_Bitmaps | ResVisit_GradientImages | ResVisit_NestedMovies)
    };
};
class Value : public ListNode<Value>
{
    friend class MovieImpl;
};
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceBinding
{
    friend class MovieDefImpl;
};
}}
namespace Scaleform {
namespace GFx {
using Render::Font;
class FontResource : public Resource
{
public:
    Font*               GetFont()    const { return pFont; }
    static FontResource*    CreateFontResource(const char* pname, unsigned fontFlags,
                                               FontProvider* pprovider, ResourceWeakLib *plib);
private:
    Ptr<Font>               pFont;
};
}}
namespace Scaleform { namespace GFx {
class FontLib : public State
{
public:
    class FontResult
    {
        MovieDef*       pMovieDef;
        FontResource*   pFontResource;
    public:
        FontResult() { pMovieDef = 0; pFontResource = 0; }
        ~FontResult();
        MovieDef*     GetMovieDef() const { return pMovieDef; }
        FontResource* GetFontResource() const { return pFontResource; }
    };
    virtual bool        FindFont(FontResult *presult,
                                 const char* name, unsigned fontFlags,
                                 MovieDef* puserDef, StateBag *pstates,
                                 ResourceWeakLib* pweakLib = 0);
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
    enum FontFlags
    {
        FF_Italic               = Font::FF_Italic,
        FF_Bold                 = Font::FF_Bold,
        FF_BoldItalic           = Font::FF_BoldItalic,
        FF_Style_Mask           = Font::FF_Style_Mask,
        FF_NoAutoFit            = 0x20
    };
    FontHandle(FontManagerBase *pmanager, Font* pfont,
               const char* pfontName = 0, unsigned overridenFontFlags = 0);
    Font*               GetFont() const { return pFont; }
    const char*         GetFontName() const
    {
        return FontName.IsEmpty() ? GetFont()->GetName() : FontName.ToCStr();
    }
    unsigned            GetFontFlags() const
    {
        return GetFont()->GetFontFlags() | OverridenFontFlags;
    }
    unsigned            GetFauxFontStyle() const { return (OverridenFontFlags & FF_Style_Mask); }
    unsigned            GetFontStyle() const
    {
        return ((GetFont()->GetFontFlags() | GetFauxFontStyle()) & FF_Style_Mask);
    }
};
class FontManagerBase : public RefCountBase<FontManagerBase, StatRender_Text_Mem>
{
public:
    struct FontSearchPathInfo
    {
        int             Indent;
        StringBuffer    Info;
    };
};
}}}
namespace Scaleform { namespace GFx {
class FontHandle : public Render::Text::FontHandle
{
    friend class FontManager;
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
class FontManagerStates : public RefCountBaseNTS<FontManagerStates, StatMV_Other_Mem>, public StateBag
{
public:
    Ptr<FontLib>      pFontLib;
    Ptr<FontMap>      pFontMap;
    Ptr<FontProvider> pFontProvider;
};
class FontManager : public Render::Text::FontManagerBase
{
public:
    struct FontKey
    {
        const char*    pFontName;
        unsigned       FontStyle;
        FontKey(const char* pfontName, unsigned style)
            : pFontName(pfontName), FontStyle(style) { }
        static UPInt CalcHashCode(const char* pname, UPInt namelen, unsigned fontFlags)
        {
            UPInt hash = String::BernsteinHashFunctionCIS(pname, namelen);
            return (hash ^ (fontFlags & Font::FF_Style_Mask));
        }
    };
    struct NodePtr
    {
        FontHandle* pNode;
        mutable bool SearchedForNonDeviceFont;
        NodePtr(FontHandle* pnode) : pNode(pnode), SearchedForNonDeviceFont(false) { }
        bool operator == (const NodePtr& other) const;
        bool operator == (const FontKey &key) const
        {
            return (Font::MatchFontFlags_Static(pNode->GetFontFlags(), key.FontStyle) &&
                !String::CompareNoCase(pNode->GetFontName(), key.pFontName));
        }
    };
    struct NodePtrHashOp
    {
        UPInt  operator() (const NodePtr& other) const
        {
            FontHandle* pnode = other.pNode;
            const char* pfontName = pnode->GetFontName();
            return (UPInt) FontKey::CalcHashCode(pfontName, SFstrlen(pfontName),
                pnode->GetFont()->GetFontFlags() | pnode->GetFontStyle());
        }
        UPInt  operator() (const FontKey& data) const
        {
            return (UPInt) FontKey::CalcHashCode(data.pFontName, SFstrlen(data.pFontName), data.FontStyle);
        }
    };
    typedef HashSetLH<NodePtr, NodePtrHashOp, NodePtrHashOp> FontSet;
protected:
    FontSet                 CreatedFonts;
    Array<Ptr<MovieDataDef> >  FontMovies;
    MovieDefImpl*           pDefImpl;
    ResourceWeakLib*        pWeakLib;
    FontManagerStates*      pState;
    Ptr<FontHandle>         pEmptyFont;
    FontMap::MapEntry       FontMapEntry;
    MovieImpl*              pMovie;
    Ptr<FontHandle>      pIMECandidateFont;
    FontHandle*             FindOrCreateHandle(const char* pfontName, unsigned matchFontFlags,
                                                FontResource** ppfoundFont, FontSearchPathInfo* searchInfo);
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
private:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<ResourceWeakLib>    pWeakResourceLib;
public:
    ResourceWeakLib* GetWeakLib() const  { return pWeakResourceLib; }
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    ResourceWeakLib*    GetWeakLib() const          { return pLoaderImpl->GetWeakLib(); }
    virtual void            VisitResources(ResourceVisitor* pvisitor, unsigned visitMask = ResVisit_AllImages);
    virtual Resource*       GetResource(const char *pexportName) const;
    struct SearchInfo
    {
        enum SearchStatus
        {
            NotFound = 0,
            FoundInResources,
            FoundInResourcesNoGlyphs,
            FoundInResourcesNeedFaux,
            FoundInImports,
            FoundInImportsFontLib,
            FoundInExports
        } Status;
        typedef HashSet<String, String::NoCaseHashFunctor> StringSet;
        StringSet ImportSearchUrls;
        String   ImportFoundUrl;
    };
    virtual FontResource*   GetFontResource(const char* pfontName, unsigned styleFlags, SearchInfo* psearchInfo = 0);
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
    MemoryHeap*    pHeap;
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
private:
    enum { buff_max_size = N, align = A };
    char  Buff[buff_max_size];
    char* BuffPtr;
    UPInt BuffSize;
};
}
namespace Scaleform {
class LocaleProvider;
class FmtResource
{
};
class Formatter : public FmtResource
{
};
class FormatterFactory
{
};
class MsgFormat : String::InitStruct
{
public:
    class Sink
    {
        friend class MsgFormat;
    public:
        Sink(String& str)
            : Type(tStr), SinkData(str) {}
        Sink(StringBuffer& buffer)
            : Type(tStrBuffer), SinkData(buffer) {}
        Sink(const StringDataPtr& strData)
            : Type(tDataPtr), SinkData(strData) {}
    private:
        enum DataType {tStr, tStrBuffer, tDataPtr};
        struct StrDataType
        {
            const char*     pStr;
            UPInt           Size;
        };
        union SinkDataType
        {
        public:
            SinkDataType(String& str)
                : pStr(&str)
            {
            }
            SinkDataType(StringBuffer& buffer)
                : pStrBuffer(&buffer)
            {
            }
            SinkDataType(const StringDataPtr& strData)
            {
                DataPtr.pStr = strData.ToCStr();
                DataPtr.Size = strData.GetSize();
            }
        public:
            String*         pStr;
            StringBuffer*   pStrBuffer;
            StrDataType     DataPtr;
        };
        DataType            Type;
        SinkDataType        SinkData;
    };
public:
    MsgFormat(const Sink& r);
    ~MsgFormat();
public:
    typedef StackMemPool<> MemoryPoolType;
    void Parse(const char* fmt);
    template <typename T>
    void FormatD1(const T& v);
    void FinishFormatD();
    UPInt GetStrSize() const
    {
        return StrSize;
    }
private:
    enum ERecType {eStrType, eParamStrType, eFmtType};
    struct str_ptr
    {
        const char*     Str;
        unsigned char   Len;
        unsigned char   ArgNum;
    };
    struct fmt_ptr
    {
        Scaleform::Formatter* Formatter;
        bool            Allocated;
    };
    union fmt_value
    {
        str_ptr         String;
        fmt_ptr         Formatter;
    };
    class fmt_record
    {
    private:
        ERecType    RecType;
        fmt_value   RecValue;
    };
private:
    template <typename T, UPInt SS = 8, class DA = Array<T> >
    class StackArray
    {
    private:
        UPInt   Size;
        DA      DynamicArray;
        char    StaticArray[SS * sizeof(T)];
    };
private:
    typedef StackArray<fmt_record, 16, ArrayPOD<fmt_record> > DataType;
    UInt8                   EscapeChar;
    UInt8                   FirstArgNum;
    UInt16                  NonPosParamNum;
    UInt16                  UnboundFmtrInd;
    UPInt                   StrSize;
    SPInt                   DataInd;
    const LocaleProvider*   pLocaleProvider;
    const Sink              Result;
    DataType                Data;
    MemoryPoolType          MemPool;
};
template <typename T1>
inline
UPInt Format(
    const MsgFormat::Sink& result,
    const char* fmt,
    const T1& v1
    )
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}
template <typename T1, typename T2>
inline
UPInt Format(
    const MsgFormat::Sink& result,
    const char* fmt,
    const T1& v1,
    const T2& v2
    )
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}
template <typename T1, typename T2, typename T3>
inline
UPInt Format(
    const MsgFormat::Sink& result,
    const char* fmt,
    const T1& v1,
    const T2& v2,
    const T3& v3
    )
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FormatD1(v3);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}
}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    FontResource*       FindRegisteredFont(const char* pfontName,
                                           unsigned matchFontFlags,
                                           MovieDef** ppsrcMovieDef) const;
};
}}
namespace Scaleform { namespace GFx {
const char* FontFlagsToString(unsigned matchFontFlags);
// src: Scaleform GFx 4.3.28 Src/GFx/GFx_FontManager.cpp:150-301
// AddSearchInfo free functions in namespace Scaleform::GFx bound by address.
// 0x1422df580 shares its code address with AppendFontDumpLine via COMDAT folding.
void AddSearchInfo(FontManager::FontSearchPathInfo* psearchInfo, const char* line);
void AddSearchInfo(FontManager::FontSearchPathInfo* psearchInfo, const char* pfontname, unsigned flags, bool fontlib_installed,
                   const MovieDefImpl::SearchInfo& resSearchInfo);
void AddSearchInfo(FontManager::FontSearchPathInfo* psearchInfo, const char* pfontname, unsigned flags, bool fontlib_installed,
                   const MovieDefImpl::SearchInfo& resSearchInfo)
{
    char buff[1024];
    StringDataPtr buffData(buff, sizeof(buff));

    if (!psearchInfo)
        return;
    if(resSearchInfo.Status == MovieDefImpl::SearchInfo::FoundInResources)
    {
        Format(buffData, "Movie resource: \"{0}\" {1} found.", pfontname, FontFlagsToString(flags));
        AddSearchInfo(psearchInfo, buff);
        return;
    }
    if(resSearchInfo.Status == MovieDefImpl::SearchInfo::FoundInResourcesNeedFaux)
    {
        Format(buffData, "Movie resource: \"{0}\" {1} found, requires faux", pfontname, FontFlagsToString(flags));
        AddSearchInfo(psearchInfo, buff);
        return;
    }
    if(resSearchInfo.Status == MovieDefImpl::SearchInfo::FoundInResourcesNoGlyphs)
    {
        Format(buffData, "Movie resource: \"{0}\" {1} ref found, requires FontLib/Map/Provider.",
                            pfontname, FontFlagsToString(flags));
        AddSearchInfo(psearchInfo, buff);
        return;
    }

    Format(buffData, "Movie resource: \"{0}\" {1} not found.", pfontname, FontFlagsToString(flags));
    AddSearchInfo(psearchInfo, buff);
    if(resSearchInfo.Status == MovieDefImpl::SearchInfo::FoundInImports ||
       (resSearchInfo.Status == MovieDefImpl::SearchInfo::FoundInImportsFontLib && !fontlib_installed) )
    {
        Format(buffData, "Imports       : \"{0}\" {1} found in \"{2}\".",
                 pfontname, FontFlagsToString(flags), resSearchInfo.ImportFoundUrl);
        AddSearchInfo(psearchInfo, buff);
        return;
    }
    if(resSearchInfo.Status == MovieDefImpl::SearchInfo::FoundInImportsFontLib)
    {
        Format(buffData, "Imports       : \"{0}\" {1} import delegates to font library.",
                 pfontname, FontFlagsToString(flags));
        AddSearchInfo(psearchInfo, buff);
        return;
    }
    Format(buffData, "Imports       : \"{0}\" {1} not found.", pfontname, FontFlagsToString(flags));
    AddSearchInfo(psearchInfo, buff);
    if (resSearchInfo.ImportSearchUrls.GetSize() > 0)
    {
        String tmp;
        for(MovieDefImpl::SearchInfo::StringSet::ConstIterator it = resSearchInfo.ImportSearchUrls.Begin();
                it != resSearchInfo.ImportSearchUrls.End(); ++it)
        {
            if (it != resSearchInfo.ImportSearchUrls.Begin())
                tmp += ", ";
            tmp += String("\"") + *it + "\"";
        }
        Format(buffData, "              : {0}.", tmp);
        AddSearchInfo(psearchInfo, buff);
    }
    if(resSearchInfo.Status == MovieDefImpl::SearchInfo::FoundInExports)
    {
        Format(buffData, "Exported      : \"{0}\" {1} found.", pfontname, FontFlagsToString(flags));
        AddSearchInfo(psearchInfo, buff);
        return;
    }
    Format(buffData, "Exported      : \"{0}\" {1} not found.", pfontname, FontFlagsToString(flags));
    AddSearchInfo(psearchInfo, buff);
}
}
}
