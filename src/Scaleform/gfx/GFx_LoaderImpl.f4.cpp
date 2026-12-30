// Functions of Scaleform/gfx/GFx_LoaderImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "shared/MemoryHeap.h"

// @f4 0x14212a620  Scaleform/gfx/GFx_LoaderImpl.cpp:327
namespace ns_Scaleform_GFx_LoaderImpl_ctor {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_LoaderImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: RefCount (Kernel/SF_RefCount.h:70).
// src: PC_PDB_2019 0x14212a620
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class Lock
{
    CRITICAL_SECTION cs;
public:
    Lock(unsigned spinCount = 0);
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
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    List()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
private:
    ListNode<B> Root;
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
    inline Ptr(C &robj) : pObject(&robj)
    { }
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
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
class String
{
public:
    struct NoCaseHashFunctor
    {
    };
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform { namespace Render {
class Image;
}}
namespace Scaleform {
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
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
public:
    typedef AllocatorLH<U, SID>                               Allocator;
    typedef typename HashNode::NodeHashF                      HashNodeF;
    typedef HashSet<HashNode, HashNodeF,
                     typename HashNode::NodeAltHashF,
                     Allocator, Entry >                       Container;
    Container   mHash;
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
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
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
public:
    void                        SetLog(Log *plog);
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
protected:
    Ptr<StateBagImpl> pDelegate;
    struct StatePtr
    {
    };
    struct StatePtrHashOp
    {
    };
    typedef HashSet<StatePtr, StatePtrHashOp> StateHash;
    StateHash       States;
    mutable Lock   StateLock;
public:
    StateBagImpl(StateBagImpl *pdelegate)
    {
        pDelegate = pdelegate;
    }
    void    CopyStatesFrom(StateBagImpl *pother);
};
struct LoadProcessNode : public ListNode<LoadProcessNode>, public NewOverrideBase<Stat_Default_Mem>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
private:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<ResourceWeakLib>    pWeakResourceLib;
    List<LoadProcessNode>   LoadProcesses;
    Lock                    LoadProcessesLock;
    bool                    DebugHeap;
    class HttpFileCache : public RefCountBase<HttpFileCache, Stat_Default_Mem>
    {
    };
    StringHashLH<Ptr<HttpFileCache> > HttpFilesOpened;
public:
    LoaderImpl(LoaderImpl* psource);
};
}}
namespace Scaleform { namespace GFx {
LoaderImpl::LoaderImpl(LoaderImpl* psource)
: pWeakResourceLib(psource->pWeakResourceLib), DebugHeap(psource->DebugHeap)
{
    if ((pStateBag = *new StateBagImpl(0)))
    {
        if (psource->pStateBag)
            pStateBag->CopyStatesFrom(psource->pStateBag);
        else
        {
            pStateBag->SetLog(Ptr<Log>(*new Log));
        }
    }
}
}}
}   // namespace ns_Scaleform_GFx_LoaderImpl_ctor

// @f4 0x14212a7c0  Scaleform/gfx/GFx_LoaderImpl.cpp:301
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_GFx_LoaderImpl_ctor_ResourceLib_bool {
#define SF_NOVTABLE __declspec(novtable)

// GFx::StateBag vftable
extern const void* const Scaleform_GFx_StateBag_vftable[];
// GFx::StateBagImpl vftables (RefCountBase part, StateBag part, LogBase part)
extern const void* const Scaleform_GFx_StateBagImpl_vftable_RefCountBase[];
extern const void* const Scaleform_GFx_StateBagImpl_vftable_StateBag[];
extern const void* const Scaleform_GFx_StateBagImpl_vftable_LogBase[];
// GFx::LoaderImpl vftables (RefCountBase part, StateBag part, LogBase part)
extern const void* const Scaleform_GFx_LoaderImpl_vftable_RefCountBase[];
extern const void* const Scaleform_GFx_LoaderImpl_vftable_StateBag[];
extern const void* const Scaleform_GFx_LoaderImpl_vftable_LogBase[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace Render
    {
        class TextureManager;
    }

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    // (RefCountImpl::AddRef/Release are folded into RefCountVImpl's in the game's symbol map)
    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr(const Ptr& src) { if (src.pObject) src.pObject->AddRef(); pObject = src.pObject; }
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }
        // takes ownership of an already AddRef'd object
        Ptr& operator=(C& robj)
        {
            if (pObject)
                pObject->Release();
            pObject = &robj;
            return *this;
        }
        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);

        char cs[40];
    };

    class Log : public RefCountBaseStatImpl<RefCountVImpl, 2>
    {
    public:
        virtual ~Log();
    };

    template <class C>
    class StringHashLH
    {
    public:
        StringHashLH() : pTable(0) {}

        void* pTable;
    };

    namespace GFx
    {
        class LoadProcessNode;

        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_ImageCreator = 14,
                State_Clipboard = 25,
                State_TextKeyMap = 26
            };
        };

        class SF_NOVTABLE StateBag
        {
        public:
            StateBag() { *reinterpret_cast<const void* const**>(this) = Scaleform_GFx_StateBag_vftable; }
            virtual ~StateBag();
            virtual void vf08();
            virtual void SetState(int stateType, State* pstate);
            void SetLog(Log* plog);
        };

        template <class Derived>
        class SF_NOVTABLE LogBase
        {
        public:
            virtual ~LogBase();
        };

        class SF_NOVTABLE StateBagImpl : public RefCountBase<StateBagImpl, 2>, public StateBag, public LogBase<StateBagImpl>
        {
        public:
            StateBagImpl(StateBagImpl* pdelegate)
                : pDelegate((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_StateBagImpl_vftable_RefCountBase, *reinterpret_cast<const void* const**>(static_cast<StateBag*>(this)) = Scaleform_GFx_StateBagImpl_vftable_StateBag, *reinterpret_cast<const void* const**>(static_cast<LogBase<StateBagImpl>*>(this)) = Scaleform_GFx_StateBagImpl_vftable_LogBase, Ptr<StateBagImpl>())), States(0)
            {
                pDelegate = pdelegate;
            }

            void CopyStatesFrom(StateBagImpl* pother);

            Ptr<StateBagImpl> pDelegate;
            void* States;
            Lock StateLock;
        };

        class ResourceWeakLib : public RefCountVImpl
        {
        };

        class ResourceLib : public RefCountBase<ResourceLib, 2>
        {
        public:
            ResourceWeakLib* GetWeakLib() const { return pWeakLib; }

            ResourceWeakLib* pWeakLib;
        };

        class ImageCreator : public State
        {
        public:
            ImageCreator(Render::TextureManager* textureManager = 0);

            void* pTextureManager;
            bool IsKeepingImageData;
        };

        class Clipboard : public State
        {
        public:
            Clipboard();

            char Data[48];
        };

        class TextKeyMap : public State
        {
        public:
            TextKeyMap();
            TextKeyMap* InitWindowsKeyMap();

            char Data[32];
        };

        class SF_NOVTABLE LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
        {
        public:
            class HttpFileCache;

            LoaderImpl(ResourceLib* plib, bool debugHeap);

            Ptr<StateBagImpl> pStateBag;
            Ptr<ResourceWeakLib> pWeakResourceLib;
            List<LoadProcessNode, LoadProcessNode> LoadProcesses;
            Lock LoadProcessesLock;
            bool DebugHeap;
            StringHashLH<Ptr<HttpFileCache> > HttpFilesOpened;
        };

        // src: PC_PDB_2019 0x14212a7c0
        LoaderImpl::LoaderImpl(ResourceLib* plib, bool debugHeap)
            : pStateBag((*reinterpret_cast<const void* const**>(this) = Scaleform_GFx_LoaderImpl_vftable_RefCountBase, *reinterpret_cast<const void* const**>(static_cast<StateBag*>(this)) = Scaleform_GFx_LoaderImpl_vftable_StateBag, *reinterpret_cast<const void* const**>(static_cast<LogBase<LoaderImpl>*>(this)) = Scaleform_GFx_LoaderImpl_vftable_LogBase, Ptr<StateBagImpl>())), DebugHeap(debugHeap)
        {
            if (plib)
                pWeakResourceLib = plib->GetWeakLib();
            pStateBag = *new StateBagImpl(0);
            if (pStateBag)
            {
                pStateBag->SetLog(Ptr<Log>(*new Log));
                pStateBag->SetState(State::State_ImageCreator, Ptr<ImageCreator>(*new ImageCreator()));
                pStateBag->SetState(State::State_Clipboard, Ptr<Clipboard>(*new Clipboard()));
                Ptr<TextKeyMap> keyMap = *(new TextKeyMap())->InitWindowsKeyMap();
                pStateBag->SetState(State::State_TextKeyMap, keyMap);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_LoaderImpl_ctor_ResourceLib_bool
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14212aa60  Scaleform/gfx/GFx_LoaderImpl.cpp:351
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_GFx_LoaderImpl_ctor_StateBag {
// __declspec(novtable) (spelled as a macro so the lint sees these as class bodies)
#define SF_NOVTABLE __declspec(novtable)

// GFx::LoaderImpl vftables (RefCountBase part, StateBag part, LogBase part)
extern const void* const Scaleform_GFx_LoaderImpl_vftable_RefCountBase[];
extern const void* const Scaleform_GFx_LoaderImpl_vftable_StateBag[];
extern const void* const Scaleform_GFx_LoaderImpl_vftable_LogBase[];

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

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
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

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(C* p) : pObject(p) { if (p) p->AddRef(); }
        Ptr& operator=(C* p)
        {
            if (p)
                p->AddRef();
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = (T*)&Root; }

        ListNode<B> Root;
    };

    class Lock
    {
    public:
        Lock(unsigned spinCount = 0);

        char cs[40];
    };

    template <class C>
    class StringHashLH
    {
    public:
        StringHashLH() : pTable(0) {}

        void* pTable;
    };

    namespace GFx
    {
        class LoadProcessNode;

        class SF_NOVTABLE StateBag
        {
        public:
            virtual ~StateBag();
        };

        class StateBagImpl : public RefCountVImpl, public StateBag
        {
        };

        class ResourceWeakLib : public RefCountVImpl
        {
        };

        class ResourceLib : public RefCountBase<ResourceLib, 2>
        {
        public:
            ResourceWeakLib* pWeakLib;
        };

        template <class Derived>
        class SF_NOVTABLE LogBase
        {
        public:
            virtual ~LogBase();
        };

        // The game's LoaderImpl vftables (Scaleform_GFx_LoaderImpl_vftable_RefCountBase / f50 / f78) have no symbol-map names,
        // so the ctor stores them by hand.
        class SF_NOVTABLE LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
        {
        public:
            class HttpFileCache;

            LoaderImpl(StateBag* pstates, ResourceLib* plib, bool debugHeap);

            Ptr<StateBagImpl> pStateBag;
            Ptr<ResourceWeakLib> pWeakResourceLib;
            List<LoadProcessNode, LoadProcessNode> LoadProcesses;
            Lock LoadProcessesLock;
            bool DebugHeap;
            StringHashLH<Ptr<HttpFileCache> > HttpFilesOpened;
        };

        // src: PC_PDB_2019 0x14212aa60
        LoaderImpl::LoaderImpl(StateBag* pstates, ResourceLib* plib, bool debugHeap)
            : pStateBag((*reinterpret_cast<const void* const**>(static_cast<RefCountBase<LoaderImpl, 2>*>(this)) = Scaleform_GFx_LoaderImpl_vftable_RefCountBase,
                         *reinterpret_cast<const void* const**>(static_cast<StateBag*>(this)) = Scaleform_GFx_LoaderImpl_vftable_StateBag,
                         *reinterpret_cast<const void* const**>(static_cast<LogBase<LoaderImpl>*>(this)) = Scaleform_GFx_LoaderImpl_vftable_LogBase, (StateBagImpl*)0)),
              DebugHeap(debugHeap)
        {
            if (plib)
                pWeakResourceLib = plib->pWeakLib;
            pStateBag = static_cast<StateBagImpl*>(pstates);
        }
    }
}
}   // namespace ns_Scaleform_GFx_LoaderImpl_ctor_StateBag
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14212bbe0  Scaleform/gfx/GFx_LoaderImpl.cpp:1224
namespace ns_Scaleform_GFx_LoaderImpl_BindMovieAndWait {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_LoaderImpl.cpp, LoaderImpl::BindMovieAndWait
// src: PC_PDB_2019 0x14212bbe0

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform {

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
};

typedef unsigned long long UPInt;
typedef long long SPInt;
typedef unsigned long UInt32;

class StringBuffer
{
    char*       pData;
    UPInt       Size;
    UPInt       BufferSize;
    UPInt       GrowSize;
    mutable bool LengthIsSize;
    MemoryHeap* pHeap;
public:
    StringBuffer(MemoryHeap* pheap = Scaleform_Memory_pGlobalHeap);
    ~StringBuffer();
    const char* ToCStr() const { return pData ? pData : ""; }
    void        operator += (const char* psrc)       { AppendString(psrc); }
    void        operator += (char ch)                { AppendChar(ch); }
    void        AppendChar(UInt32 ch);
    void        AppendString(const char* putf8str, SPInt utf8StrSz = -1);
};

template<class C> class Ptr
{
public:
    C* pObject;
    C* GetPtr() const { return pObject; }
    C* operator -> () const { return pObject; }
};

namespace GFx {

template<class C>
class LogBase
{
public:
    void LogError(const char* fmt, ...) const;
};

class LogStateHead { char pad[0x18]; };
class LogState : public LogStateHead, public LogBase<LogState>
{
};

class LoaderTask
{
public:
    virtual ~LoaderTask();
    virtual void Execute();
};

class MovieBindProcess : public LoaderTask
{
public:
    char pad[0x60 - 0x8];
};

class LoadStates
{
public:
    bool SubmitBackgroundTask(LoaderTask* ptask);
    LogState* GetLogState() const { return pLog.GetPtr(); }

    char pad0[0x18];
    Ptr<LogState> pLog;
};

class Resource
{
public:
    virtual ~Resource();
    virtual void r1(); virtual void r2(); virtual void r3(); virtual void r4(); virtual void r5();
    virtual void r6(); virtual void r7(); virtual void r8(); virtual void r9(); virtual void r10(); virtual void r11();
    virtual const char* GetFileURL() const;
    void Release();
};

class MovieDefImpl : public Resource
{
public:
    enum BindStateType { BSF_Frame1Loaded = 0x100, BSF_LastFrameLoaded = 0x200 };
    class BindTaskData
    {
    public:
        bool WaitForBindStateFlags(unsigned flags);
    };
    bool WaitForBindStateFlags(unsigned flags) { return pBindData->WaitForBindStateFlags(flags); }

    char pad[0x38 - 8];
    Ptr<BindTaskData> pBindData;
};

class LoaderImpl
{
public:
    struct LoadStackItem
    {
        MovieDefImpl*  pDefImpl;
        LoadStackItem* pNext;
    };
    enum { LoadWaitCompletion = 1, LoadWaitFrame1 = 2 };

    static MovieDefImpl* BindMovieAndWait(MovieDefImpl* pm, MovieBindProcess* pbp,
                                          LoadStates* pls, unsigned loadConstants, LoadStackItem* ploadStack);
};

MovieDefImpl* LoaderImpl::BindMovieAndWait(MovieDefImpl* pm, MovieBindProcess* pbp,
                                           LoadStates* pls, unsigned loadConstants, LoadStackItem* ploadStack)
{
    if (pbp)
    {
        if (loadConstants & LoadWaitCompletion || !pls->SubmitBackgroundTask(pbp))
            pbp->Execute();
    }

    bool waitSuceeded = true;
    bool needWait = true;

    LoadStackItem* pstack = ploadStack;
    while(pstack)
    {
        if (pstack->pDefImpl == pm)
        {
            if(pstack->pNext)
            {
                waitSuceeded = false;
                if (pls->GetLogState())
                {
                    StringBuffer buffer;

                    while(ploadStack)
                    {
                        buffer += ploadStack->pDefImpl->GetFileURL();
                        buffer += '\n';
                        ploadStack = ploadStack->pNext;
                    }

                    buffer += pm->GetFileURL();
                    pls->GetLogState()->LogError("Recursive import detected. Import stack:\n%s", buffer.ToCStr());
                }
            }
            needWait = false;
            break;
        }
        pstack = pstack->pNext;
    }
    if (needWait && (loadConstants & LoadWaitCompletion))
    {
        waitSuceeded = pm->WaitForBindStateFlags(MovieDefImpl::BSF_LastFrameLoaded);
    }
    else if (needWait && (loadConstants & LoadWaitFrame1))
    {
        waitSuceeded = pm->WaitForBindStateFlags(MovieDefImpl::BSF_Frame1Loaded);
    }
    if (!waitSuceeded)
    {
        pm->Release();
        pm = 0;
    }
    return pm;
}

} }
}   // namespace ns_Scaleform_GFx_LoaderImpl_BindMovieAndWait

// @f4 0x14212bd50  Scaleform/gfx/GFx_LoaderImpl.cpp:564
namespace ns_Scaleform_GFx_LoaderImpl_CancelLoading {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform {
class Lock {
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
        Lock* pLock;
    };
    struct { uint64_t a, b, c, d, e; } cs;
};
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void Scaleform_RefCountImpl_Release();   // RefCountVImpl::Release
    int RefCount;
};
namespace GFx {
class Task;
class State : public RefCountVImpl {
public:
    enum StateType { State_TaskManager = 0x18 };
};
class TaskManager : public State {
public:
    virtual void v1();
    virtual void AbandonTask(Task* ptask);   // 10
};
class StateBag {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual State* GetStateAddRef(State::StateType state) const;   // 18
};
class StateBagImpl : public RefCountVImpl, public StateBag {};
template <class C>
class Ptr {
public:
    Ptr(C& obj) : pObject(&obj) {}
    ~Ptr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    C* pObject;
};
template <class C>
class PtrS {
public:
    C* operator->() const { return pObject; }
    C* pObject;
};
template <class T>
struct ListNode {
    T* pPrev;   // 00
    T* pNext;   // 08
};
struct LoadProcessNode : public ListNode<LoadProcessNode> {
    Task* pTask;              // 10
};
template <class T>
class List {
public:
    T* GetFirst() const { return Root.pNext; }
    bool IsNull(const T* p) const { return reinterpret_cast<const ListNode<T>*>(p) == &Root; }
    static void Remove(T* p) {
        p->pPrev->pNext = p->pNext;
        p->pNext->pPrev = p->pPrev;
    }
    ListNode<T> Root;
};
class LoaderImpl {
public:
    void CancelLoading();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PtrS<StateBagImpl> pStateBag;                 // 20
    void* pWeakResourceLib;                       // 28
    List<LoadProcessNode> LoadProcesses;          // 30
    Lock LoadProcessesLock;                       // 40
};
}}

using namespace Scaleform;
using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x14212bd50
void LoaderImpl::CancelLoading() {
    Ptr<TaskManager> ptm = *static_cast<TaskManager*>(pStateBag->GetStateAddRef(State::State_TaskManager));
    if (ptm.GetPtr()) {
        Lock::Locker guard(&LoadProcessesLock);
        LoadProcessNode* pnode = LoadProcesses.GetFirst();
        while (!LoadProcesses.IsNull(pnode)) {
            LoadProcesses.Remove(pnode);
            ptm->AbandonTask(pnode->pTask);
            Scaleform_Memory_pGlobalHeap->Free(pnode);
            pnode = LoadProcesses.GetFirst();
        }
    }
}
}   // namespace ns_Scaleform_GFx_LoaderImpl_CancelLoading

// @f4 0x14212bf20  Scaleform/gfx/GFx_LoaderImpl.h:286
namespace ns_Scaleform_GFx_StateBagImpl_CopyStatesFrom {
// The engine's critical section, as declared by the platform's own headers.
struct RTL_CRITICAL_SECTION
{
    uint64_t opaque[5];
};

extern "C" __declspec(dllimport) void EnterCriticalSection(RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void LeaveCriticalSection(RTL_CRITICAL_SECTION* section);

namespace Scaleform
{
namespace GFx
{
class StateBagImpl
{
public:
    // Hash set of state objects, keyed by state type. src: PDB 1.10.155
    class StateSet
    {
    public:
        void** pTable;
    };

    // src: PDB 1.10.155
    class Lock
    {
    public:
        // Locks the section until the guard goes out of scope.
        class Locker
        {
        public:
            explicit Locker(Lock* plock) : pLock(plock) { EnterCriticalSection(&pLock->cs); }
            ~Locker() { LeaveCriticalSection(&pLock->cs); }

        private:
            Lock* pLock;
        };

        RTL_CRITICAL_SECTION cs;
    };

    void CopyStatesFrom(StateBagImpl* pother);

    char RefCountAndDelegate[0x28]; // RefCountBase, StateBag, LogBase and pDelegate
    StateSet States;                // 0x28
    Lock StateLock;                 // 0x30
};

// Copies psrc's entries into pdest, replacing what pdest holds. pcurrent is the
// set pdest was reached through. src: PDB 1.10.155
void Scaleform_HashSetBase_Assign_StateBagImpl(StateBagImpl::StateSet* pdest, StateBagImpl::StateSet* pcurrent,
                   const StateBagImpl::StateSet* psrc);
}
}

// Replaces this bag's states with a copy of pother's, holding both bags' locks
// while the sets are copied.
void Scaleform::GFx::StateBagImpl::CopyStatesFrom(StateBagImpl* pother)
{
    Lock::Locker thisLock(&StateLock);
    Lock::Locker otherLock(&pother->StateLock);

    Scaleform_HashSetBase_Assign_StateBagImpl(&States, &States, &pother->States);
}
}   // namespace ns_Scaleform_GFx_StateBagImpl_CopyStatesFrom

// @f4 0x14212bf90  Scaleform/gfx/GFx_LoaderImpl.cpp:515
namespace ns_Scaleform_GFx_LoaderImpl_CreateMovie {
// src: PC_PDB_2019 0x14212bf90 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots, enum values, template arguments)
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
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Alloc, Free)
    class Memory
    {
    public:
        static void* Alloc(size_t size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (members, HeapType, constructors, GetData)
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

        String(const char* data);
        String(const String& src);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)HT_Mask); }

        union
        {
            unsigned __int64 HeapTypeBits;
            uint8_t unknown000[0x8];
        };
    };

    // src: PDB 1.10.155 (class, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void Scaleform_RefCountImpl_Release();   // RefCountImpl::Release (src: PDB 1.10.155)

        int RefCount;
    };

    // src: PDB 1.10.155 (base, operator new in the global heap)
    template <class T, int Id>
    class RefCountBase : public RefCountImpl
    {
    public:
        static void* operator new(size_t size) { return Memory::Alloc(size); }
    };

    // src: PDB 1.10.155 (member, constructor, destructor, operator->, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        // takes over the reference of a new object
        Ptr(T& object) : pObject(&object) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Scaleform_RefCountImpl_Release();
            }
        }

        T* operator->() const { return pObject; }
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class StateBag;
        class MovieDefBindStates;
        class ResourceWeakLib;

        // src: PDB 1.10.155 (LoadOnThread value)
        class Loader
        {
        public:
            enum LoadConstants
            {
                LoadOnThread = 0x40
            };
        };

        // src: PDB 1.10.155 (FileUse value, LocationInfo)
        class URLBuilder
        {
        public:
            enum FileUse
            {
                File_Regular = 0
            };

            struct LocationInfo
            {
                LocationInfo(FileUse use, const String& fileName = "", const String& parentPath = "")
                    : Use(use), FileName(fileName), ParentPath(parentPath)
                {
                }

                FileUse Use;
                String FileName;
                String ParentPath;
            };
        };

        class LoaderImpl;

        // src: PDB 1.10.155 (base, constructor, members, GetLib)
        class LoadStates : public RefCountBase<LoadStates, 2>
        {
        public:
            LoadStates(LoaderImpl* pimpl, StateBag* pstates = 0, MovieDefBindStates* pbindStates = 0);

            ResourceWeakLib* GetLib() const { return pWeakResourceLib.GetPtr(); }

            uint8_t unknown010[0x48];
            Ptr<ResourceWeakLib> pWeakResourceLib;
            uint8_t unknown060[0x10];
            bool ThreadedLoading;
            uint8_t unknown071[0x1f];
        };

        // src: PDB 1.10.155 (class)
        class MovieDef
        {
        };

        // src: PDB 1.10.155 (base)
        class MovieDefImpl : public MovieDef
        {
        };

        // src: PDB 1.10.155 (CreateMovie, CreateMovie_LoadState, LoadStackItem)
        class LoaderImpl
        {
        public:
            struct LoadStackItem;

            MovieDef* CreateMovie(const char* pfilename, unsigned int loadConstants, unsigned __int64 memoryArena);
            static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const URLBuilder::LocationInfo&, unsigned int,
                                                       LoadStackItem*, unsigned __int64);
        };

        MovieDef* LoaderImpl::CreateMovie(const char* pfilename, unsigned int loadConstants, unsigned __int64 memoryArena)
        {
            // the loading states are captured once for this load
            Ptr<LoadStates> states = *new LoadStates(this);

            // a load started from another thread is always a threaded load
            if (loadConstants & Loader::LoadOnThread)
            {
                states->ThreadedLoading = true;
            }

            // without a resource library nothing can be loaded
            if (!states->GetLib())
            {
                return 0;
            }

            URLBuilder::LocationInfo loc(URLBuilder::File_Regular, pfilename);
            return CreateMovie_LoadState(states.GetPtr(), loc, loadConstants, 0, memoryArena);
        }
    }
}
}   // namespace ns_Scaleform_GFx_LoaderImpl_CreateMovie

// @f4 0x14212c0f0  Scaleform/gfx/GFx_LoaderImpl.cpp:1310
namespace ns_Scaleform_GFx_LoaderImpl_CreateMovieDefImpl {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_LoaderImpl.cpp, LoaderImpl::CreateMovieDefImpl
// src: PC_PDB_2019 0x14212c0f0

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform {

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void  Slot1() {}
    virtual void  Slot2() {}
    virtual void  Slot3() {}
    virtual void  Slot4() {}
    virtual void  Slot5() {}
    virtual void  Slot6() {}
    virtual void  Slot7() {}
    virtual void  Slot8() {}
    virtual void  Slot9() {}
    virtual void* Alloc(size_t size, void* info);   // +0x50
    virtual void  Slot11() {}
    virtual void  Free(void* p);                    // +0x60
};

class String
{
public:
    struct DataDesc
    {
        size_t Size;
        long   RefCount;
        char   Data[1];
    };
    String(const char* s1, const char* s2, const char* s3);
    ~String()
    {
        DataDesc* d = (DataDesc*)((uintptr_t)pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(d);
    }
    const char* ToCStr() const
    {
        return ((DataDesc*)((uintptr_t)pData & ~(uintptr_t)3))->Data;
    }
    void* pData;
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl() {}
    void Release();
};

namespace GFx {

class Resource
{
public:
    virtual ~Resource() {}
    void Release();
};

class ResourceKey
{
public:
    class KeyInterface
    {
    public:
        virtual ~KeyInterface() {}
        virtual void AddRef(void* hdata) = 0;
        virtual void Release(void* hdata) = 0;
    };
    ResourceKey();
    ResourceKey(const ResourceKey& src);
    ~ResourceKey()
    {
        if (pKeyInterface)
            pKeyInterface->Release(hKeyData);
    }
    KeyInterface* pKeyInterface;
    void*         hKeyData;
};

class ResourceLib
{
public:
    enum ResolveState
    {
        RS_Unbound,
        RS_Available,
        RS_WaitingResolve,
        RS_NeedsResolve
    };

    class ResourceSlot : public RefCountVImpl
    {
    public:
        void        Resolve(Resource* pres);
        void        CancelResolve(const char* perrorMessage);
        const char* GetError() const;
    };

    class BindHandle
    {
    public:
        ResolveState State;
        union
        {
            Resource*     pResource;
            ResourceSlot* pSlot;
        };
        BindHandle()
        {
            State     = RS_Unbound;
            pResource = 0;
        }
        ~BindHandle()
        {
            if (State == RS_Available)
                pResource->Release();
            else if (State >= RS_WaitingResolve)
                pSlot->Release();
        }
        Resource*   WaitForResolve();
        const char* GetResolveError() const
        {
            return (State >= RS_WaitingResolve) ? pSlot->GetError() : "";
        }
        void ResolveResource(Resource* pres) { pSlot->Resolve(pres); }
        void CancelResolve(const char* perrorMessage) { pSlot->CancelResolve(perrorMessage); }
    };
};

class ResourceWeakLib
{
public:
    ResourceLib::ResolveState BindResourceKey(ResourceLib::BindHandle* phandle, const ResourceKey& k);
};

class LoaderImpl;
class StateBagImpl;
template <class C> class Ptr { public: operator C*() const { return pObject; } C* pObject; };
class MovieDefBindStates;
class LogState;

template <class C>
class LogBase
{
public:
    void LogError(const char* fmt, ...) const;
};

class LogStateBase
{
public:
    char pad[24];
};

class LogState : public LogStateBase, public LogBase<LogState>
{
};

struct LoadTaskData
{
    char   pad[0x48];
    String FileURL;
};

class MovieDataDef
{
public:
    const char* GetFileURL() const { return pData->FileURL.ToCStr(); }
    char         pad[0x40];
    LoadTaskData* pData;
};

class LoaderImpl
{
public:
    struct LoadStackItem;
    static class MovieDefImpl* CreateMovieDefImpl(class LoadStates* pls, MovieDataDef* pmd, unsigned loadConstants,
                                                  class MovieBindProcess** ppbindProcess, bool checkCreate,
                                                  LoadStackItem* ploadStack, size_t memoryArena);
    char          pad[0x20];
    Ptr<StateBagImpl> pStateBag;
};

class LoadStates
{
public:
    char                pad0[0x10];
    MovieDefBindStates* pBindStates;
    LogState*           pLog;
    char                pad1[0x38];
    ResourceWeakLib*    pWeakResourceLib;
    LoaderImpl*         pLoaderImpl;
};

class MovieDefImpl : public Resource
{
public:
    MovieDefImpl(MovieDataDef* pdataDef, MovieDefBindStates* pstates, LoaderImpl* ploaderImpl, unsigned loadConstants,
                 StateBagImpl* pstateBag, MemoryHeap* pheap, bool stripped, size_t memoryArena);
    static ResourceKey CreateMovieKey(MovieDataDef* pdataDef, MovieDefBindStates* pbindStates);
    void* operator new(size_t sz, MemoryHeap* heap) throw() { return heap->Alloc(sz, 0); }
    void operator delete(void*, MemoryHeap*) {}
    char pad[0x38];
};

class MovieBindProcess
{
public:
    MovieBindProcess(LoadStates* pls, MovieDefImpl* pdef, LoaderImpl::LoadStackItem* ploadStack);
    void* operator new(size_t sz, MemoryHeap* heap) throw() { return heap->Alloc(sz, 0); }
    void operator delete(void*, MemoryHeap*) {}
    char pad[0x60];
};

MovieDefImpl* LoaderImpl::CreateMovieDefImpl(LoadStates* pls, MovieDataDef* pmd, unsigned loadConstants,
                                             MovieBindProcess** ppbindProcess, bool checkCreate,
                                             LoadStackItem* ploadStack, size_t memoryArena)
{
    ResourceLib::BindHandle bh;
    MovieDefImpl*           pm = 0;

    MovieDefBindStates*     pbindStates  = pls->pBindStates;
    ResourceKey             movieImplKey = MovieDefImpl::CreateMovieKey(pmd, pbindStates);
    ResourceLib::ResolveState rs;

    if ((rs = pls->pWeakResourceLib->BindResourceKey(&bh, movieImplKey)) == ResourceLib::RS_NeedsResolve)
    {
        pm = new (Scaleform_Memory_pGlobalHeap) MovieDefImpl(pmd, pbindStates, pls->pLoaderImpl, loadConstants,
                                              pls->pLoaderImpl->pStateBag, Scaleform_Memory_pGlobalHeap, 0, memoryArena);

        if (ppbindProcess)
        {
            *ppbindProcess = new (Scaleform_Memory_pGlobalHeap) MovieBindProcess(pls, pm, ploadStack);
            if (!*ppbindProcess && pm)
            {
                pm->Release();
                pm = 0;
            }
        }

        if (pm)
            bh.ResolveResource(pm);
        else
        {
            String s("Failed to bind SWF file \"", pmd->GetFileURL(), "\"\n");
            bh.CancelResolve(s.ToCStr());
            return 0;
        }
    }
    else
    {
        if ((pm = (MovieDefImpl*)bh.WaitForResolve()) == 0)
        {
            if (pls->pLog)
                pls->pLog->LogError("%s", bh.GetResolveError());
            return 0;
        }
    }

    return pm;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_LoaderImpl_CreateMovieDefImpl

// @f4 0x14212c320  Scaleform/gfx/GFx_LoaderImpl.cpp:683
namespace ns_Scaleform_GFx_LoaderImpl_CreateMovie_LoadState_URLBuilder {
// src: PC_PDB_2019 0x14212c320 (function name, parameter names pls, loc, loadConstants, ploadStack and memoryArena, local names fileName, pbp, bh, fileDataKey and s)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
struct AllocInfo;
class SysAllocPaged;

// src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
template <class Owner>
struct ListNode
{
    unsigned char unknown000[0x10];
};

// src: PDB 1.10.155 (class, base and its slots up to Free)
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
    virtual void SetLimitHandler(LimitHandler*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (GetGlobalHeap, Alloc, Free, AllocInHeap)
class Memory
{
public:
    static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    static void* Alloc(size_t amount) { return Scaleform_Memory_pGlobalHeap->Alloc(amount); }
    static void Free(void* block) { Scaleform_Memory_pGlobalHeap->Free(block); }
    static void* AllocInHeap(MemoryHeap* from, size_t amount) { return from->Alloc(amount); }
};

// src: PDB 1.10.155 (class template, the new operators in the global heap and in a given heap, the delete operators)
template <int Tag>
class NewOverrideBase
{
public:
    static void* operator new(size_t amount) { return Memory::Alloc(amount); }
    static void* operator new(size_t amount, MemoryHeap* from) { return Memory::AllocInHeap(from, amount); }
    static void operator delete(void* block) { Memory::Free(block); }
    static void operator delete(void* block, MemoryHeap*) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignments, the accessors); the library declares every member forced inline, written here as the plain keyword
template <class Elem>
class Ptr
{
public:
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(Elem& target) : pObject(&target) {}
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    __forceinline const Ptr& operator=(Elem* raw)
    {
        if (raw)
            raw->AddRef();
        if (pObject)
            pObject->Release();
        pObject = raw;
        return *this;
    }
    __forceinline const Ptr& operator=(Elem& target)
    {
        if (pObject)
            pObject->Release();
        pObject = &target;
        return *this;
    }
    __forceinline Elem* GetPtr() const { return pObject; }
    __forceinline Elem*& GetRawRef() { return pObject; }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }

private:
    Elem* pObject;
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the global-heap array allocator; its members are left out)
template <int StatTag>
class AllocatorBaseGH
{
};

// src: PDB 1.10.155 (class template, the construction and destruction of plain elements; its members are left out)
template <class Elem>
class ConstructorPOD
{
};

// src: PDB 1.10.155 (struct template, bases)
template <class Elem, int StatTag>
struct AllocatorGH_POD : public AllocatorBaseGH<StatTag>, public ConstructorPOD<Elem>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy); Item is our own name for the element type
template <class Elem, class AllocType, class PolicyType>
struct ArrayDataBase
{
    typedef Elem Item;
    Elem* Data;
    size_t Size;
    PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base)
template <class Elem, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<Elem, AllocType, PolicyType>
{
};

// src: PDB 1.10.155 (class template, member Data, GetSize, GetDataPtr)
template <class DataType>
class ArrayBase
{
public:
    size_t GetSize() const { return Data.Size; }
    const typename DataType::Item* GetDataPtr() const { return Data.Data; }
    DataType Data;
};

// src: PDB 1.10.155 (class template, base)
template <class Elem, int StatTag, class Policy>
class ArrayPOD : public ArrayBase<ArrayData<Elem, AllocatorGH_POD<Elem, StatTag>, Policy> >
{
};

// src: PDB 1.10.155 (class, the thread-safe reference count with its virtual destructor; the constructor starts at one and is force-inlined because the library marks it so)
class RefCountImplCore
{
public:
    __forceinline RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef and Release, both out of line)
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: PDB 1.10.155 (class template, base, the constructor, the new and delete operators in the global heap)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
public:
    RefCountBaseStatImpl() {}
    static void* operator new(size_t amount) { return Memory::Alloc(amount); }
    static void operator delete(void* block) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class template, bases)
template <class Owner, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (struct, the base of the raw atomic operations)
struct AtomicOpsRawBase
{
};

// src: PDB 1.10.155 (struct, base, the four-byte exchange-add)
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    static long ExchangeAdd_NoSync(volatile long* target, long amount) { return _InterlockedExchangeAdd(target, amount); }
};

// src: PDB 1.10.155 (struct template, base)
template <class Ops4>
struct AtomicOpsRaw_DefImpl : public Ops4
{
};

// src: PDB 1.10.155 (struct template, the raw operations by size)
template <int Bytes>
struct AtomicOpsRaw;

// src: PDB 1.10.155 (struct, base)
template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

// src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
template <class Elem>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(Elem)> RawOps;
    union Overlay
    {
        Elem typed;
        long raw;
    };

public:
    static Elem ExchangeAdd_NoSync(volatile Elem* target, Elem amount)
    {
        Overlay cell;
        cell.typed = amount;
        cell.raw = RawOps::ExchangeAdd_NoSync(target, cell.raw);
        return cell.typed;
    }
};

// src: PDB 1.10.155 (class, the data pointer with the heap-type bits, the data union, the data descriptor and its release; the constructors are out of line)
class String
{
protected:
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
        char Data[1];
        void Release()
        {
            if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
    };
    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
    // the data pointer without the heap-type bits, read and masked through the class's data union
    union DataDescUnion
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
    DataDesc* GetData() const
    {
        DataDescUnion bits;
        bits.pData = pData;
        bits.HeapTypeBits = bits.HeapTypeBits & ~static_cast<unsigned __int64>(3);
        return bits.pData;
    }

public:
    String();
    String(const char*, const char*, const char*);
    ~String() { GetData()->Release(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// src: PDB 1.10.155 (class template, the atomic value)
template <class Elem>
class AtomicValueBase
{
public:
    volatile Elem Value;
};

// src: PDB 1.10.155 (class template, base)
template <class Elem>
class AtomicInt : public AtomicValueBase<Elem>
{
};

// src: PDB 1.10.155 (class, the empty base of the file constants)
class FileConstants
{
};

// src: PDB 1.10.155 (class, bases)
class File : public RefCountBase<File, 2>, public FileConstants
{
};

namespace GFx
{
class MovieDefImpl;
class MovieBindProcess;
class FileOpener;
class ImageCreator;
class ImagePackParamsBase;
class ImageResource;
class TempBindData;
class ResourceWeakLib;

// src: PDB 1.10.155 (class template, the virtual destructor and the error log)
template <class Owner>
class LogBase
{
public:
    virtual ~LogBase();
    void LogError(const char*, ...) const;
};

// src: PDB 1.10.155 (class, the empty base of the file type constants, the file formats)
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened = 0,
        File_Unknown = 1,
        File_SWF = 2,
        File_GFX = 3,
        File_JPEG = 10,
        File_PNG = 11,
        File_GIF = 12,
        File_TGA = 13,
        File_DDS = 14,
        File_HDR = 15,
        File_BMP = 0x10,
        File_DIB = 0x11,
        File_PFM = 0x12,
        File_TIFF = 0x13,
        File_WAVE = 0x14,
        File_PVR = 0x15,
        File_ETC = 0x16,
        File_SIF = 0x17,
        File_GXT = 0x18,
        File_GTX = 0x19,
        File_GNF = 0x1a,
        File_KTX = 0x1b
    };
};

// src: PDB 1.10.155 (class, base, the first virtual slots)
class StateBag : public FileTypeConstants
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
};

// src: PDB 1.10.155 (class, base, the member SType)
class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_None = 0
    };
    StateType SType;
};

// src: PDB 1.10.155 (class, bases, the log member as one gap)
class LogState : public State, public LogBase<LogState>
{
public:
    unsigned char unknown020[0x8];
};

// src: PDB 1.10.155 (class, base, OpenFile and GetFileModifyTime, its first virtual slots after the destructor)
class FileOpenerBase : public State
{
public:
    virtual File* OpenFile(const char*, int, int) = 0;
    virtual __int64 GetFileModifyTime(const char*) = 0;
};

// src: PDB 1.10.155 (class, base)
class FileOpener : public FileOpenerBase
{
};

// src: PDB 1.10.155 (class, base, members pFileOpener and pImagePackParams with a gap)
class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
{
public:
    Ptr<FileOpener> pFileOpener;
    unsigned char unknown018[0x30];
    Ptr<ImagePackParamsBase> pImagePackParams;
};

// src: PDB 1.10.155 (class, base, the loader's constants)
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadAll = 0,
        LoadWaitCompletion = 1,
        LoadWaitFrame1 = 2,
        LoadOrdered = 0x10,
        LoadOnThread = 0x40,
        LoadKeepBindData = 0x80,
        LoadImageFiles = 0x10000,
        LoadDisableSWF = 0x80000,
        LoadDisableImports = 0x100000,
        LoadQuietOpen = 0x200000,
        LoadDebugHeap = 0x10000000
    };
};

// src: PDB 1.10.155 (class, base, the location of a file, IsProtocol)
class URLBuilder : public State
{
public:
    struct LocationInfo;
    static bool IsProtocol(const String&);
};

// src: PDB 1.10.155 (class, the identifier of a resource)
class ResourceId
{
private:
    unsigned long Id;
};

// src: PDB 1.10.155 (class, the key of a resource, its key interface with the first three slots, members pKeyInterface and hKeyData, the destructor)
class ResourceKey
{
public:
    class KeyInterface
    {
    public:
        virtual ~KeyInterface() {}
        virtual void AddRef(void*) = 0;
        virtual void Release(void*) = 0;
    };

    ResourceKey(const ResourceKey&);
    ~ResourceKey()
    {
        if (pKeyInterface)
            pKeyInterface->Release(hKeyData);
    }

protected:
    KeyInterface* pKeyInterface;
    void* hKeyData;
};

class ResourceLibBase;

// src: PDB 1.10.155 (class, base, members RefCount and pLib, the virtual destructor, AddRef and Release)
class Resource : public NewOverrideBase<2>
{
public:
    virtual ~Resource();
    void AddRef();
    void Release();
    AtomicInt<long> RefCount;
    ResourceLibBase* pLib;
};

// src: PDB 1.10.155 (class, base, the identifier)
class CharacterDef : public Resource
{
public:
    ResourceId Id;
};

// src: PDB 1.10.155 (class, base)
class TimelineDef : public CharacterDef
{
};

// src: PDB 1.10.155 (class, vfptr)
class ResourceReport
{
public:
    virtual void unknown000();
};

// src: PDB 1.10.155 (class, bases)
class MovieDef : public Resource, public StateBag
{
};

// src: PDB 1.10.155 (class, bases, members MovieType and pData, its load data, the constructor, Create, CreateMovieFileKey, GetFileURL)
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    enum MovieDataType
    {
        MT_Empty = 0,
        MT_Flash = 1,
        MT_Image = 2
    };
    // src: PDB 1.10.155 (class, base; its members as one gap)
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 264>
    {
    public:
        unsigned char unknown010[0x28];
    };
    // src: PDB 1.10.155 (class, base, member FileURL with a gap, GetFileURL)
    class LoadTaskData : public LoadTaskDataBase
    {
    public:
        const char* GetFileURL() const { return FileURL.ToCStr(); }
        unsigned char unknown038[0x10];
        String FileURL;
    };

    MovieDataDef(const ResourceKey&, MovieDataType, const char*, MemoryHeap*, bool, unsigned __int64);

    // a new data definition goes in the given heap, or in the global heap without one
    static MovieDataDef* Create(const ResourceKey& key, MovieDataType kind, const char* url, MemoryHeap* parentHeap = 0,
                                bool useDebugHeap = 0, size_t arena = 0)
    {
        MovieDataDef* created = new (parentHeap ? parentHeap : Memory::GetGlobalHeap())
            MovieDataDef(key, kind, url, parentHeap, useDebugHeap, arena);
        return created;
    }

    static ResourceKey CreateMovieFileKey(const char*, __int64, FileOpener*, ImageCreator*);
    const char* GetFileURL() const { return pData->GetFileURL(); }

    unsigned char unknown028[0x10];
    MovieDataType MovieType;
    Ptr<LoadTaskData> pData;
};

class LoaderImpl;
class StateBagImpl;

// src: PDB 1.10.155 (class, base, the constructor, CreateMovieKey; its members as one gap)
class MovieDefImpl : public MovieDef
{
public:
    MovieDefImpl(MovieDataDef*, MovieDefBindStates*, LoaderImpl*, unsigned int, StateBagImpl*, MemoryHeap*, bool, size_t);
    static ResourceKey CreateMovieKey(MovieDataDef*, MovieDefBindStates*);

    unsigned char unknown020[0x20];
};

// src: PDB 1.10.155 (class, base)
class ResourceLibBase : public RefCountBase<ResourceLibBase, 2>
{
};

// src: PDB 1.10.155 (class, base, the resolve states, the resource slot, the bind handle)
class ResourceLib : public RefCountBase<ResourceLib, 2>
{
public:
    enum ResolveState
    {
        RS_Unbound = 0,
        RS_Available = 1,
        RS_WaitingResolve = 2,
        RS_NeedsResolve = 3,
        RS_Error = 4
    };

    // src: PDB 1.10.155 (class, base, GetError, Resolve and CancelResolve)
    class ResourceSlot : public RefCountBase<ResourceSlot, 2>
    {
    public:
        const char* GetError() const;
        void Resolve(Resource*);
        void CancelResolve(const char*);
    };

    // src: PDB 1.10.155 (class, members State and pResource / pSlot, the constructor, the destructor, WaitForResolve, GetResolveError, ResolveResource, CancelResolve)
    class BindHandle
    {
    public:
        ResolveState State;
        union
        {
            Resource* pResource;
            ResourceSlot* pSlot;
        };

        BindHandle()
        {
            State = RS_Unbound;
            pResource = 0;
        }

        ~BindHandle()
        {
            if (State == RS_Available)
                pResource->Release();
            else if (State >= RS_WaitingResolve)
                pSlot->Release();
        }

        Resource* WaitForResolve();

        // the slot's error, or an empty text while nothing waits
        const char* GetResolveError() const
        {
            return (State >= RS_WaitingResolve) ? pSlot->GetError() : "";
        }

        // the slot of a handle that needs resolving gets the resource
        void ResolveResource(Resource* found)
        {
            pSlot->Resolve(found);
        }

        // the slot of a handle that needs resolving gets the error
        void CancelResolve(const char* message)
        {
            pSlot->CancelResolve(message);
        }
    };

    ResourceWeakLib* pWeakLib;
};

// src: PDB 1.10.155 (class, base, BindResourceKey)
class ResourceWeakLib : public ResourceLibBase
{
public:
    ResourceLib::ResolveState BindResourceKey(ResourceLib::BindHandle*, const ResourceKey&);
};

class LoaderTask;

// src: PDB 1.10.155 (class, base, members pBindStates, pLog, pWeakResourceLib and pLoaderImpl with gaps, GetLib, GetBindStates, GetFileOpener, SetRelativePathForDataDef, GetLoadTimeImageCreator, OpenFile, BuildURL, SubmitBackgroundTask)
class LoadStates : public RefCountBase<LoadStates, 2>
{
public:
    ResourceWeakLib* GetLib() const { return pWeakResourceLib.GetPtr(); }
    MovieDefBindStates* GetBindStates() const { return pBindStates.GetPtr(); }
    FileOpener* GetFileOpener() const { return pBindStates->pFileOpener; }
    void SetRelativePathForDataDef(MovieDataDef*);
    ImageCreator* GetLoadTimeImageCreator(unsigned int) const;
    File* OpenFile(const char*, unsigned int = Loader::LoadAll);
    void BuildURL(String*, const URLBuilder::LocationInfo&) const;
    bool SubmitBackgroundTask(LoaderTask*);

    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
    unsigned char unknown020[0x38];
    Ptr<ResourceWeakLib> pWeakResourceLib;
    Ptr<LoaderImpl> pLoaderImpl;
    unsigned char unknown068[0x28];
};

// src: PDB 1.10.155 (class, bases, the load stack item, the loading entry points, member pStateBag)
class LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
{
public:
    struct LoadStackItem;

private:
    static MovieDefImpl* CreateMovieDefImpl(LoadStates*, MovieDataDef*, unsigned int, MovieBindProcess**, bool, LoadStackItem*, size_t);

public:
    static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const URLBuilder::LocationInfo&, unsigned int, LoadStackItem* = 0,
                                               size_t = 0);
    static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const ArrayPOD<unsigned char, 2, ArrayDefaultPolicy>&, unsigned int,
                                               LoadStackItem* = 0, size_t = 0);
    static MovieDefImpl* BindMovieAndWait(MovieDefImpl*, MovieBindProcess*, LoadStates*, unsigned int, LoadStackItem*);
    static FileTypeConstants::FileFormatType DetectFileFormat(File*);

    Ptr<StateBagImpl> pStateBag;
};

// src: PDB 1.10.155 (class, base, the virtual destructor and Execute; the task id and state as one gap)
class Task : public RefCountBase<Task, 2>
{
public:
    virtual ~Task();
    virtual void Execute() = 0;

protected:
    unsigned char unknown010[0x8];
};

// src: PDB 1.10.155 (class, base, member pLoadStates)
class LoaderTask : public Task
{
protected:
    Ptr<LoadStates> pLoadStates;
};

// src: PDB 1.10.155 (class, bases, members pBindProcess and pTempBindData with gaps, the constructor, BeginSWFLoading, SetBindProcess, Execute, SetTempBindData)
class LoadProcess : public LoaderTask, public LogBase<LoadProcess>
{
public:
    LoadProcess(MovieDataDef*, LoadStates*, unsigned int);
    bool BeginSWFLoading(File*);
    void SetBindProcess(MovieBindProcess*);
    virtual void Execute();
    void SetTempBindData(TempBindData* data) { pTempBindData = data; }

private:
    unsigned char unknown028[0x8];
    Ptr<MovieBindProcess> pBindProcess;
    unsigned char unknown038[0x338];
    TempBindData* pTempBindData;
    unsigned char unknown378[0xa8];
};

// src: PDB 1.10.155 (class, base, member pTempBindData with a gap, the constructor, Execute, GetTempBindData)
class MovieBindProcess : public LoaderTask
{
public:
    MovieBindProcess(LoadStates*, MovieDefImpl*, LoaderImpl::LoadStackItem*);
    virtual void Execute();
    TempBindData* GetTempBindData() const { return pTempBindData; }

private:
    unsigned char unknown020[0x38];
    TempBindData* pTempBindData;
};


// src: PDB 1.10.155 (class, base, members pDef, pDefImpl, pImageFile, ImageFormat and pImageRes, the constructor, Execute, LoadingSucceeded)
class MovieImageLoadTask : public LoaderTask
{
    Ptr<MovieDataDef> pDef;
    Ptr<MovieDefImpl> pDefImpl;
    Ptr<File> pImageFile;
    FileTypeConstants::FileFormatType ImageFormat;
    Ptr<ImageResource> pImageRes;

public:
    MovieImageLoadTask(MovieDataDef*, MovieDefImpl*, File*, FileTypeConstants::FileFormatType, LoadStates*);
    virtual void Execute();
    bool LoadingSucceeded() const { return pImageRes.GetPtr() != 0; }
};

MovieDefImpl* LoaderImpl::CreateMovie_LoadState(LoadStates* pls, const URLBuilder::LocationInfo& loc, unsigned int loadConstants,
                                                LoadStackItem* ploadStack, size_t memoryArena)
{
    // the full address of the file
    String fileName;
    pls->BuildURL(&fileName, loc);

    // look the file up in the library and start the load

    ResourceLib::BindHandle bh;
    Ptr<MovieDataDef> dataDef;
    MovieDefImpl* defImpl = 0;
    LogState* logState = pls->pLog;
    bool loadsHere = 0;
    MovieDataDef::MovieDataType dataType = MovieDataDef::MT_Empty;
    Ptr<MovieBindProcess> pbp;
    Ptr<LoadProcess> process;
    Ptr<File> input;
    FileTypeConstants::FileFormatType fileFormat = Loader::File_Unopened;

    ImagePackParamsBase* packParams = pls->GetBindStates()->pImagePackParams;
    if (packParams)
        loadConstants |= Loader::LoadOrdered | Loader::LoadWaitCompletion;

    // binding runs along with loading unless the load is ordered
    bool bindWhileLoading = !(loadConstants & Loader::LoadOrdered);

    // the key holds the file's time stamp, its opener and the image creator used while loading
    ImageCreator* keyCreator = pls->GetLoadTimeImageCreator(loadConstants);
    FileOpener* opener = pls->GetFileOpener();
    unsigned __int64 stamp = opener ? opener->GetFileModifyTime(fileName.ToCStr()) : 0;

    ResourceKey fileDataKey = MovieDataDef::CreateMovieFileKey(fileName.ToCStr(), stamp, opener, keyCreator);
    ResourceLib::ResolveState answer;

    if ((answer = pls->GetLib()->BindResourceKey(&bh, fileDataKey)) == ResourceLib::RS_NeedsResolve)
    {
        // nobody has the file yet: this call loads it
        if (URLBuilder::IsProtocol(fileName))
        {
            // a protocol address is read only where network loading is built in, and this build has none
        }
        else
        {
            input = *pls->OpenFile(fileName.ToCStr(), loadConstants);
        }

        if (!input)
        {
            String s("Loader failed to open \"", fileName.ToCStr(), "\"\n");
            bh.CancelResolve(s.ToCStr());
            return 0;
        }

        // the format decides whether the file may be loaded and how: images go into the movie data their own way
        fileFormat = DetectFileFormat(input);

        switch (fileFormat)
        {
        case Loader::File_SWF:
            if (loadConstants & Loader::LoadDisableSWF)
            {
                String s("Failed loading SWF file \"", fileName.ToCStr(), "\" - GFX file format expected");
                if (logState)
                    logState->LogError("%s", s.ToCStr());
                bh.CancelResolve(s.ToCStr());
                return 0;
            }
            // an allowed SWF file is loaded as a Flash file
        case Loader::File_GFX:
            dataType = MovieDataDef::MT_Flash;
            break;

            // the image formats
        case Loader::File_JPEG:
        case Loader::File_PNG:
        case Loader::File_GIF:
        case Loader::File_TGA:
        case Loader::File_DDS:
        case Loader::File_HDR:
        case Loader::File_BMP:
        case Loader::File_DIB:
        case Loader::File_PFM:
        case Loader::File_TIFF:
        case Loader::File_PVR:
        case Loader::File_ETC:
        case Loader::File_SIF:
        case Loader::File_GXT:
        case Loader::File_KTX:
            // only when image loading is switched on
            if (loadConstants & Loader::LoadImageFiles)
            {
                dataType = MovieDataDef::MT_Image;
                break;
            }

        case Loader::File_Unopened:
            // cannot happen: the file was opened above
        case Loader::File_Unknown:
        default:
            {
                String s("Unknown file format at URL \"", fileName.ToCStr(), "\"");
                if (logState)
                    logState->LogError("%s", s.ToCStr());
                bh.CancelResolve(s.ToCStr());
            }
            return 0;
        }

        // the movie data of the format's kind
        dataDef = *MovieDataDef::Create(fileDataKey, dataType, fileName.ToCStr(), 0,
                                        (loadConstants & Loader::LoadDebugHeap) ? true : false, memoryArena);

        if (dataDef)
        {
            // the states keep the data's path
            pls->SetRelativePathForDataDef(dataDef);

            // a Flash file gets its load process and its header checked now; an image does that later
            if (dataType == MovieDataDef::MT_Flash)
            {
                process = *new LoadProcess(dataDef, pls, loadConstants);

                // reading the header also reads the export tags
                if (!process || !process->BeginSWFLoading(input))
                {
                    // without the data the error below is reported
                    process = 0;
                    dataDef = 0;
                }
            }
        }

        if (dataDef)
        {
            // an image, or a Flash file bound while it loads, gets its bound movie before the resource is resolved,
            // so no other thread starts binding first
            if ((dataType != MovieDataDef::MT_Flash) || bindWhileLoading)
            {
                defImpl = CreateMovieDefImpl(pls, dataDef, loadConstants,
                                             (dataType == MovieDataDef::MT_Flash) ? &pbp.GetRawRef() : 0, true, ploadStack,
                                             memoryArena);
            }

            bh.ResolveResource(dataDef.GetPtr());
        }
        else
        {
            String s("Failed to load SWF file \"", fileName.ToCStr(), "\"\n");
            bh.CancelResolve(s.ToCStr());
            return 0;
        }

        loadsHere = 1;
    }
    else
    {
        // another thread loads it, or it is loaded: wait for the data, which comes with a reference for us
        if ((dataDef = *static_cast<MovieDataDef*>(bh.WaitForResolve())).GetPtr() == 0)
        {
            // the load failed
            if (logState)
                logState->LogError("%s", bh.GetResolveError());
            return 0;
        }

        dataType = dataDef->MovieType;
        pls->SetRelativePathForDataDef(dataDef);
    }

    // the bound movie, unless it was made above
    if (!loadsHere || !bindWhileLoading)
    {
        if (!defImpl)
        {
            defImpl = CreateMovieDefImpl(pls, dataDef, loadConstants,
                                         (dataType == MovieDataDef::MT_Flash) ? &pbp.GetRawRef() : 0, false, ploadStack,
                                         memoryArena);
        }
    }

    if (!defImpl)
        return 0;

    // the loading itself, when this call started it
    if (loadsHere)
    {
        if (dataType == MovieDataDef::MT_Flash)
        {
            // binding runs along with loading unless the load is ordered
            MovieBindProcess* bindForLoad = (loadConstants & Loader::LoadOrdered) ? 0 : pbp.GetPtr();
            if (bindForLoad)
                process->SetBindProcess(bindForLoad);

            // the bind process supplies the temporary data
            if (pbp)
                process->SetTempBindData(pbp->GetTempBindData());

            // a task manager takes the load; otherwise it runs here
            if (loadConstants & Loader::LoadWaitCompletion || !pls->SubmitBackgroundTask(process))
                process->Execute();

            if (bindForLoad)
            {
                // the load task did the binding
                pbp = 0;
            }

            process = 0;
            input = 0;
        }
        else
        {
            Ptr<MovieImageLoadTask> imageTask = *new MovieImageLoadTask(dataDef, defImpl, input, fileFormat, pls);

            if ((loadConstants & (Loader::LoadWaitCompletion | Loader::LoadOrdered)) || !pls->SubmitBackgroundTask(imageTask))
            {
                imageTask->Execute();

                if (!imageTask->LoadingSucceeded())
                {
                    if (defImpl)
                        defImpl->Release();
                    return 0;
                }
            }
        }
    }

    // the bind task runs and is waited for as the flags say
    return BindMovieAndWait(defImpl, pbp, pls, loadConstants, ploadStack);
}

// @f4-second-body 0x14212c0f0
// written after the Scaleform GFx 4.3 source (the loader's source, after this function): the bound movie of a data
// definition, created and bound here when the library has none, else waited for
// src: PC_PDB_2019 0x14212c0f0 (function name, parameter names, local names movieImplKey, bh and s)
MovieDefImpl* LoaderImpl::CreateMovieDefImpl(LoadStates* pls, MovieDataDef* pmd, unsigned int loadConstants,
                                             MovieBindProcess** ppbindProcess, bool, LoadStackItem* ploadStack,
                                             size_t memoryArena)
{
    ResourceLib::BindHandle bh;
    MovieDefImpl* bound = 0;

    // the key of the bound movie, then the library's answer for it
    MovieDefBindStates* bindStates = pls->GetBindStates();
    ResourceKey movieImplKey = MovieDefImpl::CreateMovieKey(pmd, bindStates);
    ResourceLib::ResolveState answer;

    if ((answer = pls->GetLib()->BindResourceKey(&bh, movieImplKey)) == ResourceLib::RS_NeedsResolve)
    {
        // a new bound movie; the loader's state bag serves the states binding does not hold
        bound = new MovieDefImpl(pmd, bindStates, pls->pLoaderImpl, loadConstants, pls->pLoaderImpl->pStateBag,
                                 Scaleform_Memory_pGlobalHeap, 0, memoryArena);

        if (ppbindProcess)
        {
            // a bind process only for a Flash movie, not for an image
            *ppbindProcess = new MovieBindProcess(pls, bound, ploadStack);
            if (!*ppbindProcess && bound)
            {
                bound->Release();
                bound = 0;
            }
        }

        // the header is read first
        if (bound)
            bh.ResolveResource(bound);
        else
        {
            String s("Failed to bind SWF file \"", pmd->GetFileURL(), "\"\n");
            bh.CancelResolve(s.ToCStr());
            return 0;
        }
    }
    else
    {
        // another thread binds it, or it is bound: wait; the result comes with a reference for us
        if ((bound = static_cast<MovieDefImpl*>(bh.WaitForResolve())) == 0)
        {
            // the load failed
            if (pls->pLog)
                pls->pLog->LogError("%s", bh.GetResolveError());
            return 0;
        }
    }

    return bound;
}
}
}
}   // namespace ns_Scaleform_GFx_LoaderImpl_CreateMovie_LoadState_URLBuilder

// @f4 0x14212d410  Scaleform/gfx/GFx_LoaderImpl.cpp:610
namespace ns_Scaleform_GFx_MovieImageLoadTask_Execute {
namespace Scaleform
{
// src: RTTI and observed reference management.
class RefCountVImpl
{
public:
    void Release();
};

template <class T>
class Ptr
{
public:
    explicit Ptr(T* object) : pObject(object) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    void Pick(T* object)
    {
        if (pObject)
            pObject->Release();
        pObject = object;
    }

private:
    T* pObject;
};

// src: Reasoned declarations from the file interface.
class File
{
public:
    virtual ~File();
    virtual const char* GetFilePath();
    virtual bool IsValid();
    virtual bool IsWritable();
    virtual int Tell();
    virtual int64_t LTell();
    virtual int GetLength();
};

struct AllocInfo;
class Log;

// src: RTTI and the allocator overloads.
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual bool ArenaIsEmpty();
    virtual MemoryHeap* CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info = nullptr);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
};

extern "C" Log* Scaleform_Log_GetGlobalLog();

namespace Render
{
// src: Reasoned reference operations on the image source.
class ImageSource
{
public:
    virtual ~ImageSource();
    virtual void AddRef();
    virtual void Release();
};
}

namespace GFx
{
class LoadStates;
class State;
class ImageCreator : public RefCountVImpl {};

// src: Symbols for the log lookup and its fallback.
class LogState
{
public:
    Log* GetLog() const
    {
        Log* log = pLog;
        if (!log)
            log = Scaleform_Log_GetGlobalLog();
        return log;
    }

private:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Log* pLog;
};

// src: Reasoned partial resource library layout.
class ResourceWeakLib
{
public:
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    MemoryHeap* pImageHeap;
};

// src: Symbols for the load state and observed resource library access.
class LoadStates
{
public:
    Log* GetLog() const
    {
        return pLog ? pLog->GetLog() : nullptr;
    }

    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Ptr<LogState> pLog;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Ptr<ResourceWeakLib> pWeakResourceLib;
};

// src: Symbols for the image loader and resource methods.
class FileTypeConstants
{
public:
    enum FileFormatType {};
};

class Resource
{
public:
    enum ResourceUse
    {
        Use_Bitmap = 1
    };

    void Release();
};

class ImageResource : public Resource
{
public:

};

extern "C" ImageResource* Scaleform_GFx_ImageResource_ctor_ImageSource(void* memory, Render::ImageSource* source,
                                       Resource::ResourceUse use);

class LoaderImpl
{
public:
    static Render::ImageSource* LoadBuiltinImage(File* file, FileTypeConstants::FileFormatType format,
                                                  Resource::ResourceUse use, LoadStates* states,
                                                  Log* log, MemoryHeap* heap);
};

// src: Symbols for StateBag::GetImageCreator and the state lookup.
class StateBag
{
public:
    enum StateType
    {
        State_ImageCreator = 14
    };

    virtual ~StateBag();
    virtual StateBag* GetStateBagImpl() const;
    virtual void SetState(StateType type, State* state);
    virtual State* GetStateAddRef(StateType type) const;

    ImageCreator* GetImageCreatorAddRef() const
    {
        return reinterpret_cast<ImageCreator*>(GetStateAddRef(State_ImageCreator));
    }
};

// src: Symbols for the movie data and binding methods.
class MovieDefImpl
{
public:
    class BindTaskData
    {
    public:
        enum BindState
        {
            BindState_Error = 4,
            BindState_Finished = 0x302
        };

        void SetBindState(unsigned state);
        void UpdateBindingFrame(unsigned frame, unsigned long bytes);
    };

    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    StateBag StateBagImpl;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Ptr<BindTaskData> pBindData;
};

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        bool InitImageFileMovieDef(unsigned length, ImageResource* image,
                                   ImageCreator* imageCreator, Log* log, bool bindImage);

        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned __int64 : 64;
        unsigned long FileLength;
    };

    virtual ~MovieDataDef();
    virtual void UnresolvedVirtual01();
    virtual void UnresolvedVirtual02();
    virtual void UnresolvedVirtual03();
    virtual void UnresolvedVirtual04();
    virtual void UnresolvedVirtual05();
    virtual void UnresolvedVirtual06();
    virtual void UnresolvedVirtual07();
    virtual void UnresolvedVirtual08();
    virtual void UnresolvedVirtual09();
    virtual void UnresolvedVirtual10();
    virtual void UnresolvedVirtual11();
    virtual void UnresolvedVirtual12();
    virtual void UnresolvedVirtual13();
    virtual void UnresolvedVirtual14();
    virtual void UnresolvedVirtual15();
    virtual unsigned GetLoadingFrame() const;

    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Ptr<LoadTaskData> pData;
};

// src: Task layout and inherited load state.
class LoaderTask
{
public:
    virtual void Execute() = 0;

    unsigned __int64 : 64;
    unsigned __int64 : 64;
    Ptr<LoadStates> pLoadStates;
};

class MovieImageLoadTask : public LoaderTask
{
public:
    virtual void Execute();

private:
    Ptr<MovieDataDef> pDef;
    Ptr<MovieDefImpl> pDefImpl;
    Ptr<File> pImageFile;
    FileTypeConstants::FileFormatType ImageFormat;
    Ptr<ImageResource> pImageRes;
};

// src: PC_PDB_2019 0x14212d410
void MovieImageLoadTask::Execute()
{
    MemoryHeap* imageHeap = pLoadStates->pWeakResourceLib->pImageHeap;
    Log* log = pLoadStates->GetLog();
    Render::ImageSource* imageSource = LoaderImpl::LoadBuiltinImage(
        pImageFile, ImageFormat, Resource::Use_Bitmap, pLoadStates, log, imageHeap);
    if (imageSource)
    {
        const size_t imageResourceSize = 104;  // src: ImageResource heap allocation size.
        void* memory = imageHeap->Alloc(imageResourceSize);
        pImageRes.Pick(memory ? Scaleform_GFx_ImageResource_ctor_ImageSource(memory, imageSource, Resource::Use_Bitmap) : nullptr);
    }

    if (pImageRes)
    {
        bool initialized;
        {
            File* imageFile = pImageFile;
            Log* bindLog = pLoadStates->GetLog();
            Ptr<ImageCreator> creator(pDefImpl->StateBagImpl.GetImageCreatorAddRef());
            ImageResource* resource = pImageRes;
            MovieDataDef* definition = pDef;
            unsigned length = imageFile->GetLength();
            initialized = definition->pData->InitImageFileMovieDef(length, resource, creator,
                                                                 bindLog, true);
        }

        if (initialized)
        {
            const unsigned long fileLength = pDef->pData->FileLength;
            pDefImpl->pBindData->UpdateBindingFrame(pDef->GetLoadingFrame(), fileLength);
            pDefImpl->pBindData->SetBindState(MovieDefImpl::BindTaskData::BindState_Finished);
        }
        else
        {
            pDefImpl->pBindData->SetBindState(MovieDefImpl::BindTaskData::BindState_Error);
            pImageRes.Pick(nullptr);
        }
    }
    else
    {
        pDefImpl->pBindData->SetBindState(MovieDefImpl::BindTaskData::BindState_Error);
    }

    if (imageSource)
        imageSource->Release();
}
}
}
}   // namespace ns_Scaleform_GFx_MovieImageLoadTask_Execute

// @f4 0x14212d690  Scaleform/kernel/sf_hash.h:1250
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_LoaderImpl {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
class MemoryHeap
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void Free(void* p);
};
}

// Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void*);

namespace Scaleform {
class String
{
public:
    struct NoCaseHashFunctor;
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
            {
                Scaleform_Memory_pGlobalHeap->Free(this);
            }
        }
        unsigned __int64 Size;
        long RefCount;
    };
    ~String() { GetData()->Release(); }
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
    unsigned __int64 HeapTypeBits;
};

class StringLH : public String
{
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            Scaleform_RefCountImpl_Release(pObject);
        }
    }
    C* pObject;
};

namespace GFx {
class LoaderImpl
{
public:
    class HttpFileCache;
};
}

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF;
    StringLH First;
    C Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    void Free();
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<Ptr<GFx::LoaderImpl::HttpFileCache>, String::NoCaseHashFunctor> HttpFileCacheNode;

// src: PC_PDB_2019 0x14212d690
template <>
void HashsetCachedNodeEntry<HttpFileCacheNode, HttpFileCacheNode::NodeHashF>::Free()
{
    Value.~HttpFileCacheNode();
    NextInChain = -2;
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_LoaderImpl

// @f4 0x14212e1a0  Scaleform/gfx/GFx_LoaderImpl.cpp:475
namespace ns_Scaleform_GFx_LoaderImpl_IsMovieLoaded {
namespace Scaleform
{
    typedef uint64_t UPInt;
    typedef int64_t SInt64;

    class MemoryHeap
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const void* pinfo);
        virtual void VirtualSlot11();
        virtual void Free(void* pmemory);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;
            char Data[1];

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        String();
        String(const char* pdata);
        String(const String& src);

        ~String()
        {
            GetData()->Release();
        }

        DataDesc* GetData() const
        {
            return reinterpret_cast<DataDesc*>(HeapTypeData & ~static_cast<UPInt>(3));
        }

        const char* ToCStr() const
        {
            return GetData()->Data;
        }

        UPInt HeapTypeData;
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        volatile int RefCount;
    };

    namespace GFx
    {
        class LoaderImpl;
        class StateBag;
        class MovieDefBindStates;
        class ImageCreator;

        class FileOpener
        {
        public:
            virtual ~FileOpener();
            virtual void OpenFile();
            virtual SInt64 GetFileModifyTime(const char* purl);
        };

        class MovieDefBindStates
        {
        public:
            void* pVtable;
            volatile int RefCount;
            FileOpener* pFileOpener;
        };

        class ResourceKey
        {
        public:
            class KeyInterface
            {
            public:
                virtual void AddRef(const void* hdata);
                virtual void Unused08();
                virtual void Release(const void* hdata);
            };

            ~ResourceKey()
            {
                if (pKeyInterface)
                    pKeyInterface->Release(hKey);
            }

            KeyInterface* pKeyInterface;
            const void* hKey;
        };

        class Resource
        {
        public:
            void Release();
        };

        class ResourceWeakLib
        {
        public:
            Resource* GetResource(const ResourceKey& key);
        };

        class MovieDataDef
        {
        public:
            static ResourceKey CreateMovieFileKey(const char* pfilename, SInt64 modifyTime,
                                                  FileOpener* pfileOpener, ImageCreator* pimageCreator);
        };

        struct URLBuilder
        {
            enum LocationUse
            {
                File_Regular = 0
            };

            struct LocationInfo
            {
                LocationUse Use;
                String FileName;
                String ParentPath;

                LocationInfo(LocationUse use, const String& filename, const String& path)
                    : Use(use), FileName(filename), ParentPath(path)
                {
                }
            };
        };

        class LoadStates : public RefCountVImpl
        {
        public:
            static void* operator new(UPInt size)
            {
                return Scaleform_Memory_pGlobalHeap->Alloc(size, 0);
            }
            static void operator delete(void* pmemory)
            {
                Scaleform_Memory_pGlobalHeap->Free(pmemory);
            }

            LoadStates(LoaderImpl* ploader, StateBag* pstates = 0, MovieDefBindStates* pbindStates = 0);

            void BuildURL(String* pdest, const URLBuilder::LocationInfo& loc) const;
            ImageCreator* GetLoadTimeImageCreator(unsigned int loadConstants) const;

            FileOpener* GetFileOpener() const { return pBindStates->pFileOpener; }
            ResourceWeakLib* GetLib() const { return pWeakResourceLib; }

            MovieDefBindStates* pBindStates;
            void* pLoaderImpl;
            void* pLog;
            void* pParseControl;
            void* pProgressHandler;
            void* pTaskManager;
            void* pJpegSupport;
            void* pZlibSupport;
            void* pLzmaSupport;
            ResourceWeakLib* pWeakResourceLib;
            void* pPNGSupport;
            void* pAS2Support;
            void* pAS3Support;
            void* pImageFileHandlerRegistry;
            void* pRelativePath;
            bool ThreadedLoading;
        };

        template <class C>
        class Ptr
        {
        public:
            Ptr(C& robj) : pObject(&robj) {}
            ~Ptr()
            {
                if (pObject)
                    pObject->Release();
            }
            C* operator->() const { return pObject; }

            C* pObject;
        };

        class LoaderImpl
        {
        public:
            bool IsMovieLoaded(const char* pfilename, unsigned int loadConstants);
        };

        // src: PC_PDB_2019 0x14212e1a0
        bool LoaderImpl::IsMovieLoaded(const char* pfilename, unsigned int loadConstants)
        {
            Ptr<LoadStates> pls = *new LoadStates(this);
            SInt64 modifyTime = 0;
            if (!pls->GetLib())
                return false;
            {
                URLBuilder::LocationInfo loc(URLBuilder::File_Regular, pfilename, "");
                String fileName;
                pls->BuildURL(&fileName, loc);

                ImageCreator* pimageCreator = pls->GetLoadTimeImageCreator(loadConstants);
                FileOpener* pfileOpener = pls->GetFileOpener();
                if (pfileOpener)
                    modifyTime = pfileOpener->GetFileModifyTime(fileName.ToCStr());

                Resource* pres;
                {
                    ResourceKey fileDataKey = MovieDataDef::CreateMovieFileKey(fileName.ToCStr(), modifyTime,
                                                                               pfileOpener, pimageCreator);
                    pres = pls->GetLib()->GetResource(fileDataKey);
                }
                bool loaded = pres != 0;
                if (pres)
                    pres->Release();
                return loaded;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_LoaderImpl_IsMovieLoaded

// @f4 0x14212e3c0  Scaleform/gfx/GFx_LoaderImpl.cpp:1582
namespace ns_Scaleform_GFx_LoaderImpl_IsProtocolImage {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_LoaderImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14212e3c0
namespace Scaleform {
typedef size_t              UPInt;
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
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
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
}
namespace Scaleform {
inline int __cdecl SFstrcmp(const char* dest, const char* src)
{
    return strcmp(dest, src);
}
inline int __cdecl SFtolower(int c)
{
    return (c >= 'A' && c <= 'Z') ? c - 'A' + 'a' : c;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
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
    ~String()
    {
        GetData()->Release();
    }
    operator const char*() const        { return GetData()->Data; }
    UPInt       GetLength() const;
    String   Substring(UPInt start, UPInt end) const;
    String   ToLower() const;
    bool        operator == (const char* str) const
    {
        return SFstrcmp(GetData()->Data, str) == 0;
    }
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
namespace Scaleform { namespace GFx {
class FileTypeConstants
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
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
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
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
public:
    static bool IsProtocolImage(const String& url, bool *bilinear = 0, bool* sync = 0);
};
}}
namespace Scaleform { namespace GFx {
bool LoaderImpl::IsProtocolImage(const String& url, bool *bilinear, bool* sync)
{
    if (url.GetLength() > 6)
    {
        int firstChar = SFtolower(url[0]);
        if (firstChar == 'i' || firstChar == 's')
        {
            int idx = 0;
            if (firstChar == 's')
                idx = 1;
            String urlLowerCase = url.ToLower();
            if (urlLowerCase.Substring(0+idx, 6+idx) == "img://")
            {
                if (bilinear)
                    *bilinear = true;
                if (sync)
                    *sync = (idx != 0);
                return true;
            }
            if (urlLowerCase.Substring(0+idx, 8+idx) == "imgps://")
            {
                if (bilinear)
                    *bilinear = false;
                if (sync)
                    *sync = (idx != 0);
                return true;
            }
        }
    }
    return false;
}
}}
}   // namespace ns_Scaleform_GFx_LoaderImpl_IsProtocolImage

// @f4 0x14212e5d0  Scaleform/gfx/GFx_LoaderImpl.cpp:1449
namespace ns_Scaleform_GFx_LoaderImpl_LoadBuiltinImage {
namespace Scaleform {

class MemoryHeap;

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();

    volatile int RefCount;
};

// A reference-holding pointer.
template <class C>
class Ptr {
public:
    Ptr(const Ptr& src) : pObject(src.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }

    C* pObject;
};

class File {
public:
    virtual ~File();
    virtual const char* GetFilePath();
};

class Log {
public:
    void LogMessage(const char* pfmt, ...);
    void LogError(const char* pfmt, ...);
};

namespace Render {

class ImageSource;
class TextureManager;
class ImageUpdateSync;

enum ImageFileFormat { ImageFile_Unopened, ImageFile_Unknown };

// The arguments of image creation.
struct ImageCreateArgs {
    ImageCreateArgs() : Format(0), pHeap(0), pManager(0), pUpdateSync(0), Use(0) {}

    int Format;
    MemoryHeap* pHeap;
    TextureManager* pManager;
    ImageUpdateSync* pUpdateSync;
    unsigned Use;
};

class ImageFileReader {
public:
    virtual ~ImageFileReader();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual ImageSource* ReadImageSource(File* file, const ImageCreateArgs& args);
};

class ImageFileHandlerRegistry {
public:
    ImageFileReader* GetReader(ImageFileFormat format);

    void* readers[4];
};

} // namespace Render

namespace GFx {

class State : public RefCountVImpl {
public:
    int SType;
};

class ImageFileHandlerRegistry : public State, public Render::ImageFileHandlerRegistry {};

namespace FileTypeConstants {
enum FileFormatType { File_Unopened, File_Unknown };
}

class Resource {
public:
    enum ResourceUse { Use_None };
};

class LoadStates {
public:
    void* vtable;
    int RefCount;
    void* pBindStates;
    void* pLog;
    void* pParseControl;
    void* pProgressHandler;
    void* pTaskManager;
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
};

class LoaderImpl {
public:
    static Render::ImageFileFormat FileFormat2RenderImageFile(FileTypeConstants::FileFormatType format);
    static Render::ImageSource* LoadBuiltinImage(File* pfile, FileTypeConstants::FileFormatType format, Resource::ResourceUse use,
                                                 LoadStates* pls, Log* plog, MemoryHeap* pimageHeap);
};

} // namespace GFx
} // namespace Scaleform

// Error messages: no reader for the file's format, and no image file handler registry installed.
extern const char str_Can_t_load_image_s_appropriate_reader_is[];
extern const char str_Image_file_handler_registry_is_not_insta[];

namespace Scaleform {
namespace GFx {

// Loads an image file of a built-in format through the installed image file readers.  src: PC_PDB_2019 0x14212e5d0
Render::ImageSource* LoaderImpl::LoadBuiltinImage(File* pfile, FileTypeConstants::FileFormatType format, Resource::ResourceUse use,
                                                  LoadStates* pls, Log* plog, MemoryHeap* pimageHeap)
{
    Render::ImageSource* pimageSource = 0;
    const char* pfilePath = pfile->GetFilePath();
    Render::ImageFileFormat ff = FileFormat2RenderImageFile(format);
    if (ff == Render::ImageFile_Unknown) {
        if (plog)
            plog->LogMessage("Default image loader failed to load '%s'", pfilePath);
        return 0;
    }
    Ptr<ImageFileHandlerRegistry> pregistry = pls->pImageFileHandlerRegistry;
    if (pregistry) {
        Render::ImageFileReader* preader = pregistry->GetReader(ff);
        if (!preader) {
            if (plog)
                plog->LogError(str_Can_t_load_image_s_appropriate_reader_is, pfilePath);
        } else {
            Render::ImageCreateArgs args;
            args.pHeap = pimageHeap;
            pimageSource = preader->ReadImageSource(pfile, args);
        }
    } else if (plog) {
        plog->LogError(str_Image_file_handler_registry_is_not_insta);
    }
    return pimageSource;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_LoaderImpl_LoadBuiltinImage

// @f4 0x14212f2c0  Scaleform/gfx/GFx_LoaderImpl.cpp:539
namespace ns_Scaleform_GFx_LoaderImpl_RegisterLoadProcess {
// src: PC_PDB_2019 0x14212f2c0
// Scaleform::GFx::LoaderImpl::RegisterLoadProcess
// ?RegisterLoadProcess@LoaderImpl@GFx@Scaleform@@QEAAXPEAVLoaderTask@23@@Z

struct LoadProcessNode
{
    LoadProcessNode* next;   // +0
    LoadProcessNode* prev;   // +8
};  // size 0x10 (list sentinel); allocated nodes are 0x18 with ptask at +0x10

struct LoadProcessNodeFull
{
    LoadProcessNode links;   // +0
    void* ptask;             // +0x10
};  // size 0x18

struct CritGuard {
    CRITICAL_SECTION* p;
    CritGuard(CRITICAL_SECTION* p): p(p) { EnterCriticalSection(p); }
    ~CritGuard() { LeaveCriticalSection(p); }
};
struct AllocVTable
{
    void* pad[10];
    void* (*allocate)(void* alloc, size_t size, unsigned int flags);
};
struct Allocator
{
    AllocVTable* vtbl;
};
extern "C" { extern Allocator* Scaleform_Memory_pGlobalHeap; }

namespace Scaleform { namespace GFx {

class LoaderTask;

class LoaderImpl
{
public:
    void RegisterLoadProcess(LoaderTask* ptask);

private:
    char pad0[0x30];
    LoadProcessNode LoadProcesses;      // +0x30
    CRITICAL_SECTION LoadProcessesLock; // +0x40
};

void LoaderImpl::RegisterLoadProcess(LoaderTask* ptask)
{
    CritGuard guard(&LoadProcessesLock);

    Allocator* alloc = Scaleform_Memory_pGlobalHeap;
    LoadProcessNodeFull* raw = (LoadProcessNodeFull*)alloc->vtbl->allocate(alloc, 0x18, 0);
    LoadProcessNodeFull* node = raw;
    if (raw)
        raw->ptask = ptask;
    else
        node = 0;

    LoadProcessNode* head = &LoadProcesses;
    node->links.next = head->next;
    node->links.prev = head;
    head->next->prev = &node->links;
    head->next = &node->links;

}

} } // namespace Scaleform::GFx
}   // namespace ns_Scaleform_GFx_LoaderImpl_RegisterLoadProcess

// @f4 0x14212f8e0  Scaleform/gfx/GFx_LoaderImpl.cpp:547
namespace ns_Scaleform_GFx_LoaderImpl_UnRegisterLoadProcess {
typedef struct _CRITICAL_SECTION_X { void* opaque[5]; } CRITICAL_SECTION_X;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_X*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_X*);

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

namespace Scaleform {

class Lock
{
public:
    class Locker
    {
    public:
        Locker(Lock* l) : pLock(l) { EnterCriticalSection(&l->cs); }
        ~Locker() { LeaveCriticalSection(&pLock->cs); }
        Lock* pLock;
    };
    CRITICAL_SECTION_X cs;
};

namespace GFx {

class LoaderTask;

struct LoadProcessList
{
    struct LoadProcessNode* pPrev;
    struct LoadProcessNode* pNext;
};

struct LoadProcessNode : LoadProcessList
{
    LoaderTask* pTask;
};

class LoaderImpl
{
public:
    void UnRegisterLoadProcess(LoaderTask* ptask);

    char pad[0x30];
    LoadProcessList LoadProcesses;      // 0x30 (root)
    Lock LoadProcessesLock;             // 0x40
};

// src: PC_PDB_2019 0x14212f8e0
void LoaderImpl::UnRegisterLoadProcess(LoaderTask* ptask)
{
    Lock::Locker locker(&LoadProcessesLock);
    for (LoadProcessNode* n = LoadProcesses.pNext; n != (LoadProcessNode*)&LoadProcesses; n = n->pNext)
    {
        if (n->pTask == ptask)
        {
            n->pPrev->pNext = n->pNext;
            n->pNext->pPrev = n->pPrev;
            GlobalHeap::get().Free(n);
            break;
        }
    }
}

} }
}   // namespace ns_Scaleform_GFx_LoaderImpl_UnRegisterLoadProcess
