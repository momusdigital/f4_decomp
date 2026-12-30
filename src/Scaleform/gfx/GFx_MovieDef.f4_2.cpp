// Functions of Scaleform/gfx/GFx_MovieDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <intrin.h>
#include <string.h>
#include "shared/AllocInfo.h"

// @f4 0x1421f9400  Scaleform/gfx/GFx_MovieDef.cpp:2428
namespace ns_Scaleform_GFx_MovieDefImpl_GetASSupport {
namespace Scaleform {

class MemoryHeap;

// src: PC_PDB_2019 0x14210ebf0
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release(); // src: PC_PDB_2019 0x14210ec90

private:
    int RefCount; // src: reasoned name for the intrusive reference count
};

// src: PC_PDB_2019 0x1421f9400
template <class T>
class Ptr {
public:
    Ptr(T* object)
    {
        if (object) {
            object->AddRef();
            pObject = object;
        } else {
            pObject = nullptr;
        }
    }

    Ptr(const Ptr& other) : Ptr(other.pObject) {}

    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* operator->() const { return pObject; }
    T* GetPtr() const { return pObject; }

private:
    T* pObject;
};

namespace GFx {

class ResourceLibBase;
class LoadUpdateSync;
class StateBagImpl;
class LoaderImpl;
class MovieDefBindStates;
class ExecuteTag;
struct FrameBindData; // src: PC_PDB_2019 0x1421f9e10

// src: PC_PDB_2019 0x1421281b0
class Resource {
public:
    virtual ~Resource();

private:
    int RefCount;           // src: reasoned name for the resource reference count
    ResourceLibBase* pLib; // src: reasoned name for the owning resource library
};

// src: PC_PDB_2019 0x1421016c0
class State : public RefCountVImpl {
public:
    enum StateType {
        State_AS2Support = 0x26,
        State_AS3Support = 0x27,
    };
};

class ASSupport : public State {}; // src: PC_PDB_2019 0x142113870

// src: PC_PDB_2019 0x1421fb8f0
class StateBag {
public:
    virtual ~StateBag();
    virtual StateBag* GetStateBagImpl() const;
    virtual void SetState(State::StateType type, State* state);
    virtual State* GetStateAddRef(State::StateType type) const;

    // src: reasoned name for selecting the ActionScript support state
    State* GetASSupportAddRef(int version) const
    {
        if (version <= 2)
            return GetStateAddRef(State::State_AS2Support);
        return GetStateAddRef(State::State_AS3Support);
    }
};

// src: PC_PDB_2019 0x142113000
class MovieDef : public Resource, public StateBag {};

// src: PC_PDB_2019 0x142137170
class CharacterDef : public Resource {
    unsigned int Id;
};

// src: PC_PDB_2019 0x14239d820
class TimelineDef : public CharacterDef {
protected:
    struct Frame {
        ExecuteTag** pTags;
        unsigned int TagCount;
    };
};

// src: PC_PDB_2019 0x1421f6b10
struct MovieHeaderData {
    float FrameRectLeft;
    float FrameRectTop;
    float FrameRectRight;
    float FrameRectBottom;
    float FrameRate;
    unsigned int FrameCount;
    unsigned int Version;
    unsigned int SWFFlags;
    unsigned int FileLength;
    unsigned int TagStart;
};

// src: PC_PDB_2019 0x1421fb6b0
class MovieDataDef : public TimelineDef {
public:
    // src: PC_PDB_2019 0x1421f3d20
    class LoadTaskDataBase : public RefCountVImpl {
    protected:
        // src: reasoned names for the frame lists and their storage
        struct FrameArray {
            Frame* Data;
            size_t Size;
            size_t Capacity;
        };

        FrameArray Playlist;
        FrameArray InitActions;
    };

    // src: PC_PDB_2019 0x142135fe0
    struct SceneInfo; // src: PC_PDB_2019 0x1421f65b0

    class LoadTaskData : public LoadTaskDataBase {
    public:
        unsigned int GetFileAttributesA() const { return FileAttributes; }

    private:
        // src: reasoned names for the loading resources and frame data
        MovieDataDef* pMovieDataDef;
        MemoryHeap* pHeap;
        Ptr<LoadUpdateSync> pFrameUpdateSync;
        const char* pFileURL;
        void* pResources;
        void* pExportedResources;
        void* pFrameLabels;
        SceneInfo* pSceneInfo;
        FrameBindData* pFirstFrameBindData;
        FrameBindData* pLastFrameBindData;
        char* pMetadata;
        unsigned int MetadataSize;
        unsigned int LoadingFrame;
        unsigned int LoadState;
        unsigned int ResourceCount;
        MovieHeaderData Header;
        unsigned int FileAttributes;
    };

    const LoadTaskData* GetLoadTaskData() const { return pData.GetPtr(); }

private:
    // src: reasoned names for the resource key and load task
    struct ResourceKey {
        const void* pInterface;
        void* pHandle;
    };
    ResourceKey Key;
    MemoryHeap* pHeap;
    Ptr<LoadUpdateSync> pFrameUpdateSync;
    Ptr<LoadTaskData> pData;
};

// src: PC_PDB_2019 0x1421f9400
class MovieDefImpl : public MovieDef {
public:
    Ptr<ASSupport> GetASSupport() const;

private:
    // src: PC_PDB_2019 0x1421fafe0
    class BindTaskData : public RefCountVImpl {
    public:
        MovieDefImpl* pMovieDef;
        Ptr<MovieDataDef> pDataDef;
    };

    Ptr<StateBagImpl> pStateBag;
    Ptr<LoaderImpl> pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<BindTaskData> pBindData;
};

// src: PC_PDB_2019 0x1421f9400
Ptr<ASSupport> MovieDefImpl::GetASSupport() const
{
    const unsigned int attributes =
        pBindData->pDataDef->GetLoadTaskData()->GetFileAttributesA();
    const int version = ((attributes & 8) | 0x10) >> 3;
    State* support = GetASSupportAddRef(version);
    if (support) {
        support->Release();
        return static_cast<ASSupport*>(support);
    }
    return nullptr;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetASSupport

// @f4 0x1421f9770  Scaleform/gfx/GFx_MovieDef.cpp:2453
namespace ns_Scaleform_GFx_MovieDefImpl_GetCharacterCreateInfo {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ResourceCount (GFx/GFx_ResourceHandle.h:222), pResources (GFx/GFx_ResourceHandle.h:223), Frozen (GFx/GFx_ResourceHandle.h:232).
// src: PC_PDB_2019 0x1421f9770
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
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
public:
    T  Value;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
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
class String
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    struct ConstIterator
    {
        const C*    operator -> () const;
        bool    operator != (const ConstIterator& it) const;
    };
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
    U   Second;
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
    typedef typename Container::ConstIterator   ConstIterator;
    inline ConstIterator   End() const          ;
    ConstIterator   Find(const C& key) const    ;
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
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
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
class ResourceId
{
    UInt32    Id;
public:
    inline ResourceId(const ResourceId &src)               { Id = src.Id; }
    class HashOp
    {
    };
};
class FileTypeConstants
{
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
namespace Scaleform { namespace GFx {
class ResourceBinding;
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
    ResourceHandle& operator = (const ResourceHandle& src)
    {
        if ((src.HType == RH_Pointer) && src.pResource)
            src.pResource->AddRef();
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
        HType       = src.HType;
        pResource   = src.pResource;
        return *this;
    }
    inline Resource*    GetResourceAndBinding(ResourceBinding* pbindings, ResourceBinding** presBinding) const;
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
    union {
        Resource*                   pOwnerDefRes;
        MovieDefImpl*               pOwnerDefImpl;
    };
public:
    class MovieDefImpl* GetOwnerDefImpl() const { return pOwnerDefImpl; }
    void            GetResourceData_Locked(ResourceBindData *pdata, unsigned index) const;
    inline void     GetResourceData(ResourceBindData *pdata, unsigned index) const
    {
        if (Frozen && (index < ResourceCount))
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }
};
inline Resource* ResourceHandle::GetResourceAndBinding(ResourceBinding* pbinding,
                                                       ResourceBinding** presBinding) const
{
    if (HType == RH_Pointer)
    {
        *presBinding = pbinding;
        return pResource;
    }
    ResourceBindData rbd;
    pbinding->GetResourceData(&rbd, BindIndex);
    *presBinding = rbd.pBinding;
    return  rbd.pResource;
}
}}
namespace Scaleform {
namespace GFx {
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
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
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
class Task : public RefCountBase<Task, Stat_Default_Mem>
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
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct FontDataUseNode
{
};
struct FrameBindData
{
};
class DataAllocator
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
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    };
    typedef HashUncachedLH<
        ResourceId, ResourceHandle, ResourceId::HashOp>  ResourceHash;
    class LoadTaskData : public LoadTaskDataBase
    {
        ResourceHash        Resources;
    public:
        bool                GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
        struct ResourceLocker
        {
            ResourceLocker(const LoadTaskData* ploadData);
        };
    };
    Ptr<LoadTaskData>  pData;
    bool                GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
    {
        return pData->GetResourceHandle(phandle, rid);
    }
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
struct CharacterCreateInfo
{
    CharacterDef* pCharDef;
    MovieDefImpl* pBindDefImpl;
    Resource*     pResource;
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
    CharacterCreateInfo GetCharacterCreateInfo(ResourceId rid);
};
}}
namespace Scaleform { namespace GFx {
// @f4-second-body 0x1421fb4e0
bool    MovieDataDef::LoadTaskData::GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
{
    ResourceLocker lock(this);
    ResourceHash::ConstIterator ir = Resources.Find(rid);
    if (ir != Resources.End())
    {
        *phandle = ir->Second;
        return 1;
    }
    return 0;
}
CharacterCreateInfo     MovieDefImpl::GetCharacterCreateInfo(ResourceId rid)
{
    ResourceHandle      rh;
    CharacterCreateInfo ccinfo;
    ccinfo.pCharDef     = 0;
    ccinfo.pBindDefImpl = 0;
    ccinfo.pResource    = 0;
    if (GetDataDef()->GetResourceHandle(&rh, rid))
    {
        ResourceBinding* pbinding;
        Resource*        pres =
            rh.GetResourceAndBinding(&pBindData->ResourceBinding, &pbinding);
        if (pres)
        {
            ccinfo.pResource = pres;
            if (pres->GetResourceType() & Resource::RT_CharacterDef_Bit)
            {
                ccinfo.pBindDefImpl = pbinding->GetOwnerDefImpl();
                ccinfo.pCharDef     = (CharacterDef*) pres;
            }
        }
    }
    return ccinfo;
}
}}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetCharacterCreateInfo

// @f4 0x1421f9eb0  Scaleform/gfx/GFx_MovieDef.cpp:2674
namespace ns_Scaleform_GFx_MovieDefImpl_GetFontResource {
// src: PC_PDB_2019 0x1421f9eb0 (function name, parameter names, the locals rbd and rh, the static fontlibKey)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; gaps and unnamed virtual slots are named by offset)
struct _RTL_CRITICAL_SECTION
{
    uint8_t unknown000[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;

    // src: PDB 1.10.155 (class Lock and its scoped Locker)
    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        _RTL_CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (class template AtomicValueBase and AtomicPtr: the volatile word behind a chained pointer)
    template <class ValueT>
    class AtomicValueBase
    {
    public:
        operator ValueT() const { return Value; }

        ValueT volatile Value;
    };

    template <class Obj>
    class AtomicPtr : public AtomicValueBase<Obj*>
    {
    public:
        Obj* operator->() const { return this->Value; }
    };

    // src: PDB 1.10.155 (class template Ptr: the reference counted pointer)
    template <class Obj>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        Obj* operator->() const { return pObject; }
        operator Obj*() const { return pObject; }
        Obj* GetPtr() const { return pObject; }

        Ptr<Obj>& operator=(Obj* obj)
        {
            if (obj)
                obj->AddRef();
            if (pObject)
                pObject->Release();
            pObject = obj;
            return *this;
        }
        Ptr<Obj>& operator=(const Ptr<Obj>& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }

        Obj* pObject;
    };

    // src: PDB 1.10.155 (class String: the shared data block behind a tagged pointer; the out-of-line members are declared only)
    class String
    {
    public:
        struct NoCaseHashFunctor
        {
        };

        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;
            char Data[1];

            static UPInt GetLengthFlagBit() { return UPInt(1) << 63; }
            UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
        };

        // the data pointer's low bits hold the heap type
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        typedef union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
            return u.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }

        void operator=(const String& src);
        int CompareNoCase(const char* str) const { return CompareNoCase(GetData()->Data, str); }
        static int CompareNoCase(const char* a, const char* b);

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    // src: PDB 1.10.155 (class templates of the case-insensitive string set: Set is an out-of-line member template)
    template <class Elem, int Tag>
    struct AllocatorGH
    {
    };

    template <class Elem, int Tag>
    struct AllocatorLH
    {
    };

    template <class Elem, class HashFn>
    class HashsetCachedEntry
    {
    public:
        __int64 NextInChain;
        UPInt HashValue;
        Elem Value;
    };

    template <class Elem, class HashFn, class AltHashFn, class Alloc, class Entry>
    class HashSetBase
    {
    public:
        typedef HashSetBase<Elem, HashFn, AltHashFn, Alloc, Entry> SelfType;

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        class ConstIterator
        {
        public:
            ConstIterator() : pHash(0), Index(0) {}
            ConstIterator(const SelfType* phash, __int64 index) : pHash(phash), Index(index) {}

            bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (__int64)pHash->pTable->SizeMask); }

            bool operator==(const ConstIterator& it) const
            {
                if (IsEnd() && it.IsEnd())
                    return true;
                return (pHash == it.pHash) && (Index == it.Index);
            }
            bool operator!=(const ConstIterator& it) const { return !(*this == it); }

            const Elem* operator->() const { return &pHash->E(Index).Value; }

            const SelfType* pHash;
            __int64 Index;
        };

        template <class QueryT>
        void Set(void* pmemAddr, const QueryT& key);


        struct Iterator : public ConstIterator
        {
            Iterator() : ConstIterator(0, 0) {}
            Iterator(const SelfType* phash, __int64 index) : ConstIterator(phash, index) {}
        };

        Iterator End() { return Iterator(0, 0); }
        ConstIterator End() const { return const_cast<SelfType*>(this)->End(); }

        template <class QueryT>
        Iterator FindAlt(const QueryT& key)
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
                return Iterator(this, index);
            return Iterator(0, 0);
        }

        template <class QueryT>
        ConstIterator FindAlt(const QueryT& key) const
        {
            return const_cast<SelfType*>(this)->FindAlt(key);
        }

        const Entry& E(UPInt index) const { return *(((const Entry*)(pTable + 1)) + index); }

        TableType* pTable;

    private:
        template <class QueryT>
        __int64 findIndexAlt(const QueryT& key) const
        {
            if (pTable == 0)
                return -1;

            UPInt hashValue = AltHashFn()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class QueryT>
        __int64 findIndexCore(const QueryT& key, UPInt hashValue) const;
    };

    template <class Elem, class HashFn, class AltHashFn, class Alloc, class Entry>
    class HashSet : public HashSetBase<Elem, HashFn, AltHashFn, Alloc, Entry>
    {
    public:
        typedef HashSetBase<Elem, HashFn, AltHashFn, Alloc, Entry> BaseType;

        template <class QueryT>
        void Set(const QueryT& key)
        {
            BaseType::Set(this, key);
        }
    };

    // src: PDB 1.10.155 (class templates of the resource table: a hash of nodes that hold the key and the value)
    template <class KeyT, class ValT, class HashFn>
    struct HashNode
    {
        struct NodeHashF
        {
            UPInt operator()(const HashNode& node) const { return HashFn()(node.First); }
        };

        struct NodeAltHashF
        {
            UPInt operator()(const KeyT& data) const { return HashFn()(data); }
        };

        KeyT First;
        ValT Second;
    };

    template <class Elem, class HashFn>
    class HashsetNodeEntry
    {
    public:
        __int64 NextInChain;
        Elem Value;
    };

    template <class KeyT, class ValT, class HashFn, class Alloc, class NodeT, class Entry, class SetType>
    class Hash
    {
    public:
        typedef typename SetType::ConstIterator ConstIterator;

        ConstIterator End() const { return mHash.End(); }
        ConstIterator Find(const KeyT& key) const { return mHash.FindAlt(key); }

        SetType mHash;
    };

    template <class KeyT, class ValT, class HashFn, int Tag, class NodeT, class Entry>
    class HashLH : public Hash<KeyT, ValT, HashFn, AllocatorLH<KeyT, Tag>, NodeT, Entry,
        HashSet<NodeT, typename NodeT::NodeHashF, typename NodeT::NodeAltHashF, AllocatorLH<KeyT, Tag>, Entry> >
    {
    };

    template <class KeyT, class ValT, class HashFn, int Tag>
    class HashUncachedLH : public HashLH<KeyT, ValT, HashFn, Tag, HashNode<KeyT, ValT, HashFn>,
        HashsetNodeEntry<HashNode<KeyT, ValT, HashFn>, typename HashNode<KeyT, ValT, HashFn>::NodeHashF> >
    {
    };

    // src: PDB 1.10.155 (class template ArrayLH over the array base: data pointer, size and policy)
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class Elem, class Alloc, class Policy>
    struct ArrayDataBase
    {
        typedef Elem ValueType;

        Elem* Data;
        UPInt Size;
        Policy SizePolicy;
    };

    template <class Elem, class Alloc, class Policy>
    struct ArrayData : public ArrayDataBase<Elem, Alloc, Policy>
    {
    };

    template <class Store>
    class ArrayBase
    {
    public:
        typedef typename Store::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }

        Store Data;
    };

    template <class Elem, int Tag, class Policy>
    class ArrayLH : public ArrayBase<ArrayData<Elem, AllocatorLH<Elem, Tag>, Policy> >
    {
    };

    namespace Render
    {
        template <class Num>
        struct Rect;
        class TextureGlyph;
        class ShapeDataInterface;
        class GlyphShape;
        class GlyphRaster;

        // src: PDB 1.10.155 (class RefCountBase of the font: the virtual destructor, then the count)
        class Font
        {
        public:
            enum FontFlags
            {
                FF_Italic = 1,
                FF_Bold = 2,
                FF_BoldItalic = 3,
                FF_Style_Mask = 3,
                FF_DeviceFont = 0x10,
                FF_NotResolved = 0x40,
                FF_CodePage_Mask = 0x300
            };

            virtual ~Font();
            virtual const char* GetName() const = 0;
            virtual int GetGlyphIndex(unsigned short code) = 0;
            virtual float GetAdvance(unsigned int glyphIndex) const = 0;
            virtual float GetKerningAdjustment(unsigned int lastCode, unsigned int thisCode) const = 0;
            virtual float GetGlyphWidth(unsigned int glyphIndex) const = 0;
            virtual float GetGlyphHeight(unsigned int glyphIndex) const = 0;
            virtual Rect<float>& GetGlyphBounds(unsigned int glyphIndex, Rect<float>* prect) const = 0;
            virtual bool IsHintedVectorGlyph(unsigned int glyphIndex, unsigned int hintedSize) const;
            virtual bool IsHintedRasterGlyph(unsigned int glyphIndex, unsigned int hintedSize) const;
            virtual const TextureGlyph* GetTextureGlyph(unsigned int glyphIndex) const;
            virtual void* GetTextureGlyphData() const;
            virtual void SetTextureGlyphData(void* data);
            virtual float GetTextureGlyphHeight() const;
            virtual const ShapeDataInterface* GetPermanentGlyphShape(unsigned int glyphIndex) const = 0;
            virtual bool GetTemporaryGlyphShape(unsigned int glyphIndex, unsigned int hintedSize, GlyphShape* shape);
            virtual bool GetGlyphRaster(unsigned int glyphIndex, unsigned int hintedSize, GlyphRaster* raster);
            virtual int GetCharValue(unsigned int glyphIndex) const;
            virtual unsigned int GetGlyphShapeCount() const;
            virtual bool HasVectorOrRasterGlyphs() const;
            virtual String GetCharRanges() const;
            virtual float GetNominalGlyphWidth() const;
            virtual float GetNominalGlyphHeight() const;

            unsigned int GetFontFlags() const { return Flags; }
            bool IsResolved() const { return (Flags & FF_NotResolved) == 0; }

            // The game's flag rule: the device flag and the code page are compared only when the query asks for them.
            static bool MatchFontFlags_Static(unsigned int fontFlags, unsigned int matchFlags)
            {
                unsigned int matchMask = (matchFlags & FF_DeviceFont) | ((matchFlags & FF_CodePage_Mask) ? FF_CodePage_Mask : 0);
                unsigned int ourFlags = fontFlags & (FF_Style_Mask | matchMask);
                unsigned int flags = matchFlags & (FF_Style_Mask | FF_DeviceFont | FF_CodePage_Mask);
                return ourFlags == flags;
            }

            bool MatchFontFlags(unsigned int matchFlags) const { return MatchFontFlags_Static(GetFontFlags(), matchFlags); }

            bool MatchFont(const char* name, unsigned int matchFlags) const
            {
                return MatchFontFlags(matchFlags) && !String::CompareNoCase(GetName(), name);
            }

            volatile int RefCount;
            unsigned char unknown00c[0x4];
            float Ascent;
            float Descent;
            float Leading;
            unsigned int Flags;
            unsigned char unknown020[0x18];
        };
    }

    namespace GFx
    {
        class ResourceBinding;
        class ResourceId;
        class MovieDefImpl;
        class LoadStates;
        class MemoryContext;
        class MemoryParams;
        class ActionControl;
        class ExporterInfo;
        class ResourceReport;
        class Movie;
        class StateBagImpl;
        class LoaderImpl;
        class MovieDefBindStates;
        class FontResource;
        class FrameBindData;
        class ResourceDataNode;

        // src: PDB 1.10.155 (struct ResourceKey)
        struct ResourceKey
        {
            struct KeyInterface;

            KeyInterface* pKeyInterface;
            void* hKeyData;
        };

        // src: PDB 1.10.155 (class Resource: AddRef and Release are out of line in the game)
        class Resource
        {
        public:
            enum ResourceType
            {
                RT_Font = 2
            };

            virtual ~Resource();
            virtual ResourceKey GetKey();
            virtual unsigned int GetResourceTypeCode() const;
            virtual ResourceReport* GetResourceReport();

            void AddRef();
            void Release();

            ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & 0xff00) >> 8); }

            volatile long RefCount;
            unsigned char unknown00c[0x4];
            void* pLib;
        };

        // src: PDB 1.10.155 (class FontResource: the font behind the resource)
        class FontResource : public Resource
        {
        public:
            Render::Font* GetFont() const { return pFont; }
            const char* GetName() const { return pFont->GetName(); }

            Ptr<Render::Font> pFont;
            ResourceBinding* pBinding;
            ResourceKey FontKey;
            short LowerCaseTop;
            short UpperCaseTop;
        };

        // src: PDB 1.10.155 (class ResourceId: the copy constructor makes it travel by reference)
        class ResourceId
        {
        public:
            ResourceId() : Id(0) {}
            ResourceId(unsigned long id) : Id(id) {}
            ResourceId(const ResourceId& src) : Id(src.Id) {}

            ResourceId operator=(const ResourceId& src)
            {
                Id = src.Id;
                return *this;
            }

            class HashOp
            {
            public:
                UPInt operator()(const ResourceId& rid)
                {
                    UPInt id = rid.Id;
                    return id ^ (id >> 8);
                }
            };

            unsigned long Id;
        };

        // src: PDB 1.10.155 (class ResourceHandle: either a pointer or a binding index)
        class ResourceHandle
        {
        public:
            enum HandleType
            {
                RH_Pointer = 0,
                RH_Index = 1
            };

            ResourceHandle() : HType(RH_Pointer), pResource(0) {}
            ~ResourceHandle()
            {
                if ((HType == RH_Pointer) && pResource)
                    pResource->Release();
            }

            ResourceHandle& operator=(const ResourceHandle& src)
            {
                if ((src.HType == RH_Pointer) && src.pResource)
                    src.pResource->AddRef();
                if ((HType == RH_Pointer) && pResource)
                    pResource->Release();
                HType = src.HType;
                pResource = src.pResource;
                return *this;
            }

            Resource* GetResource(const ResourceBinding* pbinding) const;

            HandleType HType;
            union
            {
                unsigned int BindIndex;
                Resource* pResource;
            };
        };

        // src: PDB 1.10.155 (struct ResourceBindData)
        struct ResourceBindData
        {
            ResourceBindData() : pBinding(0) {}
            ResourceBindData(const ResourceBindData& src)
            {
                pResource = src.pResource;
                pBinding = src.pBinding;
            }

            ResourceBindData& operator=(const ResourceBindData& src)
            {
                pResource = src.pResource;
                pBinding = src.pBinding;
                return *this;
            }

            Ptr<Resource> pResource;
            ResourceBinding* pBinding;
        };

        // src: PDB 1.10.155 (class ResourceBinding: the locked slow path is out of line; frozen tables are read in line)
        class ResourceBinding
        {
        public:
            void GetResourceData_Locked(ResourceBindData* pdata, unsigned int index) const;

            inline void GetResourceData(ResourceBindData* pdata, unsigned int index) const
            {
                if (Frozen && (index < ResourceCount))
                    *pdata = pResources[index];
                else
                    GetResourceData_Locked(pdata, index);
            }

            MemoryHeap* pHeap;
            volatile unsigned int ResourceCount;
            ResourceBindData* volatile pResources;
            Lock ResourceLock;
            volatile bool Frozen;
            Resource* pOwnerDefRes;
        };

        inline Resource* ResourceHandle::GetResource(const ResourceBinding* pbinding) const
        {
            if (HType == RH_Pointer)
                return pResource;

            ResourceBindData rbd;
            pbinding->GetResourceData(&rbd, BindIndex);
            return rbd.pResource;
        }

        // src: PDB 1.10.155 (struct FontDataUseNode)
        struct FontDataUseNode
        {
            ResourceId Id;
            Ptr<Render::Font> pFontData;
            unsigned int BindIndex;
            AtomicPtr<FontDataUseNode> pNext;
        };

        // src: PDB 1.10.155 (class ImportData and its Symbol)
        class ImportData
        {
        public:
            struct Symbol
            {
                String SymbolName;
                int CharacterId;
                unsigned int BindIndex;
            };

            ArrayLH<Symbol, 2, ArrayDefaultPolicy> Imports;
            StringLH SourceUrl;
            unsigned int Frame;
            unsigned int ImportIndex;
            AtomicPtr<ImportData> pNext;
        };

        // src: PDB 1.10.155 (struct DefBindingData of the loaded movie data)
        struct DefBindingData
        {
            AtomicPtr<FrameBindData> pFrameData;
            FrameBindData* pFrameDataLast;
            AtomicPtr<ImportData> pImports;
            ImportData* pImportsLast;
            AtomicPtr<FontDataUseNode> pFonts;
            FontDataUseNode* pFontsLast;
            AtomicPtr<ResourceDataNode> pResourceNodes;
            ResourceDataNode* pResourceNodesLast;
        };

        // src: PDB 1.10.155 (class MovieDataDef: the timeline and report bases, the resource key, then the loaded data;
        // its nested LoadTaskData holds the header, the playlists and the tables, shown here as gaps)
        class MovieDataDef
        {
        public:
            class LoadTaskData
            {
            public:
                enum FileAttrType
                {
                    FileAttr_UseActionScript3 = 8
                };

                enum MovieLoadState
                {
                    LS_Uninitialized = 0,
                    LS_LoadingFrames = 1,
                    LS_LoadFinished = 2,
                    LS_LoadCanceled = 3,
                    LS_LoadError = 4
                };

                typedef HashUncachedLH<ResourceId, ResourceHandle, ResourceId::HashOp, 2> ResourceHash;

                struct ResourceLocker
                {
                    const LoadTaskData* pLoadData;

                    ResourceLocker(const LoadTaskData* ploadData)
                    {
                        pLoadData = 0;
                        if (ploadData->LoadState < LS_LoadFinished)
                        {
                            pLoadData = ploadData;
                            pLoadData->ResourceLock.DoLock();
                        }
                    }
                    ~ResourceLocker()
                    {
                        if (pLoadData)
                            pLoadData->ResourceLock.Unlock();
                    }
                };

                bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;

                FontDataUseNode* GetFirstFont() const { return BindData.pFonts; }
                ImportData* GetFirstImport() const { return BindData.pImports; }

                unsigned char unknown000[0xd0];
                unsigned int FileAttributes;
                unsigned char unknown0d4[0x10];
                MovieLoadState LoadState;
                unsigned char unknown0e8[0x18];
                DefBindingData BindData;
                unsigned char unknown140[0x8];
                mutable Lock ResourceLock;
                unsigned char unknown170[0x8];
                ResourceHash Resources;
                unsigned char unknown180[0x90];
            };

            FontDataUseNode* GetFirstFont() const { return pData->GetFirstFont(); }
            ImportData* GetFirstImport() const { return pData->GetFirstImport(); }
            int GetASVersion() const { return (pData->FileAttributes & LoadTaskData::FileAttr_UseActionScript3) ? 3 : 2; }
            bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const { return pData->GetResourceHandle(phandle, rid); }

            unsigned char unknown000[0x38];
            int MovieType;
            unsigned char unknown03c[0x4];
            Ptr<LoadTaskData> pData;
        };

        // src: PDB 1.10.155 (class StateBag: the second base of the movie definition)
        class StateBag
        {
        public:
            virtual StateBag* GetStateBagImpl() const;
        };

        // src: PDB 1.10.155 (class MovieDef: the pure virtual slots 4 to 27, declared where the PDB declares them)
        class MovieDef : public Resource, public StateBag
        {
        public:
            class ImportVisitor;
            class ResourceVisitor;

            virtual unsigned int GetVersion() const = 0;
            virtual unsigned int GetLoadingFrame() const = 0;
            virtual float GetWidth() const = 0;
            virtual float GetHeight() const = 0;
            virtual unsigned int GetFrameCount() const = 0;
            virtual float GetFrameRate() const = 0;
            virtual Render::Rect<float> GetFrameRect() const = 0;
            virtual unsigned int GetSWFFlags() const = 0;
            virtual const char* GetFileURL() const = 0;
            virtual void WaitForLoadFinish(bool cancel) const = 0;
            virtual void WaitForFrame(unsigned int frame) const = 0;
            virtual unsigned int GetFileAttributesA() const = 0;
            virtual unsigned int GetMetadata(char* pbuff, unsigned int buffSize) const = 0;
            virtual MemoryHeap* GetLoadDataHeap() const = 0;
            virtual MemoryHeap* GetBindDataHeap() const = 0;
            virtual MemoryHeap* GetImageHeap() const = 0;
            virtual Resource* GetMovieDataResource() const = 0;
            virtual const ExporterInfo* GetExporterInfo() const = 0;
            virtual MemoryContext* CreateMemoryContext(const char* heapName, const MemoryParams& memParams, bool debugHeap) = 0;
            virtual Movie* CreateInstance(MemoryContext* memContext, bool initFirstFrame, ActionControl* actionControl, void* queue) = 0;
            virtual Movie* CreateInstance(const MemoryParams& memParams, bool initFirstFrame, ActionControl* actionControl, void* queue) = 0;
            virtual void VisitImportedMovies(ImportVisitor* visitor) = 0;
            virtual void VisitResources(ResourceVisitor* visitor, unsigned int visitMask) = 0;
            virtual Resource* GetResource(const char* pexportName) const = 0;
        };

        // src: PDB 1.10.155 (class MovieDefImpl: the bind data holds the resource binding, the data definition and the import movies)
        class MovieDefImpl : public MovieDef
        {
        public:
            struct SearchInfo
            {
                enum SearchStatus
                {
                    NotFound = 0,
                    FoundInResources = 1,
                    FoundInResourcesNoGlyphs = 2,
                    FoundInResourcesNeedFaux = 3,
                    FoundInImports = 4,
                    FoundInImportsFontLib = 5,
                    FoundInExports = 6
                };

                SearchStatus Status;
                HashSet<String, String::NoCaseHashFunctor, String::NoCaseHashFunctor, AllocatorGH<String, 2>,
                    HashsetCachedEntry<String, String::NoCaseHashFunctor> > ImportSearchUrls;
                String ImportFoundUrl;
            };

            class BindTaskData
            {
            public:
                MovieDataDef* GetDataDef() const { return pDataDef; }

                unsigned char unknown000[0x10];
                unsigned char unknown010[0x8];
                Ptr<MovieDataDef> pDataDef;
                unsigned char unknown020[0x10];
                ResourceBinding ResourceBinding;
                ArrayLH<Ptr<MovieDefImpl>, 264, ArrayDefaultPolicy> ImportSourceMovies;
                Lock ImportSourceLock;
                unsigned char unknown0c0[0x40];
            };

            virtual FontResource* GetFontResource(const char* pfontName, unsigned int styleFlags, SearchInfo* psearchInfo);

            MovieDataDef* GetDataDef() const { return pBindData->GetDataDef(); }

            Ptr<StateBagImpl> pStateBag;
            Ptr<LoaderImpl> pLoaderImpl;
            Ptr<MovieDefBindStates> pBindStates;
            Ptr<BindTaskData> pBindData;
        };

        // @f4-second-body 0x1421fb4e0
        // src: PC_PDB_2019 0x1421fb4e0
        bool MovieDataDef::LoadTaskData::GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
        {
            ResourceLocker lock(this);

            ResourceHash::ConstIterator ir = Resources.Find(rid);
            if (ir != Resources.End())
            {
                *phandle = ir->Second;
                return 1;
            }
            return 0;
        }

        FontResource* MovieDefImpl::GetFontResource(const char* pfontName, unsigned int styleFlags, SearchInfo* psearchInfo)
        {
            MovieDataDef* pdataDef = GetDataDef();

            for (FontDataUseNode* pfont = pdataDef->GetFirstFont(); pfont != 0; pfont = pfont->pNext)
            {
                if (pfont->pFontData->MatchFont(pfontName, styleFlags))
                {
                    ResourceBindData rbd;
                    pBindData->ResourceBinding.GetResourceData(&rbd, pfont->BindIndex);
                    if (rbd.pResource)
                    {
                        FontResource* pfontRes = (FontResource*)rbd.pResource.GetPtr();
                        if (psearchInfo)
                        {
                            if (!pfontRes->GetFont()->IsResolved())
                                psearchInfo->Status = SearchInfo::FoundInResourcesNoGlyphs;
                            else if ((styleFlags & Render::Font::FF_BoldItalic) && !pfontRes->GetFont()->HasVectorOrRasterGlyphs())
                                psearchInfo->Status = SearchInfo::FoundInResourcesNeedFaux;
                            else
                                psearchInfo->Status = SearchInfo::FoundInResources;
                        }
                        return pfontRes;
                    }
                }
            }

            // Imported names also count as font names, so an imported shared font is found by its import name or its real name.
            ImportData* pimport = pdataDef->GetFirstImport();

            for (; pimport != 0; pimport = pimport->pNext)
            {
                for (unsigned int j = 0; j < pimport->Imports.GetSize(); j++)
                {
                    if (psearchInfo)
                        psearchInfo->ImportSearchUrls.Set(pimport->SourceUrl);

                    ResourceHandle rh;
                    if (pdataDef->GetResourceHandle(&rh, ResourceId(pimport->Imports[j].CharacterId)))
                    {
                        Resource* pres = rh.GetResource(&pBindData->ResourceBinding);
                        if (pres && (pres->GetResourceType() == Resource::RT_Font))
                        {
                            FontResource* pfontRes = (FontResource*)pres;
                            if (pfontRes->GetFont()->MatchFontFlags(styleFlags))
                            {
                                if (!pimport->Imports[j].SymbolName.CompareNoCase(pfontName) ||
                                    !String::CompareNoCase(pfontRes->GetName(), pfontName))
                                {
                                    if (psearchInfo)
                                    {
                                        const UPInt fontlibKeySize = sizeof("gfxfontlib.swf") - 1;

                                        if ((pimport->SourceUrl.GetSize() >= fontlibKeySize) &&
                                            (String::CompareNoCase(pimport->SourceUrl.ToCStr() + (pimport->SourceUrl.GetSize() - fontlibKeySize), "gfxfontlib.swf") == 0))
                                            psearchInfo->Status = SearchInfo::FoundInImportsFontLib;
                                        else
                                            psearchInfo->Status = SearchInfo::FoundInImports;
                                        psearchInfo->ImportFoundUrl = pimport->SourceUrl;
                                    }
                                    return pfontRes;
                                }
                            }
                        }
                    }
                }
            }

            // Exported fonts are looked up by name as well.
            Resource* pres = GetResource(pfontName);
            if (pres && (pres->GetResourceType() == Resource::RT_Font))
            {
                FontResource* pfontRes = (FontResource*)pres;
                if (pfontRes->GetFont()->MatchFontFlags(styleFlags))
                {
                    if (psearchInfo)
                        psearchInfo->Status = SearchInfo::FoundInExports;
                    return pfontRes;
                }
            }

            if (!pres && pdataDef->GetASVersion() >= 3 && pdataDef->GetFirstImport())
            {
                // An AS3 movie also searches every imported source movie for the font by its name.
                Lock::Locker loc(&pBindData->ImportSourceLock);
                for (UPInt i = 0; i < pBindData->ImportSourceMovies.GetSize(); i++)
                {
                    MovieDefImpl* pdef = pBindData->ImportSourceMovies[i];
                    if (pdef)
                    {
                        FontResource* rv = pdef->GetFontResource(pfontName, styleFlags, psearchInfo);
                        if (rv)
                            return rv;
                    }
                }
            }

            if (psearchInfo)
                psearchInfo->Status = SearchInfo::NotFound;
            return 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetFontResource

// @f4 0x1421fa410  Scaleform/gfx/GFx_MovieDef.cpp:930
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFrameLabel {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);

namespace Scaleform {

class String {
public:
    struct NoCaseHashFunctor {};
    void* pData;
};

template<class C, class HashF>
struct StringLH_HashNode {
    struct NodeHashF {};
};

template<class N, class H>
class HashsetCachedNodeEntry {};

template<class C, int SID, class HashF, class NodeT, class EntryT>
class StringHashLH {
    void* pTable;
};

struct Lock {
    char cs[40];
    void DoLock() { EnterCriticalSection(cs); }
    void Unlock() { LeaveCriticalSection(cs); }
    struct Locker {
        Lock* pLock;
        Locker(Lock* l) : pLock(l) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

namespace GFx {

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> FrameNode;
typedef StringHashLH<unsigned int, 2, String::NoCaseHashFunctor, FrameNode,
                     HashsetCachedNodeEntry<FrameNode, FrameNode::NodeHashF> > NamedFramesHash;

struct MovieDataDef {
    static const String* TranslateNumberToFrameString(const NamedFramesHash& namedFrames,
                                                      unsigned int frameNumber,
                                                      unsigned int* exactFrameNumberForLabel);
    struct LoadTaskData {
        char pad0[0xe4];
        int LoadState;
        char pad1[0x190 - 0xe8];
        Lock PlaylistLock;
        char pad2[0x1f0 - 0x190 - sizeof(Lock)];
        NamedFramesHash NamedFrames;
        const String* GetFrameLabel(unsigned int frameNumber, unsigned int* exactFrameNumberForLabel) const;
    };
};

// src: PC_PDB_2019 0x1421fa410
const String* MovieDataDef::LoadTaskData::GetFrameLabel(unsigned int frameNumber, unsigned int* exactFrameNumberForLabel) const
{
    if (LoadState >= 2)
        return TranslateNumberToFrameString(NamedFrames, frameNumber, exactFrameNumberForLabel);
    Lock::Locker lock(const_cast<Lock*>(&PlaylistLock));
    return TranslateNumberToFrameString(NamedFrames, frameNumber, exactFrameNumberForLabel);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFrameLabel

// @f4 0x1421fa4b0  Scaleform/gfx/GFx_MovieDef.cpp:940
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFrameLabels {
// src: PC_PDB_2019 0x1421fa4b0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, copy constructor)
    class String
    {
    public:
        String(const String& source);

        // src: PDB 1.10.155 (NoCaseHashFunctor)
        struct NoCaseHashFunctor
        {
        };

        uint64_t unknown000[0x1];
    };

    // src: PDB 1.10.155 (base)
    class StringLH : public String
    {
    };

    // src: PDB 1.10.155 (member, DoLock, Unlock)
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Construct)
    template <class T>
    struct ConstructorMov
    {
        static void Construct(void* place, const T& source) { ::new (place) T(source); }
    };

    // src: PDB 1.10.155 (bases)
    template <class T, int Id>
    struct AllocatorGH : public ConstructorMov<T>
    {
    };

    template <class T, int Id>
    struct AllocatorLH;

    // src: PDB 1.10.155 (members, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* heapAddr, unsigned __int64 newSize);

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& value)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            Allocation::Construct(this->Data + this->Size - 1, value);
        }
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], PushBack)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void PushBack(const T& value) { Data.PushBack(value); }

        ArrayData<T, Allocation, Sizing> Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing>
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, NodeHashF, NodeAltHashF)
    template <class T, class Hasher>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        T Second;
    };

    // src: PDB 1.10.155 (members, IsEmpty)
    template <class T, class Hasher>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, ConstIterator, Begin, End)
    template <class T, class Hasher, class AltHasher, class Allocation, class Element>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        const Element& E(unsigned __int64 index) const { return reinterpret_cast<const Element*>(pTable + 1)[index]; }

        struct ConstIterator
        {
            ConstIterator(const HashSetBase* owner, __int64 index) : pHash(owner), Index(index) {}

            const T* operator->() const { return &pHash->E(Index).Value; }

            // step to the next filled entry
            void operator++()
            {
                if (Index <= (__int64)pHash->pTable->SizeMask)
                {
                    Index++;
                    while ((unsigned __int64)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }

            bool IsEnd() const
            {
                return pHash == 0 || pHash->pTable == 0 || Index > (__int64)pHash->pTable->SizeMask;
            }

            bool operator==(const ConstIterator& other) const
            {
                if (IsEnd() && other.IsEnd())
                {
                    return true;
                }
                return pHash == other.pHash && Index == other.Index;
            }

            bool operator!=(const ConstIterator& other) const { return !(*this == other); }

            const HashSetBase* pHash;
            __int64 Index;
        };

        // src: PDB 1.10.155 (Iterator, base)
        struct Iterator : public ConstIterator
        {
            Iterator(const HashSetBase* owner, __int64 index) : ConstIterator(owner, index) {}
        };

        Iterator Begin()
        {
            if (pTable == 0)
            {
                return Iterator(0, 0);
            }
            unsigned __int64 first = 0;
            while (first <= pTable->SizeMask && E(first).IsEmpty())
            {
                first++;
            }
            return Iterator(this, first);
        }

        Iterator End() { return Iterator(0, 0); }

        ConstIterator Begin() const { return const_cast<HashSetBase*>(this)->Begin(); }
        ConstIterator End() const { return const_cast<HashSetBase*>(this)->End(); }

        TableType* pTable;
    };

    // src: PDB 1.10.155 (member mHash, Begin, End; the member's set type is written as its HashSetBase base)
    template <class T, int Id, class Hasher, class Node, class Element>
    class StringHashLH
    {
    public:
        typedef HashSetBase<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorLH<T, Id>, Element>
            Container;
        typedef typename Container::ConstIterator ConstIterator;

        ConstIterator Begin() const { return mHash.Begin(); }
        ConstIterator End() const { return mHash.End(); }

        Container mHash;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (nested data, members, GetFrameLabels)
        class MovieDataDef
        {
        public:
            enum MovieLoadState
            {
                LS_Uninitialized = 0,
                LS_LoadingFrames = 1,
                LS_LoadFinished = 2
            };

            class LoadTaskData
            {
            public:
                Array<String, 2, ArrayDefaultPolicy>* GetFrameLabels(unsigned int frameNumber,
                                                                     Array<String, 2, ArrayDefaultPolicy>* destArr) const;

                uint8_t unknown000[0xe4];
                MovieLoadState LoadState;
                uint8_t unknown0e8[0xa8];
                mutable Lock PlaylistLock;
                uint8_t unknown1b8[0x38];
                StringHashLH<unsigned int, 2, String::NoCaseHashFunctor,
                             StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>,
                             HashsetCachedNodeEntry<StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>,
                                                    StringLH_HashNode<unsigned int,
                                                                      String::NoCaseHashFunctor>::NodeHashF> >
                    NamedFrames;
                uint8_t unknown1f8[0x18];
            };
        };

        Array<String, 2, ArrayDefaultPolicy>* MovieDataDef::LoadTaskData::GetFrameLabels(
            unsigned int frameNumber, Array<String, 2, ArrayDefaultPolicy>* destArr) const
        {
            // the frame names are only locked while loading is still going on
            bool heldLock = false;
            if (LoadState < LS_LoadFinished)
            {
                PlaylistLock.DoLock();
                heldLock = true;
            }

            typedef StringHashLH<unsigned int, 2, String::NoCaseHashFunctor,
                                 StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>,
                                 HashsetCachedNodeEntry<StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>,
                                                        StringLH_HashNode<unsigned int,
                                                                          String::NoCaseHashFunctor>::NodeHashF> >
                FrameHash;
            FrameHash::ConstIterator it = NamedFrames.Begin();
            int count = 0;
            while (it != NamedFrames.End())
            {
                if (frameNumber == it->Second)
                {
                    destArr->PushBack(it->First);
                    ++count;
                }
                ++it;
            }

            if (heldLock)
            {
                PlaylistLock.Unlock();
            }
            return count ? destArr : 0;
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFrameLabels

// @f4 0x1421fade0  Scaleform/gfx/GFx_MovieDef.cpp:920
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetLabeledFrame {
// Frame-name lookup table (src: PDB 1.10.155)
struct NamedFramesMap
{
    uint8_t opaque[0x40];
};

extern bool Scaleform_GFx_MovieDataDef_TranslateFrameString(const NamedFramesMap* frames, const char* label,
                          unsigned int* frameNumber, bool translateNumbers);

// Scoped lock over a Windows critical section (src: reasoned)
class ScopedLock
{
public:
    explicit ScopedLock(CRITICAL_SECTION* section) : section_(section) { EnterCriticalSection(section_); }
    ~ScopedLock() { LeaveCriticalSection(section_); }

private:
    CRITICAL_SECTION* section_;
};

namespace Scaleform {
namespace GFx {
namespace MovieDataDef {

// Layout from the 2019-10-20 symbols (src: PC_PDB_2019 0x1421fade0)
class LoadTaskData
{
public:
    bool GetLabeledFrame(char const* label, unsigned int* frameNumber, bool translateNumbers) const;

private:
    uint8_t pad0[0xe4];
    int32_t loadState; // 0xe4
    uint8_t pad1[0x190 - 0xe4 - 4];
    mutable CRITICAL_SECTION playlistLock; // 0x190
    uint8_t pad2[0x1f0 - 0x190 - sizeof(CRITICAL_SECTION)];
    NamedFramesMap namedFrames; // 0x1f0
};

// src: PC_PDB_2019 0x1421fade0
bool LoadTaskData::GetLabeledFrame(char const* label, unsigned int* frameNumber, bool translateNumbers) const
{
    if (loadState >= 2)
        return Scaleform_GFx_MovieDataDef_TranslateFrameString(&namedFrames, label, frameNumber, translateNumbers);

    ScopedLock lock(&playlistLock);
    return Scaleform_GFx_MovieDataDef_TranslateFrameString(&namedFrames, label, frameNumber, translateNumbers);
}

} // namespace MovieDataDef
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetLabeledFrame

// @f4 0x1421fafe0  Scaleform/gfx/GFx_MovieDef.cpp:1917
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetMovieDefImplAddRef {
struct CRITICAL_SECTION
{
    void* DebugInfo;                                        // +0x00
    long LockCount;                                         // +0x08
    long RecursionCount;                                    // +0x0C
    void* OwningThread;                                     // +0x10
    void* LockSemaphore;                                    // +0x18
    unsigned __int64 SpinCount;                             // +0x20
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

namespace Scaleform
{
// A critical section with the engine's lock interface.
class Lock
{
public:
    void Enter() { EnterCriticalSection(&m_cs); }
    void Leave() { LeaveCriticalSection(&m_cs); }

    CRITICAL_SECTION m_cs;                                  // +0x00
};

class LockGuard
{
public:
    explicit LockGuard(Lock& rLock) : m_pLock(&rLock) { m_pLock->Enter(); }
    ~LockGuard() { m_pLock->Leave(); }

private:
    Lock* m_pLock;
};

namespace GFx
{
class Resource
{
public:
    bool AddRef_NotZero();
};

class MovieDefImpl : public Resource
{
public:
    class BindTaskData
    {
    public:
        MovieDefImpl* GetMovieDefImplAddRef();

        unsigned char m_pad_0000[0x20];                     // +0x00
        MovieDefImpl* pDefImpl_Unsafe;                      // +0x20
        unsigned char m_pad_0028[0x98 - 0x28];              // +0x28
        Lock ImportSourceLock;                              // +0x98
    };
};
}
}

// src: PC_PDB_2019 0x1421fafe0
Scaleform::GFx::MovieDefImpl* Scaleform::GFx::MovieDefImpl::BindTaskData::GetMovieDefImplAddRef()
{
    Scaleform::LockGuard kGuard(ImportSourceLock);

    return (pDefImpl_Unsafe && pDefImpl_Unsafe->AddRef_NotZero()) ? pDefImpl_Unsafe : 0;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetMovieDefImplAddRef

// @f4 0x1421fb2e0  Scaleform/gfx/GFx_MovieDef.cpp:2645
namespace ns_Scaleform_GFx_MovieDefImpl_GetResource {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDefImpl::GetResource
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Hash.h, SF_StringHash.h, SF_String.h, Src/GFx/GFx_ResourceHandle.h
// src: PC_PDB_2019 0x1421fb2e0

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SInt64;
typedef __int64 SPInt;

class MemoryHeap {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void Free(void* memory);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class Lock {
public:
    char cs[40];
    void DoLock() { EnterCriticalSection(cs); }
    void Unlock() { LeaveCriticalSection(cs); }
};

class String {
public:
    struct DataDesc {
        UPInt Size;
        long  RefCount;
    };
    UPInt HeapTypeBits;

    String(const char* pdata);
    ~String()
    {
        DataDesc* d = GetData();
        if (_InterlockedDecrement(&d->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(d);
    }
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(UPInt)3); }
    const char* ToCStr() const { return reinterpret_cast<const char*>(GetData()) + 12; }
    UPInt GetSize() const { return GetData()->Size & 0x7FFFFFFFFFFFFFFFui64; }

    static UPInt BernsteinHashFunctionCIS(const void* pdata, UPInt size, UPInt seed);

    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
    struct NoCaseHashFunctor {
        UPInt operator()(const NoCaseKey& data) const
        {
            UPInt size = data.pStr->GetSize();
            return String::BernsteinHashFunctionCIS(data.pStr->ToCStr(), size, 5381);
        }
    };
};

namespace GFx {

class Resource {
public:
    virtual void* Slot0();
    virtual void* Slot1();
};

class ResourceBinding {
public:
    char pad[0x50];
};

class ResourceHandle {
public:
    enum HandleType { RH_Pointer, RH_Index };
    HandleType HType;
    union {
        unsigned  BindIndex;
        Resource* pResource;
    };
    Resource* GetResource(const ResourceBinding* pbindings) const;
};

}

template<class Value, class HashF>
struct StringLH_HashNode {
    typedef String KeyType;
    typedef Value ValueType;
    struct NodeHashF {
        UPInt operator()(const KeyType& key) const { return 0; }
    };
    struct NodeAltHashF {
        template<class K>
        UPInt operator()(const K& key) const { return HashF()(key); }
    };
    String First;
    Value  Second;
};

template<class T, int Alignment>
struct AllocatorLH {
    enum { Align = Alignment };
};

template<class HashNode, class HashF>
class HashsetCachedNodeEntry {
public:
    SPInt   NextInChain;
    UPInt   HashValue;
    HashNode Value;
};

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType* pTable;

    Entry& E(UPInt index) const
    {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    struct ConstIterator {
        const HashSetBase* pHash;
        SPInt Index;
        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const HashSetBase* h, SPInt index) : pHash(h), Index(index) {}
        const C* operator->() const { return &pHash->E(Index).Value; }
        bool IsEnd() const
        {
            return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask);
        }
        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }
    };
    typedef ConstIterator Iterator;

    Iterator End() { return Iterator(0, 0); }

    template<class K>
    Iterator FindAlt(const K& key)
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(0, 0);
    }

private:
    template<class K>
    SInt64 findIndexCore(const K& key, UPInt hash) const;

    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hash = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hash);
    }
};

namespace GFx {

class MovieDefImpl;

typedef StringLH_HashNode<ResourceHandle, String::NoCaseHashFunctor> ExpNode;
typedef AllocatorLH<ResourceHandle, 2> ExpAlloc;
typedef HashsetCachedNodeEntry<ExpNode, ExpNode::NodeHashF> ExpEntry;
typedef HashSetBase<ExpNode, ExpNode::NodeHashF, ExpNode::NodeAltHashF, ExpAlloc, ExpEntry> ExpHashSet;

struct LoadTaskData {
    char          pad1[0xe4];
    int           LoadState;
    char          pad2[0x148 - 0xe8];
    Lock          ResourceLock;
    char          pad3[0x180 - 0x170];
    ExpHashSet    Exports;

    struct ResourceLocker {
        const LoadTaskData* pLoadData;
        ResourceLocker(const LoadTaskData* ploadData)
        {
            pLoadData = 0;
            if (ploadData->LoadState < 2)
            {
                pLoadData = ploadData;
                const_cast<LoadTaskData*>(pLoadData)->ResourceLock.DoLock();
            }
        }
        ~ResourceLocker()
        {
            if (pLoadData)
                const_cast<LoadTaskData*>(pLoadData)->ResourceLock.Unlock();
        }
    };
};

struct MovieDataDefS {
    char          pad0[0x40];
    LoadTaskData* pData;
};

struct BindTaskData {
    char                pad0[0x18];
    MovieDataDefS*      pDataDef;
    char                pad1[0x30 - 0x20];
    ResourceBinding     ResourceBinding_;
};

class MovieDefImpl : public Resource {
public:
    virtual void* Slot03();
    virtual void* Slot04(); virtual void* Slot05(); virtual void* Slot06(); virtual void* Slot07();
    virtual void* Slot08(); virtual void* Slot09(); virtual void* Slot10(); virtual void* Slot11();
    virtual void* Slot12(); virtual void* Slot13(); virtual void* Slot14(); virtual void* Slot15();
    virtual void* Slot16(); virtual void* Slot17(); virtual void* Slot18(); virtual void* Slot19();
    virtual void* Slot20(); virtual void* Slot21(); virtual void* Slot22(); virtual void* Slot23();
    virtual void* Slot24(); virtual void* Slot25();
    char          pad0[0x38 - 8];
    BindTaskData* pBindData;
    MovieDataDefS* GetDataDef() const { return pBindData->pDataDef; }

    virtual Resource* GetResource(const char* pexportName) const;
};

// src: PC_PDB_2019 0x1421fb2e0
Resource* MovieDefImpl::GetResource(const char* pexportName) const
{
    if (!pexportName)
        return 0;

    String str(pexportName);

    LoadTaskData::ResourceLocker lock(GetDataDef()->pData);

    String::NoCaseKey ikey(str);
    ExpHashSet& exports = GetDataDef()->pData->Exports;
    ExpHashSet::ConstIterator iexport = exports.FindAlt(ikey);
    if (iexport == exports.End())
        return 0;

    Resource* pres = iexport->Second.GetResource(&pBindData->ResourceBinding_);
    return pres;
}

}}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetResource

// @f4 0x1421fb420  Scaleform/gfx/GFx_ResourceHandle.h:339
namespace ns_Scaleform_GFx_ResourceHandle_GetResourceAndBinding {
namespace Scaleform { namespace GFx {
class Resource { public: void AddRef(); void Release(); };
template <class C>
class PtrR {
public:
    PtrR() : pObject(0) {}
    ~PtrR() { if (pObject) pObject->Release(); }
    PtrR& operator=(const PtrR& src) {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C* pObject;
};
class ResourceBinding;
struct ResourceBindData {
    ResourceBindData() : pBinding(0) {}
    PtrR<Resource> pResource;
    ResourceBinding* pBinding;
};
class ResourceBinding {
public:
    void GetResourceData(ResourceBindData* pdata, unsigned index) const {
        if (Frozen && index < ResourceCount)
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }
    void GetResourceData_Locked(ResourceBindData* pdata, unsigned index) const;
    uint64_t unk00;
    volatile unsigned ResourceCount; // 08
    ResourceBindData* volatile pResources;   // 10
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    volatile bool Frozen;            // 40
};
class ResourceHandle {
public:
    enum HandleType { RH_Pointer, RH_Index };
    Resource* GetResourceAndBinding(ResourceBinding* pbinding, ResourceBinding** presBinding) const;
    HandleType HType;
    union {
        unsigned BindIndex;
        Resource* pResource;
    };
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421fb420
Resource* ResourceHandle::GetResourceAndBinding(ResourceBinding* pbinding, ResourceBinding** presBinding) const {
    if (HType == RH_Pointer) {
        *presBinding = pbinding;
        return pResource;
    }
    ResourceBindData rbd;
    pbinding->GetResourceData(&rbd, BindIndex);
    *presBinding = rbd.pBinding;
    return rbd.pResource.GetPtr();
}
}   // namespace ns_Scaleform_GFx_ResourceHandle_GetResourceAndBinding

// @f4 0x1421fb4e0  Scaleform/gfx/GFx_MovieDef.cpp:829
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetResourceHandle {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421fb4e0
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
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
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
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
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
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    struct ConstIterator
    {
        const C*    operator -> () const
        {
            return &pHash->E(Index).Value;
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
    Iterator        End()           { return Iterator(0, 0); }
    ConstIterator   End() const     { return const_cast<SelfType*>(this)->End();   }
    template<class K>
    Iterator FindAlt(const K& key)
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(0, 0);
    }
    template<class K>
    ConstIterator FindAlt(const K& key) const    { return const_cast<SelfType*>(this)->FindAlt(key); }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const;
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
    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
public:
    SPInt NextInChain;
    C     Value;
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
    typedef typename Container::ConstIterator   ConstIterator;
    inline ConstIterator   End() const          { return mHash.End();   }
    ConstIterator   Find(const C& key) const    { return mHash.FindAlt(key);  }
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
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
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
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    inline ResourceId(const ResourceId &src)               ;
    class HashOp
    {
    public:
        UPInt operator () (const ResourceId& idref)
        {
            return (idref.Id ^ (idref.Id >> (16 - 8)));
        }
    };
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
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
public:
    void        AddRef();
    void        Release();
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
    ResourceHandle& operator = (const ResourceHandle& src)
    {
        if ((src.HType == RH_Pointer) && src.pResource)
            src.pResource->AddRef();
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
        HType       = src.HType;
        pResource   = src.pResource;
        return *this;
    }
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
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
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
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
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
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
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
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
        AtomicPtr<ImportData>       pImports;
        ImportData*                 pImportsLast;
        AtomicPtr<FontDataUseNode>  pFonts;
        FontDataUseNode*            pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode*           pResourceNodesLast;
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
    typedef HashUncachedLH<
        ResourceId, ResourceHandle, ResourceId::HashOp>  ResourceHash;
    class LoadTaskData : public LoadTaskDataBase
    {
        Ptr<MemoryHeap>     pImageHeap;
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
        unsigned            ResIndexCounter;
        mutable Lock        ResourceLock;
        Ptr<MovieDef>       pExtMovieDef;
        ResourceHash        Resources;
    public:
        bool                GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
        struct ResourceLocker
        {
            const LoadTaskData *pLoadData;
            ResourceLocker(const LoadTaskData* ploadData)
            {
                pLoadData = 0;
                if (ploadData->LoadState < LS_LoadFinished)
                {
                    pLoadData = ploadData;
                    pLoadData->ResourceLock.DoLock();
                }
            }
            ~ResourceLocker()
            {
                if (pLoadData)
                    pLoadData->ResourceLock.Unlock();
            }
        };
    };
};
}}
namespace Scaleform { namespace GFx {
bool    MovieDataDef::LoadTaskData::GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
{
    ResourceLocker lock(this);
    ResourceHash::ConstIterator ir = Resources.Find(rid);
    if (ir != Resources.End())
    {
        *phandle = ir->Second;
        return 1;
    }
    return 0;
}
}}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetResourceHandle

// @f4 0x1421fb780  Scaleform/gfx/GFx_MovieDef.cpp:2214
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetShapeMeshProvider {
namespace Scaleform {
namespace Render {

struct ShapeMeshProviderVtbl {
    void (*unused)(void*);
    void (*addRef)(void*);
    void (*release)(void*);
};

struct MeshProvider_KeySupport {
    ShapeMeshProviderVtbl* vtbl;
};

class ShapeMeshProvider {
public:
    char header[0x10];
    MeshProvider_KeySupport refSupport;
    char trailing[0x70];
};

} // namespace Render

template<class T>
class Ptr {
    T* pObject;
public:
    Ptr() : pObject(0) {}
    Ptr(T* p) { if (p) p->refSupport.vtbl->addRef(&p->refSupport); pObject = p; }
    Ptr(const Ptr& other) { if (other.pObject) other.pObject->refSupport.vtbl->addRef(&other.pObject->refSupport); pObject = other.pObject; }
    ~Ptr() { if (pObject) pObject->refSupport.vtbl->release(&pObject->refSupport); }
};

struct CriticalSection { char opaque[40]; };

extern "C" __declspec(dllimport) void EnterCriticalSection(CriticalSection*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CriticalSection*);

class ScopeLock {
    CriticalSection* section;
public:
    explicit ScopeLock(CriticalSection* p) : section(p) { EnterCriticalSection(p); }
    ~ScopeLock() { LeaveCriticalSection(section); }
};

namespace GFx {

class MovieDefImpl {
public:
    class BindTaskData {
        char beforeLock[0x98];
        CriticalSection importSourceLock;
        char betweenLockAndProviders[0xd8 - 0x98 - sizeof(CriticalSection)];
        unsigned char* nodes;
        char providerTail[0x20];

    public:
        Ptr<Render::ShapeMeshProvider> GetShapeMeshProvider(Render::ShapeMeshProvider* defMeshProv);
    };
};

} // namespace GFx
} // namespace Scaleform

using namespace Scaleform;
using namespace Scaleform::Render;

struct HashNode {
    char hashPrefix[8];
    ShapeMeshProvider* key;
    char nodeTail[16];
};

extern "C" long long Scaleform_HashSetBase_findIndexAlt_ShapeMeshProvider(unsigned char** set, ShapeMeshProvider* const& key);

// src: PC_PDB_2019 0x1421fb780
Ptr<Render::ShapeMeshProvider> GFx::MovieDefImpl::BindTaskData::GetShapeMeshProvider(Render::ShapeMeshProvider* defMeshProv)
{
    ScopeLock locker(&importSourceLock);
    long long index = Scaleform_HashSetBase_findIndexAlt_ShapeMeshProvider(&nodes, defMeshProv);
    HashNode* node = index >= 0 ? &((HashNode*)nodes)[index + 1] : 0;
    Ptr<Render::ShapeMeshProvider>* entry = node ? (Ptr<Render::ShapeMeshProvider>*)&node->key : 0;
    Ptr<Render::ShapeMeshProvider> result = entry ? *entry : Ptr<Render::ShapeMeshProvider>();
    return result;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetShapeMeshProvider

// @f4 0x1421fc2f0  Scaleform/gfx/GFx_MovieDef.h:347
namespace ns_Scaleform_GFx_LoadUpdateSync_NotifyLoadFinished {

namespace Scaleform
{
class Mutex
{
public:
    void DoLock();
    void Unlock();

    unsigned char m_pad_0000[40];
};

class WaitCondition
{
public:
    void NotifyAll();

    unsigned char m_pad_0000[8];
};

namespace GFx
{
class LoadUpdateSync
{
public:
    void NotifyLoadFinished();

    unsigned char m_pad_0000[16];           // +0x00
    Mutex mMutex;                           // +0x10
    WaitCondition WC;                       // +0x38
    bool LoadFinished;                      // +0x40
};

class MutexLocker
{
public:
    explicit MutexLocker(Mutex& rMutex) : m_rMutex(rMutex) { m_rMutex.DoLock(); }
    ~MutexLocker() { m_rMutex.Unlock(); }

private:
    Mutex& m_rMutex;
};
}
}

// src: PC_PDB_2019 0x1421fc2f0
void Scaleform::GFx::LoadUpdateSync::NotifyLoadFinished()
{
    Scaleform::GFx::MutexLocker kLock(mMutex);

    LoadFinished = true;
    WC.NotifyAll();
}
}   // namespace ns_Scaleform_GFx_LoadUpdateSync_NotifyLoadFinished

// @f4 0x1421fe1b0  Scaleform/gfx/GFx_MovieDef.cpp:889
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_SetLoadingInitActionFrame {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421fe1b0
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
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
    ValueType& operator [] (UPInt index)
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
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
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
    inline C* GetPtr() const               { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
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
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
public:
    struct NoCaseHashFunctor
    {
    };
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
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
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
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
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
public:
    class HashOp
    {
    };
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
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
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
public:
    struct Frame
    {
        ExecuteTag**    pTagPtrList;
        unsigned        TagCount;
        Frame& operator = (const Frame &src)
        { pTagPtrList = src.pTagPtrList; TagCount = src.TagCount; return *this; }
    };
};
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
{
};
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
public:
    inline void LogError(const char* fmt, ...);
    static Log*     GetGlobalLog();
};
}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
};
}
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
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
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
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
};
class LogState : public State, public LogBase<LogState>
{
    Ptr<Log> pLog;
public:
    Log*    GetLog() const          { return pLog ? pLog.GetPtr() : Log::GetGlobalLog(); }
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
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
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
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
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
        AtomicPtr<ImportData>       pImports;
        ImportData*                 pImportsLast;
        AtomicPtr<FontDataUseNode>  pFonts;
        FontDataUseNode*            pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode*           pResourceNodesLast;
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
    typedef HashUncachedLH<
        ResourceId, ResourceHandle, ResourceId::HashOp>  ResourceHash;
    class LoadTaskData : public LoadTaskDataBase
    {
        Ptr<MemoryHeap>     pImageHeap;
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
        unsigned            ResIndexCounter;
        mutable Lock        ResourceLock;
        Ptr<MovieDef>       pExtMovieDef;
        ResourceHash        Resources;
        StringHashLH<ResourceHandle>                                Exports;
        HashLH<ResourceId, StringLH, FixedSizeHash<ResourceId> >    InvExports;
        mutable Lock        PlaylistLock;
        ArrayLH<Frame>      Playlist;
        ArrayLH<Frame>      InitActionList;
        int                 InitActionsCnt;
    public:
        virtual void        SetLoadingInitActionFrame(const Frame& frame, LogState *plog);
    };
};
class ExecuteTag
{
};
}}
namespace Scaleform { namespace GFx {
void    MovieDataDef::LoadTaskData::SetLoadingInitActionFrame(const Frame& frame, LogState *plog)
{
    Lock::Locker lock(&PlaylistLock);
    if (InitActionList.GetSize() <= LoadingFrame)
    {
        if (plog && plog->GetLog())
            plog->GetLog()->LogError("Invalid SWF file: failed to load init action frame #%d since total frames counter is %d",
            int(LoadingFrame + 1), int(InitActionList.GetSize()));
        return;
    }
    InitActionList[LoadingFrame] = frame;
    ++InitActionsCnt;
}
}}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_SetLoadingInitActionFrame

// @f4 0x1421fe280  Scaleform/gfx/GFx_MovieDef.cpp:874
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_SetLoadingPlaylistFrame {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421fe280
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
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
public:
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
        { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
        { pLock->Unlock();  }
    };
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
    ValueType& operator [] (UPInt index)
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
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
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
    inline C* GetPtr() const               { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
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
typedef Point<float> PointF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
public:
    struct NoCaseHashFunctor
    {
    };
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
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
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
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
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
public:
    class HashOp
    {
    };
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
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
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
public:
    struct Frame
    {
        ExecuteTag**    pTagPtrList;
        unsigned        TagCount;
        Frame& operator = (const Frame &src)
        { pTagPtrList = src.pTagPtrList; TagCount = src.TagCount; return *this; }
    };
};
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
{
};
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
public:
    inline void LogError(const char* fmt, ...);
    static Log*     GetGlobalLog();
};
}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
};
}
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
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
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
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
};
class LogState : public State, public LogBase<LogState>
{
    Ptr<Log> pLog;
public:
    Log*    GetLog() const          { return pLog ? pLog.GetPtr() : Log::GetGlobalLog(); }
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
}}
namespace Scaleform { namespace GFx {
typedef void (__stdcall *TagLoaderFunctionType)(LoadProcess*, const TagInfo&);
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
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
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
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
        AtomicPtr<ImportData>       pImports;
        ImportData*                 pImportsLast;
        AtomicPtr<FontDataUseNode>  pFonts;
        FontDataUseNode*            pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode*           pResourceNodesLast;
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
    typedef HashUncachedLH<
        ResourceId, ResourceHandle, ResourceId::HashOp>  ResourceHash;
    class LoadTaskData : public LoadTaskDataBase
    {
        Ptr<MemoryHeap>     pImageHeap;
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
        unsigned            ResIndexCounter;
        mutable Lock        ResourceLock;
        Ptr<MovieDef>       pExtMovieDef;
        ResourceHash        Resources;
        StringHashLH<ResourceHandle>                                Exports;
        HashLH<ResourceId, StringLH, FixedSizeHash<ResourceId> >    InvExports;
        mutable Lock        PlaylistLock;
        ArrayLH<Frame>      Playlist;
    public:
        virtual void        SetLoadingPlaylistFrame(const Frame& frame, LogState *plog);
    };
};
class ExecuteTag
{
};
}}
namespace Scaleform { namespace GFx {
void    MovieDataDef::LoadTaskData::SetLoadingPlaylistFrame(const Frame& frame, LogState *plog)
{
    Lock::Locker lock(&PlaylistLock);
    if (Playlist.GetSize() <= LoadingFrame)
    {
        if (plog && plog->GetLog())
            plog->GetLog()->LogError("Invalid SWF file: failed to load frame #%d since total frames counter is %d",
                int(LoadingFrame + 1), int(Playlist.GetSize()));
        return;
    }
    Playlist[LoadingFrame] = frame;
}
}}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_SetLoadingPlaylistFrame

// @f4 0x1421fe4a0  Scaleform/gfx/GFx_MovieDef.cpp:2178
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_SetResourceBindData_ResourceId {
namespace Scaleform { namespace GFx {
class Resource {
public:
    void Release();
};
class ResourceId {
public:
    ResourceId(const ResourceId& o) : Id(o.Id) {}
    uint32_t Id;
};
struct ResourceBindData;
class ResourceHandle {
public:
    enum HandleType { RH_Pointer = 0, RH_Index = 1 };
    ResourceHandle() : HType(RH_Pointer), pResource(0) {}
    ~ResourceHandle() {
        if (HType == RH_Pointer && pResource)
            pResource->Release();
    }
    unsigned GetBindIndex() const { return BindIndex; }
    HandleType HType;
    union {
        Resource* pResource;
        unsigned BindIndex;
    };
};
class ResourceBinding {
public:
    void SetBindData(unsigned index, const ResourceBindData& bindData);
};
class MovieDataDef {
public:
    class LoadTaskData;
    LoadTaskData* GetLoadTaskData() const { return pData; }
    class LoadTaskData {
    public:
        bool GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
    };
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    LoadTaskData* pData;   // 40
};
class MovieDefImpl {
public:
    class BindTaskData {
    public:
        bool SetResourceBindData(ResourceId rid, ResourceBindData& bindData, const char* pimportSymbolName);
        MovieDataDef* GetDataDef() const { return pDataDef; }
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        MovieDataDef* pDataDef;          // 18
        uint64_t unk20;
        uint64_t unk28;
        ResourceBinding ResourceBinding;  // 30
    };
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x1421fe4a0
bool MovieDefImpl::BindTaskData::SetResourceBindData(ResourceId rid, ResourceBindData& bindData, const char*) {
    ResourceHandle rh;
    if (GetDataDef()->GetLoadTaskData()->GetResourceHandle(&rh, rid)) {
        ResourceBinding.SetBindData(rh.GetBindIndex(), bindData);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_SetResourceBindData_ResourceId

// @f4 0x1421fe560  Scaleform/gfx/GFx_MovieDef.cpp:196
namespace ns_Scaleform_GFx_MovieDataDef_TranslateFrameString {
// src: PC_PDB_2019 0x1421fe560 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, template arguments, virtual slots)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (members, HeapType, constructor, destructor, GetData, NoCaseHashFunctor)
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    Memory::Free(this);
                }
            }

            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor;

        String(const char* data);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)HT_Mask); }

        unsigned __int64 HeapTypeBits;
    };

    // src: PDB 1.10.155 (template arguments, NodeHashF)
    template <class Value, class Hasher>
    struct StringLH_HashNode
    {
        struct NodeHashF;
    };

    template <class Value, class Hasher>
    class HashsetCachedNodeEntry;

    // src: PDB 1.10.155 (template arguments, GetCaseInsensitive)
    template <class Value, int Id, class Hasher, class Node, class Entry>
    class StringHashLH
    {
    public:
        bool GetCaseInsensitive(const String& key, Value* value) const;
    };

    double SFstrtod(const char* str, char** tailPtr);

    namespace GFx
    {
        // src: PDB 1.10.155 (TranslateFrameString)
        class MovieDataDef
        {
        public:
            typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> LabelNode;
            typedef StringHashLH<unsigned int, 2, String::NoCaseHashFunctor, LabelNode,
                                 HashsetCachedNodeEntry<LabelNode, LabelNode::NodeHashF> >
                LabelHash;

            static bool TranslateFrameString(const LabelHash& namedFrames, const char* label,
                                             unsigned int* frameNumber, bool translateNumbers);
        };

        // a label made only of digits, signs before the first digit, spaces and tabs is a 1-based frame number
        // (when numbers are translated); anything else is looked up by name, ignoring case
        bool MovieDataDef::TranslateFrameString(const LabelHash& namedFrames, const char* label,
                                                unsigned int* frameNumber, bool translateNumbers)
        {
            if (!label || !label[0])
            {
                return false;
            }

            if (translateNumbers)
            {
                bool sawDigit = false;
                for (int pos = 0; label[pos] != 0; pos++)
                {
                    unsigned char c = label[pos];
                    if (c >= '0' && c <= '9')
                    {
                        sawDigit = true;
                        continue;
                    }
                    if ((c == '+' || c == '-') && !sawDigit)
                    {
                        continue;
                    }
                    if (c == ' ' || c == '\t')
                    {
                        continue;
                    }
                    goto by_name;
                }

                {
                    char* tail = 0;
                    unsigned int number = (unsigned int)SFstrtod(label, &tail);
                    if (tail == label || *tail != 0)
                    {
                        return false;
                    }
                    *frameNumber = number - 1;
                    return true;
                }
            }

        by_name:
            return namedFrames.GetCaseInsensitive(String(label), frameNumber);
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_TranslateFrameString

// @f4 0x1421fefe0  Scaleform/gfx/GFx_MovieDef.cpp:1946
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_WaitForBindStateFlags {
namespace Scaleform {

class Mutex
{
public:
    void DoLock();
    void Unlock();
    char data[0x28];

    class Locker
    {
    public:
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
};

class WaitCondition
{
public:
    bool Wait(Mutex* pmutex, unsigned delay);
    char data[8];
};

namespace GFx {

class LoadUpdateSync
{
public:
    char pad[0x10];
    Mutex mutex;
    WaitCondition cond;
};

class MovieDefImpl
{
public:
    class BindTaskData
    {
    public:
        bool WaitForBindStateFlags(unsigned int flags);

        char pad[0xE0];
        volatile unsigned int BindState;
        LoadUpdateSync* pBindUpdate;
    };
};

// src: PC_PDB_2019 0x1421fefe0
bool MovieDefImpl::BindTaskData::WaitForBindStateFlags(unsigned int flags)
{
    LoadUpdateSync* sync = pBindUpdate;
    if (sync)
    {
        Mutex::Locker lock(&sync->mutex);
        while ((int)(BindState & 0xF) < 3 && !(BindState & flags))
            pBindUpdate->cond.Wait(&pBindUpdate->mutex, 0xFFFFFFFF);
    }
    return (BindState & flags) != 0;
}

}
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_WaitForBindStateFlags

// @f4 0x1421ff070  Scaleform/gfx/GFx_MovieDef.cpp:772
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_WaitForFrame {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDataDef::LoadTaskData::WaitForFrame
// src: PC_PDB_2019 0x1421ff070
namespace Scaleform {

void Scaleform_Mutex_DoLock(void* pmutex);
void Scaleform_Mutex_Unlock(void* pmutex);
void Scaleform_WaitCondition_Wait(void* pcond, void* pmutex, unsigned timeout);

class Mutex
{
public:
    char Data[40];
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* m) : pMutex(m) { Scaleform_Mutex_DoLock(pMutex); }
        ~Locker() { Scaleform_Mutex_Unlock(pMutex); }
    };
};

namespace GFx {

template<class T> class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

class LoadUpdateSync
{
public:
    Mutex& GetMutex() { return mMutex; }
    void WaitForNotify() { Scaleform_WaitCondition_Wait(&WC, &mMutex, (unsigned)-1); }

private:
    char   pad0[16];
    Mutex  mMutex;
    char   WC[8];
    bool   LoadFinished;
};

class MovieDataDef
{
public:
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };

    class LoadTaskData
    {
    public:
        void WaitForFrame(unsigned frame);
    private:
        char                    pad0[228];
        MovieLoadState          LoadState;
        unsigned                LoadingFrame;
        char                    pad1[8];
        Ptr<LoadUpdateSync>     pFrameUpdate;
    };
};

void MovieDataDef::LoadTaskData::WaitForFrame(unsigned frame)
{
    if (LoadState <= LS_LoadingFrames && LoadingFrame <= frame)
    {
        Mutex::Locker lock(&pFrameUpdate->GetMutex());
        while (LoadState <= LS_LoadingFrames && LoadingFrame <= frame)
            pFrameUpdate->WaitForNotify();
    }
}

}
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_WaitForFrame

// @f4 0x1421ff130  Scaleform/gfx/GFx_MovieDef.cpp:759
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_WaitForLoadFinish {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDataDef::LoadTaskData::WaitForLoadFinish
// src: PC_PDB_2019 0x1421ff130
namespace Scaleform {

void Scaleform_Mutex_DoLock(void* pmutex);
void Scaleform_Mutex_Unlock(void* pmutex);
void Scaleform_WaitCondition_Wait(void* pcond, void* pmutex, unsigned timeout);

class Mutex
{
public:
    char Data[40];
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* m) : pMutex(m) { Scaleform_Mutex_DoLock(pMutex); }
        ~Locker() { Scaleform_Mutex_Unlock(pMutex); }
    };
};

namespace GFx {

template<class T> class Ptr
{
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

class LoadUpdateSync
{
public:
    void WaitForLoadFinished()
    {
        Mutex::Locker lock(&mMutex);
        while (!IsLoadFinished())
            WaitForNotify();
    }
private:
    bool IsLoadFinished() const { return LoadFinished; }
    void WaitForNotify() { Scaleform_WaitCondition_Wait(&WC, &mMutex, (unsigned)-1); }

    char   pad0[16];
    Mutex  mMutex;
    char   WC[8];
    bool   LoadFinished;
};

class MovieDataDef
{
public:
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };

    class LoadTaskData
    {
    public:
        void WaitForLoadFinish();
    private:
        char                    pad0[228];
        MovieLoadState          LoadState;
        char                    pad1[16];
        Ptr<LoadUpdateSync>     pFrameUpdate;
    };
};

void MovieDataDef::LoadTaskData::WaitForLoadFinish()
{
    if (LoadState <= LS_LoadingFrames)
    {
        pFrameUpdate->WaitForLoadFinished();
    }
}

}
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_WaitForLoadFinish

// @f4 0x1421ff1d0  Scaleform/gfx/GFx_MovieDef.h:1468
namespace ns_Scaleform_GFx_MovieDefImpl_WaitForLoadFinish {
// src: PC_PDB_2019 0x1421ff1d0
namespace Scaleform {

class Mutex
{
public:
    char pad[0x28];
    void DoLock();
    void Unlock();
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };
};

class WaitCondition
{
public:
    void* pad;
    bool Wait(Mutex* pmutex, unsigned int delay = 0xFFFFFFFF);
};

namespace GFx {

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        char pad[0xe4];
        int LoadState;
        int pad2;
        bool LoadingCanceled;
        void WaitForLoadFinish();
    };
    char pad[0x40];
    LoadTaskData* pData;
};

struct BindWait
{
    char pad[0x10];
    Mutex BindingFrameLock;
    WaitCondition BindingFrameCond;
    bool BindingFinished;
};

class MovieDefImpl
{
public:
    class BindTaskData
    {
    public:
        char pad[0x18];
        MovieDataDef* pDataDef;
        char pad2[0xc8];
        BindWait* pWait;
    };
    void* vtbl;
    char pad[0x30];
    BindTaskData* pBindData;

    void WaitForLoadFinish(bool cancel) const;
};

void MovieDefImpl::WaitForLoadFinish(bool cancel) const
{
    MovieDataDef* pdataDef = pBindData->pDataDef;
    if (cancel)
    {
        MovieDataDef::LoadTaskData* pld = pdataDef->pData;
        if (pld->LoadState <= 1)
            pld->LoadingCanceled = true;
    }
    pdataDef->pData->WaitForLoadFinish();
    BindWait* pw = pBindData->pWait;
    Mutex::Locker lock(&pw->BindingFrameLock);
    while (!pw->BindingFinished)
        pw->BindingFrameCond.Wait(&pw->BindingFrameLock);
}

}
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_WaitForLoadFinish

// @f4 0x1421ff260  Scaleform/gfx/GFx_MovieDef.h:356
namespace ns_Scaleform_GFx_LoadUpdateSync_WaitForLoadFinished {
namespace Scaleform
{
class Mutex
{
public:
    void DoLock();
    void Unlock();

    unsigned char m_pad_0000[40];
};

class WaitCondition
{
public:
    bool Wait(Mutex* pMutex, unsigned int timeout);

    unsigned char m_pad_0000[8];
};

namespace GFx
{
class LoadUpdateSync
{
public:
    void WaitForLoadFinished();

    unsigned char m_pad_0000[16];           // +0x00
    Mutex mMutex;                           // +0x10
    WaitCondition WC;                       // +0x38
    bool LoadFinished;                      // +0x40
};

class MutexLocker
{
public:
    explicit MutexLocker(Mutex& rMutex) : m_rMutex(rMutex) { m_rMutex.DoLock(); }
    ~MutexLocker() { m_rMutex.Unlock(); }

private:
    Mutex& m_rMutex;
};
}
}

// src: PC_PDB_2019 0x1421ff260
void Scaleform::GFx::LoadUpdateSync::WaitForLoadFinished()
{
    Scaleform::GFx::MutexLocker kLock(mMutex);

    while (!LoadFinished)
        WC.Wait(&mMutex, 0xFFFFFFFFu);
}
}   // namespace ns_Scaleform_GFx_LoadUpdateSync_WaitForLoadFinished

// @f4 0x1421ffa50  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_StringLH_HashNode_ResourceHandle {
class MemoryHeap {
public:
    virtual void v00() = 0;
    virtual void Size() = 0;
    virtual void GetMemoryStats() = 0;
    virtual void ContainsBlockImpl() = 0;
    virtual void AllocateAlignImpl() = 0;
    virtual void DeallocateAlignImpl() = 0;
    virtual void TryAllocateImpl() = 0;
    virtual void GetName() = 0;
    virtual void Allocate() = 0;
    virtual void Deallocate() = 0;
    virtual void* Alloc(size_t size, const AllocInfo* info) = 0; // +0x50
    virtual void TotalSize() = 0;
    virtual void Free(void* ptr) = 0; // +0x60
    virtual void ShouldTrySmallBlockPools() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0; // +0x70
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Alg {
    uint8_t __cdecl UpperBit(uint64_t val);
}

struct StringDataDesc {
    uint64_t Size;
    volatile long RefCount;
    char Data[1];
};

class String {
public:
    uintptr_t HeapTypeBits;

    __forceinline StringDataDesc* GetData() const {
        return reinterpret_cast<StringDataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
    __forceinline const char* ToCStr() const { return GetData()->Data; }

    __forceinline ~String() {
        StringDataDesc* p = GetData();
        if (_InterlockedDecrement(&p->RefCount) == 0) {
            Scaleform_Memory_pGlobalHeap->Free(p);
        }
    }

    static uint64_t __cdecl BernsteinHashFunction(const void* pdataIn, uint64_t size, uint64_t seed);
    static uint64_t __cdecl BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);

    struct NoCaseHashFunctor {
        __forceinline uint64_t operator()(const String& s) const {
            StringDataDesc* d = s.GetData();
            return String::BernsteinHashFunctionCIS(d->Data, d->Size & 0x7fffffffffffffffULL, 5381);
        }
    };
};

class StringLH : public String {};

template <class T, int SID>
struct AllocatorLH {};

template <class T, int SID>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    void Clear() { Value.~T(); NextInChain = -2; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U Second;
    struct NodeHashF {
        __forceinline uint64_t operator()(const StringLH_HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    uint64_t operator()(const T& data) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    HashSetBase() : pTable(0) {}

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void Clear();

    template <class K>
    void Add(void* pmemAddr, const K& key) {
        uint64_t hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);

    void setRawCapacity(void* pheapAddr, uint64_t newSize);
};

template <class T, int SID>
struct AllocatorDH {};

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
};

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace GFx {
class Resource {
public:
    void Release();
};
class ResourceHandle {
public:
    uint32_t HType;
    uint32_t unk04;
    Resource* pResource;
    __forceinline ~ResourceHandle() {
        if (HType == 0 && pResource) {
            pResource->Release();
        }
    }
};
}

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<GFx::ResourceHandle, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x1421ffa50
template <>
void TargetHashSet::setRawCapacity(void* pheapAddr, uint64_t newSize)
{
    if (newSize == 0) {
        Clear();
        return;
    }

    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = static_cast<uint64_t>(1) << (Alg::UpperBit(newSize - 1) + 1);
    }

    AllocInfo info;
    info.StatId = 2;
    TargetHashSet newHash;
    newHash.pTable = static_cast<TableType*>(Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize, &info));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;

    for (uint64_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT& e = E(i);
            if (!e.IsEmpty()) {
                newHash.Add(pheapAddr, e.Value);
                e.Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }

    pTable = newHash.pTable;
}
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_StringLH_HashNode_ResourceHandle
