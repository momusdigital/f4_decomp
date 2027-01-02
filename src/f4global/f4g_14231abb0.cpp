// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ShapeSwf.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14231abb0
extern "C" void* memmove(void* dst, const void* src, size_t count);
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
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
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
    virtual void    FUN_14210ebf0() = 0;
    virtual void    FUN_14210ec90() = 0;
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
    static MemoryHeap *DAT_146577eb0;
    static void* __stdcall Alloc(UPInt size, const AllocInfo& info)                ;
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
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
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    FUN_14210ebf0();
     void    FUN_14210ec90();
};
class RefCountVImpl : public RefCountImplCore
{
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
    inline Ptr(const Ptr<C> &src)
    {
        if (src.pObject) src.pObject->FUN_14210ebf0();
        pObject = src.pObject;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->FUN_14210ec90();
    }
    inline C* operator -> ()  const        { return pObject; }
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
namespace Scaleform { namespace Render {
class Color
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
}}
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
    static void Construct(void* p, const T& source);
    static void ConstructArray(void* p, UPInt count);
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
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
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "Src/Kernel/SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "Src/Kernel/SF_Array.h", 142);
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
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "Src/Kernel/SF_Array.h", 161);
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
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Resize(UPInt newSize)       { Data.Resize(newSize); }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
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
}
namespace Scaleform {
class String
{
public:
    const char* ToCStr() const          ;
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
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
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace GFx {
struct StreamContext
{
};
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
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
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
};
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
struct ImageFillMode
{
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
struct ShapePosInfo
{
};
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
};
struct FillStyleType
{
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
};
struct DashArray : public RefCountBase<DashArray, StatRender_TreeCache_Mem>
{
};
struct StrokeStyleType
{
    float               Width;
    float               Units;
    unsigned            Flags;
    float               Miter;
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
    Ptr<DashArray>      pDashes;
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
class PathAllocator : public NewOverrideBase<StatMD_CharDefs_Mem>
{
public:
    UByte* AllocRawPath(UInt32 sizeInBytes);
    bool   ReallocLastBlock(UByte* ptr, UInt32 oldSize, UInt32 newSize);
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
typedef Array<FillStyleType, StatMD_ShapeData_Mem> FillStyleArrayTemp;
typedef Array<StrokeStyleType, StatMD_ShapeData_Mem> StrokeStyleArrayTemp;
class ShapeDataBase : public ShapeDataInterface
{
    friend class ShapeSwfReader;
public:
    enum
    {
        Flags_TexturedFill       = 1,
        Flags_Sfactor20          = 2,
        Flags_NeedsResolving     = 4,
        Flags_NonZeroFill        = 8,
        Flags_ValidBounds        = 0x10,
        Flags_StylesSupport      = 0x40,
        Flags_S9GSupport         = 0x80
    };
    virtual void    SetBoundsLocal(const RectF&)    ;
    virtual void    SetRectBoundsLocal(const RectF&) ;
    void            SetValidBoundsFlag(bool flag)   ;
private:
    const UByte*    Paths;
    UByte           Flags;
};
class ConstShapeWithStyles : public ShapeDataBase
{
public:
    virtual bool    Read(LoadProcess* p, TagType tagType, unsigned lenInBytes, bool withStyle);
private:
    UByte*                  Styles;
    unsigned                FillStylesNum;
    unsigned                StrokeStylesNum;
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
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
public:
    inline void LogWarning(const char* pfmt, ...) const ;
    inline void LogParse(const char* pfmt, ...) const ;
    inline void LogParseShape(const char* pfmt, ...) const ;
};
}}
namespace Scaleform {
namespace GFx {
class Stream : public LogBase<Stream>
{
public:
    Stream(const UByte* pbuffer, unsigned bufSize, MemoryHeap* pheap,
           Log *plog, ParseControl *pparseControl);
    void            Align()  ;
    unsigned        ReadUInt(unsigned bitcount);
    int             ReadSInt(unsigned bitcount);
    unsigned        ReadUInt1();
    inline UByte   ReadU8();
    inline int   Tell();
    void            SetPosition(int pos);
    String& GetFileName() ;
    void            ReadRect(RectF *pr);
    int             ReadToBuffer(UByte* pdestBuf, unsigned sz);
    Log*            GetLog() const;
    bool            IsVerboseParseShape() const;
    ParseControl*      GetParseControl() const ;
};
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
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
class MovieBindProcess;
struct SWFProcessInfo
{
};
class LoaderTask : public Task
{
protected:
    Ptr<LoadStates>         pLoadStates;
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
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
        PathAllocator*      GetPathAllocator()          { return pPathAllocator; }
    };
};
}}
namespace Scaleform {
namespace GFx {
struct TempBindData : public NewOverrideBase<Stat_Default_Mem>
{
};
class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    typedef MovieDataDef::LoadTaskData LoadTaskData;
private:
    unsigned                ParseFlags;
    Ptr<MovieBindProcess>   pBindProcess;
    Ptr<LoadTaskData>       pLoadData;
public:
    inline  Stream* GetStream()          ;
    inline  void       SetAltStream(Stream* ns) ;
    inline UInt8    ReadU8()                ;
    inline UInt16   ReadU16()               ;
    inline void     AlignStream()           ;
    inline int      Tell()                  ;
    MemoryHeap*     GetLoadHeap() const             { return pLoadData->GetHeap(); }
    PathAllocator*  GetPathAllocator() const        { return pLoadData->GetPathAllocator(); }
};
}}
namespace Scaleform { namespace GFx {
class FillStyleSwfReader
{
public:
    FillStyleSwfReader(FillStyleType& fillStyle) ;
    bool HasTextureFill() const ;
    bool NeedsResolving() const ;
    void    Read(LoadProcess* p, TagType tagType);
};
class StrokeStyleSwfReader
{
public:
    StrokeStyleSwfReader(StrokeStyleType& strokeStyle) ;
    bool HasTextureFill() const ;
    bool NeedsResolving() const ;
    void    Read(LoadProcess* p, TagType tagType);
};
class ShapeSwfReader
{
    ShapeDataBase&       Shape;
    PathAllocator*       pAllocator;
    FillStyleArrayTemp   FillStyles;
    StrokeStyleArrayTemp StrokeStyles;
private:
    int ReadFillStyles(LoadProcess* p, TagType tagType);
    int ReadStrokeStyles(LoadProcess* p, TagType tagType);
public:
    ShapeSwfReader(ShapeDataBase& shape, PathAllocator* pallocator)
        : Shape(shape), pAllocator(pallocator) {}
    bool Read(LoadProcess* p, TagType tagType, unsigned lenInBytes, bool withStyle);
    unsigned GetFillStyleCount() const   { return (unsigned)FillStyles.GetSize(); }
    unsigned GetStrokeStyleCount() const { return (unsigned)StrokeStyles.GetSize(); }
    const FillStyleType*   GetFillStyle(UPInt i) const   { return &FillStyles[i];   }
    const StrokeStyleType* GetStrokeStyle(UPInt i) const { return &StrokeStyles[i]; }
};
// @f4-second-body 0x14231c840
int    ShapeSwfReader::ReadFillStyles(LoadProcess* p, TagType tagType)
{
    unsigned fillStyleCount = p->ReadU8();
    if (tagType > Tag_DefineShape)
    {
        if (fillStyleCount == 0xFF)
            fillStyleCount = p->ReadU16();
    }
    int off = p->Tell();
    p->LogParse("  GFx_ReadFillStyles: count = %d\n", fillStyleCount);
    unsigned baseIndex = (unsigned)FillStyles.GetSize();
    if (fillStyleCount)
        FillStyles.Resize(baseIndex + fillStyleCount);
    for (unsigned i = 0; i < fillStyleCount; i++)
    {
        p->AlignStream();
        FillStyleSwfReader fr(FillStyles[baseIndex + i]);
        fr.Read(p, tagType);
        if (fr.HasTextureFill())
            Shape.Flags |= ShapeDataBase::Flags_TexturedFill;
        if (fr.NeedsResolving())
            Shape.Flags |= ShapeDataBase::Flags_NeedsResolving;
    }
    return off;
}
// @f4-second-body 0x14231d380
int    ShapeSwfReader::ReadStrokeStyles(LoadProcess* p, TagType tagType)
{
    unsigned lineStyleCount = p->ReadU8();
    p->LogParse("  GFx_ReadStrokeStyles: count = %d\n", lineStyleCount);
    if (lineStyleCount == 0xFF)
    {
        lineStyleCount = p->ReadU16();
        p->LogParse("  GFx_ReadStrokeStyles: count2 = %d\n", lineStyleCount);
    }
    int off = p->Tell();
    unsigned baseIndex = (unsigned)StrokeStyles.GetSize();
    StrokeStyles.Resize(baseIndex + lineStyleCount);
    for (unsigned i = 0; i < lineStyleCount; i++)
    {
        p->AlignStream();
        StrokeStyleSwfReader sr(StrokeStyles[baseIndex + i]);
        sr.Read(p, tagType);
        if (sr.HasTextureFill())
            Shape.Flags |= ShapeDataBase::Flags_TexturedFill;
        if (sr.NeedsResolving())
            Shape.Flags |= ShapeDataBase::Flags_NeedsResolving;
    }
    return off;
}
// @f4-second-body 0x14231b6c0
bool    ShapeSwfReader::Read(LoadProcess* p, TagType tagType, unsigned lenInBytes, bool withStyle)
{
    PathAllocator* ppathAllocator = pAllocator? pAllocator : p->GetPathAllocator();
    Stream*  in = p->GetStream();
    Shape.Flags = 0;
    int stylesLen;
    if (withStyle)
    {
        int curOffset = in->Tell();
        Shape.SetValidBoundsFlag(true);
        RectF bounds;
        in->ReadRect(&bounds);
        Shape.SetBoundsLocal(bounds);
        if ((tagType == Tag_DefineShape4) || (tagType == Tag_DefineFont3))
        {
            RectF rectBound;
            in->ReadRect(&rectBound);
            Shape.SetRectBoundsLocal(rectBound);
            in->ReadU8();
        }
        else
            Shape.SetRectBoundsLocal(bounds);
        ReadFillStyles(p, tagType);
        ReadStrokeStyles(p, tagType);
        stylesLen = in->Tell() - curOffset;
    }
    else
        stylesLen = 0;
    unsigned shapeLen = (unsigned)lenInBytes - stylesLen;
    unsigned memBlockSize = shapeLen;
    unsigned originalShapeLen = shapeLen;
    UByte *pmemBlock = ppathAllocator->AllocRawPath(memBlockSize);
    if (!pmemBlock)
    {
        in->LogWarning("Corrupted shape detected in file %s",
            in->GetFileName().ToCStr());
        return false;
    }
    UByte *ptr = pmemBlock;
    in->Align();
    in->ReadToBuffer(ptr, shapeLen);
    float sfactor = 1.0f;
    if (tagType == Tag_DefineFont3)
    {
        sfactor = 1.0f / 20.0f;
        Shape.Flags |= ShapeDataBase::Flags_Sfactor20;
    }
    Stream* poriginalStream = in;
    Stream ss(ptr, shapeLen, p->GetLoadHeap(), in->GetLog(), in->GetParseControl());
    in = &ss;
    p->SetAltStream(in);
    in->Align();
    int numFillBits = in->ReadUInt(4);
    int numLineBits = in->ReadUInt(4);
    if (withStyle)
        in->LogParse("  ShapeCharacter read: nfillbits = %d, nlinebits = %d\n", numFillBits, numLineBits);
    int fillBase = 0;
    int lineBase = 0;
    int moveX = 0, moveY = 0;
    int numMoveBits = 0;
    unsigned totalPathsCount = 0;
    unsigned totalShapesCount = 0;
    int curEdgesCount = 0;
    int curPathsCount = 0;
    bool shapeIsCorrupted = false;
    while(!shapeIsCorrupted)
    {
        int typeFlag = in->ReadUInt1();
        if (typeFlag == 0)
        {
            int flags = in->ReadUInt(5);
            if (flags == 0)
            {
                if (curEdgesCount > 0)
                {
                    ++totalPathsCount;
                    curEdgesCount = 0;
                    ++curPathsCount;
                }
                break;
            }
            if (flags & 0x01)
            {
                if (curEdgesCount > 0)
                {
                    ++totalPathsCount;
                    curEdgesCount = 0;
                    ++curPathsCount;
                }
                numMoveBits = in->ReadUInt(5);
                moveX = in->ReadSInt(numMoveBits);
                moveY = in->ReadSInt(numMoveBits);
                if (in->IsVerboseParseShape())
                    in->LogParseShape("  ShapeCharacter read: moveto %4g %4g\n", (float) moveX * sfactor, (float) moveY * sfactor);
            }
            if ((flags & 0x02) && numFillBits > 0)
            {
                if (curEdgesCount > 0)
                {
                    ++totalPathsCount;
                    curEdgesCount = 0;
                    ++curPathsCount;
                }
                int style = in->ReadUInt(numFillBits);
                if (in->IsVerboseParseShape())
                {
                    if (style > 0)
                    {
                        style += fillBase;
                    }
                    in->LogParseShape("  ShapeCharacter read: fill0 = %d\n", style);
                }
            }
            if ((flags & 0x04) && numFillBits > 0)
            {
                if (curEdgesCount > 0)
                {
                    ++totalPathsCount;
                    curEdgesCount = 0;
                    ++curPathsCount;
                }
                int style = in->ReadUInt(numFillBits);
                if (in->IsVerboseParseShape())
                {
                    if (style > 0)
                    {
                        style += fillBase;
                    }
                    in->LogParseShape("  ShapeCharacter read: fill1 = %d\n", style);
                }
            }
            if ((flags & 0x08) && numLineBits > 0)
            {
                if (curEdgesCount > 0)
                {
                    ++totalPathsCount;
                    curEdgesCount = 0;
                    ++curPathsCount;
                }
                int style = in->ReadUInt(numLineBits);
                if (style > 0)
                {
                    style += lineBase;
                }
                if (in->IsVerboseParseShape())
                    in->LogParseShape("  ShapeCharacter read: line = %d\n", style);
            }
            if (flags & 0x10)
            {
                in->LogParse("  ShapeCharacter read: more fill styles\n");
                if (curPathsCount > 0)
                {
                    ++totalShapesCount;
                    curPathsCount = 0;
                }
                if (curEdgesCount > 0)
                {
                    ++totalPathsCount;
                    curEdgesCount = 0;
                    ++curPathsCount;
                }
                fillBase = (int)FillStyles.GetSize();
                lineBase = (int)StrokeStyles.GetSize();
                int fsoff = in->Tell();
                int foff = ReadFillStyles(p, tagType);
                int moff = in->Tell();
                int loff = ReadStrokeStyles(p, tagType);
                int eoff = in->Tell();
                if (moff != foff)
                {
                    if (foff > moff || unsigned(moff) > originalShapeLen)
                    {
                        shapeIsCorrupted = true;
                        break;
                    }
                    else
                    {
                        if ((int)FillStyles.GetSize() > fillBase)
                        {
                            *(ptr + fsoff) = 0xFF;
                            *(ptr + fsoff + 1) = UByte((fillBase >> 16) & 0xFF);
                            *(ptr + fsoff + 2) = UByte((fillBase >> 8) & 0xFF);
                            *(ptr + fsoff + 3) = UByte((fillBase) & 0xFF);
                            foff += 4 - (foff - fsoff);
                        }
                        memmove(ptr + foff, ptr + moff, loff - moff);
                        loff -= moff - foff;
                        moff = foff;
                    }
                }
                if (loff != eoff)
                {
                    if (loff > eoff || unsigned(eoff) > originalShapeLen)
                    {
                        shapeIsCorrupted = true;
                        break;
                    }
                    else
                    {
                        if ((int)StrokeStyles.GetSize() > lineBase)
                        {
                            *(ptr + moff) = 0xFF;
                            *(ptr + moff + 1) = UByte((lineBase >> 16) & 0xFF);
                            *(ptr + moff + 2) = UByte((lineBase >> 8) & 0xFF);
                            *(ptr + moff + 3) = UByte((lineBase) & 0xFF);
                            loff += 4 - (loff - moff);
                        }
                        memmove(ptr + loff, ptr + eoff, shapeLen - eoff);
                        shapeLen -= eoff - loff;
                    }
                }
                in->SetPosition(loff);
                numFillBits = in->ReadUInt(4);
                numLineBits = in->ReadUInt(4);
            }
        }
        else
        {
            int edgeFlag = in->ReadUInt1();
            ++curEdgesCount;
            if (edgeFlag == 0)
            {
                unsigned numbits = 2 + in->ReadUInt(4);
                int cx = in->ReadSInt(numbits);
                int cy = in->ReadSInt(numbits);
                int ax = in->ReadSInt(numbits);
                int ay = in->ReadSInt(numbits);
                if (in->IsVerboseParseShape())
                {
                    in->LogParseShape("  ShapeCharacter read: curved edge   = %4g %4g - %4g %4g - %4g %4g\n",
                        (float) moveX * sfactor, (float) moveY * sfactor,
                        (float) (moveX + cx) * sfactor, (float) (moveY + cy) * sfactor,
                        (float) (moveX + cx + ax ) * sfactor, (float) (moveY + cy + ay ) * sfactor);
                }
                moveX += ax + cx;
                moveY += ay + cy;
            }
            else
            {
                unsigned numbits = 2 + in->ReadUInt(4);
                int lineFlag = in->ReadUInt1();
                int dx = 0, dy = 0;
                if (lineFlag)
                {
                    dx = in->ReadSInt(numbits);
                    dy = in->ReadSInt(numbits);
                }
                else
                {
                    int vertFlag = in->ReadUInt1();
                    if (vertFlag == 0) {
                        dx = in->ReadSInt(numbits);
                    } else {
                        dy = in->ReadSInt(numbits);
                    }
                }
                if (in->IsVerboseParseShape())
                {
                    in->LogParseShape("  ShapeCharacter read: straight edge = %4g %4g - %4g %4g\n",
                        (float)moveX * sfactor, (float)moveY * sfactor,
                        (float)(moveX + dx) * sfactor, (float)(moveY + dy) * sfactor);
                }
                moveX += dx;
                moveY += dy;
            }
        }
        shapeIsCorrupted = ((unsigned)in->Tell() > originalShapeLen);
    }
    unsigned newMemBlockSize = memBlockSize - (originalShapeLen - shapeLen);
    if (!shapeIsCorrupted && newMemBlockSize < (1L << 21))
    {
        if (memBlockSize > newMemBlockSize)
        {
            ppathAllocator->ReallocLastBlock(pmemBlock, memBlockSize, newMemBlockSize);
        }
    }
    else
    {
        shapeIsCorrupted = true;
        in->LogWarning("Corrupted shape detected in file %s",
                       poriginalStream->GetFileName().ToCStr());
        unsigned offset = 0;
        unsigned newMemBlockSize = 1 + 1 ;
        pmemBlock[offset++] = 0;
        pmemBlock[offset++] = 0;
        if (memBlockSize > newMemBlockSize)
        {
            ppathAllocator->ReallocLastBlock(pmemBlock, memBlockSize, newMemBlockSize);
        }
    }
    Shape.Paths = pmemBlock;
    p->SetAltStream(0);
    return !shapeIsCorrupted;
}
bool    ConstShapeWithStyles::Read(LoadProcess* p, TagType tagType, unsigned lenInBytes, bool withStyle)
{
    ShapeSwfReader reader(*this, p->GetPathAllocator());
    if (!reader.Read(p, tagType, lenInBytes, withStyle))
        return false;
    FillStylesNum   = reader.GetFillStyleCount();
    StrokeStylesNum = reader.GetStrokeStyleCount();
    MemoryHeap* pheap = p->GetLoadHeap();
    if (FillStylesNum || StrokeStylesNum)
    {
        Styles = (UByte*)Scaleform::Memory::AllocInHeap((pheap),(sizeof(FillStyleType) * FillStylesNum + sizeof(StrokeStyleType) * StrokeStylesNum));
        FillStyleType* destFillStyles = (FillStyleType*)Styles;
        for (unsigned i = 0; i < FillStylesNum; ++i)
        {
            Construct<FillStyleType>(destFillStyles, *reader.GetFillStyle(i));
            ++destFillStyles;
        }
        StrokeStyleType* destStrokeStyles = (StrokeStyleType*)destFillStyles;
        for (unsigned i = 0; i < StrokeStylesNum; ++i)
        {
            Construct<StrokeStyleType>(&destStrokeStyles[i], *reader.GetStrokeStyle(i));
        }
    }
    else
        Styles = 0;
    return true;
}
}}
