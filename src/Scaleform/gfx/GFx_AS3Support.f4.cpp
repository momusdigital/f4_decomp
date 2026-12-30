// Functions of Scaleform/gfx/GFx_AS3Support in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <windows.h>

// @f4 0x1422ed8f0  Scaleform/gfx/GFx_AS3Support.cpp:200
namespace ns_Scaleform_GFx_AS3Support_ctor {
extern void* Scaleform_GFx_AS3Support_vftable;

namespace Scaleform {

// src: PC_PDB_2019
class RefCountImplCore
{
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore() {}

    volatile int RefCount;
};

namespace GFx {

class LoadProcess;
struct TagInfo;

// src: PC_PDB_2019 0x1421369a0
bool RegisterTagLoader(unsigned tagType, void (*loader)(LoadProcess*, const TagInfo&));

namespace AS3 {
// src: PC_PDB_2019 0x1422eed60
void SymbolClassLoader(LoadProcess* p, const TagInfo& tag);
// src: PC_PDB_2019 0x1422ee9b0
void DoAbcLoader(LoadProcess* p, const TagInfo& tag);
}

// Support state shared by the script back ends; the state type lives after the count.
// src: PC_PDB_2019
class ASSupport : public RefCountImplCore
{
public:
    int SType;
};

// src: PC_PDB_2019
class AS3Support : public ASSupport
{
public:
    AS3Support();
};

// src: PC_PDB_2019 0x1422ed8f0
AS3Support::AS3Support()
{
    SType = 0x27;
    *reinterpret_cast<void**>(this) = &Scaleform_GFx_AS3Support_vftable;
    RegisterTagLoader(76, AS3::SymbolClassLoader);
    RegisterTagLoader(82, AS3::DoAbcLoader);
}

}
}
}   // namespace ns_Scaleform_GFx_AS3Support_ctor

// @f4 0x1422ed980  Scaleform/gfx/as3/as3_abcdatabuffer.h:53
namespace ns_Scaleform_GFx_AS3_AbcDataBuffer_ctor {
extern void* Scaleform_GFx_AS3_AbcDataBuffer_vftable[];
void Scaleform_String_ctor_SF_String(void*, void*, int, int);
void Scaleform_StringLH_ctor_SF_String(void*);

namespace Scaleform {
class RefCountImplCore {
public:
    volatile int RefCount;
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};
}

struct Object_2ed980 : public Scaleform::RefCountImplCore
{
    unsigned char m10;
    uint8_t pad11[0x7];
    int m18;
    unsigned char m1c;
    uint8_t pad1d[0x3];
    unsigned char m20;
    Object_2ed980(void* apArg2, int apArg3, int apArg4);
};
Object_2ed980::Object_2ed980(void* name, int flags, int dataSize)
{
        *(void***)this = Scaleform_GFx_AS3_AbcDataBuffer_vftable;
        Scaleform_String_ctor_SF_String(&m10, name, flags, dataSize);
        m18 = dataSize;
        m1c = (unsigned char)flags;
        Scaleform_StringLH_ctor_SF_String(&m20);
}
}   // namespace ns_Scaleform_GFx_AS3_AbcDataBuffer_ctor

// @f4 0x1422ee3c0  Scaleform/gfx/GFx_AS3Support.cpp:273
namespace ns_Scaleform_GFx_AS3Support_CreateCharacterInstance {
namespace Scaleform {
namespace GFx {
class ASMovieRootBase;
class InteractiveObject;
class MovieDefImpl;
class ResourceId {
public:
  unsigned id;
  ResourceId(const ResourceId &other) : id(other.id) {}
};
struct DefinitionMethods {
  void *resourceMethods[4];
  unsigned (*getType)(const void *);
};
class CharacterDef {
public:
  DefinitionMethods *methods;
};
struct CharacterCreateInfo {
  CharacterDef *definition;
  MovieDefImpl *binding;
};
struct Heap;
struct HeapMethods {
  void *heapMethods[10];
  void *(*alloc)(Heap *, unsigned __int64, const void *);
};
struct Heap {
  HeapMethods *methods;
  void *allocate(unsigned size) { return methods->alloc(this, size, 0); }
};
struct Movie {
  char state[0x18];
  ASMovieRootBase *root;
  char movieState[0x20];
  Heap *heap;
};
class TimelineDef : public CharacterDef {};
class Sprite {
public:
  Sprite(TimelineDef *, MovieDefImpl *, ASMovieRootBase *, InteractiveObject *,
         ResourceId, bool);
  char displayData[320];
};
class ButtonDef : public CharacterDef {};
class Button {
public:
  Button(ButtonDef *, MovieDefImpl *, ASMovieRootBase *, InteractiveObject *,
         ResourceId);
  char displayData[368];
};
struct TextFieldDef : public CharacterDef {};
class TextField {
public:
  TextField(TextFieldDef *, MovieDefImpl *, ASMovieRootBase *,
            InteractiveObject *, ResourceId);
  char displayData[328];
};
class StaticTextDef : public CharacterDef {};
class StaticTextCharacter {
public:
  StaticTextCharacter(StaticTextDef *, MovieDefImpl *, ASMovieRootBase *,
                      InteractiveObject *, ResourceId);
  char displayData[384];
};
namespace AS3 {
class ShapeObject {
public:
  ShapeObject(CharacterDef *, ASMovieRootBase *, InteractiveObject *,
              ResourceId);
  char displayData[216];
};
class AvmBitmap {
public:
  AvmBitmap(ASMovieRootBase *, const CharacterCreateInfo &, InteractiveObject *,
            ResourceId);
  char displayData[216];
};
class AvmMovieClip {
public:
  explicit AvmMovieClip(Sprite *);
  char scriptData[112];
};
class AvmSprite {
public:
  explicit AvmSprite(Sprite *);
  char scriptData[112];
};
class AvmButton {
public:
  explicit AvmButton(Button *);
  char scriptData[80];
};
class AvmTextField {
public:
  explicit AvmTextField(TextField *);
  char scriptData[80];
};
class AvmStaticText {
public:
  explicit AvmStaticText(StaticTextCharacter *);
  char scriptData[56];
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;
void *Scaleform_GFx_AS3Support_CreateCharacterInstance(void *, Movie *proot, const CharacterCreateInfo &ccinfo,
                    InteractiveObject *pparent, ResourceId rid, int type) {
  if (!type)
    type = ccinfo.definition->methods->getType(ccinfo.definition);
  switch (type) {
  case 1:
    return new (proot->heap->allocate(sizeof(ShapeObject)))
        ShapeObject(ccinfo.definition, proot->root, pparent, rid);
  case 3: {
    char *storage = static_cast<char *>(
        proot->heap->allocate(sizeof(Sprite) + sizeof(AvmMovieClip)));
    Sprite *display =
        new (storage) Sprite(static_cast<TimelineDef *>(ccinfo.definition),
                             ccinfo.binding, proot->root, pparent, rid, false);
    new (storage + sizeof(Sprite)) AvmMovieClip(display);
    return display;
  }
  case 9: {
    char *storage = static_cast<char *>(
        proot->heap->allocate(sizeof(Sprite) + sizeof(AvmSprite)));
    Sprite *display =
        new (storage) Sprite(static_cast<TimelineDef *>(ccinfo.definition),
                             ccinfo.binding, proot->root, pparent, rid, false);
    new (storage + sizeof(Sprite)) AvmSprite(display);
    return display;
  }
  case 6: {
    char *storage = static_cast<char *>(
        proot->heap->allocate(sizeof(Button) + sizeof(AvmButton)));
    Button *display =
        new (storage) Button(static_cast<ButtonDef *>(ccinfo.definition),
                             ccinfo.binding, proot->root, pparent, rid);
    new (storage + sizeof(Button)) AvmButton(display);
    return display;
  }
  case 4: {
    char *storage = static_cast<char *>(
        proot->heap->allocate(sizeof(TextField) + sizeof(AvmTextField)));
    TextField *display =
        new (storage) TextField(static_cast<TextFieldDef *>(ccinfo.definition),
                                ccinfo.binding, proot->root, pparent, rid);
    new (storage + sizeof(TextField)) AvmTextField(display);
    return display;
  }
  case 5: {
    char *storage = static_cast<char *>(proot->heap->allocate(
        sizeof(StaticTextCharacter) + sizeof(AvmStaticText)));
    StaticTextCharacter *display = new (storage)
        StaticTextCharacter(static_cast<StaticTextDef *>(ccinfo.definition),
                            ccinfo.binding, proot->root, pparent, rid);
    new (storage + sizeof(StaticTextCharacter)) AvmStaticText(display);
    return display;
  }
  case 8:
    return new (proot->heap->allocate(sizeof(AvmBitmap)))
        AvmBitmap(proot->root, ccinfo, pparent, rid);
  default:
    return 0;
  }
}
}   // namespace ns_Scaleform_GFx_AS3Support_CreateCharacterInstance

// @f4 0x1422ee730  Scaleform/gfx/GFx_AS3Support.cpp:229
namespace ns_Scaleform_GFx_AS3Support_CreateMemoryContext {
namespace Scaleform {
class MemoryHeap;
// src: Scaleform Kernel/SF_RefCount.h (RefCountImplCore: vtable, then `volatile int RefCount`, starting at 1). The
// game's Scaleform constructors keep the RefCountImplCore vtable store before the count store (kept copies
// 0x14205dd20 ASRefCountCollector, 0x1421ab1e0 ASStringManager), which only the volatile count reproduces.
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
    RefCountImplCore() : RefCount(1) {}
    // SF_HEAP_NEW(heap): the object is allocated on the given heap
    static void* operator new(size_t sz, MemoryHeap* pheap);
    static void operator delete(void*, MemoryHeap*) {}
    volatile int RefCount;
};
class RefCountVImpl : public RefCountImplCore { public: void Release(); };
class MemoryHeap {
public:
    struct HeapDesc {
        unsigned Flags, MinAlign;
        size_t Granularity, Reserve, Threshold, LimitBeforeCollection, Limit, HeapId;
        void* Arena;
    };
    struct LimitHandler {
        virtual bool OnExceedLimit(MemoryHeap*, size_t) = 0;
        virtual void OnFreeSegment(MemoryHeap*, size_t) = 0;
        unsigned UserDebugFlags;
        LimitHandler() : UserDebugFlags(0) {}
    };
    virtual ~MemoryHeap();
    virtual void AddRef();
    virtual void Release();
    virtual void SetTracer(void*);
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void SetLimitHandler(LimitHandler*);
    virtual void SetLimit(size_t);
    virtual size_t GetLimit();
    virtual void SetHeapId(size_t);
    virtual size_t GetHeapId();
    virtual void* Alloc(size_t, const void*);
    void AssignToCurrentThread();
    void ReleaseOnFree(void*);
};
// src: Scaleform Kernel/SF_RefCount.h (Ptr<C>: assigning an object reference takes it over without AddRef)
template <class C>
class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr& operator=(C& robj)
    {
        if (pObject)
            pObject->Release();
        pObject = &robj;
        return *this;
    }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }

    C* pObject;
};
namespace GFx {
struct MemoryParams {
    MemoryHeap::HeapDesc Desc;
    float HeapLimitMultiplier;
    unsigned MaxCollectionRoots, FramesBetweenCollections, InitialDynamicLimit;
    unsigned RunsToUpgradeGen, RunsToCollectYoung, RunsToCollectOld;
};
// src: map name (ASStringManager constructor 0x1421ab1e0); 0xa0 bytes, members not modelled
class ASStringManager : public RefCountVImpl { public: ASStringManager(MemoryHeap*); char unk010[0xa0 - 0x10]; };
class MemoryContext : public RefCountVImpl {};
namespace AS3 {
// src: map names (ASRefCountCollector constructor 0x14205dd20, SetParams 0x1420d0f80); 0xe8 bytes, members not modelled
class ASRefCountCollector : public RefCountVImpl {
public:
    ASRefCountCollector();
    void SetParams(unsigned, unsigned, unsigned, unsigned, unsigned);
    char unk010[0xe8 - 0x10];
};
class MemoryContextImpl : public MemoryContext {
public:
    // src: map names (MemoryContextImpl::HeapLimit: OnExceedLimit 0x1420bb3c0, OnFreeSegment 0x1420bbbb0)
    class HeapLimit : public MemoryHeap::LimitHandler {
    public:
        virtual bool OnExceedLimit(MemoryHeap*, size_t);
        virtual void OnFreeSegment(MemoryHeap*, size_t);
        MemoryContextImpl* Context;
        size_t UserLevelLimit, LastCollectionFootprint, CurrentLimit;
        float HeapLimitMultiplier;
        HeapLimit() : UserLevelLimit(0),
            LastCollectionFootprint(0), CurrentLimit(0), HeapLimitMultiplier(0.25f) {}
    };
    virtual ~MemoryContextImpl();
    MemoryHeap* Heap;
    Ptr<ASStringManager> StringManager;
    Ptr<ASRefCountCollector> Collector;
    Ptr<RefCountVImpl> TextAllocator;
    HeapLimit Limiter;
    MemoryContextImpl() : Heap(0) { Limiter.Context = this; }
};
}
struct AS3Support {
    virtual MemoryContext* CreateMemoryContext(const char*, const MemoryParams&, bool);
};
}
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap
inline void* Scaleform::RefCountImplCore::operator new(size_t sz, MemoryHeap* pheap) { return pheap->Alloc(sz, 0); }
namespace Scaleform { namespace GFx {
// src: PC_PDB_2019 0x1422ee730
MemoryContext* AS3Support::CreateMemoryContext(const char* heapName, const MemoryParams& memParams, bool debugHeap)
{
    MemoryHeap::HeapDesc desc = memParams.Desc;
    desc.Flags |= (debugHeap ? 0x1000 : 0) | 3;
    desc.HeapId = 3;
    desc.Limit = memParams.InitialDynamicLimit == 0xffffffff ? 0x20000 : memParams.InitialDynamicLimit;
    MemoryHeap* heap = Scaleform_Memory_pGlobalHeap->CreateHeap(heapName, desc);
    heap->AssignToCurrentThread();
    AS3::MemoryContextImpl* context = new (heap) AS3::MemoryContextImpl;
    context->Heap = heap;
    context->Collector = *new (heap) AS3::ASRefCountCollector;
    context->Collector->SetParams(memParams.FramesBetweenCollections, memParams.MaxCollectionRoots,
        memParams.RunsToUpgradeGen, memParams.RunsToCollectYoung, memParams.RunsToCollectOld);
    context->StringManager = *new (heap) ASStringManager(heap);
    context->Limiter.UserLevelLimit = memParams.Desc.Limit;
    context->Limiter.HeapLimitMultiplier = memParams.HeapLimitMultiplier;
    heap->SetLimitHandler(&context->Limiter);
    heap->ReleaseOnFree(context);
    return context;
}
}}
}   // namespace ns_Scaleform_GFx_AS3Support_CreateMemoryContext

// @f4 0x1422eec10  Scaleform/gfx/GFx_AS3Support.cpp:56
namespace ns_Scaleform_GFx_AS3_DoAbc_Execute {
void Scaleform_RefCountImpl_Release(void* object) throw();
extern const char str_Can_t_execute_ABC_from_s[];

namespace Scaleform {

template <class T>
class Ptr
{
public:
    T* pObject;
    ~Ptr() { if (pObject) Scaleform_RefCountImpl_Release(pObject); }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

class Log
{
public:
    void LogError(const char* fmt, ...);
};

namespace GFx {

class StateBag
{
public:
    Ptr<Log> GetLog() const;
};

class NamedObject
{
public:
    virtual void Dummy0(); virtual void Dummy1(); virtual void Dummy2(); virtual void Dummy3();
    virtual void Dummy4(); virtual void Dummy5(); virtual void Dummy6(); virtual void Dummy7();
    virtual void Dummy8(); virtual void Dummy9(); virtual void Dummy10(); virtual void Dummy11();
    virtual const char* GetName();                  // 0x60
};

class DisplayObjContainer
{
public:
    virtual void Dummy0(); virtual void Dummy1(); virtual void Dummy2(); virtual void Dummy3();
    virtual void Dummy4(); virtual void Dummy5(); virtual void Dummy6(); virtual void Dummy7();
    virtual void Dummy8(); virtual void Dummy9(); virtual void Dummy10(); virtual void Dummy11();
    virtual void Dummy12(); virtual void Dummy13(); virtual void Dummy14(); virtual void Dummy15();
    virtual void Dummy16(); virtual void Dummy17(); virtual void Dummy18(); virtual void Dummy19();
    virtual void Dummy20(); virtual void Dummy21(); virtual void Dummy22(); virtual void Dummy23();
    virtual void Dummy24(); virtual void Dummy25(); virtual void Dummy26(); virtual void Dummy27();
    virtual void Dummy28(); virtual void Dummy29(); virtual void Dummy30(); virtual void Dummy31();
    virtual void Dummy32(); virtual void Dummy33(); virtual void Dummy34(); virtual void Dummy35();
    virtual void Dummy36(); virtual void Dummy37(); virtual void Dummy38(); virtual void Dummy39();
    virtual void Dummy40(); virtual void Dummy41(); virtual void Dummy42(); virtual void Dummy43();
    virtual void Dummy44(); virtual void Dummy45(); virtual void Dummy46(); virtual void Dummy47();
    virtual void Dummy48(); virtual void Dummy49(); virtual void Dummy50(); virtual void Dummy51();
    virtual void Dummy52(); virtual void Dummy53(); virtual void Dummy54(); virtual void Dummy55();
    virtual void Dummy56(); virtual void Dummy57(); virtual void Dummy58(); virtual void Dummy59();
    virtual void Dummy60(); virtual void Dummy61(); virtual void Dummy62(); virtual void Dummy63();
    virtual void Dummy64(); virtual void Dummy65();
    virtual NamedObject* GetCharacterDef();         // 0x210

    char pad08[0x65];
    uint8_t AvmObjOffset;                           // 0x6d
};

struct MovieImplHolder
{
    char pad00[0x10];
    char* pMovie;                                   // 0x10
};

struct RootHolder
{
    char pad00[0x20];
    MovieImplHolder* pHolder;                       // 0x20
};

namespace AS3 {

class AbcDataBuffer;
class MovieRoot
{
public:
    bool ExecuteAbc(AbcDataBuffer* abc, DisplayObjContainer* container);
};

class AvmDisplayObj
{
public:
    MovieRoot* GetAS3Root() const;

    char pad00[0x18];
    RootHolder* pDispObj;                           // 0x18
};

class ExecuteTag
{
public:
    virtual void Dummy0();
};

// src: PC_PDB_2019 0x1422eec10
class DoAbc : public ExecuteTag
{
public:
    virtual void Execute(DisplayObjContainer* m);

    AbcDataBuffer* pAbc;                            // 8
};

void DoAbc::Execute(DisplayObjContainer* m)
{
    AvmDisplayObj* avm = (AvmDisplayObj*)((uint32_t*)m + m->AvmObjOffset);
    AbcDataBuffer* abc = pAbc;
    if (!avm->GetAS3Root()->ExecuteAbc(abc, m))
    {
        Log* log = ((StateBag*)(avm->pDispObj->pHolder->pMovie + 0x10))->GetLog();
        if (log)
        {
            NamedObject* obj = m->GetCharacterDef();
            ((StateBag*)(avm->pDispObj->pHolder->pMovie + 0x10))->GetLog()->LogError(str_Can_t_execute_ABC_from_s, obj->GetName());
        }
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_DoAbc_Execute

// @f4 0x1422eed60  Scaleform/gfx/GFx_AS3Support.cpp:93
namespace ns_Scaleform_GFx_AS3_SymbolClassLoader {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_AS3Support.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422eed60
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
    static MemoryHeap*  __stdcall GetGlobalHeap()                 ;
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
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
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
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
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
    const char* ToCStr() const          { return GetData()->Data; }
};
class StringDH : public String
{
    MemoryHeap* pHeap;
public:
    StringDH(MemoryHeap* pheap = Memory::GetGlobalHeap());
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
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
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
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
class FileConstants
{
};
class File : public RefCountBase<File, Stat_Default_Mem>, public FileConstants
{
};
}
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
    inline explicit ResourceId(UInt32 resId)                  { Id = resId; }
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
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
public:
    void        Release();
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
};
class TimelineIODef : public TimelineDef
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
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
public:
    virtual ~LogBase () ;
public:
    inline void LogError(const char* pfmt, ...) const ;
    inline void LogParse(const char* pfmt, ...) const ;
};
}}
namespace Scaleform {
namespace GFx {
struct TagInfo
{
};
class Stream : public LogBase<Stream>
{
public:
    void            Align()  { UnusedBits = 0; }
    inline UInt16  ReadU16();
    bool            ReadString(String* pstr);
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
    inline bool  EnsureBufferSize(int size);
    bool            PopulateBuffer(int size);
};
bool    Stream::EnsureBufferSize(int size)
{
    Align();
    if (((int)DataSize-(int)Pos) < size)
        return PopulateBuffer(size);
    return true;
}
UInt16      Stream::ReadU16()
{
    EnsureBufferSize(sizeof(UInt16));
    UInt16 val = (UInt16(pBuffer[Pos])) | (UInt16(pBuffer[Pos+1]<<8));
    Pos += sizeof(UInt16);
    return val;
}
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
    UInt32              FileLength;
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
class MovieDef : public Resource, public StateBag
{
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
        void                ExportResource(const String& symbol, ResourceId rid, const ResourceHandle &hres);
        bool                GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const;
    };
};
class MovieDefImpl : public MovieDef
{
public:
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        friend class MovieBindProcess;
    };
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
    inline  Stream* GetStream()          { return !pAltStream ? &ProcessInfo.Stream : pAltStream; }
    MemoryHeap*     GetLoadHeap() const             { return pLoadData->GetHeap(); }
    void                ExportResource(const String& symbol, ResourceId rid, const ResourceHandle &hres)
    {
        pLoadData->ExportResource(symbol, rid, hres);
    }
    inline bool         GetResourceHandle(ResourceHandle* phandle, ResourceId rid) const
    {
        return pLoadData->GetResourceHandle(phandle, rid);
    }
};
}}
namespace Scaleform { namespace GFx {
namespace AS3
{
void    __stdcall SymbolClassLoader(LoadProcess* p, const TagInfo& tagInfo)
{
    (tagInfo);
    Stream* pin     = p->GetStream();
    unsigned numOfRecs  = pin->ReadU16();
    p->LogParse("  SymbolClassLoader: num = %d\n", numOfRecs);
    for (unsigned i = 0; i < numOfRecs; ++i)
    {
        UInt16      id = pin->ReadU16();
        StringDH    name(p->GetLoadHeap());
        pin->ReadString(&name);
        p->LogParse("       id = %d, symbol = '%s'\n", id, name.ToCStr());
        ResourceId     rid(id);
        ResourceHandle hres;
        if (id == 0 || p->GetResourceHandle(&hres, rid))
        {
            p->ExportResource(name, rid, hres);
        }
        else
        {
            p->LogError("SymbolClassLoader can't find Resource with id = %d, name = '%s'",
                        id, name.ToCStr());
        }
    }
}
}
}}
}   // namespace ns_Scaleform_GFx_AS3_SymbolClassLoader
