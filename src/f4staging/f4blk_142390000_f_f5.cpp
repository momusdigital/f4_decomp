// src/f4staging/f4blk_142390000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14239fb10
namespace f4m_14239fb10 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_FontGlyphPacker.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14239fb10
typedef __int64 ptrdiff_t;
extern "C" void* memset(void* dst, int value, size_t count);
extern "C" float floorf(float x);
extern "C" float ceilf(float x);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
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
    static MemoryHeap *DAT_146577eb0;
    static void* __stdcall Alloc(UPInt size, const AllocInfo& info)                ;
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) ;            void operator delete(void *p, Scaleform::MemoryHeap*) ;
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
public:
    static void Free(void *p)
    {
        Memory::Free(p);
    }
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
    static void Destruct(T* p);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() ;
};
template<class T>
class ConstructorCPP
{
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
    void Reserve(UPInt newCapacity)
    {
        BaseType::Reserve(this, newCapacity);
    }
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
    void    Reserve(UPInt newCapacity)
    {
        if (newCapacity > Data.GetCapacity())
            Data.Reserve(newCapacity);
    }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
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
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) ;            void operator delete(void *p, Scaleform::MemoryHeap*) ;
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() ;
    inline Ptr(C &robj) ;
    template<class R>
    inline const Ptr<C>& operator = (const Ptr<R> &src);
    inline C* GetPtr() const               ;
    inline C* operator -> ()  const        ;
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
    inline Size(T width, T height)     ;
};
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline T Width() const     ;
    inline T Height() const    ;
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
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
class String
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    void Clear()
    {
        if (pTable)
        {
            for (UPInt i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry*  e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
    }
private:
    Entry& E(UPInt index)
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
    C   First;
    U   Second;
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    bool    IsEmpty() const            { return NextInChain == -2;  }
    void    Clear()
    {
        Value.~C();
        NextInChain = -2;
    }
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
public:
    inline void    Clear() { mHash.Clear(); }
    inline void    Add(const C& key, const U& value);
    inline U*  Get(const C& key);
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
namespace Scaleform { namespace GFx {
class ResourceId
{
public:
    inline  ResourceId   GenerateNextId();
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
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};
template<class T, int SID=Stat_Default_Mem>
class ArrayUnsafe :
    public ArrayUnsafeBase<T, AllocatorGH<T, SID> >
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
    UByte*      pData;
};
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
class ImageData
{
public:
    ImagePlane* pPlanes;
};
class Image;
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
public:
    virtual ImageSize       GetSize() const     = 0;
};
class Image : public ImageBase
{
};
class RawImage : public Image
{
public:
    static RawImage* __stdcall    Create(ImageFormat format, unsigned mipLevels,
                                          const ImageSize& size, unsigned use,
                                          MemoryHeap* pheap = 0,
                                          ImageUpdateSync* pupdateSync = 0);
    bool                    GetImageData(ImageData* pdata);
};
}}
namespace Scaleform { namespace Render {
struct ShapePosInfo
{
};
enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};
enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0,
    Edge_MaxCoord = 6
};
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
class   ImageCreator;
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
protected:
    StateType       SType;
};
class FontPackParams : public State
{
public:
    struct TextureConfig
    {
        int     NominalSize;
        int     PadPixels;
        int     TextureWidth, TextureHeight;
    };
public:
    static const float          GlyphBoundBox;
    bool            GetUseSeparateTextures() const    ;
    int             GetGlyphCountLimit() const        { return GlyphCountLimit; }
private:
    TextureConfig   PackTextureConfig;
    bool            SeparateTextures;
    int             GlyphCountLimit;
};
}}
namespace Scaleform { namespace Render {
class LinearHeap
{
    struct PageType
    {
    };
private:
    MemoryHeap*     pHeap;
    UPInt           Granularity;
    PageType*       pPagePool;
    PageType*       pLastPage;
    UPInt           MaxPages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
}}
namespace Scaleform { namespace GFx {
class ImageResource : public Resource
{
public:
    ImageResource(Render::Image* pimage, ResourceUse use = Use_Bitmap);
};
}}
namespace Scaleform { namespace Render {
struct TextureGlyph : public RefCountBase<TextureGlyph, Stat_Default_Mem>
{
    Ptr<Image>  pImage;
    RectF       UvBounds;
    PointF      UvOrigin;
    unsigned    BindIndex;
};
}}
namespace Scaleform {
template<class T>
class ConstructorPagedPOD : public ConstructorPOD<T>
{
};
template<class T, int SID> struct AllocatorPagedLH_POD : AllocatorBaseLH<SID>, ConstructorPagedPOD<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
private:
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};
template<class T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedLH_POD :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedLH_POD<T, SID> >
{
};
}
namespace Scaleform {
namespace GFx {
using Render::Font;
using Render::TextureGlyph;
class TextureGlyphData : public RefCountBaseNTS<TextureGlyphData, StatMD_Fonts_Mem>
{
public:
    typedef FontPackParams::TextureConfig TextureConfig;
public:
    TextureGlyphData(unsigned glyphCount = 0, bool isLoadedFromFile = false);
    void    SetTextureConfig(const TextureConfig& config)  ;
    const TextureGlyph&     GetTextureGlyph(unsigned glyphIndex) const;
    void                    AddTextureGlyph(unsigned glyphIndex, const TextureGlyph& glyph);
    void                    AddTexture(ResourceId textureId, ImageResource* pimageRes);
};
class FontResource : public Resource
{
public:
    Font*               GetFont()    const { return pFont; }
    inline unsigned         GetGlyphShapeCount() const          ;
private:
    Ptr<Font>               pFont;
};
}}
namespace Scaleform { namespace Render {
class RectPacker
{
    enum { SID = Stat_Default_Mem };
public:
    struct RectType
    {
        unsigned x, y, Id;
    };
    struct PackType
    {
        unsigned NumRects;
    };
    void Clear();
    void AddRect(unsigned w, unsigned h, unsigned id);
    void Pack();
    UPInt           GetNumPacks()          const ;
    const PackType& GetPack(UPInt packIdx) const ;
    const RectType& GetRect(const PackType& pack, unsigned rectIdx) const;
private:
    struct NodeType
    {
    };
    unsigned                                Width;
    unsigned                                Height;
    unsigned                                NumPacked;
    unsigned                                MinWidth;
    unsigned                                MinHeight;
    ArrayPagedLH_POD<RectType, 8, 64, SID>  SrcRects;
    ArrayPagedLH_POD<RectType, 8, 64, SID>  PackedRects;
    ArrayPagedLH_POD<PackType, 4, 16, SID>  Packs;
    ArrayPagedLH_POD<NodeType, 8, 64, SID>  PackTree;
    ArrayPagedLH_POD<unsigned, 6, 64, SID>  Failed;
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class Rasterizer : public TessBase
{
public:
    enum FillRuleType
    {
        FillNonZero,
        FillEvenOdd
    };
    virtual void        Clear();
private:
    struct Cell
    {
        int x, y, Cover, Area;
    };
    struct SortedY
    {
    };
    LinearHeap                  LHeap;
    FillRuleType                FillRule;
    float                       Gamma1;
    float                       Gamma2;
    UByte                       GammaLut[2][256];
    ArrayPaged<Cell, 4, 16>     Cells;
    ArrayUnsafe<Cell*>          SortedCells;
    ArrayUnsafe<SortedY>        SortedYs;
    Cell                        CurrCell;
    int                         MinX;
    int                         MinY;
    int                         MaxX;
    int                         MaxY;
    int                         StartX;
    int                         StartY;
    int                         LastX;
    int                         LastY;
    float                       LastXf;
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform { namespace GFx {
class FontGlyphPacker : public RefCountBaseNTS<FontGlyphPacker, Stat_Default_Mem>
{
    struct GlyphInfo
    {
        FontResource*   pFont;
        unsigned        GlyphIndex;
        unsigned        GlyphReuse;
        unsigned        TextureIdx;
        RectF           Bounds;
        Render::PointF  Origin;
    };
    struct GlyphGeometryKey
    {
        const FontResource*                 pFont;
        const Render::ShapeDataInterface*   pShape;
        UInt32                              Hash;
        GlyphGeometryKey(const FontResource* font,
                         const Render::ShapeDataInterface* shape,
                         UInt32 hash);
    };
public:
    void GenerateFontBitmaps(const Array<FontResource*>& fonts);
private:
    void generateGlyphInfo(Array<GlyphInfo>* glyphs, FontResource* f);
    unsigned packGlyphRects(Array<GlyphInfo>* glyphs,
                        unsigned start, unsigned end, unsigned texIdx);
    unsigned packGlyphRects(Array<GlyphInfo>* glyphs);
    void rasterizeGlyph(Render::RawImage* texImage, GlyphInfo* gi);
    void generateTextures(Array<GlyphInfo>* glyphs, unsigned numTextures);
    typedef HashLH<GlyphGeometryKey, unsigned, GlyphGeometryKey,  Stat_Default_Mem> GlyphGeometryHashType;
    FontPackParams*                 pFontPackParams;
    FontPackParams::TextureConfig   PackTextureConfig;
    ResourceId*                     pTextureIdGen;
    Ptr<ImageCreator>               pImageCreator;
    Ptr<Log>                        pLog;
    MemoryHeap*                     pFontHeap;
    Render::RectPacker              Packer;
    Render::Rasterizer              Ras;
    GlyphGeometryHashType           GlyphGeometryHash;
};
}}
namespace Scaleform { namespace Render {
enum BoundEdges
{
    Bound_OuterEdges,
    Bound_FillEdges,
    Bound_AllEdges
};
template<class Transformer>
RectF ComputeBoundsFill(const ShapeDataInterface& shape, const Transformer& trans,
                        BoundEdges edgesToCheck=Bound_OuterEdges);
}}
namespace Scaleform { namespace GFx {
UInt32 ComputeGeometryHash(const Render::ShapeDataInterface& sh);
// @f4-second-body 0x1423a0600
void FontGlyphPacker::generateGlyphInfo(Array<GlyphInfo>* glyphs, FontResource* font)
{
    if (font->GetGlyphShapeCount() == 0)
        return;
    Ptr<TextureGlyphData> ptextureGlyphData =
        *new(pFontHeap) TextureGlyphData(font->GetGlyphShapeCount());
    ptextureGlyphData->SetTextureConfig(PackTextureConfig);
    font->GetFont()->SetTextureGlyphData(ptextureGlyphData);
    float    glyphToPix = PackTextureConfig.NominalSize / FontPackParams::GlyphBoundBox;
    unsigned i;
    unsigned n = font->GetGlyphShapeCount();
    for (i = 0; i < n; i++)
    {
        const TextureGlyph& tg = ptextureGlyphData->GetTextureGlyph(i);
        if (!tg.pImage)
        {
            const ShapeDataInterface* sh = font->GetFont()->GetPermanentGlyphShape(i);
            if (sh)
            {
                RectF glyphBounds = Render::ComputeBoundsFill(*sh, Matrix2F(), Render::Bound_FillEdges);
                if (glyphBounds.Width() > 0 && glyphBounds.Height() > 0)
                {
                    GlyphInfo gi;
                    gi.Bounds.x1 = glyphBounds.x1 * glyphToPix - PackTextureConfig.PadPixels;
                    gi.Bounds.y1 = glyphBounds.y1 * glyphToPix - PackTextureConfig.PadPixels;
                    gi.Bounds.x2 = glyphBounds.x2 * glyphToPix + PackTextureConfig.PadPixels;
                    gi.Bounds.y2 = glyphBounds.y2 * glyphToPix + PackTextureConfig.PadPixels;
                    gi.Origin.x  = 0;
                    gi.Origin.y  = 0;
                    if (gi.Bounds.Width() > 0 && gi.Bounds.Height() > 0)
                    {
                        gi.pFont       = font;
                        gi.GlyphIndex  = i;
                        gi.GlyphReuse  = ~0U;
                        gi.TextureIdx  = ~0U;
                        GlyphGeometryKey key(font, sh, ComputeGeometryHash(*sh));
                        const unsigned*  val = GlyphGeometryHash.Get(key);
                        if (val)
                        {
                            gi.GlyphReuse = *val;
                        }
                        else
                        {
                            unsigned glyphIdx = (unsigned)glyphs->GetSize();
                            GlyphGeometryHash.Add(key, glyphIdx);
                        }
                        glyphs->PushBack(gi);
                    }
                }
            }
        }
    }
}
unsigned FontGlyphPacker::packGlyphRects(Array<GlyphInfo>* glyphs,
                                         unsigned start, unsigned end, unsigned texIdx)
{
    Packer.Clear();
    unsigned i, j, w, h;
    for (i = start; i < end; i++)
    {
        const GlyphInfo& gi = (*glyphs)[i];
        if(gi.GlyphReuse == ~0U)
        {
            w = int(ceilf(gi.Bounds.x2) - floorf(gi.Bounds.x1));
            h = int(ceilf(gi.Bounds.y2) - floorf(gi.Bounds.y1));
            Packer.AddRect(w, h, i);
        }
    }
    Packer.Pack();
    for (i = 0; i < Packer.GetNumPacks(); i++)
    {
        const Render::RectPacker::PackType& pack = Packer.GetPack(i);
        for(j = 0; j < pack.NumRects; j++)
        {
            const Render::RectPacker::RectType& rect = Packer.GetRect(pack, j);
            GlyphInfo& gi = (*glyphs)[rect.Id];
            w = unsigned(ceilf(gi.Bounds.x2) - floorf(gi.Bounds.x1));
            h = unsigned(ceilf(gi.Bounds.y2) - floorf(gi.Bounds.y1));
            gi.Origin.x   = float(rect.x) - gi.Bounds.x1;
            gi.Origin.y   = float(rect.y) - gi.Bounds.y1;
            gi.Bounds.x1  = float(rect.x);
            gi.Bounds.y1  = float(rect.y);
            gi.Bounds.x2  = float(rect.x + w);
            gi.Bounds.y2  = float(rect.y + h);
            gi.TextureIdx = texIdx + i;
        }
    }
    return (unsigned)(texIdx + Packer.GetNumPacks());
}
unsigned FontGlyphPacker::packGlyphRects(Array<GlyphInfo>* glyphs)
{
    unsigned numTextures = 0;
    if(pFontPackParams->GetUseSeparateTextures())
    {
        unsigned i;
        unsigned start = 0;
        for (i = 1; i < glyphs->GetSize(); i++)
        {
            if ((*glyphs)[i-1].pFont != (*glyphs)[i].pFont)
            {
                numTextures = packGlyphRects(glyphs, start, i, numTextures);
                start = i;
            }
        }
        numTextures = packGlyphRects(glyphs, start, (unsigned)glyphs->GetSize(), numTextures);
    }
    else
    {
        numTextures = packGlyphRects(glyphs, 0, (unsigned)glyphs->GetSize(), 0);
    }
    return numTextures;
}
// @f4-second-body 0x1423a09d0
void FontGlyphPacker::generateTextures(Array<GlyphInfo>* glyphs, unsigned numTextures)
{
    unsigned i, j;
    for (i = 0; i < numTextures; i++)
    {
        unsigned maxWidth  = 0;
        unsigned maxHeight = 0;
        for(j = 0; j < glyphs->GetSize(); j++)
        {
            const GlyphInfo& gi = (*glyphs)[j];
            if (gi.TextureIdx == i)
            {
                if (int(ceilf(gi.Bounds.x2)) > (int)maxWidth)
                    maxWidth = int(ceilf(gi.Bounds.x2));
                if (int(ceilf(gi.Bounds.y2)) > (int)maxHeight)
                    maxHeight = int(ceilf(gi.Bounds.y2));
            }
        }
        unsigned texWidth  = PackTextureConfig.TextureWidth;
        unsigned texHeight = PackTextureConfig.TextureHeight;
        if (maxWidth <= (unsigned)PackTextureConfig.TextureWidth / 2)
        {
            texWidth = 1;
            while (texWidth < maxWidth) texWidth <<= 1;
        }
        if (maxHeight <= (unsigned)PackTextureConfig.TextureHeight / 2)
        {
            texHeight = 1;
            while (texHeight < maxHeight) texHeight <<= 1;
        }
        Ptr<Render::RawImage> texImage =
            *Render::RawImage::Create(Render::Image_A8, 1,
                                      Render::ImageSize(texWidth, texHeight),
                                      Render::ImageUse_GenMipmaps,
                                      pFontHeap);
        Render::ImageData d;
        texImage->GetImageData(&d);
        memset(d.pPlanes->pData, 0, texWidth * texHeight);
        for(j = 0; j < glyphs->GetSize(); j++)
        {
            GlyphInfo& gi = (*glyphs)[j];
            if (gi.TextureIdx == i)
            {
                rasterizeGlyph(texImage, &gi);
            }
        }
        Render::ImageSize s = texImage->GetSize();
        float pixToU = 1.0f / s.Width;
        float pixToV = 1.0f / s.Height;
        ResourceId textureId = pTextureIdGen->GenerateNextId();
        Ptr<ImageResource> pimageRes = *new(pFontHeap) ImageResource(texImage.GetPtr(), Resource::Use_FontTexture);
        for(j = 0; j < glyphs->GetSize(); j++)
        {
            GlyphInfo gi = (*glyphs)[j];
            if (gi.GlyphReuse != ~0U)
            {
                const GlyphInfo& gi2 = (*glyphs)[gi.GlyphReuse];
                gi.TextureIdx = gi2.TextureIdx;
                gi.Bounds     = gi2.Bounds;
                gi.Origin     = gi2.Origin;
            }
            if (gi.TextureIdx == i)
            {
                Render::TextureGlyph tg;
                tg.pImage      = texImage;
                tg.UvBounds.x1 = gi.Bounds.x1 * pixToU;
                tg.UvBounds.y1 = gi.Bounds.y1 * pixToV;
                tg.UvBounds.x2 = gi.Bounds.x2 * pixToU;
                tg.UvBounds.y2 = gi.Bounds.y2 * pixToV;
                tg.UvOrigin.x  = gi.Origin.x  * pixToU;
                tg.UvOrigin.y  = gi.Origin.y  * pixToV;
                tg.BindIndex   = ~0U;
                TextureGlyphData* tgd = (TextureGlyphData*)gi.pFont->GetFont()->GetTextureGlyphData();
                tgd->AddTextureGlyph(gi.GlyphIndex, tg);
                tgd->AddTexture(textureId, pimageRes);
            }
        }
    }
}
void FontGlyphPacker::GenerateFontBitmaps(const Array<FontResource*>& fonts)
{
    unsigned i;
    unsigned totalNumGlyphs = 0;
    for (i = 0; i < fonts.GetSize(); i++)
    {
        if (fonts[i]->GetFont()->GetTextureGlyphData() != 0)
            continue;
        if (pFontPackParams->GetGlyphCountLimit() &&
            (int)fonts[i]->GetFont()->GetGlyphShapeCount() > pFontPackParams->GetGlyphCountLimit())
            continue;
        totalNumGlyphs += fonts[i]->GetFont()->GetGlyphShapeCount();
    }
    Array<GlyphInfo> glyphInfo;
    glyphInfo.Reserve(totalNumGlyphs);
    GlyphGeometryHash.Clear();
    for (i = 0; i < fonts.GetSize(); i++)
    {
        if (fonts[i]->GetFont()->GetTextureGlyphData() != 0)
            continue;
        if (pFontPackParams->GetGlyphCountLimit() &&
            (int)fonts[i]->GetFont()->GetGlyphShapeCount() > pFontPackParams->GetGlyphCountLimit())
            continue;
        generateGlyphInfo(&glyphInfo, fonts[i]);
    }
    unsigned numTextures = packGlyphRects(&glyphInfo);
    generateTextures(&glyphInfo, numTextures);
}
}}
}   // namespace f4m_14239fb10
