// Functions of Scaleform/render/Render_Context in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <new>

// @f4 0x14213e300  Scaleform/render/Render_Context.cpp:677
namespace ns_Scaleform_Render_ContextImpl_RTHandle_ctor_Entry {
// EnterCriticalSection / LeaveCriticalSection import slots
extern "C" void(__stdcall* imp_EnterCriticalSection)(CRITICAL_SECTION*);
extern "C" void(__stdcall* imp_LeaveCriticalSection)(CRITICAL_SECTION*);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // stand-in: only the allocation slot (0x50) is reached here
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
        virtual void* Alloc(UPInt size, const void* pinfo);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr<C>& operator=(C& psrc)
        {
            if (pObject)
                pObject->Release();
            pObject = &psrc;
            return *this;
        }

        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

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

        void DoLock() { imp_EnterCriticalSection(&cs); }
        void Unlock() { imp_LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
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
        T* GetRoot() const { return (T*)&Root; }

        void PushBack(T* p)
        {
            p->pPrev = Root.pPrev;
            p->pNext = GetRoot();
            Root.pPrev->pNext = p;
            Root.pPrev = p;
        }

        ListNode<B> Root;
    };

    namespace Render
    {
        class TreeCacheNode;

        namespace ContextImpl
        {
            class Context;
            class EntryChange;
            class EntryData;
            class EntryTable;

            class Entry
            {
            public:
                enum
                {
                    NF_HasRTHandle = 1
                };

                struct PropagateNode
                {
                    void* pPrev;
                    void* pNext;
                };

                Context* GetContext() const;

                void SetHasRTHandle() { pNative = (EntryData*)((UPInt)pNative | NF_HasRTHandle); }

                union
                {
                    Entry* pPrev;
                    EntryChange* pChange;
                };
                union
                {
                    Entry* pNext;
                    UPInt RefCount;
                };
                EntryData* pNative;
                TreeCacheNode* pRenderer;
                Entry* pParent;
                PropagateNode PNode;
            };

            class EntryTable
            {
            public:
                void* unk00;
                void* unk08;
                Context* pContext;
            };

            // stand-in for the entry page header: the table sits at +0x18
            struct EntryPage
            {
                void* unk00;
                void* unk08;
                void* unk10;
                EntryTable* pTable;
            };

            inline Context* Entry::GetContext() const
            {
                return ((EntryPage*)((UPInt)this & ~(UPInt)0xFFF))->pTable->pContext;
            }

            class RTHandle
            {
            public:
                class HandleData : public RefCountVImpl, public ListNode<HandleData>
                {
                public:
                    void* operator new(size_t sz) { return Scaleform_Memory_pGlobalHeap->Alloc(sz, 0); }


                    HandleData(Entry* entry, Context* context);

                    Context* pContext;
                    Entry* pEntry;
                    int State;
                };

                RTHandle(Entry* entry);

                Ptr<HandleData> pData;
            };

            // stand-in: the capture lock holder (refcounted, lock at +0x10)
            class ContextLock
            {
            public:
                virtual ~ContextLock();

                int RefCount;
                Lock LockObject;
            };

            class Context
            {
            public:
                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                void* unk38;
                void* unk40;
                void* unk48;
                void* unk50;
                void* unk58;
                void* unk60;
                void* unk68;
                ContextLock* pCaptureLock;
                void* unk78;
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                void* unkA8;
                void* unkB0;
                List<RTHandle::HandleData> RTHandleList;
            };

            // src: PC_PDB_2019 0x14213e300
            RTHandle::RTHandle(Entry* entry)
            {
                if (!entry)
                    return;

                Context* context = entry->GetContext();
                pData = *new HandleData(entry, context);

                Lock::Locker lock(&context->pCaptureLock->LockObject);
                entry->SetHasRTHandle();
                context->RTHandleList.PushBack(pData.GetPtr());
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_RTHandle_ctor_Entry

// @f4 0x14213e5a0  Scaleform/render/Render_Context.cpp:891
namespace ns_Scaleform_Render_ContextImpl_Context_dtor {
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();

    void Release();

    volatile int RefCount;
};

class Lock
{
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker
    {
    public:
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }

        Lock* pLock;
    };

    _RTL_CRITICAL_SECTION cs;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* operator->() const { return pObject; }

    C* pObject;
};

template <class T>
struct ListNode
{
    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = (T*)(UPInt)-1;
        pNext = (T*)(UPInt)-1;
    }

    T* pPrev;
    T* pNext;
};

template <class T, class B = T>
class List
{
public:
    typedef T ValueType;

    const ValueType* GetFirst() const { return Root.pNext; }
    ValueType* GetFirst() { return Root.pNext; }

    bool IsEmpty() const { return Root.pNext == (const ValueType*)&Root; }
    bool IsNull(const ValueType* p) const { return p == (const ValueType*)&Root; }

    static ValueType* GetNext(ValueType* p) { return p->pNext; }

    void PushBack(ValueType* p)
    {
        p->pPrev = Root.pPrev;
        p->pNext = (ValueType*)&Root;
        Root.pPrev->pNext = p;
        Root.pPrev = p;
    }

    ListNode<B> Root;
};

namespace Render {
namespace ContextImpl {

class Context;

class ContextLock : public RefCountVImpl
{
public:
    Lock LockObject;
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
public:
    virtual ~ContextCaptureNotify();

    Context* pOwnedContext;
};

struct SnapshotPage : public ListNode<SnapshotPage>
{
};

struct EntryPage : public ListNode<EntryPage>
{
    UPInt UseCount;
    void* pFreeEntries;
    SnapshotPage* pSnapshotPage;
};

class Snapshot
{
public:
    MemoryHeap* pHeap;
    Context* pContext;
    UPInt FrameId;
    List<SnapshotPage> SnapshotPages;
};

class EntryTable
{
public:
    Context* pContext;
    MemoryHeap* pHeap;
    List<EntryPage> EntryPages;
    List<EntryPage> FreePages;
    UPInt EntryPageCount;
    UPInt FreeEntryCount;
    void* pFreeEntries;
    void* pFreeEntriesTail;
    UPInt SnapshotPageCount;
    UPInt Reserved;
};

class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
};

struct HandleData : public ListNode<HandleData>
{
};

class Event;

enum SnapshotType
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalized,
    SS_Count
};

class Context
{
public:
    ~Context();

    void Shutdown(bool waitFor);

private:
    void destroySnapshot(Snapshot* p);

public:
    MemoryHeap* pHeap;
    void* CreateThreadId;
    EntryTable Table;
    Ptr<ContextLock> pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify* pRenderer;
    bool MultiThreadedUse;
    bool NextCaptureCalledInFrame;
    volatile bool CaptureCalled;
    volatile bool DIChangesRequired;
    volatile bool ShutdownRequested;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<HandleData> RTHandleList;
    Snapshot* pSnapshots[SS_Count];
    UPInt SnapshotFrameIds[SS_Count];
    UPInt FinalizedFrameId;
};

// src: PC_PDB_2019 0x14213e5a0
Context::~Context()
{
    Shutdown(true);

    destroySnapshot(pSnapshots[SS_Finalized]);
    destroySnapshot(pSnapshots[SS_Displaying]);
    destroySnapshot(pSnapshots[SS_Captured]);

    if (Snapshot* activeSnapshot = pSnapshots[SS_Active])
    {
        // Hand every page's snapshot data back to the active snapshot so it is freed with it.
        List<SnapshotPage>& snapshotPages = activeSnapshot->SnapshotPages;
        EntryPage* page = Table.EntryPages.GetFirst();
        while (!Table.EntryPages.IsNull(page))
        {
            snapshotPages.PushBack(page->pSnapshotPage);
            page = page->pNext;
        }
        destroySnapshot(pSnapshots[SS_Active]);
    }

    // Detach every capture listener still registered with this context.
    while (!CaptureNotifyList.IsEmpty())
    {
        ContextCaptureNotify* notify = CaptureNotifyList.GetFirst();
        Lock::Locker lock(&pCaptureLock->LockObject);
        if (notify->pOwnedContext == this)
        {
            notify->RemoveNode();
            notify->pOwnedContext = 0;
        }
    }
}

}
}
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_dtor

// @f4 0x14213f0f0  Scaleform/render/Render_Context.cpp:1040
namespace ns_Scaleform_Render_ContextImpl_Context_Capture {
// Note: volatile is copied from the library's own declaration: ShutdownRequested (Render/Render_Context.h:841).
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp, Context::Capture
// src: PC_PDB_2019 0x14213f0f0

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

typedef unsigned __int64 UPInt;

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
    T* pPrev;
    T* pNext;
};

template<class T, class B = T> class List {
public:
    ListNode<B> Root;
    T* GetFirst() const { return Root.pNext; }
    T* GetNext(const T* p) const { return p->pNext; }
    bool IsNull(const T* p) const { return (p == (const T*)&Root); }
    void PushBack(T* p)
    {
        p->pPrev = Root.pPrev;
        p->pNext = (T*)&Root;
        Root.pPrev->pNext = p;
        Root.pPrev = p;
    }
};

class MemoryHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* Alloc(unsigned __int64 size, void* info);
};

class GlobalHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* v0a();
    virtual void* v0b();
    virtual void Free(void* p);
};

namespace Render {
namespace ContextImpl {

class Context;
class Entry;
class EntryData;
struct SnapshotPage;
struct EntryPage;
class Snapshot;
class RenderNotify;

}}}

extern Scaleform::GlobalHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render { namespace ContextImpl {

class EntryData {
public:
    virtual void v00();
    virtual void v01();
    virtual void CopyTo(void* pdest) const;
};

class EntryChange;

class Entry {
public:
    EntryChange* pChange;
    UPInt RefCount;
    EntryData* pNative;
    void* pRenderer;
    Entry* pParent;
    void* PNode[2];

    EntryChange* GetChange() const { return pChange; }
    void SetChange(EntryChange* p) { pChange = p; }
    EntryData* GetNative() const { return (EntryData*)(((UPInt)pNative) & ~UPInt(1)); }
};

class EntryChange {
public:
    Entry* pNode;
    unsigned ChangeBits;
    bool IsNewNode() const { return (ChangeBits & 0x80000000u) != 0; }
};

enum { PageEntryCount = 72 };

struct SnapshotPage : public ListNode<SnapshotPage> {
    EntryPage* pEntryPage;
    SnapshotPage* pOlderSnapshotPage;
    SnapshotPage* pNewerSnapshotPage;
    EntryData* pData[PageEntryCount];

    void SetData_KeepDestroyedBit(unsigned index, EntryData* arg)
    { pData[index] = (EntryData*)(((UPInt)arg & ~(UPInt)1) | (((UPInt)pData[index]) & 1)); }
    EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};

struct EntryPage : public ListNode<EntryPage> {
    unsigned UseCount;
    Snapshot* pSnapshot;
    SnapshotPage* pSnapshotPage;
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
    Entry Entries[PageEntryCount];
};

class EntryRef {
    EntryPage* pPage;
    unsigned Index;
public:
    EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)(((UPInt)pentry) & ~(UPInt)(0x1000 - 1));
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryPage* GetEntryPage() const { return pPage; }
    unsigned GetIndex() const { return Index; }
    SnapshotPage* GetDisplaySnapshotPage() const { return pPage->pDisplaySnapshotPage; }
};

template<class C, int ItemsPerPage> class PagedItemBuffer {
public:
    struct Page {
        Page* pNext;
        unsigned Count;
        C Items[ItemsPerPage];
        Page* GetNextPage() const { return pNext; }
        unsigned GetSize() const { return Count; }
        C& GetItem(unsigned index) { return Items[index]; }
    };
    Page* pPages;
    Page* pLast;
    Page* GetFirstPage() const { return pPages; }
};

typedef PagedItemBuffer<EntryChange, (0x400 - 16) / sizeof(EntryChange)> ChangeBuffer;

class Snapshot : public ListNode<Snapshot> {
public:
    Context* pContext;
    List<SnapshotPage> SnapshotPages;
    ChangeBuffer Changes;
    char rest[0x68];

    Snapshot(Context* context, MemoryHeap* pheap);
    ~Snapshot();
    void Merge(Snapshot* psnapshot);

    static void* operator new(UPInt size, MemoryHeap* pheap)
    { return pheap->Alloc(size, 0); }
    static void operator delete(void* p, MemoryHeap*) { }
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class EntryTable {
public:
    Context* pContext;
    MemoryHeap* pHeap;
    List<EntryPage> EntryPages;
    char FreeNodes[0x38];
    Snapshot* pActiveSnapshot;

    void GetActiveSnapshotPages(List<SnapshotPage>* plist)
    {
        EntryPage* ppage = EntryPages.GetFirst();
        while (!EntryPages.IsNull(ppage))
        {
            plist->PushBack(ppage->pSnapshotPage);
            ppage = ppage->pNext;
        }
    }
    void NextSnapshot(Snapshot* pnewSnapshot);
};

class ContextLock {
public:
    char refcount[0x10];
    Lock LockObject;
    Context* pContext;
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify> {
public:
    virtual ~ContextCaptureNotify();
    virtual void OnCapture();
};

class Context {
public:
    enum { SS_Active, SS_Captured, SS_Displaying, SS_Finalizing, SS_Total_States };

    MemoryHeap* pHeap;
    void* CreateThreadId;
    EntryTable Table;
    ContextLock* pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify* pRenderer;
    bool MultiThreadedUse;
    bool NextCaptureCalledInFrame;
    bool CaptureCalled;
    bool DIChangesRequired;
    volatile bool ShutdownRequested;
    char pad[0x33];
    Snapshot* pSnapshots[SS_Total_States];
    unsigned __int64 SnapshotFrameIds[SS_Total_States];

    Lock* getLock() const { return &pCaptureLock->LockObject; }
    void PropagateChangesUp();
    void handleFinalizingSnaphot();
    bool Capture();
};

bool Context::Capture()
{
    PropagateChangesUp();

    if (ShutdownRequested)
        return false;

    Lock::Locker scopeLock(getLock());

    handleFinalizingSnaphot();

    Snapshot* pactiveSnapshot = pSnapshots[SS_Active];

    Table.GetActiveSnapshotPages(&pactiveSnapshot->SnapshotPages);

    if (pSnapshots[SS_Captured])
    {
        pactiveSnapshot->Merge(pSnapshots[SS_Captured]);
        delete pSnapshots[SS_Captured];
    }
    pSnapshots[SS_Captured] = pactiveSnapshot;
    SnapshotFrameIds[SS_Captured] = SnapshotFrameIds[SS_Active];

    ChangeBuffer::Page* pcbPage = pactiveSnapshot->Changes.GetFirstPage();
    while (pcbPage)
    {
        unsigned iitem;
        for (iitem = 0; iitem < pcbPage->GetSize(); iitem++)
        {
            EntryChange& change = pcbPage->GetItem(iitem);
            if (change.pNode)
                change.pNode->SetChange(0);
        }
        pcbPage = pcbPage->pNext;
    }

    Snapshot* pnextSnapshot = new (pHeap) Snapshot(this, pHeap);
    Table.NextSnapshot(pnextSnapshot);
    pSnapshots[SS_Active] = pnextSnapshot;
    SnapshotFrameIds[SS_Active]++;

    Snapshot* pd = pSnapshots[SS_Displaying];
    if (pd)
    {
        ChangeBuffer::Page* pcbPage = pd->Changes.GetFirstPage();
        while (pcbPage)
        {
            unsigned iitem;
            for (iitem = 0; iitem < pcbPage->GetSize(); iitem++)
            {
                EntryChange& change = pcbPage->GetItem(iitem);
                Entry* pentry = change.pNode;
                if (!pentry || (change.IsNewNode()))
                    continue;
                EntryRef entryRef(pentry);
                unsigned index = entryRef.GetIndex();

                SnapshotPage* pnewSSPage = entryRef.GetDisplaySnapshotPage()->pNewerSnapshotPage;

                EntryData* pdata = pnewSSPage->GetCleanData(index);
                if (entryRef.GetDisplaySnapshotPage()->pData[index] == pdata)
                {
                    pdata->CopyTo(pentry->GetNative());
                    pnewSSPage->SetData_KeepDestroyedBit(index, pentry->pNative);
                }
            }
            pcbPage = pcbPage->pNext;
        }
    }

    CaptureCalled = true;

    ContextCaptureNotify* notify = CaptureNotifyList.GetFirst();
    while (!CaptureNotifyList.IsNull(notify))
    {
        notify->OnCapture();
        notify = notify->pNext;
    }

    return true;
}

}}}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_Capture

// @f4 0x14213f760  Scaleform/render/Render_Context.cpp:359
namespace ns_Scaleform_Render_ContextImpl_EntryTable_FreeEntryPage {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp, EntryTable::FreeEntryPage
// src: PC_PDB_2019 0x14213f760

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

typedef unsigned __int64 UPInt;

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
    T* pPrev;
    T* pNext;
    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};

template<class T, class B = T> class List {
public:
    ListNode<B> Root;
};

class MemoryHeap;

class GlobalHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* v0a();
    virtual void* v0b();
    virtual void Free(void* p);
};

namespace Render {
namespace ContextImpl {

class Context;
class Entry;
class Snapshot;
struct EntryPage;
struct EntryListAccessor;

}}}

extern Scaleform::GlobalHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render { namespace ContextImpl {

class Entry {
public:
    Entry* pPrev;
    Entry* pNext;
    void* pNative;
    void* pRenderer;
    Entry* pParent;
    void* PNode[2];
};

template<class C, class A> class List2 {
public:
    C Root;
};

typedef List2<Entry, EntryListAccessor> EntryList;

enum { PageEntryCount = 72 };

struct SnapshotPage : public ListNode<SnapshotPage> {
    EntryPage* pEntryPage;
    SnapshotPage* pOlderSnapshotPage;
    SnapshotPage* pNewerSnapshotPage;
    void* pData[PageEntryCount];

    void Free()
    {
        if (pNewerSnapshotPage)
            pNewerSnapshotPage->pOlderSnapshotPage = pOlderSnapshotPage;
        if (pOlderSnapshotPage)
            pOlderSnapshotPage->pNewerSnapshotPage = pNewerSnapshotPage;
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    void ClearEntryPagePointers()
    {
        SnapshotPage* p = this;
        while (p->pNewerSnapshotPage)
            p = p->pNewerSnapshotPage;
        do {
            p->pEntryPage = 0;
            p = p->pOlderSnapshotPage;
        } while (p);
    }
};

struct EntryPageBase : public ListNode<EntryPageBase> {
    unsigned UseCount;
    Snapshot* pSnapshot;
    SnapshotPage* pSnapshotPage;
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
};

struct EntryPage : public EntryPageBase {
    Entry Entries[PageEntryCount];
    void RemoveEntriesFromList(EntryList* plist);
};

struct CaptureLock {
    char pad[0x10];
    Lock LockObject;
};

class Context {
public:
    char pad[0x70];
    CaptureLock* pCaptureLock;
    Lock* getLock() const { return &pCaptureLock->LockObject; }
};

class EntryTable {
    Context* pContext;
    MemoryHeap* pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList FreeNodes;
    Snapshot* pActiveSnapshot;
    void FreeEntryPage(EntryPage* ppage);
};

void EntryTable::FreeEntryPage(EntryPage* ppage)
{
    Lock::Locker lock(pContext->getLock());

    ppage->RemoveNode();
    ppage->RemoveEntriesFromList(&FreeNodes);

    ppage->pSnapshotPage->ClearEntryPagePointers();
    if (ppage->pSnapshotPage->pNext)
        ppage->pSnapshotPage->RemoveNode();
    ppage->pSnapshotPage->Free();
    Scaleform_Memory_pGlobalHeap->Free(ppage);
}

}}}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryTable_FreeEntryPage

// @f4 0x142140110  Scaleform/render/Render_Context.cpp:696
namespace ns_Scaleform_Render_ContextImpl_RTHandle_NextCapture {
// src: PC_PDB_2019 0x142140110 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps are named by offset)
// Written after the Scaleform GFx 4.3 source (RTHandle::NextCapture and Context::nextCapture_LockScope), in our own words.
// The critical section is the system's 40-byte one: only its address is used here.
struct _RTL_CRITICAL_SECTION
{
    void* unknownField000[5];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

namespace Scaleform
{
    // src: PDB 1.10.155 (class, the critical section wrapper)
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }
        private:
            Lock* pLock;
        };

        _RTL_CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (class template, the intrusive list node)
    template <class T>
    class ListNode
    {
    public:
        T* pPrev;
        T* pNext;
    };

    // src: PDB 1.10.155 (class template, the intrusive list)
    template <class T>
    class List
    {
    public:
        T* GetFirst() const { return Root.pNext; }
        bool IsNull(const T* p) const { return p == static_cast<const T*>(&Root); }

        ListNode<T> Root;
    };

    // src: PDB 1.10.155 (class template, the smart pointer; only the access used here)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            class Context;
            class RenderNotify;
            class RTHandle;

            // src: PDB 1.10.155 (class)
            class ContextLock
            {
            public:
                virtual void unknown000();

                int unknownField008;
                int unknownField00c;
                Lock LockObject;                    // +0x10
                Context* pContext;                  // +0x38
            };

            // src: PDB 1.10.155 (class)
            class Entry;

            // src: PDB 1.10.155 (struct)
            struct EntryPage
            {
                unsigned char unknownField000[0x28];
                struct SnapshotPage* pDisplaySnapshotPage;      // +0x28
            };

            // src: PDB 1.10.155 (struct)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                EntryPage* pEntryPage;              // +0x10
            };

            // src: PDB 1.10.155 (class)
            class Snapshot
            {
            public:
                unsigned char unknownField000[0x18];
                List<SnapshotPage> SnapshotPages;   // +0x18
            };

            // src: PDB 1.10.155 (class, the renderer's notification interface)
            class RenderNotify
            {
            public:
                virtual ~RenderNotify();
                virtual void NewCapture(Context* context, bool hasChanges);
            };

            // src: PDB 1.10.155 (class)
            class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
            {
            public:
                virtual ~ContextCaptureNotify();
                virtual void OnCapture();
                virtual void OnNextCapture(RenderNotify* notify);

                Context* pOwnedContext;
            };

            // src: PDB 1.10.155 (class)
            class Context
            {
            public:
                enum CaptureMode
                {
                    Capture_Regular,
                    Capture_OnceAFrame
                };

                enum SnapshotType
                {
                    SS_Active,
                    SS_Captured,
                    SS_Displaying,
                    SS_Finalizing,
                    SS_Total_States
                };

                Lock* getLock() const { return &pCaptureLock->LockObject; }

                bool nextCapture_LockScope(Snapshot** updateSnapshot, RenderNotify* pnotify, CaptureMode mode)
                {
                    Lock::Locker scopeLock(getLock());

                    if ((mode == Capture_OnceAFrame) && NextCaptureCalledInFrame)
                        return true;

                    if (ShutdownRequested)
                    {
                        clearRTHandleList();
                        shutdownRendering_NoLock();

                        ContextCaptureNotify* notify = CaptureNotifyList.GetFirst();
                        ContextCaptureNotify* notifyNext;
                        while (!CaptureNotifyList.IsNull(notify))
                        {
                            notifyNext = notify->pNext;
                            notify->OnNextCapture(pnotify);
                            notify = notifyNext;
                        }
                        DIChangesRequired = false;

                        return false;
                    }

                    if (pnotify && (mode == Capture_OnceAFrame))
                        NextCaptureCalledInFrame = true;

                    if (!pSnapshots[SS_Captured])
                    {
                        if (pnotify)
                            pnotify->NewCapture(this, false);
                        return true;
                    }

                    List<SnapshotPage>& sspages = pSnapshots[SS_Captured]->SnapshotPages;
                    SnapshotPage* ppage = sspages.GetFirst();
                    while (!sspages.IsNull(ppage))
                    {
                        if (ppage->pEntryPage)
                            ppage->pEntryPage->pDisplaySnapshotPage = ppage;
                        ppage = ppage->pNext;
                    }

                    pSnapshots[SS_Finalizing] = pSnapshots[SS_Displaying];
                    pSnapshots[SS_Displaying] = pSnapshots[SS_Captured];
                    pSnapshots[SS_Captured] = 0;

                    SnapshotFrameIds[SS_Finalizing] = SnapshotFrameIds[SS_Displaying];
                    SnapshotFrameIds[SS_Displaying] = SnapshotFrameIds[SS_Captured];

                    if (pnotify)
                    {
                        *updateSnapshot = pSnapshots[SS_Displaying];
                        pnotify->NewCapture(this, true);
                    }

                    ContextCaptureNotify* notify = CaptureNotifyList.GetFirst();
                    ContextCaptureNotify* notifyNext;
                    while (!CaptureNotifyList.IsNull(notify))
                    {
                        notifyNext = notify->pNext;
                        notify->OnNextCapture(pnotify);
                        notify = notifyNext;
                    }
                    DIChangesRequired = false;
                    return true;
                }

                unsigned char unknownField000[0x70];
                Ptr<ContextLock> pCaptureLock;      // +0x70
                List<ContextCaptureNotify> CaptureNotifyList;   // +0x78
                unsigned char unknownField088[8];
                bool MultiThreadedUse;              // +0x90
                bool NextCaptureCalledInFrame;      // +0x91
                volatile bool CaptureCalled;                 // +0x92
                volatile bool DIChangesRequired;             // +0x93
                volatile bool ShutdownRequested;             // +0x94
                unsigned char unknownField095[0x33];
                Snapshot* pSnapshots[SS_Total_States];          // +0xc8
                unsigned long long SnapshotFrameIds[SS_Total_States];   // +0xe8

            private:
                friend class RTHandle;
                void clearRTHandleList();
                void shutdownRendering_NoLock();
                void nextCapture_NotifyChanges(Snapshot* displaySnaphot, RenderNotify* pnotify);
            };

            // src: PDB 1.10.155 (class)
            class RTHandle
            {
            public:
                enum HandleState
                {
                    State_PreCapture,
                    State_Valid,
                    State_Dead
                };

                struct HandleData : public ListNode<HandleData>
                {
                    int unknownField000[4];
                    Ptr<ContextLock> pContextLock;  // +0x20
                    HandleState State;              // +0x28
                    Entry* pEntry;                  // +0x30
                };

                bool NextCapture(RenderNotify* render);

                Ptr<HandleData> pData;
            };

            bool RTHandle::NextCapture(RenderNotify* render)
            {
                if (!pData)
                    return false;

                Lock* lockObject = &pData->pContextLock->LockObject;
                lockObject->DoLock();

                Context* context = pData->pContextLock->pContext;
                if (!context || (pData->State == State_Dead))
                {
                    lockObject->Unlock();
                    return false;
                }

                Snapshot* displaySnaphot = 0;
                bool result = context->nextCapture_LockScope(&displaySnaphot, render, Context::Capture_OnceAFrame);

                if (!result)
                {
                    pData->pContextLock->pContext = 0;
                    lockObject->Unlock();
                    return false;
                }

                if (pData->State == State_PreCapture)
                    pData->State = State_Valid;
                result = (pData->State == State_Valid);

                lockObject->Unlock();

                if (displaySnaphot)
                    context->nextCapture_NotifyChanges(displaySnaphot, render);

                return result;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_RTHandle_NextCapture

// @f4 0x142140530  Scaleform/render/Render_Context.cpp:1536
namespace ns_Scaleform_Render_ContextImpl_Context_PropagateChangesUp {
namespace Scaleform {
class MemoryHeap {
  struct Operations {
    void *beforeAlloc[10];
    void *(*Alloc)(MemoryHeap *, size_t, const void *);
    void *Realloc;
    void (*Free)(MemoryHeap *, void *);
  } *operations;

public:
  void *Alloc(size_t size) { return operations->Alloc(this, size, 0); }
  void Free(void *data) { operations->Free(this, data); }
};
extern MemoryHeap *Scaleform_Memory_pGlobalHeap;
namespace Render {
template <class T> class DepthUpdateArrayPOD {
  T *pArray;

public:
  unsigned Size, Capacity;
  MemoryHeap *pHeap;
  T NullValue, StaticArray[32];
  DepthUpdateArrayPOD(MemoryHeap *heap, T empty)
      : pArray(StaticArray), Size(0), Capacity(32), pHeap(heap),
        NullValue(empty) {
    for (unsigned i = 0; i < 32; ++i)
      StaticArray[i] = NullValue;
  }
  ~DepthUpdateArrayPOD() {
    if (pArray != StaticArray)
      Scaleform_Memory_pGlobalHeap->Free(pArray);
  }
  T operator[](unsigned i) const { return pArray[i]; }
  __forceinline void Link(unsigned depth, T *pnext, T value) {
    if (depth >= Capacity) {
      unsigned size = depth + 1, capacity = (size + 31) & ~31u;
      T *array = static_cast<T *>(pHeap->Alloc(sizeof(T) * capacity));
      if (!array)
        return;
      memcpy(array, pArray, sizeof(T) * Size);
      unsigned count = capacity - Size;
      for (unsigned i = 0; i < count; ++i)
        array[Size + i] = NullValue;
      if (pArray != StaticArray)
        Scaleform_Memory_pGlobalHeap->Free(pArray);
      pArray = array;
      Capacity = size;
    }
    *pnext = pArray[depth];
    pArray[depth] = value;
    Size = Size < depth + 1 ? depth + 1 : Size;
  }
};
namespace ContextImpl {
class Entry;
class EntryData {
  struct Operations {
    void *beforePropagateUp[5];
    bool (*PropagateUp)(const EntryData *, Entry *);
  } *operations;

public:
  bool PropagateUp(Entry *entry) const {
    return operations->PropagateUp(this, entry);
  }
};
class Entry {
public:
  void *pChange;
  size_t RefCount;
  EntryData *pNative;
  void *pRenderer;
  Entry *pParent;
  struct PropagateNode {
    PropagateNode *pPrev, *pNext;
    Entry *entry() {
      return reinterpret_cast<Entry *>(reinterpret_cast<char *>(this) -
                                       offsetof(Entry, PNode));
    }
  } PNode;
  EntryData *data() {
    struct SnapshotPage {
      void *state[5];
      EntryData *data[72];
    };
    struct EntryPage {
      void *state[4];
      SnapshotPage *pSnapshot;
      void *links[2];
      Entry Entries[72];
    };
    EntryPage *page =
        reinterpret_cast<EntryPage *>(size_t(this) & ~size_t(4095));
    unsigned index = unsigned(this - page->Entries);
    return page->pSnapshot->data[index];
  }
};
template <class T> struct List {
  T Root;
  T *GetFirst() const { return Root.pNext; }
  bool IsNull(const T *node) const { return node == &Root; }
  void Clear() {
    Root.pPrev = &Root;
    Root.pNext = &Root;
  }
};
class Snapshot {
public:
  char changes[64];
  List<Entry::PropagateNode> PropagateEntrys;
};
class Context {
  MemoryHeap *pHeap;
  char entryTableAndCaptureState[192];
  Snapshot *pSnapshots[4];

public:
  void PropagateChangesUp();
};
// src: PC_PDB_2019 0x142140530
void Context::PropagateChangesUp() {
  Snapshot *snapshot = pSnapshots[0];
  typedef Entry::PropagateNode Node;
  DepthUpdateArrayPOD<Node *> DepthUpdates(pHeap, 0);

  for (Node *p = snapshot->PropagateEntrys.GetFirst();
       !snapshot->PropagateEntrys.IsNull(p);) {
    Node *next = p->pNext;
    unsigned depth = 0;
    for (Entry *parent = p->entry()->pParent; parent; parent = parent->pParent)
      ++depth;
    DepthUpdates.Link(depth, &p->pNext, p);
    p->pPrev = reinterpret_cast<Node *>(1);
    p = next;
  }
  snapshot->PropagateEntrys.Clear();
  for (unsigned depth = DepthUpdates.Size - 1; depth + 1 > 0; --depth) {
    for (Node *p = DepthUpdates[depth]; p;) {
      Entry *entry = p->entry();
      if (entry->data()->PropagateUp(entry)) {
        Entry *parent = entry->pParent;
        if (parent && !parent->PNode.pNext)
          DepthUpdates.Link(depth - 1, &parent->PNode.pNext, &parent->PNode);
      }
      p = p->pNext;
      entry->PNode.pNext = 0;
      entry->PNode.pPrev = 0;
    }
  }
}
} // namespace ContextImpl
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ContextImpl_Context_PropagateChangesUp

// @f4 0x142140e10  Scaleform/render/Render_Context.cpp:817
namespace ns_Scaleform_Render_ContextImpl_RenderNotify_ServiceQueues {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

namespace Scaleform {
class Event;

template<class T> struct ListNode {
    T* pPrev;
    T* pNext;
};

template<class T, class B = T> struct List {
    ListNode<B> Root;
    T* GetFirst() const { return Root.pNext; }
    static T* GetNext(T* node) { return node->pNext; }
    bool IsNull(T* node) const { return node == &Root; } // Q14: compare the node to the sentinel.
};

class Lock {
    uint64_t cs[5];
public:
    class Locker {
        Lock* pLock;
    public:
        explicit Locker(Lock* lock) : pLock(lock) { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pLock->cs)); }
        ~Locker() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pLock->cs)); }
    };
};

namespace Render { namespace ContextImpl {
class RenderNotify;
class ContextLock {
    virtual ~ContextLock();
    int RefCount;
public:
    Lock LockObject;
};

class Context {
    char heapAndEntryTable[0x70];
    ContextLock* pCaptureLock;
    char captureListAndFlags[0x20];
    Event* volatile pShutdownEvent; // Render_ContextImpl_Context.h:38
    void shutdownRendering_NoLock();
public:
    bool HasShutdownEvent() const { return pShutdownEvent != 0; }
    void ShutdownRendering(RenderNotify*) {
        Lock::Locker lock(&pCaptureLock->LockObject);
        shutdownRendering_NoLock();
    }
};

class RenderNotify {
    struct ContextNode : ListNode<ContextNode> { Context* pContext; };
    List<ContextNode> ActiveContextSet;
public:
    virtual void ServiceQueues();
};

// src: PC_PDB_2019 0x142140e10
void RenderNotify::ServiceQueues() {
    ContextNode* node = ActiveContextSet.GetFirst();
    while (!ActiveContextSet.IsNull(node)) {
        ContextNode* current = node;
        node = ActiveContextSet.GetNext(node);
        if (current->pContext->HasShutdownEvent())
            current->pContext->ShutdownRendering(this);
    }
}
}}}
}   // namespace ns_Scaleform_Render_ContextImpl_RenderNotify_ServiceQueues

// @f4 0x142141350  Scaleform/render/Render_Context.cpp:222
namespace ns_Scaleform_Render_ContextImpl_Entry_destroyHelper {
namespace Scaleform {
namespace Render {
namespace ContextImpl {
class Context;
class Entry;
class EntryTable;
}
}
}
namespace Scaleform {
namespace Render {
namespace ContextImpl {
class Context {
    friend class Scaleform::Render::ContextImpl::Entry;
private:
    void clearRTHandle(Scaleform::Render::ContextImpl::Entry *);
};
class Entry {
protected:
    void destroyHelper();
};
class EntryTable {
public:
    void FreeEntry(Scaleform::Render::ContextImpl::Entry *);
};
}
}
}

extern int64_t * Scaleform_Memory_pGlobalHeap;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

inline bool bit_31(uint32_t f) { return (f >> 31) & 1; }

struct CriticalSectionGuard {
    uint8_t *section;
    CriticalSectionGuard(uint8_t *aSection) : section(aSection) { EnterCriticalSection(section); }
    ~CriticalSectionGuard() { LeaveCriticalSection(section); }
};

// src: PC_PDB_2019 0x142141350
void Scaleform::Render::ContextImpl::Entry::destroyHelper()
{
    uint8_t *self = (uint8_t *)this;
    uint64_t *v1;
    int64_t v2;
    uint64_t *v3;
    int64_t v4;
    int64_t *v5;
    uint64_t v6;

    v3 = *(uint64_t **)self;
    v6 = (uint64_t)self & 0xfffffffffffff000;
    v4 = *(int64_t *)(v6 + 0x18);
    v2 = ((int64_t)(self + (-0x38 - v6)) / 0x38 & 0xffffffffU) * 8 + 0x28;
    v5 = *(int64_t **)(v2 + *(int64_t *)(v6 + 0x20));
    (*(void (**)(int64_t *))(*v5 + 0x18))(v5);
    if (*(int64_t *)(self + 0x28) != 0) {
        *(uint64_t *)(*(int64_t *)(self + 0x28) + 8) = *(uint64_t *)(self + 0x30);
        **(uint64_t **)(self + 0x30) = *(uint64_t *)(self + 0x28);
        *(uint64_t *)(self + 0x30) = 0;
        *(uint64_t *)(self + 0x28) = 0;
    }
    if (v3 != (uint64_t *)0x0) {
        (*(void (**)(int64_t *))(*v5 + 0x20))(v5);
        if (bit_31(*(uint32_t *)(v3 + 1))) {
            if (((uint8_t)self[0x10] & 1) != 0) {
                CriticalSectionGuard guard((uint8_t *)(*(int64_t *)(*(int64_t *)(v4 + 0x10) + 0x70) + 0x10));
                ((Scaleform::Render::ContextImpl::Context *)(*(uint8_t **)(v4 + 0x10)))->clearRTHandle((Scaleform::Render::ContextImpl::Entry *)(self));
            }
            (*(void (**)(int64_t *, int64_t *))(*Scaleform_Memory_pGlobalHeap + 0x60))(Scaleform_Memory_pGlobalHeap,v5);
            ((Scaleform::Render::ContextImpl::EntryTable *)((uint8_t *)(*(int64_t *)(v4 + 0x10) + 0x10)))->FreeEntry((Scaleform::Render::ContextImpl::Entry *)(self));
        }
        else {
            v5 = (int64_t *)(v4 + 0x50);
            v1 = (uint64_t *)(v2 + *(int64_t *)(v6 + 0x20));
            *v1 = *v1 | 1;
            v2 = *v5;
            *(int64_t **)(self + 8) = v5;
            *(int64_t *)self = v2;
            *(uint8_t **)(*v5 + 8) = self;
            *v5 = (int64_t)self;
        }
        *v3 = 0;
        v3[1] = *(uint64_t *)(v4 + 0x38);
        *(uint64_t **)(v4 + 0x38) = v3;
    }
    else {
        v5 = (int64_t *)(v4 + 0x50);
        v1 = (uint64_t *)(v2 + *(int64_t *)(v6 + 0x20));
        *v1 = *v1 | 1;
        v2 = *v5;
        *(int64_t **)(self + 8) = v5;
        *(int64_t *)self = v2;
        *(uint8_t **)(*v5 + 8) = self;
        *v5 = (int64_t)self;
    }
    return;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Entry_destroyHelper

// @f4 0x142141b50  Scaleform/render/Render_Context.cpp:1289
namespace ns_Scaleform_Render_ContextImpl_Context_nextCapture_LockScope {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp, Context::nextCapture_LockScope
// src: PC_PDB_2019 0x142141b50
// Note: volatile is copied from the library's own declaration: ShutdownRequested (Render/Render_Context.h:841).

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

typedef unsigned __int64 UPInt;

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
    T* pPrev;
    T* pNext;
};

template<class T, class B = T> class List {
public:
    ListNode<B> Root;
    T* GetFirst() const { return Root.pNext; }
    T* GetNext(const T* p) const { return p->pNext; }
    bool IsNull(const T* p) const { return (p == (const T*)&Root); }
    void PushBack(T* p)
    {
        p->pPrev = Root.pPrev;
        p->pNext = (T*)&Root;
        Root.pPrev->pNext = p;
        Root.pPrev = p;
    }
};

class MemoryHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* Alloc(unsigned __int64 size, void* info);
};

class GlobalHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* v0a();
    virtual void* v0b();
    virtual void Free(void* p);
};

namespace Render {
namespace ContextImpl {

class Context;
class Entry;
class EntryData;
struct SnapshotPage;
struct EntryPage;
class Snapshot;
class RenderNotify;

}}}

extern Scaleform::GlobalHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace Render { namespace ContextImpl {

class EntryData {
public:
    virtual void v00();
    virtual void v01();
    virtual void CopyTo(void* pdest) const;
};

class EntryChange;

class Entry {
public:
    EntryChange* pChange;
    UPInt RefCount;
    EntryData* pNative;
    void* pRenderer;
    Entry* pParent;
    void* PNode[2];

    EntryChange* GetChange() const { return pChange; }
    void SetChange(EntryChange* p) { pChange = p; }
    EntryData* GetNative() const { return (EntryData*)(((UPInt)pNative) & ~UPInt(1)); }
};

class EntryChange {
public:
    Entry* pNode;
    unsigned ChangeBits;
    bool IsNewNode() const { return (ChangeBits & 0x80000000u) != 0; }
};

enum { PageEntryCount = 72 };

struct SnapshotPage : public ListNode<SnapshotPage> {
    EntryPage* pEntryPage;
    SnapshotPage* pOlderSnapshotPage;
    SnapshotPage* pNewerSnapshotPage;
    EntryData* pData[PageEntryCount];

    void SetData_KeepDestroyedBit(unsigned index, EntryData* arg)
    { pData[index] = (EntryData*)(((UPInt)arg & ~(UPInt)1) | (((UPInt)pData[index]) & 1)); }
    EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};

struct EntryPage : public ListNode<EntryPage> {
    unsigned UseCount;
    Snapshot* pSnapshot;
    SnapshotPage* pSnapshotPage;
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
    Entry Entries[PageEntryCount];
};

class EntryRef {
    EntryPage* pPage;
    unsigned Index;
public:
    EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)(((UPInt)pentry) & ~(UPInt)(0x1000 - 1));
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryPage* GetEntryPage() const { return pPage; }
    unsigned GetIndex() const { return Index; }
    SnapshotPage* GetDisplaySnapshotPage() const { return pPage->pDisplaySnapshotPage; }
};

template<class C, int ItemsPerPage> class PagedItemBuffer {
public:
    struct Page {
        Page* pNext;
        unsigned Count;
        C Items[ItemsPerPage];
        Page* GetNextPage() const { return pNext; }
        unsigned GetSize() const { return Count; }
        C& GetItem(unsigned index) { return Items[index]; }
    };
    Page* pPages;
    Page* pLast;
    Page* GetFirstPage() const { return pPages; }
};

typedef PagedItemBuffer<EntryChange, (0x400 - 16) / sizeof(EntryChange)> ChangeBuffer;

class Snapshot : public ListNode<Snapshot> {
public:
    Context* pContext;
    List<SnapshotPage> SnapshotPages;
    ChangeBuffer Changes;
    char rest[0x68];

    Snapshot(Context* context, MemoryHeap* pheap);
    ~Snapshot();
    void Merge(Snapshot* psnapshot);

    static void* operator new(UPInt size, MemoryHeap* pheap)
    { return pheap->Alloc(size, 0); }
    static void operator delete(void* p, MemoryHeap*) { }
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class EntryTable {
public:
    Context* pContext;
    MemoryHeap* pHeap;
    List<EntryPage> EntryPages;
    char FreeNodes[0x38];
    Snapshot* pActiveSnapshot;

    void GetActiveSnapshotPages(List<SnapshotPage>* plist)
    {
        EntryPage* ppage = EntryPages.GetFirst();
        while (!EntryPages.IsNull(ppage))
        {
            plist->PushBack(ppage->pSnapshotPage);
            ppage = ppage->pNext;
        }
    }
    void NextSnapshot(Snapshot* pnewSnapshot);
};

class ContextLock {
public:
    char refcount[0x10];
    Lock LockObject;
    Context* pContext;
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify> {
public:
    virtual ~ContextCaptureNotify();
    virtual void OnCapture();
    virtual void OnNextCapture(RenderNotify* notify);
};

class RenderNotify {
public:
    virtual ~RenderNotify();
    virtual void NewCapture(Context* context, bool hasChanges);
};

class Context {
public:
    enum { SS_Active, SS_Captured, SS_Displaying, SS_Finalizing, SS_Total_States };

    MemoryHeap* pHeap;
    void* CreateThreadId;
    EntryTable Table;
    ContextLock* pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify* pRenderer;
    bool MultiThreadedUse;
    bool NextCaptureCalledInFrame;
    bool CaptureCalled;
    bool DIChangesRequired;
    volatile bool ShutdownRequested;
    char pad[0x33];
    Snapshot* pSnapshots[SS_Total_States];
    unsigned __int64 SnapshotFrameIds[SS_Total_States];

    enum CaptureMode { Capture_Immediate, Capture_OnceAFrame };

private:
    Lock* getLock() const { return &pCaptureLock->LockObject; }
    void clearRTHandleList();
    void shutdownRendering_NoLock();
public:
    bool nextCapture_LockScope(Snapshot** updateSnapshot, RenderNotify* pnotify, CaptureMode mode);
};

bool Context::nextCapture_LockScope(Snapshot** updateSnapshot,
                                    RenderNotify* pnotify, CaptureMode mode)
{
    Lock::Locker scopeLock(getLock());

    if ((mode == Capture_OnceAFrame) && NextCaptureCalledInFrame)
        return true;

    if (ShutdownRequested)
    {
        clearRTHandleList();
        shutdownRendering_NoLock();

        ContextCaptureNotify* notify = CaptureNotifyList.GetFirst(), *notifyNext;
        while(!CaptureNotifyList.IsNull(notify))
        {
            notifyNext = notify->pNext;
            notify->OnNextCapture(pnotify);
            notify = notifyNext;
        }
        DIChangesRequired = false;

        return false;
    }

    if (pnotify && (mode == Capture_OnceAFrame))
        NextCaptureCalledInFrame = true;

    if (!pSnapshots[SS_Captured])
    {
        if (pnotify)
            pnotify->NewCapture(this, false);
        return true;
    }

    List<SnapshotPage>& sspages = pSnapshots[SS_Captured]->SnapshotPages;
    SnapshotPage*         ppage = sspages.GetFirst();
    while(!sspages.IsNull(ppage))
    {
        if (ppage->pEntryPage)
            ppage->pEntryPage->pDisplaySnapshotPage = ppage;
        ppage = sspages.GetNext(ppage);
    }

    pSnapshots[SS_Finalizing] = pSnapshots[SS_Displaying];
    pSnapshots[SS_Displaying] = pSnapshots[SS_Captured];
    pSnapshots[SS_Captured]   = 0;

    SnapshotFrameIds[SS_Finalizing] = SnapshotFrameIds[SS_Displaying];
    SnapshotFrameIds[SS_Displaying] = SnapshotFrameIds[SS_Captured];

    if (pnotify)
    {
        *updateSnapshot = pSnapshots[SS_Displaying];
        pnotify->NewCapture(this, true);
    }

    ContextCaptureNotify* notify = CaptureNotifyList.GetFirst(), *notifyNext;
    while(!CaptureNotifyList.IsNull(notify))
    {
        notifyNext = notify->pNext;
        notify->OnNextCapture(pnotify);
        notify = notifyNext;
    }
    DIChangesRequired = false;

    return true;
}

}}}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_nextCapture_LockScope
