// Functions of Scaleform/gfx/GFx_ShapeSwf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "shared/MemoryHeap.h"

// @f4 0x142319a10
namespace ns_Scaleform_GFx_SwfShapeCharacterDef_dtor {
extern "C" void* Scaleform_GFx_Resource_vftable[]; // src: PDB 1.10.155 Resource vftable
extern "C" void* Scaleform_GFx_ShapeBaseCharacterDef_vftable[]; // src: PDB 1.10.155 ShapeBaseCharacterDef vftable

extern "C" void Scaleform_RefCountImpl_Release(void* object); // src: PDB 1.10.155 Scaleform::RefCountImpl::Release

class MeshProvider_RCImpl
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Release(); // src: PDB 1.10.155 MeshProvider slot 2
};

struct ShapeMeshProvider
{
    void* unk00; // 0x00
    void* unk08; // 0x08
    MeshProvider_RCImpl meshProvider; // 0x10
};

struct ShapeMeshProviderPtr
{
    ShapeMeshProvider* pObject;

    ~ShapeMeshProviderPtr()
    {
        if (pObject)
            pObject->meshProvider.Release();
    }
};

struct ShapeDataBase;

struct ShapeDataBasePtr
{
    ShapeDataBase* pObject;

    ~ShapeDataBasePtr()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
    }
};

struct LocalResource
{
    void** vftable; // 0x00
    uint64_t refCount; // 0x08
    void* pLib; // 0x10
    uint64_t id; // 0x18

    ~LocalResource()
    {
        vftable = Scaleform_GFx_Resource_vftable;
    }
};

struct LocalShapeBaseCharacterDef : LocalResource
{
    ShapeMeshProviderPtr pShapeMeshProvider; // 0x20

    ~LocalShapeBaseCharacterDef()
    {
        vftable = Scaleform_GFx_ShapeBaseCharacterDef_vftable;
    }
};

struct SwfShapeCharacterDef : LocalShapeBaseCharacterDef
{
    ShapeDataBasePtr pShape; // 0x28

    ~SwfShapeCharacterDef()
    {
    }
};

void Scaleform_GFx_SwfShapeCharacterDef_dtor(SwfShapeCharacterDef* object)
{
    object->~SwfShapeCharacterDef();
}
}   // namespace ns_Scaleform_GFx_SwfShapeCharacterDef_dtor

// @f4 0x142319c20
namespace ns_Scaleform_GFx_SwfShapeCharacterDef_scalar_deleting_dtor {
// src: reasoned name unknown; kept as the placeholder.

extern const void* Scaleform_GFx_ShapeBaseCharacterDef_vftable[];
extern const void* Scaleform_GFx_Resource_vftable[];


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The reference-counted part of the shape data.
class MeshProvider_RCImpl {
public:
    virtual void V00();
    virtual void AddRef();
    virtual void Release();
};

// Shape data: its reference count lives in a base at +0x10.
struct ShapeData {
    uint8_t unk00[0x10];
    MeshProvider_RCImpl refCount;
};

void Scaleform_RefCountImpl_Release(void* apMesh);

// Holds a reference to the shape data.
struct ShapePtr {
    ShapeData* pObject;
    ~ShapePtr()
    {
        if (pObject)
            pObject->refCount.Release();
    }
};

// The resource base: restores its vtable when destroyed.
struct Resource {
    const void* vtbl;
    ~Resource() { vtbl = Scaleform_GFx_Resource_vftable; }
};

// The shape character base: owns the shape data.
struct ShapeBase : Resource {
    uint8_t unk08[0x20 - 0x08];
    ShapePtr pShape;
    ~ShapeBase() { vtbl = Scaleform_GFx_ShapeBaseCharacterDef_vftable; }
};

// A shape character with a cached mesh provider.
struct SwfShapeCharacterDef : ShapeBase {
    void* pShape;
    ~SwfShapeCharacterDef()
    {
        if (pShape)
            Scaleform_RefCountImpl_Release(pShape);
    }

    void* Scaleform_GFx_SwfShapeCharacterDef_scalar_deleting_dtor(unsigned int auiFlags);
};

// Destroys the shape character and frees it when asked.
void* SwfShapeCharacterDef::Scaleform_GFx_SwfShapeCharacterDef_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->~SwfShapeCharacterDef();
    if (auiFlags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_SwfShapeCharacterDef_scalar_deleting_dtor

// @f4 0x142319ce0  Scaleform/gfx/GFx_ShapeSwf.cpp:1471
namespace ns_Scaleform_GFx_ConstShapeWithStyles_BindResourcesInStyles {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ShapeSwf.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ResourceCount (GFx/GFx_ResourceHandle.h:222), pResources (GFx/GFx_ResourceHandle.h:223), Frozen (GFx/GFx_ResourceHandle.h:232).
// src: PC_PDB_2019 0x142319ce0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
class AtomicValueBase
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
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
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
namespace Scaleform { namespace GFx {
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
}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
struct ImageFillMode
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
    Matrix2F            ImageMatrix;
    ImageFillMode       FillMode;
    unsigned            BindIndex;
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
namespace Scaleform { namespace Render {
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceBinding;
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class ShapeDataBase : public ShapeDataInterface
{
private:
    const UByte*    Paths;
    UByte           Flags;
};
class ConstShapeWithStyles : public ShapeDataBase
{
public:
    virtual void    BindResourcesInStyles(const GFx::ResourceBinding& resourceBinding);
private:
    UByte*                  Styles;
    unsigned                FillStylesNum;
    unsigned                StrokeStylesNum;
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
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
void    ConstShapeWithStyles::BindResourcesInStyles(const GFx::ResourceBinding& resourceBinding)
{
    FillStyleType* fillStyles = (FillStyleType*)Styles;
    ResourceBindData rdata;
    for (unsigned i = 0; i < FillStylesNum; ++i)
    {
        if (fillStyles[i].pFill && fillStyles[i].pFill->BindIndex != ~0u)
        {
            resourceBinding.GetResourceData(&rdata, fillStyles[i].pFill->BindIndex);
            if (rdata.pResource.GetPtr() && rdata.pResource->GetResourceType() == Resource::RT_Image)
            {
                ImageResource* imgRes       = static_cast<ImageResource*>(rdata.pResource.GetPtr());
                fillStyles[i].pFill->pImage = static_cast<Image*>(imgRes->GetImage());
                fillStyles[i].pFill->BindIndex = ~0u;
            }
            else
            {
                fillStyles[i].pFill = 0;
                fillStyles[i].Color = 0xFFA7DD39;
            }
        }
    }
    StrokeStyleType* strokeStyles = (StrokeStyleType*)(fillStyles + FillStylesNum);
    for (UPInt i = 0; i < StrokeStylesNum; ++i)
    {
        if (strokeStyles[i].pFill && strokeStyles[i].pFill->BindIndex != ~0u)
        {
            resourceBinding.GetResourceData(&rdata, strokeStyles[i].pFill->BindIndex);
            if (rdata.pResource.GetPtr() && rdata.pResource->GetResourceType() == Resource::RT_Image)
            {
                ImageResource* imgRes           = static_cast<ImageResource*>(rdata.pResource.GetPtr());
                strokeStyles[i].pFill->pImage   = static_cast<Image*>(imgRes->GetImage());
                strokeStyles[i].pFill->BindIndex = ~0u;
            }
            else
            {
                strokeStyles[i].pFill = 0;
                strokeStyles[i].Color = 0xFFA7DD39;
            }
        }
    }
}
}}
}   // namespace ns_Scaleform_GFx_ConstShapeWithStyles_BindResourcesInStyles

// @f4 0x14231bfb0  Scaleform/gfx/GFx_ShapeSwf.cpp:333
namespace ns_Scaleform_GFx_StrokeStyleSwfReader_Read {
// src: PC_PDB_2019 0x14231bfb0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; helper names)
// Written after the Scaleform GFx 4.3 source.
// The library declares its stream helpers and its smart pointer's operations forced inline (SF_INLINE); written as __forceinline.
namespace Scaleform
{
    typedef unsigned long UInt32;
    typedef unsigned short UInt16;

    // src: PDB 1.10.155 (class, the reference counted base: the count and the two operations)
    class RefCountImpl
    {
    public:
        void AddRef();
        void Release();

        uint8_t unknown000[0x10];
    };

    // src: PDB 1.10.155 (class template, the smart pointer; the operations are forced inline in the library)
    template <class ObjT>
    class Ptr
    {
    public:
        __forceinline Ptr() : pObject(0) {}
        __forceinline ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        __forceinline const Ptr<ObjT>& operator=(const Ptr<ObjT>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }

        __forceinline const Ptr<ObjT>& operator=(ObjT* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }

        ObjT* operator->() const { return pObject; }
        operator ObjT*() const { return pObject; }

        ObjT* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class, the packed colour: the raw word)
        class Color
        {
        public:
            UInt32 ToColor32() const { return Raw; }

            UInt32 Raw;
        };

        // src: PDB 1.10.155 (class, one gradient stop: ratio and colour)
        class GradientRecord
        {
        public:
            unsigned char Ratio;
            Color ColorV;
        };

        // src: PDB 1.10.155 (class, the gradient: the record count and the records)
        class GradientData : public RefCountImpl
        {
        public:
            UInt16 GetRecordCount() const { return RecordCount; }
            GradientRecord& At(unsigned index) { return pRecords[index]; }

            uint8_t unknown010[2];
            UInt16 RecordCount;
            uint8_t unknown014[4];
            GradientRecord* pRecords;
        };

        // src: PDB 1.10.155 (struct, the complex fill: image, gradient, bind index)
        struct ComplexFill : public RefCountImpl
        {
            void* pImage;
            GradientData* pGradient;
            uint8_t unknown020[0x24];
            unsigned int BindIndex;
        };

        // src: PDB 1.10.155 (struct, the fill style: colour and complex fill)
        struct FillStyleType
        {
            UInt32 Color;
            Ptr<ComplexFill> pFill;
        };

        // src: PDB 1.10.155 (struct, the stroke style)
        struct StrokeStyleType
        {
            float Width;
            float Units;
            unsigned Flags;
            float Miter;
            UInt32 Color;
            Ptr<ComplexFill> pFill;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (enum, the shape tag with the stroke extensions)
        enum TagType
        {
            Tag_DefineShape4 = 83
        };

        // src: PDB 1.10.155 (class template, the logging base)
        template <class Owner>
        class LogBase
        {
        public:
            uint8_t unknown000[0x8];
        };

        // src: PDB 1.10.155 (class, the tag stream: the buffer helpers and the 16-bit read; forced inline in the library)
        class Stream : public LogBase<Stream>
        {
        public:
            void Align() { UnusedBits = 0; }

            __forceinline bool EnsureBufferSize(int size)
            {
                Align();
                if (((int)DataSize - (int)Pos) < size)
                    return PopulateBuffer(size);
                return true;
            }

            __forceinline UInt16 ReadU16()
            {
                EnsureBufferSize(sizeof(UInt16));
                UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos + 1] << 8));
                Pos += sizeof(UInt16);
                return val;
            }

        private:
            bool PopulateBuffer(int size);

        public:
            uint8_t unknown008[0x21];
            unsigned char UnusedBits;
            uint8_t unknown02a[0x22];
            unsigned int Pos;
            unsigned int DataSize;
            unsigned int FilePos;
            bool ResyncFile;
            unsigned char* pBuffer;
            uint8_t unknown068[0x208];
        };

        // src: PDB 1.10.155 (struct, the process info holding the stream)
        struct SWFProcessInfo
        {
            Stream Stream;
        };

        // src: PDB 1.10.155 (class, the loader task base with its destructor slot)
        class LoaderTask
        {
        public:
            virtual ~LoaderTask();

            uint8_t unknown008[0x18];
        };

        // src: PDB 1.10.155 (class, the load process: stream access and tag colour reading)
        class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
        {
        public:
            Stream* GetStream() { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
            UInt16 ReadU16() { return GetStream()->ReadU16(); }
            void ReadRgbaTag(Render::Color* pcolor, TagType tagType);

            uint8_t unknown028[0x28];
            SWFProcessInfo ProcessInfo;
            uint8_t unknown2c0[0x158];
            Stream* pAltStream;
        };

        // src: PDB 1.10.155 (class, the fill style reader)
        class FillStyleSwfReader
        {
        public:
            FillStyleSwfReader(Render::FillStyleType& style) : FillStyle(style) {}

            void Read(LoadProcess* p, TagType tagType);

            Render::FillStyleType& FillStyle;
        };

        // src: PC_PDB_2019 0x14231bfb0
        class StrokeStyleSwfReader
        {
            enum Style
            {
                LineJoin_Miter = 0x0020,
                StrokeFlag_ComplexFill = 0x0008
            };

            Render::StrokeStyleType& StrokeStyle;

        public:
            static unsigned ConvertSwfLineStyles(unsigned swfLineStyle);

            void Read(LoadProcess* p, TagType tagType);
        };

        void StrokeStyleSwfReader::Read(LoadProcess* p, TagType tagType)
        {
            unsigned width = p->ReadU16();
            float miterSize = 3;

            UInt16 styleFlags = 0;

            if (tagType == Tag_DefineShape4)
            {
                styleFlags = p->ReadU16();

                if (styleFlags & LineJoin_Miter)
                {
                    miterSize = (float)(p->ReadU16()) / 256.0f;
                }
            }

            unsigned flags = ConvertSwfLineStyles(styleFlags);

            if (flags & StrokeFlag_ComplexFill)
            {
                Render::FillStyleType fs;
                FillStyleSwfReader fsr(fs);
                fsr.Read(p, tagType);

                StrokeStyle.Color = fs.Color;
                StrokeStyle.Miter = miterSize;
                StrokeStyle.Width = (float)width;

                StrokeStyle.pFill = fs.pFill;

                if (!fs.pFill)
                    StrokeStyle.Color = fs.Color;
                else if (fs.pFill->pGradient)
                {
                    Render::GradientData* pgdata = fs.pFill->pGradient;
                    if (pgdata && pgdata->GetRecordCount() > 0)
                        StrokeStyle.Color = pgdata->At(0).ColorV.ToColor32();
                }
            }
            else
            {
                Render::Color color;
                p->ReadRgbaTag(&color, tagType);

                StrokeStyle.Color = color.ToColor32();
                StrokeStyle.Miter = miterSize;
                StrokeStyle.pFill = 0;
                StrokeStyle.Width = (float)width;
            }
            StrokeStyle.Units = 0.05f;
            StrokeStyle.Flags = flags;
        }
    }
}
}   // namespace ns_Scaleform_GFx_StrokeStyleSwfReader_Read

// @f4 0x14231dc70  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_StrokeStyleType_259 {
namespace Scaleform {

typedef size_t UPInt;

class RefCountVImpl;

// RefCountVImpl::Release (PC_PDB_2019 name; not bound in the shared map, so called by address).
void Scaleform_RefCountImpl_Release(RefCountVImpl* object);

// src: Scaleform (RefCountVImpl)
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();

    void Release() { Scaleform_RefCountImpl_Release(this); }

    int RefCount;  // 08
};

// src: Scaleform (Ptr<C>)
template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

namespace Render {

class ComplexFill : public RefCountVImpl
{
};

// src: PC_PDB_2019 (Scaleform::Render::StrokeStyleType, 0x28 bytes)
struct StrokeStyleType
{
    float              Width;    // 00
    float              Units;    // 04
    float              Miter;    // 08
    unsigned           Flags;    // 0c
    unsigned           Color;    // 10
    Ptr<ComplexFill>   pFill;    // 18
    Ptr<RefCountVImpl> pExtra;   // 20
};

} // namespace Render

// src: Scaleform (AllocatorGH<T, SID>, the part used here)
template <class T, int SID>
struct AllocatorGH
{
    static void DestructArray(T* pobj, UPInt count)
    {
        pobj += count - 1;
        for (UPInt i = 0; i < count; ++i, --pobj)
            pobj->~T();
    }
};

// src: Scaleform (ArrayDefaultPolicy)
struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

// src: PC_PDB_2019 (Scaleform::ArrayDataBase<T, Allocator, SizePolicy>)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T*         Data;    // 00
    UPInt      Size;    // 08
    SizePolicy Policy;  // 10
};

// src: PC_PDB_2019 0x14231dc70
template <class T, class Allocator, class SizePolicy>
void ArrayDataBase<T, Allocator, SizePolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    UPInt oldSize = Size;

    if (newSize < oldSize)
    {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

template void ArrayDataBase<Render::StrokeStyleType, AllocatorGH<Render::StrokeStyleType, 259>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

} // namespace Scaleform
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_StrokeStyleType_259
