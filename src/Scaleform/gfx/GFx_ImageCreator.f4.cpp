// Functions of Scaleform/gfx/GFx_ImageCreator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>

// @f4 0x1422fcc10  Scaleform/gfx/GFx_ImageCreator.cpp:48
namespace ns_Scaleform_GFx_ImageCreator_ctor {
extern void* Scaleform_GFx_ImageCreator_vftable[];
extern void Scaleform_RefCountImpl_AddRef(void*);

struct TextureManager;

namespace Scaleform {
class RefCountImplCore {
public:
    volatile int RefCount;
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};
}

class ImageCreator : public Scaleform::RefCountImplCore {
public:
    int unk10;
    TextureManager* pTextureManager;
    ImageCreator(TextureManager* textureManager);
};

// src: PC_PDB_2019 0x1422fcc10
ImageCreator::ImageCreator(TextureManager* textureManager)
{
    unk10 = 14;
    *(void***)this = Scaleform_GFx_ImageCreator_vftable;
    if (textureManager)
        Scaleform_RefCountImpl_AddRef(textureManager);
    pTextureManager = textureManager;
}
}   // namespace ns_Scaleform_GFx_ImageCreator_ctor

// @f4 0x1422fcc80  Scaleform/gfx/GFx_ImageCreator.cpp:168
namespace ns_Scaleform_GFx_ImageFileHandlerRegistry_ctor {
// vftables of GFx::ImageFileHandlerRegistry (State part, Render::ImageFileHandlerRegistry part)
extern const void* const Scaleform_GFx_ImageFileHandlerRegistry_vftable_State[];
extern const void* const Scaleform_GFx_ImageFileHandlerRegistry_vftable_Render[];

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class T>
    class ArrayLH
    {
    public:
        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    namespace Render
    {
        class ImageFileHandler
        {
        public:
            virtual ~ImageFileHandler();
        };

        class ImageFileHandlerRegistry
        {
        public:
            ImageFileHandlerRegistry(unsigned handlerCount, ...);
            virtual ~ImageFileHandlerRegistry();

            void AddHandler(ImageFileHandler* handler);

            ArrayLH<ImageFileHandler*> Handlers;
        };
    }
}

// the built-in image file readers' singleton instances
extern Scaleform::Render::ImageFileHandler Scaleform_Render_SIF_FileReader_Instance;
extern Scaleform::Render::ImageFileHandler Scaleform_Render_TGA_FileReader_Instance;
extern Scaleform::Render::ImageFileHandler Scaleform_Render_PNG_FileReader_Instance;
extern Scaleform::Render::ImageFileHandler Scaleform_Render_DDS_FileReader_Instance;

namespace Scaleform
{
    namespace GFx
    {
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_ImageFileHandlerRegistry = 15
            };

            State(StateType st) : SType(st) {}
            virtual ~State();

            StateType SType;
        };

        // The game's vftables for this class (Scaleform_GFx_ImageFileHandlerRegistry_vftable_State / Scaleform_GFx_ImageFileHandlerRegistry_vftable_Render) have no
        // symbol-map names, so the ctor stores them by hand.
        class __declspec(novtable) ImageFileHandlerRegistry : public State, public Render::ImageFileHandlerRegistry
        {
        public:
            enum InitType
            {
                InitNone,
                InitDefault
            };

            ImageFileHandlerRegistry(InitType init = InitDefault);
        };

        // src: PC_PDB_2019 0x1422fcc80
        ImageFileHandlerRegistry::ImageFileHandlerRegistry(InitType init) : State(State_ImageFileHandlerRegistry), Render::ImageFileHandlerRegistry(0)
        {
            *reinterpret_cast<const void* const**>(static_cast<State*>(this)) = Scaleform_GFx_ImageFileHandlerRegistry_vftable_State;
            *reinterpret_cast<const void* const**>(static_cast<Render::ImageFileHandlerRegistry*>(this)) = Scaleform_GFx_ImageFileHandlerRegistry_vftable_Render;
            switch (init)
            {
            case InitDefault:
                AddHandler(&Scaleform_Render_SIF_FileReader_Instance);
                AddHandler(&Scaleform_Render_TGA_FileReader_Instance);
                AddHandler(&Scaleform_Render_PNG_FileReader_Instance);
                AddHandler(&Scaleform_Render_DDS_FileReader_Instance);
                break;
            default:
                break;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_ImageFileHandlerRegistry_ctor

// @f4 0x1422fcd30
namespace ns_Scaleform_GFx_ImageFileHandlerRegistry_dtor {
namespace Scaleform {

// The global allocator interface; Free is its thirteenth virtual function.
class MemoryHeap {
public:
    virtual void Unknown00() = 0;
    virtual void Unknown01() = 0;
    virtual void Unknown02() = 0;
    virtual void Unknown03() = 0;
    virtual void Unknown04() = 0;
    virtual void Unknown05() = 0;
    virtual void Unknown06() = 0;
    virtual void Unknown07() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown09() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown11() = 0;
    virtual void Free(void* block) = 0;
};

// Memory::pGlobalHeap
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The reference count base of GFx::State; its destructor lives in another unit.
class RefCountImpl_Scaleform_RefCountImplCore_dtor {
public:
    virtual ~RefCountImpl_Scaleform_RefCountImplCore_dtor();

    int32_t refCount;
};

namespace GFx {

class State : public RefCountImpl_Scaleform_RefCountImplCore_dtor {
public:
    virtual ~State() {}

    uint32_t stateType;
};

}   // namespace GFx

namespace Render {

class ImageFileHandler;

// The virtual function table of Render::ImageFileHandlerRegistry
extern const void* Scaleform_Render_ImageFileHandlerRegistry_vftable[];

// Render::ImageFileHandlerRegistry: the list of image file handlers. Its virtual function table pointer is a plain
// field until the shared symbol map names that table.
class ImageFileHandlerRegistry {
public:
    ~ImageFileHandlerRegistry()
    {
        vtable = Scaleform_Render_ImageFileHandlerRegistry_vftable;
    }

    const void* const* vtable;

    struct HandlerArray {
        ~HandlerArray()
        {
            if (data)
                Scaleform_Memory_pGlobalHeap->Free(data);
        }
        ImageFileHandler** data;
        uint64_t size;
        uint64_t capacity;
    } handlers;
};

}   // namespace Render

namespace GFx {

// The destructor is the implicit one: it defines no virtual function table store of its own.
// src: PC_PDB_2019 0x1422fcd30
class ImageFileHandlerRegistry : public State, public Render::ImageFileHandlerRegistry {
};

}   // namespace GFx

// The unit creates its registries on the heap; creating one defines the class's destructor here.
template <class T>
T* NewState()
{
    return new T;
}

template GFx::ImageFileHandlerRegistry* NewState<GFx::ImageFileHandlerRegistry>();

}   // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ImageFileHandlerRegistry_dtor

// @f4 0x1422fcf20  Scaleform/gfx/GFx_ImageCreator.cpp:132
namespace ns_Scaleform_GFx_ImageCreator_LoadExportedImage {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ImageCreator.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422fcf20
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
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
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
public:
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
}
namespace Scaleform {
inline int __cdecl SFstrcmp(const char* dest, const char* src)
{
    return strcmp(dest, src);
}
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
                Scaleform::Memory::Free((this));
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
    String(const String& src);
    ~String()
    {
        GetData()->Release();
    }
    const char* ToCStr() const          { return GetData()->Data; }
    void        AppendString(const char* putf8str, SPInt utf8StrSz = -1);
    String   ToLower() const;
    static bool HasExtension(const char* path);
    bool    HasExtension() const    { return HasExtension(ToCStr()); }
    String  GetExtension() const;
    String& StripExtension();
    void        operator += (const char* psrc)       { AppendString(psrc); }
    bool        operator == (const char* str) const
    {
        return SFstrcmp(GetData()->Data, str) == 0;
    }
    bool        operator != (const char* str) const
    {
        return !operator == (str);
    }
};
}
namespace Scaleform {
class FileConstants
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
class Image;
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
struct ImageCreateArgs
{
};
class ImageSource : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
class ImageFileHandler
{
};
class ImageFileReader : public ImageFileHandler
{
};
class ImageFileHandlerRegistry
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
using Render::Image;
class ImageCreateInfo
{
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
};
}}
namespace Scaleform { namespace GFx {
Image* ImageCreator::LoadExportedImage(const ImageCreateExportInfo& info, const String& url)
{
    Image* result = LoadImageFile(info, url);
    if (!result && url.HasExtension())
    {
        if (url.GetExtension().ToLower() != ".dds")
        {
            String url2 = url;
            url2.StripExtension();
            url2 += ".dds";
            result = LoadImageFile(info, url2);
        }
    }
    return result;
}
}}
}   // namespace ns_Scaleform_GFx_ImageCreator_LoadExportedImage
