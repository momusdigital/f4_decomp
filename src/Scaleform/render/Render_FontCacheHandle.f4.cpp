// Functions of Scaleform/render/Render_FontCacheHandle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <windows.h>

// @f4 0x142423890  Scaleform/render/Render_FontCacheHandle.cpp:53
namespace ns_Scaleform_Render_FontCacheHandleManager_DestroyAllFonts {
namespace Scaleform {
class MemoryHeap;
}
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
class RefCountImpl;
extern "C" void Scaleform_RefCountImpl_Release(RefCountImpl* object);

class MemoryHeap {
    struct HeapVTable {
        void* beforeFree[12];
        void (*Free)(MemoryHeap*, void*);
    };
    const HeapVTable* methods;

public:
    void Free(void* storage) { methods->Free(this, storage); }
};

namespace Render {
class FontCacheHandleManager;

struct ListLink {
    ListLink* prev;
    ListLink* next;

    void Clear()
    {
        prev = this;
        next = this;
    }
};

class FontCacheHandle;

struct Font {
    unsigned char fontState[0x28];
    void* volatile handleManager;
    FontCacheHandle* handle;
};

class FontCacheHandle : public ListLink {
public:
    FontCacheHandleManager* manager;
    Font* font;

    void DetachFont()
    {
        font->handle = 0;
        void* manager = InterlockedExchangePointer(&font->handleManager, 0);
        if (manager)
            Scaleform_RefCountImpl_Release(static_cast<RefCountImpl*>(manager));
        font = 0;
    }
};

class GlyphCache {
public:
    void CleanUpFont(FontCacheHandle* fontHandle);
    void MergeCacheSlots();
};

class Lock {
    CRITICAL_SECTION section;

public:
    class Locker {
        Lock* lock;

    public:
        explicit Locker(Lock* lock) : lock(lock) { EnterCriticalSection(&lock->section); }
        ~Locker() { LeaveCriticalSection(&lock->section); }
    };
};

class FontCacheHandleManager {
    unsigned char refCountState[0x10];
    Lock lock;
    ListLink fonts;
    ListLink killList;
    MemoryHeap* heap;
    GlyphCache* glyphCache;

    enum FontListType { RegisteredFonts, KilledFonts };
    void destroyFontList_NTS(FontListType type);

public:
    void DestroyAllFonts();
};

inline void FontCacheHandleManager::destroyFontList_NTS(FontListType type)
{
    ListLink& list = type == KilledFonts ? killList : fonts;
    ListLink* link = list.next;
    if (link != &list) {
        bool cleaned = false;
        do {
            FontCacheHandle* handle = static_cast<FontCacheHandle*>(link);
            ListLink* next = handle->next;
            if (type == RegisteredFonts) {
                handle->DetachFont();
            } else if (glyphCache) {
                glyphCache->CleanUpFont(handle);
                cleaned = true;
            }
            Scaleform_Memory_pGlobalHeap->Free(handle);
            link = next;
        } while (link != &list);
        list.Clear();
        if (cleaned)
            glyphCache->MergeCacheSlots();
    }
}

// src: reasoned; drains the kill list, then disconnects and frees registered handles under the lock.
void FontCacheHandleManager::DestroyAllFonts()
{
    Lock::Locker guard(&lock);
    destroyFontList_NTS(KilledFonts);
    destroyFontList_NTS(RegisteredFonts);
}
}
}
}   // namespace ns_Scaleform_Render_FontCacheHandleManager_DestroyAllFonts

// @f4 0x142423a00  Scaleform/render/Render_FontCacheHandle.cpp:45
namespace ns_Scaleform_Render_FontCacheHandleManager_ProcessKillList {
// src: Scaleform GFx 4.3.28, Src/Render/Render_FontCacheHandle.cpp, FontCacheHandleManager::ProcessKillList
// src: PC_PDB_2019 0x142423a00
// Scaleform GFx is copyright Autodesk and used under the library's licence; see its LICENSE.

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

namespace Scaleform {

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker {
    public:
        Lock* pLock;
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

template<class T> struct ListNode {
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

    void Clear()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }

    const ValueType* GetFirst() const { return Root.pNext; }
          ValueType* GetFirst()       { return Root.pNext; }

    bool IsEmpty()                   const { return Root.pVoidNext == (const T*)(const B*)&Root; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }

    static const ValueType* GetNext(const ValueType* p) { return p->pNext; }
    static       ValueType* GetNext(      ValueType* p) { return p->pNext; }

private:
    ListNode<B> Root;
};

}

namespace Scaleform {

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(); virtual void v11();
    virtual void Free(void* ptr);
};

}

namespace Scaleform { namespace Render {

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

class FontCacheHandle;

class GlyphCache
{
public:
    void CleanUpFont(FontCacheHandle* font);
    void MergeCacheSlots();
};

class FontCacheHandle : public ListNode<FontCacheHandle>
{
public:
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefBase
{
public:
    virtual ~RefBase() {}
    int RefCount;
};

class FontCacheHandleManager : public RefBase
{
public:

    void ProcessKillList();

private:
    enum FontListType
    {
        Font_LiveList,
        Font_KillList,
        Font_List_Count
    };

    Lock* getLock() { return &FontLock; }

    void destroyFontList_NTS(FontListType type)
    {
        List<FontCacheHandle>& list = Fonts[type];
        if (list.IsEmpty())
            return;

        FontCacheHandle* font = list.GetFirst();

        bool merge = false;
        do {
            FontCacheHandle* temp = font->pNext;

            if (type != Font_KillList)
            {
            }
            else
            {
                if (pCache)
                {
                    pCache->CleanUpFont(font);
                    merge = true;
                }
            }
            delete font;
            font = temp;
        } while(!list.IsNull(font));
        list.Clear();
        if (merge)
            pCache->MergeCacheSlots();
    }

    Lock                    FontLock;
    List<FontCacheHandle>   Fonts[Font_List_Count];
    MemoryHeap*             pRenderHeap;
    GlyphCache*             pCache;
};

void FontCacheHandleManager::ProcessKillList()
{
    Lock::Locker scopeLock(getLock());
    destroyFontList_NTS(Font_KillList);
}

}}
}   // namespace ns_Scaleform_Render_FontCacheHandleManager_ProcessKillList

// @f4 0x142423ad0  Scaleform/render/Render_FontCacheHandle.cpp:121
namespace ns_Scaleform_Render_FontCacheHandleManager_RegisterFont {
// src: Scaleform GFx 4.3.28, Src/Render/Render_FontCacheHandle.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Store_Release (Kernel/SF_Atomic.h:664), Store_Release (Kernel/SF_Atomic.h:719), Value (Kernel/SF_Atomic.h:733), pFontHandle (Render/Render_Font.h:91).
// src: PC_PDB_2019 0x142423ad0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct ReleaseSync {  };
};
struct AtomicOpsRaw_8ByteImpl : public AtomicOpsRawBase
{
    typedef LONG64      T;
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::ReleaseSync O_ReleaseSync;
    inline static void  Store_Release(volatile O_T* p, O_T val)  { O_ReleaseSync sync; (sync); *p = val; }
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<>
struct AtomicOpsRaw<8> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_8ByteImpl>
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
    inline static void  Store_Release(volatile C* p, C val)             { C2T_union u; u.c = val; Ops::Store_Release((PT)p, u.t); }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    volatile T  Value;
    inline operator T() const { return Value; }
    inline void  Store_Release(T val)               { Ops::Store_Release(&Value, val); }
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
public:
    inline T* operator = (T* val)  { this->Store_Release(val); return val; }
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
    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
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
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*) ;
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
class RefCountImpl : public RefCountImplCore
{
public:
     void    AddRef();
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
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
class FontCacheHandleRef
{
    friend class FontCacheHandleManager;
    friend class FontCacheHandle;
    AtomicPtr<FontCacheHandleManager> pManager;
    FontCacheHandle* volatile         pFontHandle;
};
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
    friend class FontCacheHandleManager;
protected:
    float    Ascent;
    float    Descent;
    float    Leading;
    unsigned Flags;
    SInt16   LowerCaseTop, UpperCaseTop;
    FontCacheHandleRef  hRef;
};
}}
namespace Scaleform { namespace Render {
class FontCacheHandleManager : public RefCountBase<FontCacheHandleManager, StatRender_Font_Mem>
{
public:
    FontCacheHandle* RegisterFont(Font* font);
private:
    enum FontListType
    {
        Font_LiveList,
        Font_KillList,
        Font_List_Count
    };
    Lock* getLock() { return &FontLock; }
private:
    Lock                    FontLock;
    List<FontCacheHandle>   Fonts[Font_List_Count];
    MemoryHeap*             pRenderHeap;
};
class FontCacheHandle : public ListNode<FontCacheHandle>, public NewOverrideBase<StatRender_Font_Mem>
{
public:
    FontCacheHandle(FontCacheHandleManager* man, Font* fnt) : pManager(man), pFont(fnt) {}
    FontCacheHandleManager*  pManager;
    Font*                    pFont;
};
}}
namespace Scaleform { namespace Render {
FontCacheHandle* FontCacheHandleManager::RegisterFont(Font* font)
{
    FontCacheHandleRef& handle = font->hRef;
    if (!handle.pManager)
    {
        AddRef();
        handle.pManager = this;
    }
    if (!handle.pFontHandle)
    {
        Lock::Locker scope(getLock());
        handle.pFontHandle = new(pRenderHeap) FontCacheHandle(this, font);
        if (!handle.pFontHandle)
            return 0;
        Fonts[Font_LiveList].PushBack(handle.pFontHandle);
    }
    return handle.pFontHandle;
}
}}
}   // namespace ns_Scaleform_Render_FontCacheHandleManager_RegisterFont
