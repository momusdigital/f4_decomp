// Functions of Scaleform/render/Render_Context in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <string.h>
#include <new>
#include "BSSimpleList.h"
#include <type_traits>
#include <Windows.h>
#include "shared/MovieDefRootNode.h"
#include "shared/ObjectSlot.h"
#include "shared/ListNode.h"

// @f4 0x14213de50  Scaleform/kernel/SF_RefCount.h:409
namespace ns_Scaleform_Ptr_Scaleform_Render_ContextImpl_ContextLock_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_ContextImpl_ContextLock_ctor(ObjectSlot* destination, ObjectSlot* src)
{
    void* object = src->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = src->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ContextImpl_ContextLock_ctor

// @f4 0x14213e020  Scaleform/render/Render_Context.cpp:866
namespace ns_Scaleform_Render_ContextImpl_Context_ctor {
extern "C" char Scaleform_Render_ContextImpl_ContextLock_vftable[];
extern "C" char Scaleform_RefCountImplCore_vftable[];   // ??_7RefCountImplCore@Scaleform@@6B@

void Scaleform_Lock_ctor(void* lock, uint32_t mode);
void Scaleform_RefCountImpl_Release(void* object);
void* Scaleform_GetCurrentThreadId();
void* Scaleform_Render_ContextImpl_Snapshot_ctor(void* snapshot, void* context, void* heap);

struct MemoryHeap
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void* unk50(uint32_t size, uint32_t flags) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Context
{
    void* pHeap;
    void* CreateThreadId;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint8_t unk40[0x28];
    void* unk68;
    void* pCaptureLock;
    void* captureFirst;
    void* captureLast;
    void* pRenderer;
    bool multiThreaded;
    bool nextCaptureCalledInFrame;
    volatile bool captureCalled;
    volatile bool diChangesRequired;
    volatile bool shutdownRequested;
    uint8_t unk95[3];
    void* pShutdownEvent;
    uint8_t renderNode[8];
    void* renderNodeSentinel;
    void* renderNodeOwner;
    void* rtFirst;
    void* rtLast;
    void* pSnapshots[4];
    uint64_t snapshotFrameIds[4];
    uint64_t finalizedFrameId;
};

struct ContextLock
{
    void* vtable;
    volatile uint32_t refCount;
    uint8_t unk0c[4];
    uint8_t lockStorage[0x28];
    Context* owner;
};

static inline void InitSelfList(void** field)
{
    field[0] = field;
    field[1] = field;
}

static inline void InitList(void** field, size_t offset)
{
    void* node = field ? (void*)((char*)field - offset) : 0;
    field[0] = node;
    field[1] = node;
}

// src: PC_PDB_2019 0x14213e020
Context* Scaleform_Render_ContextImpl_Context_ctor(Context* context, MemoryHeap* pheap)
{
    context->pHeap = pheap;
    context->unk10 = context;
    context->unk18 = pheap;
    InitSelfList(&context->unk20);
    InitSelfList(&context->unk30);
    context->unk68 = 0;
    context->pCaptureLock = 0;
    InitList(&context->captureFirst, 8);
    context->pRenderer = 0;
    (&context->nextCaptureCalledInFrame)[0] = false;
    (&context->diChangesRequired)[0] = false;
    void** rtField = &context->rtFirst;
    (&context->shutdownRequested)[0] = false;
    context->pShutdownEvent = 0;
    context->renderNodeOwner = context;
    InitList(rtField, 0x10);

    void* mem = Scaleform_Memory_pGlobalHeap->unk50(0x40, 0);
    ContextLock* lock;
    if (mem)
    {
        lock = (ContextLock*)mem;
        (&lock->vtable)[0] = Scaleform_RefCountImplCore_vftable;
        lock->refCount = 1;
        lock->vtable = Scaleform_Render_ContextImpl_ContextLock_vftable;
        Scaleform_Lock_ctor(lock->lockStorage, 0);
        lock->owner = context;
    }
    else
        lock = 0;

    if (context->pCaptureLock)
        Scaleform_RefCountImpl_Release(context->pCaptureLock);
    context->pCaptureLock = lock;
    context->CreateThreadId = Scaleform_GetCurrentThreadId();
    context->multiThreaded = false;

    void* snapshot = ((MemoryHeap*)context->pHeap)->unk50(0xa0, 0);
    context->pSnapshots[0] = snapshot ? Scaleform_Render_ContextImpl_Snapshot_ctor(snapshot, context, context->pHeap) : 0;
    context->pSnapshots[3] = 0;
    context->pSnapshots[2] = 0;
    context->pSnapshots[1] = 0;
    context->finalizedFrameId = 0;
    void* firstSnapshot = context->pSnapshots[0];
    context->snapshotFrameIds[1] = 0;
    context->snapshotFrameIds[2] = 0;
    context->snapshotFrameIds[3] = 0;
    context->snapshotFrameIds[0] = 1;
    context->unk68 = firstSnapshot;
    context->captureCalled = false;
    return context;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_ctor

// @f4 0x14213e1c0  Scaleform/render/Render_Context.h:126
namespace ns_Scaleform_Render_ContextImpl_ContextLock_ctor {
struct ContextLock;
struct Base;

struct ContextLock
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0x27];
    void* m38;
};

struct Base
{
    void* volatile m0;
    int m8;
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_Render_ContextImpl_ContextLock_vftable[];
void Scaleform_Lock_ctor(void*, int);

void* Scaleform_Render_ContextImpl_ContextLock_ctor(ContextLock* apArg1, void* context)
{
    ((Base*)apArg1)->m0 = Scaleform_RefCountImplCore_vftable;
    apArg1->m8 = 1;
    apArg1->m0 = Scaleform_Render_ContextImpl_ContextLock_vftable;
    Scaleform_Lock_ctor(&apArg1->m10, 0);
    apArg1->m38 = context;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextLock_ctor

// @f4 0x14213e250  Scaleform/render/Render_Context.cpp:662
namespace ns_Scaleform_Render_ContextImpl_RTHandle_HandleData_ctor {
// src: PC_PDB_2019 0x14213e250

extern "C" char Scaleform_RefCountImplCore_vftable[]; // ??_7RefCountImplCore@Scaleform@@6B@
extern "C" char Scaleform_Render_ContextImpl_RTHandle_HandleData_vftable[]; // ??_7HandleData... vftable
extern "C" void Scaleform_RefCountImpl_AddRef(void*);

namespace Scaleform {
namespace Render {
namespace ContextImpl {

class ContextLock;
class Entry;

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr() throw() {}
    inline Ptr& operator=(const Ptr<T>& src) throw() {
        if (src.pObject)
            Scaleform_RefCountImpl_AddRef(src.pObject);
        pObject = src.pObject;
        return *this;
    }
};

class Context {
public:
    char pad[112];
    Ptr<ContextLock> pCaptureLock; // offset 112 = 0x70
};

struct RTHandle {
    enum HandleState {
        Handle_None = 0
    };

    struct HandleData {
        void* vptr;
        volatile int RefCount;
        int padC;
        void* pPrev;
        void* pNext;
        Ptr<ContextLock> pContextLock; // offset 32 = 0x20
        HandleState State;             // offset 40 = 0x28
        int pad2C;
        Entry* pEntry;                 // offset 48 = 0x30

        HandleData(Entry* entry, Context* context) throw();
    };
};

RTHandle::HandleData::HandleData(Entry* entry, Context* context) throw()
{
    this->vptr = Scaleform_RefCountImplCore_vftable;
    this->RefCount = 1;
    this->vptr = Scaleform_Render_ContextImpl_RTHandle_HandleData_vftable;

    this->pContextLock = context->pCaptureLock;
    this->pEntry = entry;
    this->State = Handle_None;
}

} // namespace ContextImpl
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ContextImpl_RTHandle_HandleData_ctor

// @f4 0x14213e3e0  Scaleform/render/Render_Context.cpp:509
namespace ns_Scaleform_Render_ContextImpl_Snapshot_ctor {
struct Snapshot;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct MemoryHeap;
struct Object7;
struct Object8;

struct Snapshot
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    unsigned char m40; // +0x40
    uint8_t pad41[0xf];
    unsigned char m50; // +0x50
    uint8_t pad51[0x37];
    unsigned char m88; // +0x88
    uint8_t pad89[0x7];
    unsigned char m90; // +0x90
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object4
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object5
{
    Object8* m0; // +0x0
    void* m8; // +0x8
};

struct MemoryHeap
{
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
    virtual Object7* vf10(int, int);
};

struct Object7
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    __int64 m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
};

struct Object8
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


Snapshot* Scaleform_Render_ContextImpl_Snapshot_ctor(Snapshot* apArg1, void* pcontext, MemoryHeap* pheap)
{
    apArg1->m10 = pcontext;
    Object2* sub = (Object2*)&apArg1->m18;
    sub->m0 = &apArg1->m18;
    sub->m8 = sub;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    Object3* sub2 = (Object3*)&apArg1->m40;
    sub2->m0 = &apArg1->m40;
    sub2->m8 = sub2;
    Object4* sub3 = (Object4*)&apArg1->m50;
    sub3->m0 = &apArg1->m50;
    sub3->m8 = sub3;
    apArg1->m88 = 0;
    Object5* sub4 = (Object5*)&apArg1->m90;
    sub4->m0 = (Object8*)&apArg1->m90;
    sub4->m8 = sub4;
    Object7* result = (Object7*)(pheap->vf10(0 + 0x38, 0));
    Object7* value6;
    if (result != 0)
    {
        result->m10 = pheap;
        result->m18 = 0x2000;
        result->m20 = 0;
        result->m28 = 0;
        result->m30 = 0;
        value6 = result;
    }
    else
    {
        value6 = 0;
    }
    value6->m0 = sub4->m0;
    value6->m8 = sub4;
    sub4->m0->m8 = value6;
    sub4->m0 = (Object8*)value6;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Snapshot_ctor

// @f4 0x14213e4d0  Scaleform/render/render_containers.h:664
namespace ns_Scaleform_Render_PagedItemBuffer_dtor {
// src: PC_PDB_2019 0x14213e4d0 (function name)
// src: PDB 1.10.155 (class, struct, member, method and template names, layouts of the stand-in types below)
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
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class, nested Entry and EntryChange with its pNode member and layout)
        class ContextImpl
        {
        public:
            class Entry;

            class EntryChange
            {
            public:
                Entry* pNode;
                unsigned char unknown008[8];   // a union of the change bits and the next free node, not read here
            };
        };

        // src: PDB 1.10.155 (class template, struct Page with its members, pPages, pLast, freePages, the destructor):
        // items are allocated page by page and every page is freed when the buffer goes
        template <class T, int PerPage>
        class PagedItemBuffer
        {
        public:
            struct Page
            {
                Page* pNext;
                unsigned int Count;
                T Items[PerPage];
            };

            ~PagedItemBuffer();

        private:
            void freePages(bool keepLast)
            {
                Page* page = pPages;
                Page* previous = 0;

                while (page)
                {
                    for (unsigned int i = 0; i < page->Count; i++)
                        page->Items[i].~T();
                    if (previous)
                        Memory::Free(previous);
                    previous = page;
                    page = page->pNext;
                }

                if (previous)
                {
                    if (keepLast)
                    {
                        previous->Count = 0;
                    }
                    else
                    {
                        Memory::Free(previous);
                        previous = 0;
                    }
                }

                pLast = pPages = previous;
            }

            Page* pPages;
            Page* pLast;
        };

        template <>
        PagedItemBuffer<ContextImpl::EntryChange, 63>::~PagedItemBuffer()
        {
            freePages(false);
        }
    }
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_dtor

// @f4 0x14213e6f0  Scaleform/render/Render_Context.cpp:851
extern uint8_t Scaleform_Render_ContextImpl_ContextCaptureNotify_vftable[];
extern void Scaleform_Render_ContextImpl_Context_RemoveCaptureNotify(uint64_t, uint64_t);

void Scaleform_Render_ContextImpl_ContextCaptureNotify_dtor(uint64_t *self)
{
  *self = reinterpret_cast<uint64_t>(Scaleform_Render_ContextImpl_ContextCaptureNotify_vftable);
  if (self[3] == 0) {
    return;
  }
  Scaleform_Render_ContextImpl_Context_RemoveCaptureNotify((uint64_t)(self[3]), (uint64_t)(self));
  return;
}

// @f4 0x14213e710
namespace ns_Scaleform_Render_ContextImpl_ContextLock_dtor {
struct ContextLock;

struct ContextLock
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_Lock_dtor(void*);

void Scaleform_Render_ContextImpl_ContextLock_dtor(ContextLock* apArg1)
{
    Scaleform_Lock_dtor(&apArg1->m10);
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextLock_dtor

// @f4 0x14213e730  Scaleform/render/Render_Context.cpp:306
namespace ns_Scaleform_Render_ContextImpl_EntryData_dtor {
struct EntryData;

struct EntryData
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_ContextImpl_EntryData_vftable[];

void* Scaleform_Render_ContextImpl_EntryData_dtor(EntryData* apArg1)
{
    apArg1->m0 = Scaleform_Render_ContextImpl_EntryData_vftable;
    return Scaleform_Render_ContextImpl_EntryData_vftable;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryData_dtor

// @f4 0x14213e740  Scaleform/render/Render_Context.cpp:666
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_ContextImpl_RTHandle_HandleData_dtor {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::ContextImpl::RTHandle::HandleData vftable (unnamed in the symbol map)
extern const void* const Scaleform_Render_ContextImpl_RTHandle_HandleData_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    class Lock
    {
    public:
        void DoLock() { ::EnterCriticalSection(&cs); }
        void Unlock() { ::LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* plock)
            {
                pLock = plock;
                pLock->DoLock();
            }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        CRITICAL_SECTION cs;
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

    namespace Render
    {
        namespace ContextImpl
        {
            class Context;

            class ContextLock : public RefCountVImpl
            {
            public:
                Lock LockObject;
                Context* pContext;
            };

            // stand-in: only the flags word is reached here
            class Entry
            {
            public:
                void ClearHasRTHandle() { Flags &= ~(UPInt)1; }

                void* unk00[2];
                UPInt Flags;
            };

            class RTHandle
            {
            public:
                enum HandleState
                {
                    State_Valid
                };

                // stand-in for RefCountBase<HandleData,69>: its destructor is out of line and unnamed
                class SF_NOVTABLE HandleDataBase
                {
                public:
                    virtual ~HandleDataBase() {}

                    int RefCount;
                };

                class SF_NOVTABLE HandleData : public HandleDataBase, public ListNode<HandleData>
                {
                public:
                    virtual ~HandleData();

                    ContextLock* pContextLock;
                    HandleState State;
                    Entry* pEntry;
                };
            };
        }
    }
}

// Scaleform::RefCountImplCore::~RefCountImplCore (unnamed in the symbol map)
void Scaleform_RefCountImplCore_dtor(void* pthis);

namespace Scaleform
{
    namespace Render
    {
        namespace ContextImpl
        {
            // src: PC_PDB_2019 0x14213e740
            RTHandle::HandleData::~HandleData()
            {
                *reinterpret_cast<const void* const**>(this) = Scaleform_Render_ContextImpl_RTHandle_HandleData_vftable;
                {
                    Lock::Locker lock(&pContextLock->LockObject);
                    if (pContextLock->pContext && pEntry)
                    {
                        pEntry->ClearHasRTHandle();
                        RemoveNode();
                    }
                }
                if (pContextLock)
                    pContextLock->Release();
                Scaleform_RefCountImplCore_dtor(this);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_RTHandle_HandleData_dtor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x14213e7f0  Scaleform/render/Render_Context.cpp:691
namespace ns_Scaleform_Render_ContextImpl_RTHandle_dtor {
struct RTHandle {
    void* ptr;
};

void Scaleform_RefCountImpl_Release(void* ptr);

void Scaleform_Render_ContextImpl_RTHandle_dtor(RTHandle* holder)
{
    void* ptr = holder->ptr;
    if (ptr != 0)
        Scaleform_RefCountImpl_Release(ptr);
}
}   // namespace ns_Scaleform_Render_ContextImpl_RTHandle_dtor

// @f4 0x14213e800  Scaleform/render/Render_Context.cpp:792
namespace ns_Scaleform_Render_ContextImpl_RenderNotify_dtor {
struct RenderNotify;

struct RenderNotify
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

extern unsigned char Scaleform_Render_ContextImpl_RenderNotify_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_Render_ContextImpl_RenderNotify_ReleaseAllContextData(RenderNotify*);

void Scaleform_Render_ContextImpl_RenderNotify_dtor(RenderNotify* apArg1)
{
    apArg1->m0 = Scaleform_Render_ContextImpl_RenderNotify_vftable;
    Scaleform_Render_ContextImpl_RenderNotify_ReleaseAllContextData(apArg1);
    Scaleform_RefCountImplCore_dtor(&apArg1->m20);
}
}   // namespace ns_Scaleform_Render_ContextImpl_RenderNotify_dtor

// @f4 0x14213e840  Scaleform/render/Render_Context.cpp:515
namespace ns_Scaleform_Render_ContextImpl_Snapshot_dtor {
struct Object;

struct ListNodeBase
{
    ListNodeBase* unk00;
    ListNodeBase* unk08;
};

struct MemoryHeap
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60(void* value) = 0;
};

extern Object* Scaleform_Memory_pGlobalHeap;

struct Element
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct FirstNode
{
    FirstNode* unk00;
    FirstNode* unk08;
    MemoryHeap* unk10;
    uint64_t unk18;
    Element* unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct SecondNode
{
    SecondNode* unk00;
    SecondNode* unk08;
    uint64_t unk10;
    SecondNode* unk18;
    SecondNode* unk20;
};

struct Snapshot
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    void* unk98;
};

template <class Node>
static inline void Unlink(Node* node)
{
    Node* previous = node->unk00;
    Node* following = node->unk08;
    previous->unk08 = following;
    node->unk08->unk00 = node->unk00;
}

void Scaleform_Render_PagedItemBuffer_dtor(uint64_t* state);

void Scaleform_Render_ContextImpl_Snapshot_dtor(Snapshot* object)
{
    {
        ListNodeBase* head = reinterpret_cast<ListNodeBase*>(&object->unk90);
        if (head->unk08 != head)
        {
            uint64_t zero = 0;
            do
            {
                FirstNode* node = reinterpret_cast<FirstNode*>(object->unk98);
                Unlink(node);
                node->unk00 = reinterpret_cast<FirstNode*>(static_cast<uintptr_t>(-1));
                node->unk08 = reinterpret_cast<FirstNode*>(static_cast<uintptr_t>(-1));

                uint64_t count = (&node->unk30)[0];
                if (count != zero)
                {
                    void** slots = reinterpret_cast<void**>(node->unk20);
                    Element* element = reinterpret_cast<Element*>(slots + (count * 3 - 3));
                    do
                    {
                        --node->unk30;
                        void* value = element->unk00;
                        if (value)
                            node->unk10->unk60(value);
                        --element;
                    } while (node->unk30 != zero);

                    MemoryHeap* disposer = node->unk10;
                    --node->unk30;
                    disposer->unk60(node->unk20);
                }

                node->unk28 = zero;
                node->unk20 = reinterpret_cast<Element*>(static_cast<uintptr_t>(zero));
                node->unk30 = zero;
                (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(node);
            } while (head->unk08 != head);
        }
    }

    {
        ListNodeBase* head = reinterpret_cast<ListNodeBase*>(&object->unk18);
        if (head->unk08 != head)
        {
            do
            {
                SecondNode* node = reinterpret_cast<SecondNode*>(object->unk20);
                Unlink(node);
                SecondNode* nextLink = node->unk20;
                node->unk00 = reinterpret_cast<SecondNode*>(static_cast<uintptr_t>(-1));
                node->unk08 = reinterpret_cast<SecondNode*>(static_cast<uintptr_t>(-1));
                if (nextLink)
                    nextLink->unk18 = node->unk18;
                if (node->unk18)
                    node->unk18->unk20 = node->unk20;
                (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(node);
            } while (head->unk08 != head);
        }
    }

    return Scaleform_Render_PagedItemBuffer_dtor(&object->unk28);
}
}   // namespace ns_Scaleform_Render_ContextImpl_Snapshot_dtor

// @f4 0x14213ea20  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_operator_assign_Render_Context {
// src: PC_PDB_2019 0x14213ea20
namespace Scaleform
{
	class Unnamed;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_operator_assign_Render_Context

// @f4 0x14213ea60  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_ContextImpl_ContextLock_operator_assign {
// src: PC_PDB_2019 0x14213ea60
namespace Scaleform
{
	class Unnamed;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ContextImpl_ContextLock_operator_assign

// @f4 0x14213eac0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_RTHandle {
struct MemoryHeap;

struct MemoryHeap
{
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
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_RTHandle(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_RTHandle

// @f4 0x14213eb00
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ContextLock {
struct MemoryHeap;

struct MemoryHeap
{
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
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_ContextLock(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_ContextLock

// @f4 0x14213eb40
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_69 {
struct MemoryHeap;

struct MemoryHeap
{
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
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_69(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_69

// @f4 0x14213eb80
namespace ns_Scaleform_Render_ContextImpl_ContextCaptureNotify_scalar_deleting_dtor {
struct ContextCaptureNotify;

struct ContextCaptureNotify
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern unsigned char Scaleform_Render_ContextImpl_ContextCaptureNotify_vftable[];
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_Render_ContextImpl_Context_RemoveCaptureNotify(void*, void*);

void* Scaleform_Render_ContextImpl_ContextCaptureNotify_scalar_deleting_dtor(ContextCaptureNotify* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_ContextImpl_ContextCaptureNotify_vftable;
    if (apArg1->m18 != 0)
    {
        Scaleform_Render_ContextImpl_Context_RemoveCaptureNotify(apArg1->m18, apArg1);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextCaptureNotify_scalar_deleting_dtor

// @f4 0x14213ebd0
namespace ns_Scaleform_Render_ContextImpl_ContextLock_scalar_deleting_dtor {
struct ContextLock;
struct MemoryHeap;

struct ContextLock
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_Lock_dtor(void*, int);

void* Scaleform_Render_ContextImpl_ContextLock_scalar_deleting_dtor(ContextLock* apArg1, int apArg2)
{
    Scaleform_Lock_dtor(&apArg1->m10, apArg2);
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextLock_scalar_deleting_dtor

// @f4 0x14213ec20
namespace ns_Scaleform_Render_ContextImpl_RTHandle_HandleData_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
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
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_ContextImpl_RTHandle_HandleData_dtor(void*, int);

void* Scaleform_Render_ContextImpl_RTHandle_HandleData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_ContextImpl_RTHandle_HandleData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_RTHandle_HandleData_scalar_deleting_dtor

// @f4 0x14213ec60
namespace ns_Scaleform_Render_ContextImpl_Snapshot_HeapNode_scalar_deleting_dtor {
struct HeapNode;
struct MemoryHeap;

struct HeapNode
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct MemoryHeap
{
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
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_LinearHeap_ClearAndRelease(void*, int);

void* Scaleform_Render_ContextImpl_Snapshot_HeapNode_scalar_deleting_dtor(HeapNode* apArg1, int apArg2)
{
    Scaleform_Render_LinearHeap_ClearAndRelease(&apArg1->m10, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Snapshot_HeapNode_scalar_deleting_dtor

// @f4 0x14213eca0
namespace ns_Scaleform_Render_ContextImpl_RenderNotify_scalar_deleting_dtor {
struct RenderNotify;

struct RenderNotify
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

extern unsigned char Scaleform_Render_ContextImpl_RenderNotify_vftable[];
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_Render_ContextImpl_RenderNotify_ReleaseAllContextData(RenderNotify*, int);

void* Scaleform_Render_ContextImpl_RenderNotify_scalar_deleting_dtor(RenderNotify* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_ContextImpl_RenderNotify_vftable;
    Scaleform_Render_ContextImpl_RenderNotify_ReleaseAllContextData(apArg1, apArg2);
    Scaleform_RefCountImplCore_dtor(&apArg1->m20);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_RenderNotify_scalar_deleting_dtor

// @f4 0x14213ecf0
namespace ns_Scaleform_Render_ContextImpl_Snapshot_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_ContextImpl_Snapshot_dtor(void*, int);

void* Scaleform_Render_ContextImpl_Snapshot_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_ContextImpl_Snapshot_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Snapshot_scalar_deleting_dtor

// @f4 0x14213ed30  Scaleform/render/Render_Context.cpp:1444
namespace ns_Scaleform_Render_ContextImpl_Context_AddCaptureNotify {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp, Context::AddCaptureNotify
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.h, Context / ContextCaptureNotify / getLock
// src: PC_PDB_2019 0x14213ed30

namespace Scaleform {

extern void (*imp_EnterCriticalSection)(void*);
extern void (*imp_LeaveCriticalSection)(void*);

class Lock
{
public:
    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* p) : pLock(p) { imp_EnterCriticalSection(p); }
        ~Locker() { imp_LeaveCriticalSection(pLock); }
    };
};


template<class T>
class ListNode
{
public:
    T* pPrev;
    T* pNext;
};

template<class T>
class List
{
public:
    ListNode<T> Root;
    void PushBack(T* p)
    {
        p->pPrev          = Root.pPrev;
        p->pNext          = (T*)&Root;
        Root.pPrev->pNext = p;
        Root.pPrev        = p;
    }
};

namespace Render { namespace ContextImpl {

class ContextCaptureNotify;
class Context;

template<class T>
class Ptr
{
public:
    T* pObject;
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) pObject->Release(); }
    T* operator -> () const { return pObject; }
};

class ContextLock
{
public:
    int RefCount;
    void* pad;
    Lock LockObject;
    Context* pContext;
    void Release();
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
public:
    virtual ~ContextCaptureNotify() {}
    Context* pOwnedContext;
};

class Context
{
public:
    void* pHeap;
    void* CreateThreadId;
    char Table[96];
    Ptr<ContextLock> pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;

    Lock* getLock() const { return &pCaptureLock->LockObject; }
    void AddCaptureNotify(ContextCaptureNotify* notify);
};

void Context::AddCaptureNotify(ContextCaptureNotify* notify)
{
    Lock::Locker scopeLock(getLock());
    notify->pOwnedContext = this;
    CaptureNotifyList.PushBack(notify);
}

} } // Render::ContextImpl

} // Scaleform
}   // namespace ns_Scaleform_Render_ContextImpl_Context_AddCaptureNotify

// @f4 0x14213ed90  Scaleform/render/Render_Context.cpp:533
namespace ns_Scaleform_Render_ContextImpl_Snapshot_AddChangeItem {
// src: PC_PDB_2019 0x14213ed90
namespace Scaleform { namespace Render {

template <class T, int PageSize> class PagedItemBuffer
{
public:
    struct Page
    {
        Page* pNext;
        unsigned int Count;
        T Items[PageSize];
    };
    T* AddItem()
    {
        ensureCountAvailable(1);
        Page* page = pLast;
        return &page->Items[page->Count++];
    }
private:
    void ensureCountAvailable(unsigned int count);
public:
    Page* pPages;
    Page* pLast;
};

namespace ContextImpl {
class Entry;

class EntryChange
{
public:
    Entry* pNode;
    union
    {
        unsigned int ChangeBits;
        EntryChange* pNextFreeNode;
    };
};

class Snapshot
{
public:
    EntryChange* AddChangeItem(Entry* pentry, unsigned int changeBits);
    char pad[0x28];
    PagedItemBuffer<EntryChange, 63> Changes; // 0x28
    EntryChange* pFreeChangeNodes;            // 0x38
};

EntryChange* Snapshot::AddChangeItem(Entry* pentry, unsigned int changeBits)
{
    EntryChange* e;
    if (pFreeChangeNodes)
    {
        e = pFreeChangeNodes;
        pFreeChangeNodes = e->pNextFreeNode;
    }
    else
    {
        e = Changes.AddItem();
    }
    e->pNode = pentry;
    e->ChangeBits = changeBits;
    return e;
}
}

} }
}   // namespace ns_Scaleform_Render_ContextImpl_Snapshot_AddChangeItem

// @f4 0x14213ee00  Scaleform/render/Render_Context.cpp:312
namespace ns_Scaleform_Render_ContextImpl_EntryPage_AddEntriesToList {
struct ListNode
{
    ListNode* next;
    ListNode* prev;
    uint8_t unk10[0x28];
};

struct EntryPage
{
    ListNode nodes[73];
    void AddEntriesToList(ListNode* head);
};

void EntryPage::AddEntriesToList(ListNode* plist)
{
    for (uint32_t group = 0; group < 12; ++group)
    {
        for (uint32_t index = 0; index < 6; ++index)
        {
            ListNode* node = &nodes[group * 6 + index + 1];
            node->next = plist->next;
            node->prev = plist;
            plist->next->prev = node;
            plist->next = node;
        }
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryPage_AddEntriesToList

// @f4 0x14213eeb0  Scaleform/render/render_containers.h:669
namespace ns_Scaleform_Render_PagedItemBuffer_AddItem_ContextImpl {
namespace Scaleform { namespace Render
{
    namespace ContextImpl
    {
        class Entry;

        class EntryChange
        {
        public:
            Entry* pNode;
            union
            {
                unsigned     ChangeBits;
                EntryChange* pNextFreeNode;
            };
        };
    }

    template<class T, int PageSize>
    class PagedItemBuffer
    {
    public:
        struct Page
        {
            Page*    pNext;
            unsigned Count;
            T        Items[PageSize];
        };

        // src: PC_PDB_2019 0x14213eeb0
        T* AddItem()
        {
            ensureCountAvailable(1);
            return &pLast->Items[pLast->Count++];
        }

    private:
        void ensureCountAvailable(unsigned count);

        Page* pPages;
        Page* pLast;
    };

    template ContextImpl::EntryChange* PagedItemBuffer<ContextImpl::EntryChange, 63>::AddItem();
} }
}   // namespace ns_Scaleform_Render_PagedItemBuffer_AddItem_ContextImpl

// @f4 0x14213ef00  Scaleform/render/Render_Context.cpp:446
namespace ns_Scaleform_Render_ContextImpl_SnapshotPage_Alloc {
struct MemoryHeap {
    virtual void unk00();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl();
    virtual void AllocateAlignImpl();
    virtual void DeallocateAlignImpl();
    virtual void TryAllocateImpl();
    virtual void GetName();
    virtual void Allocate();
    virtual void* Deallocate(uint32_t size, uint32_t align, uint32_t flags);
};

struct SnapshotPage {
    uint64_t unk00;
    uint64_t unk08;
    void* pEntryPage;
    uint64_t unk18;
    uint64_t unk20;
};

SnapshotPage* Scaleform_Render_ContextImpl_SnapshotPage_Alloc(MemoryHeap* pheap, void* pentryPage)
{
    SnapshotPage* node = (SnapshotPage*)pheap->Deallocate(0x268, 0x10, 0);
    if (node == 0)
        return 0;

    node->pEntryPage = pentryPage;
    node->unk00 = 0;
    node->unk08 = 0;
    node->unk18 = 0;
    node->unk20 = 0;
    return node;
}
}   // namespace ns_Scaleform_Render_ContextImpl_SnapshotPage_Alloc

// @f4 0x14213ef50  Scaleform/render/Render_Context.cpp:385
namespace ns_Scaleform_Render_ContextImpl_EntryTable_AllocEntry {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14213ef50
namespace Scaleform {
typedef size_t              UPInt;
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
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
    inline static void SetPrev(ValueType* self, ValueType* what)  { Accessor::SetPrev(self, what);  }
    inline static void SetNext(ValueType* self, ValueType* what)  { Accessor::SetNext(self, what);  }
    inline static const ValueType* GetNext(const ValueType* self) { return Accessor::GetNext(self); }
    inline static       ValueType* GetPrev(ValueType* self)       { return Accessor::GetPrev(self); }
    inline static       ValueType* GetNext(ValueType* self)       { return Accessor::GetNext(self); }
          ValueType* GetFirst()       { return GetNext(&Root); }
    bool IsEmpty()                   const { return GetNext(&Root) == &Root; }
    static void Remove(ValueType* p)
    {
        SetNext(GetPrev(p), GetNext(p));
        SetPrev(GetNext(p), GetPrev(p));
    }
private:
    ValueType Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
class RefCountImplCore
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
class TreeCacheNode;
namespace ContextImpl {
    class Context;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend struct EntryListAccessor;
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
};
struct EntryListAccessor
{
    static void SetPrev(Entry* self, Entry* what)  { self->pPrev = what; }
    static void SetNext(Entry* self, Entry* what)  { self->pNext = what; }
    static const Entry* GetNext(const Entry* self) { return self->pNext; }
    static       Entry* GetPrev(Entry* self)       { return self->pPrev; }
    static       Entry* GetNext(Entry* self)       { return self->pNext; }
};
typedef List2<Entry, EntryListAccessor> EntryList;
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryPage*       GetEntryPage() const       { return pPage; }
    inline EntryData*&      GetDataRef() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    bool            AllocEntryPage();
public:
    Entry*  AllocEntry(EntryData* pdata);
};
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
}}}
namespace Scaleform { namespace Render { namespace ContextImpl {
EntryData*& EntryRef::GetDataRef() const
{
    return pPage->pSnapshotPage->pData[Index];
}
Entry* EntryTable::AllocEntry(EntryData* pdata)
{
    if (FreeNodes.IsEmpty() && !AllocEntryPage())
        return 0;
    Entry* p = FreeNodes.GetFirst();
    FreeNodes.Remove(p);
    EntryRef eref(p);
    eref.GetEntryPage()->UseCount++;
    eref.GetDataRef() = pdata;
    return p;
}
}}}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryTable_AllocEntry

// @f4 0x14213eff0  Scaleform/render/Render_Context.cpp:333
namespace ns_Scaleform_Render_ContextImpl_EntryTable_AllocEntryPage {
namespace Scaleform
{
    typedef size_t UPInt;
    struct AllocInfo;

    // src: Scaleform SDK (Kernel/SF_MemoryHeap.h); overloads sit reversed in the vtable
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(UPInt arena, void* sysAlloc);
        virtual void DestroyArena(UPInt arena);
        virtual bool ArenaIsEmpty(UPInt arena);
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
        virtual void SetLimitHandler(void* handler);
        virtual void SetLimit(UPInt newLimit);
        virtual void AddRef();
        virtual void Release();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

            // src: Scaleform SDK (Kernel/SF_List.h)
            template <class T, class B = T>
            struct ListNode
            {
                ListNode() : pPrev(0), pNext(0) {}
                T* pPrev;
                T* pNext;
            };

            template <class T, class B = T>
            class List
            {
            public:
                void PushBack(T* p)
                {
                    p->pPrev = Root.pPrev;
                    p->pNext = (T*)&Root;
                    Root.pPrev->pNext = p;
                    Root.pPrev = p;
                }
                ListNode<B> Root;
            };

            template <class T, class Accessor>
            class List2
            {
            public:
                T* pFirst;
            };

    namespace Render
    {
        namespace ContextImpl
        {
            class Context;
            class Snapshot;
            class Entry;
            class EntryPage;
            struct EntryListAccessor;

            // src: Scaleform SDK (Render/Render_Context.h)
            class SnapshotPage : public ListNode<SnapshotPage>
            {
            public:
                SnapshotPage(EntryPage* entryPage)
                    : pEntryPage(entryPage), pSnapshot(0), pPrevSnapshotPage(0)
                {
                }


                EntryPage* pEntryPage;           // 10
                Snapshot* pSnapshot;             // 18
                SnapshotPage* pPrevSnapshotPage; // 20
                char Data[0x268 - 0x28];         // 28 entry snapshot data
            };

            class EntryPageBase : public ListNode<EntryPageBase>
            {
            };

            class EntryPage : public EntryPageBase
            {
            public:
                enum { PageSize = 0x1000 - 8 };

                void AddEntriesToList(List2<Entry, EntryListAccessor>* list);

                unsigned UseCount;           // 10
                Snapshot* pSnapshot;         // 18
                SnapshotPage* pSnapshotPage; // 20
                Entry* pFreeEntries;         // 28
            };

            // src: PC_PDB_2019 (Scaleform::Render::ContextImpl::EntryTable)
            class EntryTable
            {
            public:
                bool AllocEntryPage();

                Context* pContext;                                  // 00
                MemoryHeap* pHeap;                                  // 08
                List<EntryPage, EntryPageBase> EntryPages;          // 10
                List2<Entry, EntryListAccessor> FreeNodes;          // 20
                char FreeNodesData[0x58 - 0x28];
                Snapshot* pActiveSnapshot;                          // 58
            };
        }
    }
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace Render { namespace ContextImpl {

// src: PC_PDB_2019 0x14213eff0
bool EntryTable::AllocEntryPage()
{
    EntryPage* page = (EntryPage*)pHeap->Alloc(EntryPage::PageSize, 0x1000);
    if (!page)
        return false;
    memset(page, 0, EntryPage::PageSize);

    void* mem = pHeap->Alloc(sizeof(SnapshotPage), 16);
    page->pSnapshotPage = !mem ? 0 : new(mem) SnapshotPage(page);
    if (!page->pSnapshotPage)
    {
        Scaleform_Memory_pGlobalHeap->Free(page);
        return false;
    }
    page->pFreeEntries = 0;
    page->pSnapshot = pActiveSnapshot;
    page->UseCount = 0;
    page->AddEntriesToList(&FreeNodes);
    EntryPages.PushBack(page);
    return true;
}

}}}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryTable_AllocEntryPage

// @f4 0x14213f3f0  Scaleform/render/render_containers.h:69
namespace ns_Scaleform_Render_LinearHeap_ClearAndRelease {
namespace Scaleform
{
    typedef unsigned char UByte;
    typedef size_t UPInt;

    struct AllocInfo;

    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
        virtual void* Realloc(void* oldPtr, UPInt newSize);
        virtual void Free(void* ptr);
    };

    namespace Render
    {
        class LinearHeap
        {
        public:
            struct PageType
            {
                UByte* pStart;
                UByte* pEnd;
                UByte* pFree;
            };

            void ClearAndRelease();

            MemoryHeap* pHeap;
            UPInt Granularity;
            PageType* pPagePool;
            PageType* pLastPage;
            UPInt MaxPages;
        };
    }
}

// Frees every page (last first) and the page pool itself.
// src: PC_PDB_2019 0x14213f3f0
void Scaleform::Render::LinearHeap::ClearAndRelease()
{
    if (MaxPages)
    {
        PageType* page = pPagePool + MaxPages - 1;
        while (MaxPages--)
        {
            if (page->pStart)
                pHeap->Free(page->pStart);
            --page;
        }
        pHeap->Free(pPagePool);
    }
    pPagePool = pLastPage = 0;
    MaxPages = 0;
}
}   // namespace ns_Scaleform_Render_LinearHeap_ClearAndRelease

// @f4 0x14213f4b0  Scaleform/render/Render_Context.cpp:462
namespace ns_Scaleform_Render_ContextImpl_SnapshotPage_Clone {
// src: PC_PDB_2019 0x14213f4b0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments)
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
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
    };

    // src: PDB 1.10.155 (AllocInHeap)
    class Memory
    {
    public:
        static void* AllocInHeap(MemoryHeap* heap, size_t size, size_t align) { return heap->Alloc(size, align); }
    };

    // src: PDB 1.10.155 (members)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            class EntryPage;
            class EntryData;

            // src: PDB 1.10.155 (base, members, Clone)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                static SnapshotPage* Clone(MemoryHeap* pheap, SnapshotPage* psource);

                EntryPage* pEntryPage;
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];
            };

            SnapshotPage* SnapshotPage::Clone(MemoryHeap* pheap, SnapshotPage* psource)
            {
                SnapshotPage* page = static_cast<SnapshotPage*>(Memory::AllocInHeap(pheap, sizeof(SnapshotPage), 16));
                if (!page)
                {
                    return 0;
                }

                // a copy of the source's entries, linked to it as its newer page
                page->pNext = page->pPrev = 0;
                page->pEntryPage = psource->pEntryPage;
                page->pOlderSnapshotPage = psource;
                page->pNewerSnapshotPage = 0;
                memcpy(page->pData, psource->pData, sizeof(page->pData));

                psource->pNewerSnapshotPage = page;
                return page;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_SnapshotPage_Clone

// @f4 0x14213f5c0  Scaleform/render/Render_Context.cpp:809
void Scaleform_Render_ContextImpl_RenderNotify_ContextReleased(uint64_t self,int64_t context)
{
  *(uint64_t *)(*(int64_t *)(context + 0xa0) + 8) = *(uint64_t *)(context + 0xa8);
  **(uint64_t **)(context + 0xa8) = *(uint64_t *)(context + 0xa0);
  *(uint64_t *)(context + 0xa0) = 0xffffffffffffffff;
  *(uint64_t *)(context + 0xa8) = 0xffffffffffffffff;
  *(uint64_t *)(context + 0x88) = 0;
  *(uint8_t *)(context + 0x91) = 0;
  return;
}

// @f4 0x14213f610  Scaleform/render/Render_Context.cpp:839
void Scaleform_Render_ContextImpl_RenderNotify_EndFrameContextNotify(int64_t self)
{
  int64_t value1;

  for (value1 = *(int64_t *)(self + 0x10); value1 != self + 8; value1 = *(int64_t *)(value1 + 8)
      ) {
    *(uint8_t *)(*(int64_t *)(value1 + 0x10) + 0x91) = 0;
  }
  return;
}

// @f4 0x14213f640  Scaleform/render/Render_Context.h:521
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ContextImpl_RenderNotify_EntryChanges() {
}

// @f4 0x14213f650  Scaleform/render/Render_Context.h:522
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ContextImpl_RenderNotify_EntryDestroy() {
}

// @f4 0x14213f660  Scaleform/render/Render_Context.h:525
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ContextImpl_RenderNotify_EntryFlush() {
}

// @f4 0x14213f670  Scaleform/render/Render_Context.cpp:1428
namespace ns_Scaleform_Render_ContextImpl_Context_ForceUpdateImages {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Snapshot
{
    uint8_t unknown000[0x88];
    uint8_t unknown088;
};

struct Context
{
    uint8_t unknown000[0xc8];
    Snapshot* pSnapshots[4];
    void ForceUpdateImages();
};

void Context::ForceUpdateImages()
{
    Snapshot* snapshot = pSnapshots[0];
    if (snapshot != nullptr)
    {
        snapshot->unknown088 = 1;
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_ForceUpdateImages

// @f4 0x14213f690  Scaleform/render/Render_Context.cpp:479
namespace ns_Scaleform_Render_ContextImpl_SnapshotPage_Free {
struct SnapshotPage;
struct Object2;
struct Object3;
struct MemoryHeap;

struct SnapshotPage
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
    Object2* m20; // +0x20
    void Free();
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct MemoryHeap
{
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
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void SnapshotPage::Free()
{
    if (m20 != 0)
    {
        m20->m18 = m18;
    }
    if (m18 != 0)
    {
        m18->m20 = m20;
    }
    Scaleform_Memory_pGlobalHeap->vf12(this);
}
}   // namespace ns_Scaleform_Render_ContextImpl_SnapshotPage_Free

// @f4 0x14213f6d0  Scaleform/render/Render_Context.cpp:553
namespace ns_Scaleform_Render_ContextImpl_Snapshot_FreeChangeItem {
namespace Scaleform { namespace Render {
class ContextImpl {
public:
    struct EntryChange { void* pNode; EntryChange* pNext; };
    class Snapshot {
    public:
        void FreeChangeItem(EntryChange* pnode);
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        EntryChange* pFreeChangeItems;   // 38
    };
};
}}

// src: PC_PDB_2019 0x14213f6d0
void Scaleform::Render::ContextImpl::Snapshot::FreeChangeItem(EntryChange* pnode) {
    pnode->pNode = 0;
    pnode->pNext = pFreeChangeItems;
    pFreeChangeItems = pnode;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Snapshot_FreeChangeItem

// @f4 0x14213f6f0  Scaleform/render/Render_Context.cpp:400
namespace ns_Scaleform_Render_ContextImpl_EntryTable_FreeEntry {
struct HeapRegion;

struct HeapPageLookup {
    uint8_t unk00[0x28];
    void* slots[1];
};

struct HeapRegion {
    uint8_t unk00[0x10];
    uint32_t count;
    uint8_t unk14[0xc];
    HeapPageLookup* lookup;
};

struct Entry {
    Entry* next;
    Entry* prev;
};

struct EntryTable {
    uint8_t unk00[0x20];
    Entry head;
    void FreeEntry(Entry* node);
};

void Scaleform_Render_ContextImpl_EntryTable_FreeEntryPage(EntryTable* owner, HeapRegion* region);

void EntryTable::FreeEntry(Entry* p)
{
    Entry* previous = this->head.prev;
    Entry* head = &this->head;
    p->next = head;
    p->prev = previous;
    head->prev->next = p;
    head->prev = p;

    uintptr_t address = (uintptr_t)p;
    HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    region->lookup->slots[(uint32_t)index] = 0;

    if (--region->count == 0)
        Scaleform_Render_ContextImpl_EntryTable_FreeEntryPage(this, region);
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryTable_FreeEntry

// @f4 0x14213f900  Scaleform/render/Render_Context.cpp:168
namespace ns_Scaleform_Render_ContextImpl_Entry_GetContext {
struct Header
{
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Block
{
    uint8_t unknown000[0x10];
    void* unknown010;
};

void* Scaleform_Render_ContextImpl_Entry_GetContext(void* address)
{
    Header* header = (Header*)((uintptr_t)address & 0xfffffffffffff000);
    return ((Block*)header->unknown018)->unknown010;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Entry_GetContext

// @f4 0x14213f910  Scaleform/render/Render_Context.cpp:196
namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetDataRef {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {
namespace ContextImpl {

class EntryData;

class EntryPage
{
    uint8_t unknown000[0x20];
public:
    EntryData** unknown020;
};

class EntryRef
{
public:
    EntryPage* pPage;
    unsigned int Index;

    EntryData*& GetDataRef() const;
};

}
}
}

Scaleform::Render::ContextImpl::EntryData*& Scaleform::Render::ContextImpl::EntryRef::GetDataRef() const
{
    EntryPage* page = pPage;
    uint64_t index = static_cast<uint64_t>(Index);
    return page->unknown020[index + 5];
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetDataRef

// @f4 0x14213f930  Scaleform/render/render_containers.h:1081
namespace ns_Scaleform_Render_DepthUpdateArrayPOD_GetDepthUsed {
struct Obj
{
    char pad[8];
    int f;
};

int Scaleform_Render_DepthUpdateArrayPOD_GetDepthUsed(Obj* p)
{
    return p->f;
}
}   // namespace ns_Scaleform_Render_DepthUpdateArrayPOD_GetDepthUsed

// @f4 0x14213f940  Scaleform/render/Render_Context.cpp:188
namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetDisplaySnapshotPage {
struct EntryRef;
struct EntryPage;

struct EntryRef
{
    EntryPage* pPage; // +0x0
    void* GetDisplaySnapshotPage();
};

struct EntryPage
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};


void* EntryRef::GetDisplaySnapshotPage()
{
    return pPage->m28;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetDisplaySnapshotPage

// @f4 0x14213f950  Scaleform/render/Render_Context.cpp:173
struct LocalA { char pad[40]; int f; };
LocalA* Scaleform_Render_ContextImpl_Entry_PropagateNode_GetEntry(int* p) { return (LocalA*)((char*)p - 40); }

// @f4 0x14213f960  Scaleform/render/Render_Context.h:582
namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetEntryPage {
struct EntryRef
{
    void* f;
    void* Scaleform_Render_ContextImpl_EntryRef_GetEntryPage();
};

void* EntryRef::Scaleform_Render_ContextImpl_EntryRef_GetEntryPage()
{
    return f;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetEntryPage

// @f4 0x14213f970  Scaleform/kernel/sf_list.h:376
namespace ns_Scaleform_List2_GetFirst {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List2_GetFirst();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List2_GetFirst()
{
    return form;
}
}   // namespace ns_Scaleform_List2_GetFirst

// @f4 0x14213f980  Scaleform/kernel/sf_list.h:145
namespace ns_Scaleform_List_GetFirst_RenderNotify {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_RenderNotify();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_RenderNotify()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_RenderNotify

// @f4 0x14213f990  Scaleform/kernel/sf_list.h:145
namespace ns_Scaleform_List_GetFirst_EntryPage {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_EntryPage();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_EntryPage()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_EntryPage

// @f4 0x14213f9a0  Scaleform/kernel/sf_list.h:145
namespace ns_Scaleform_List_GetFirst_RTHandle {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_RTHandle();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_RTHandle()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_RTHandle

// @f4 0x14213f9b0  Scaleform/kernel/sf_list.h:145
namespace ns_Scaleform_List_GetFirst_Snapshot {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_Snapshot();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_Snapshot()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_Snapshot

// @f4 0x14213f9c0  Scaleform/kernel/sf_list.h:145
namespace ns_Scaleform_List_GetFirst_Entry {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_Entry();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_Entry()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_Entry

// @f4 0x14213f9d0  Scaleform/kernel/sf_list.h:145
namespace ns_Scaleform_List_GetFirst_SnapshotPage {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_SnapshotPage();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_SnapshotPage()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_SnapshotPage

// @f4 0x14213f9e0  Scaleform/kernel/sf_list.h:145
namespace ns_Scaleform_List_GetFirst_ContextCaptureNotify {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetFirst_ContextCaptureNotify();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetFirst_ContextCaptureNotify()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetFirst_ContextCaptureNotify

// @f4 0x14213f9f0  Scaleform/render/render_containers.h:719
namespace ns_Scaleform_Render_PagedItemBuffer_GetFirstPage {
// src: PC_PDB_2019 0x14213f9f0

namespace Scaleform {
namespace Render {
namespace ContextImpl {

struct Entry {
    Entry* pPrev;        // +0x00 (union with pChange)
    Entry* pNext;        // +0x08 (union with RefCount)
    void* pNative;       // +0x10
    void* pRenderer;     // +0x18
    Entry* pParent;      // +0x20
    struct PropagateNode {
        void* unk00;
        void* unk08;
    } PNode;             // +0x28
};

struct EntryListAccessor {
};

} // namespace ContextImpl

class List2 {
public:
    ContextImpl::Entry Root;   // +0x00

    ContextImpl::Entry* GetLast();
};

ContextImpl::Entry* List2::GetLast()
{
    return Root.pPrev;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_PagedItemBuffer_GetFirstPage

// @f4 0x14213fa00  Scaleform/render/Render_Context.h:583
namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetIndex {
struct EntryRef
{
    char pad[8];
    int f;
    int GetIndex();
};

int EntryRef::GetIndex()
{
    return f;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetIndex

// @f4 0x14213fa10  Scaleform/render/render_containers.h:599
namespace ns_Scaleform_Render_PagedItemBuffer_Page_GetItem {
// src: PC_PDB_2019 0x14213fa10

namespace Scaleform
{
namespace Render
{
namespace ContextImpl
{
class EntryChange
{
public:
    void* pNode;
    unsigned int ChangeBits;
    unsigned int m_padding;
};

class Entry;
}

template <typename T, int PageSize>
class PagedItemBuffer
{
public:
    struct Page
    {
        Page* pNext;
        unsigned int Count;
        T Items[PageSize];

        T& GetItem(unsigned int index) { return Items[index]; }
    };
};
}
}

template class Scaleform::Render::PagedItemBuffer<Scaleform::Render::ContextImpl::EntryChange, 63>;
}   // namespace ns_Scaleform_Render_PagedItemBuffer_Page_GetItem

// @f4 0x14213fa20  Scaleform/kernel/sf_list.h:377
namespace ns_Scaleform_List2_GetLast {
struct Obj
{
    void* f;
    void* Scaleform_List2_GetLast();
};

void* Obj::Scaleform_List2_GetLast()
{
    return f;
}
}   // namespace ns_Scaleform_List2_GetLast

// @f4 0x14213fa30  Scaleform/kernel/sf_list.h:146
namespace ns_Scaleform_List_GetLast_ContextImpl {
struct Obj
{
    void* f;
    void* Scaleform_List_GetLast_ContextImpl();
};

void* Obj::Scaleform_List_GetLast_ContextImpl()
{
    return f;
}
}   // namespace ns_Scaleform_List_GetLast_ContextImpl

// @f4 0x14213fa40  Scaleform/render/Render_Context.h:303
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

uint64_t Scaleform_Render_ContextImpl_Entry_GetNative(UnkObject* obj)
{
    return obj->unk10 & ~(uint64_t)1;
}

// @f4 0x14213fa50  Scaleform/kernel/sf_list.h:360
namespace ns_Scaleform_List2_GetNext_Render_Context {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List2_GetNext_Render_Context();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List2_GetNext_Render_Context()
{
    return form;
}
}   // namespace ns_Scaleform_List2_GetNext_Render_Context

// @f4 0x14213fa60  Scaleform/kernel/sf_list.h:358
namespace ns_Scaleform_List2_GetNext_Render_Context_2 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List2_GetNext_Render_Context_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List2_GetNext_Render_Context_2()
{
    return form;
}
}   // namespace ns_Scaleform_List2_GetNext_Render_Context_2

// @f4 0x14213fa70  Scaleform/kernel/sf_list.h:159
namespace ns_Scaleform_List_GetNext_ContextImpl {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_List_GetNext_ContextImpl();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_List_GetNext_ContextImpl()
{
    return form;
}
}   // namespace ns_Scaleform_List_GetNext_ContextImpl

// @f4 0x14213fa80  Scaleform/render/Render_Context.h:343
namespace ns_Scaleform_Render_ContextImpl_EntryListAccessor_GetNext {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Render_ContextImpl_EntryListAccessor_GetNext();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Render_ContextImpl_EntryListAccessor_GetNext()
{
    return form;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryListAccessor_GetNext

// @f4 0x14213fa90  Scaleform/render/Render_Context.h:341
namespace ns_Scaleform_Render_ContextImpl_EntryListAccessor_GetNext_2 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_Render_ContextImpl_EntryListAccessor_GetNext_2();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_Render_ContextImpl_EntryListAccessor_GetNext_2()
{
    return form;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryListAccessor_GetNext_2

// @f4 0x14213faa0  Scaleform/kernel/sf_list.h:359
namespace ns_Scaleform_List2_GetPrev {
struct Entry
{
    void* f;
};

void* Scaleform_List2_GetPrev(Entry* self)
{
    return self->f;
}
}   // namespace ns_Scaleform_List2_GetPrev

// @f4 0x14213fab0  Scaleform/render/Render_Context.h:342
namespace ns_Scaleform_Render_ContextImpl_EntryListAccessor_GetPrev {
struct Entry
{
    void* f;
};

void* Scaleform_Render_ContextImpl_EntryListAccessor_GetPrev(Entry* self)
{
    return self->f;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryListAccessor_GetPrev

// @f4 0x14213fac0  Scaleform/render/Render_Context.h:311
namespace ns_Scaleform_Render_ContextImpl_Entry_GetRenderDataClean {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace Render {

class TreeCacheNode;

class ContextImpl
{
public:
    class Entry
    {
    public:
        TreeCacheNode* GetRenderDataClean(void) const;
    };
};

}

}

Scaleform::Render::TreeCacheNode* Scaleform_Render_ContextImpl_Entry_GetRenderDataClean(const Scaleform::Render::ContextImpl::Entry* object)
{
    struct EntryData
    {
        uint8_t unknown000[0x18];
        Scaleform::Render::TreeCacheNode* renderDataClean;
    };
    const EntryData* data = (const EntryData*)object;
    return data->renderDataClean != (Scaleform::Render::TreeCacheNode*)0xbad ? data->renderDataClean : nullptr;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Entry_GetRenderDataClean

// @f4 0x14213fad0  Scaleform/render/Render_Context.cpp:783
namespace ns_Scaleform_Render_ContextImpl_RTHandle_GetRenderEntry {
struct RTHandle;
struct HandleData;

struct RTHandle
{
    HandleData* m0; // +0x0
    void* GetRenderEntry();
};

struct HandleData
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
};


void* RTHandle::GetRenderEntry()
{
    if (m0 != 0)
    {
        if (m0->m28 == 1)
        {
            return m0->m30;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_ContextImpl_RTHandle_GetRenderEntry

// @f4 0x14213faf0  Scaleform/render/render_containers.h:598
namespace ns_Scaleform_Render_PagedItemBuffer_Page_GetSize_ContextImpl {
struct Obj
{
    char pad[8];
    int f;
    int Scaleform_Render_PagedItemBuffer_Page_GetSize_ContextImpl();
};

int Obj::Scaleform_Render_PagedItemBuffer_Page_GetSize_ContextImpl()
{
    return f;
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_Page_GetSize_ContextImpl

// @f4 0x14213fb00  Scaleform/render/Render_Context.cpp:180
namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetSnapshot {
struct EntryRef;
struct EntryPage;

struct EntryRef
{
    EntryPage* m0; // +0x0
    void* GetSnapshot();
};

struct EntryPage
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};


void* EntryRef::GetSnapshot()
{
    return m0->m18;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetSnapshot

// @f4 0x14213fb10  Scaleform/render/Render_Context.cpp:184
namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetSnapshotPage {
struct EntryRef;
struct EntryPage;

struct EntryRef
{
    EntryPage* m0; // +0x0
    void* GetSnapshotPage();
};

struct EntryPage
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void* EntryRef::GetSnapshotPage()
{
    return m0->m20;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryRef_GetSnapshotPage

// @f4 0x14213fb20  Scaleform/render/Render_Context.cpp:1031
namespace ns_Scaleform_Render_ContextImpl_Context_HasChanges {
struct Item
{
    uint64_t unk00;
    uint32_t value;
};


struct Snapshot
{
    uint8_t unk00[0x28];
    Item* item;
    uint8_t unk30[0x20];
    ListNode list;
};

struct Context
{
    uint8_t unk00[0x93];
    volatile uint8_t flag;
    uint8_t unk94[0x34];
    Snapshot* sub;
    bool HasChanges();
};

__forceinline bool Cond_1(Item*& item)
{
    return item != 0 && item->value != 0;
}

bool Context::HasChanges()
{
    Snapshot* sub = this->sub;

    Item* item = sub->item;
    if (Cond_1(item))
        goto isTrue;

    ListNode* node = &sub->list;
    if (node->next != node)
        goto isTrue;

    if (flag == 0)
        return false;

isTrue:
    return true;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_HasChanges

// @f4 0x14213fb50  Scaleform/render/Render_Context.h:291
namespace ns_Scaleform_Render_ContextImpl_Entry_Init {
struct Entry;

struct Entry
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    void Init(void* apArg2, void* apArg3);
};

void Entry::Init(void* pnative, void* pchange)
{
    m8 = (void*)1;
    m10 = pnative;
    (&m18)[0] = 0;
    m20 = 0;
    m0 = pchange;
    m30 = 0;
    m28 = 0;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Entry_Init

// @f4 0x14213fb80  Scaleform/render/Render_Context.cpp:200
namespace ns_Scaleform_Render_ContextImpl_EntryRef_IsDestroyed {
// src: PC_PDB_2019 0x14213fb80
// Scaleform::Render::ContextImpl::EntryRef::IsDestroyed

namespace Scaleform { namespace Render {

class EntryPage;

class ContextImpl
{
public:
    class EntryRef
    {
    public:
        bool IsDestroyed() const;

    private:
        EntryPage* pPage;       // 0x00
        unsigned int Index;     // 0x08
    };
};

// One eight-byte entry of a page's table; the destroyed bit is the low bit.
struct EntryInfo
{
    unsigned char m_isDestroyed : 1;
    unsigned char m_reserved : 7;
    unsigned char m_payload[7];
};

// The table itself starts with a 0x28-byte header, then the entries.
struct EntryTable
{
    unsigned char m_header[0x28];
    EntryInfo m_entries[1];
};

class EntryPage
{
public:
    unsigned char m_state[0x20];        // 0x00
    EntryTable* m_table;                // 0x20
};

} } // namespace Scaleform::Render

bool Scaleform::Render::ContextImpl::EntryRef::IsDestroyed() const
{
    return pPage->m_table->m_entries[Index].m_isDestroyed;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryRef_IsDestroyed

// @f4 0x14213fba0  Scaleform/render/Render_Context.h:655
namespace ns_Scaleform_Render_ContextImpl_SnapshotPage_IsDestroyed {
namespace Scaleform
{
namespace Render
{
namespace ContextImpl
{

class EntryData;
struct EntryPage;

template <class T>
class ListNode
{
public:
    T* pPrev;
    T* pNext;
};

enum
{
    PageEntryCount = 72
};

// SnapshotPage holds a table of EntryData pointers for its associated
// EntryPage; the low bit of a slot marks the entry as destroyed.
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage* pEntryPage;
    SnapshotPage* pOlderSnapshotPage;
    SnapshotPage* pNewerSnapshotPage;
    EntryData* pData[PageEntryCount];

    bool IsDestroyed(unsigned index) const;
};

// src: PC_PDB_2019 0x14213fba0
bool SnapshotPage::IsDestroyed(unsigned index) const
{
    return *((uintptr_t*)(void*)&pData[index]) & 1;
}

}
}
}
}   // namespace ns_Scaleform_Render_ContextImpl_SnapshotPage_IsDestroyed

// @f4 0x14213fbb0  Scaleform/kernel/sf_list.h:379
namespace ns_Scaleform_List2_IsEmpty {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool Scaleform_List2_IsEmpty(Object* apArg1)
{
    return (apArg1->m8 == apArg1);
}
}   // namespace ns_Scaleform_List2_IsEmpty

// @f4 0x14213fbc0  Scaleform/kernel/sf_list.h:151
namespace ns_Scaleform_List_IsEmpty_RenderNotify {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool Scaleform_List_IsEmpty_RenderNotify(Object* apArg1)
{
    return (apArg1->m8 == apArg1);
}
}   // namespace ns_Scaleform_List_IsEmpty_RenderNotify

// @f4 0x14213fbd0  Scaleform/kernel/sf_list.h:151
namespace ns_Scaleform_List_IsEmpty_RTHandle {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct NodeOwner;

struct HandleData
{
    uint8_t unknown000[0x10];
};

struct ListNodeHandleData
{
    ListNodeHandleData* next;
    NodeOwner* prev;
    HandleData value;
};

struct List
{
    ListNodeHandleData root;
    bool IsEmpty() const;
};

struct ListPrefix
{
    uint8_t unknown000[0x10];
};

struct NodeOwner : ListPrefix, List
{
};

bool List::IsEmpty() const
{
    const NodeOwner* owner = static_cast<const NodeOwner*>(this);
    return root.prev == owner;
}
}   // namespace ns_Scaleform_List_IsEmpty_RTHandle

// @f4 0x14213fbf0  Scaleform/kernel/sf_list.h:151
namespace ns_Scaleform_List_IsEmpty_Snapshot {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool Scaleform_List_IsEmpty_Snapshot(Object* apArg1)
{
    return (apArg1->m8 == apArg1);
}
}   // namespace ns_Scaleform_List_IsEmpty_Snapshot

// @f4 0x14213fc00  Scaleform/kernel/sf_list.h:151
namespace ns_Scaleform_List_IsEmpty_SnapshotPage {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};


bool Scaleform_List_IsEmpty_SnapshotPage(Object* apArg1)
{
    return (apArg1->m8 == apArg1);
}
}   // namespace ns_Scaleform_List_IsEmpty_SnapshotPage

// @f4 0x14213fc10  Scaleform/kernel/sf_list.h:151
namespace ns_Scaleform_List_IsEmpty_ContextCaptureNotify {
// Scaleform_List_IsEmpty_ContextCaptureNotify: 21 bytes.
// A node of an intrusive list keeps a back pointer to the owner record that sits immediately before it in
// memory; the check answers whether that back pointer is the owner, which is null for the list head. The
// comparison itself is unconditional, as the original is.

// The owner record an intrusive node hangs off.
struct Owner
{
    char m_kFields[0x08];
};

struct Node
{
    char m_kHead[0x08];  // +0x00
    void* m_pBack;       // +0x08
};

bool Scaleform_List_IsEmpty_ContextCaptureNotify(Node* apNode)
{
    void* const pOwner = (apNode != 0) ? (void*)((Owner*)apNode - 1) : 0;

    return apNode->m_pBack == pOwner;
}
}   // namespace ns_Scaleform_List_IsEmpty_ContextCaptureNotify

// @f4 0x14213fc30  Scaleform/render/render_containers.h:714
namespace ns_Scaleform_Render_PagedItemBuffer_IsEmpty {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Page
{
    uint8_t unknown000[8];
    uint32_t unknown008;
};

struct PagedItemBuffer
{
    Page* pPages;
    Page* pLast;
    bool IsEmpty() const;
};

bool PagedItemBuffer::IsEmpty() const
{
    Page* pPages = this->pPages;
    if (pPages == nullptr || pPages->unknown008 == 0)
        return true;
    return false;
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_IsEmpty

// @f4 0x14213fc50  Scaleform/render/Render_Context.h:466
// One flag of the object state word at 0x08: this accessor reads only the
// highest bit of the word.
class FlaggedObject
{
public:
    void* pUnknown;               // 0x00
    unsigned int Settings : 31;   // 0x08
    unsigned int HighBit : 1;     // bit 31 of the word at 0x08
};

// src: unknown (this address has no name in the shared symbol map)
bool Scaleform_Render_ContextImpl_EntryChange_IsNewNode(FlaggedObject* pObject)
{
    return pObject->HighBit;
}

// @f4 0x14213fc60  Scaleform/kernel/sf_list.h:382
namespace ns_Scaleform_List2_IsNull {
// src: PC_PDB_2019 0x14213fc60
// Scaleform::List2<Scaleform::Render::ContextImpl::Entry,
//                  Scaleform::Render::ContextImpl::EntryListAccessor>::IsNull
// The list object is its own sentinel node, so "null" means "the list itself".

namespace Scaleform
{
namespace Render
{

class ContextImpl
{
public:
	// One node of an entry list.
	class Entry
	{
	public:
		char m_links[56];
	};

	// Intrusive list accessors for the entry links.
	struct EntryListAccessor
	{
	};
};

}   // namespace Render
}   // namespace Scaleform

namespace Scaleform
{

template <class T, class Accessor>
class List2 : public T
{
public:
	bool IsNull(const T* p) const;
};

template <class T, class Accessor>
bool List2<T, Accessor>::IsNull(const T* p) const
{
	return p == this;
}

}   // namespace Scaleform

template class Scaleform::List2<Scaleform::Render::ContextImpl::Entry, Scaleform::Render::ContextImpl::EntryListAccessor>;
}   // namespace ns_Scaleform_List2_IsNull

// @f4 0x14213fc70  Scaleform/kernel/sf_list.h:154
namespace ns_Scaleform_List_IsNull_RenderNotify {
// src: PC_PDB_2019 0x14213fc70
//
// Scaleform::List::IsNull: a node pointer names the list's root when it points
// at the list header itself, which is where the root node sits.

namespace Scaleform
{
// One link of a list: the node before it and the node after it.
template <class T>
class ListNode
{
public:
	ListNode<T>* pNext;   // +0
	ListNode<T>* pPrev;   // +8
};

namespace Render
{
namespace ContextImpl
{
struct EntryPageBase
{
};

struct EntryPage : EntryPageBase
{
};
}
}

// The intrusive list: the root node comes first.
template <class T, class U>
class List
{
public:
	bool IsNull(const T* p) const
	{
		return p == (const T*)&Root;
	}

	ListNode<U> Root;   // +0
};

// The unit instantiates the list for the render context's pages.
template class List<Render::ContextImpl::EntryPage, Render::ContextImpl::EntryPageBase>;
}
}   // namespace ns_Scaleform_List_IsNull_RenderNotify

// @f4 0x14213fc80  Scaleform/kernel/sf_list.h:154
namespace ns_Scaleform_List_IsNull_EntryPage {
// src: PC_PDB_2019 0x14213fc80

namespace Scaleform
{
    template <class T>
    class ListNode
    {
    public:
        ListNode* pNext;
        ListNode* pPrev;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            struct EntryPageBase;
            struct EntryPage;
        }
    }

    template <class C, class B>
    class List
    {
    public:
        ListNode<B> Root;

        bool IsNull(const C* p) const;
    };

    template <class C, class B>
    bool List<C, B>::IsNull(const C* p) const
    {
        return p == (const C*)&Root;
    }
}

namespace Scaleform
{
    namespace Render
    {
        namespace ContextImpl
        {
            struct EntryPageBase : public Scaleform::ListNode<EntryPageBase>
            {
            };

            struct EntryPage : public EntryPageBase
            {
            };
        }
    }
}

template bool Scaleform::List<Scaleform::Render::ContextImpl::EntryPage,
                              Scaleform::Render::ContextImpl::EntryPageBase>::IsNull(
    const Scaleform::Render::ContextImpl::EntryPage* p) const;
}   // namespace ns_Scaleform_List_IsNull_EntryPage

// @f4 0x14213fc90  Scaleform/kernel/sf_list.h:154
struct ContextCaptureNotify;

bool Scaleform_List_IsNull_RTHandle(void* pThis, const ContextCaptureNotify* p)
{
    return p == (pThis ? (const ContextCaptureNotify*)((const char*)pThis - 0x10) : 0);
}

// @f4 0x14213fcb0  Scaleform/kernel/sf_list.h:154
namespace ns_Scaleform_List_IsNull_Entry {
// src: PC_PDB_2019 0x14213fcb0

namespace Scaleform {

template <class T>
class ListNode
{
public:
    ListNode* pPrev;
    ListNode* pNext;
    T*        pValue;
};

template <class T, class B>
class List
{
public:
    ListNode<B> Root;

    bool IsNull(const T* p) const;
};

namespace Render {
namespace ContextImpl {

struct EntryPageBase
{
    char BaseData[56];
};

struct EntryPage : EntryPageBase
{
    char Entries[4032];
};

} // namespace ContextImpl
} // namespace Render

template <class T, class B>
bool List<T, B>::IsNull(const T* p) const
{
    return p == reinterpret_cast<const T*>(&Root);
}

template bool List<Render::ContextImpl::EntryPage, Render::ContextImpl::EntryPageBase>::IsNull(
    const Render::ContextImpl::EntryPage* p) const;

} // namespace Scaleform
}   // namespace ns_Scaleform_List_IsNull_Entry

// @f4 0x14213fcc0  Scaleform/kernel/sf_list.h:154
namespace ns_Scaleform_List_IsNull_SnapshotPage {
// src: PC_PDB_2019 0x14213fcc0

namespace Scaleform
{
    template <class T>
    class ListNode
    {
    public:
        ListNode* pNext;
        ListNode* pPrev;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            struct SnapshotPage;
        }
    }

    template <class C, class B>
    class List
    {
    public:
        ListNode<B> Root;

        bool IsNull(const C* p) const;
    };

    template <class C, class B>
    bool List<C, B>::IsNull(const C* p) const
    {
        return p == (const C*)&Root;
    }
}

namespace Scaleform
{
    namespace Render
    {
        namespace ContextImpl
        {
            struct SnapshotPage : public Scaleform::ListNode<SnapshotPage>
            {
            };
        }
    }
}

template bool Scaleform::List<Scaleform::Render::ContextImpl::SnapshotPage,
                              Scaleform::Render::ContextImpl::SnapshotPage>::IsNull(
    const Scaleform::Render::ContextImpl::SnapshotPage* p) const;
}   // namespace ns_Scaleform_List_IsNull_SnapshotPage

// @f4 0x14213fcd0  Scaleform/kernel/sf_list.h:154
namespace ns_Scaleform_List_IsNull_ContextCaptureNotify {
// src: PC_PDB_2019 0x14213fcd0

// A list node wrapper: the node it wraps sits just before the list object.
class List
{
public:
    bool IsNull(MovieDefRootNode const* pNode) const;
};

// Whether the given node is the one this list object carries.
bool List::IsNull(MovieDefRootNode const* p) const
{
    return p == (this ? reinterpret_cast<MovieDefRootNode const*>(this) - 1 : 0);
}
}   // namespace ns_Scaleform_List_IsNull_ContextCaptureNotify

// @f4 0x14213fcf0  Scaleform/render/Render_Context.cpp:1280
namespace ns_Scaleform_Render_ContextImpl_Context_IsShutdownComplete {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ShutdownRequested (Render/Render_Context.h:841).
// src: PC_PDB_2019 0x14213fcf0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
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
class MemoryHeap;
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
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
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
typedef void* ThreadId;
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
class TreeCacheNode;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class EntryChange;
class Context;
class RenderNotify;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
public:
    Lock     LockObject;
};
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
};
struct EntryListAccessor
{
};
typedef List2<Entry, EntryListAccessor> EntryList;
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
struct EntryPage : public EntryPageBase
{
};
class EntryTable
{
    Context*        pContext;
    MemoryHeap*     pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList       FreeNodes;
    Snapshot*       pActiveSnapshot;
};
class Context
{
public:
    bool    IsShutdownComplete() const;
private:
    Lock*    getLock() const { return &pCaptureLock->LockObject; }
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool            MultiThreadedUse;
    bool            NextCaptureCalledInFrame;
    bool   CaptureCalled;
    bool   DIChangesRequired;
    volatile bool   ShutdownRequested;
};
}}}
namespace Scaleform { namespace Render { namespace ContextImpl {
bool Context::IsShutdownComplete() const
{
    Lock::Locker scopeLock(getLock());
    return ShutdownRequested && (pRenderer == 0);
}
}}}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_IsShutdownComplete

// @f4 0x14213fd50  Scaleform/render/render_containers.h:1101
namespace ns_Scaleform_Render_DepthUpdateArrayPOD_Link {
// src: PC_PDB_2019 0x14213fd50
namespace Scaleform { namespace Render {

namespace ContextImpl { class Entry { public: struct PropagateNode { void* pPrev; void* pNext; }; }; }

template <class T> class DepthUpdateArrayPOD
{
public:
    void Link(unsigned int index, T* pnext, T val);
private:
    bool grow(unsigned int size);
public:
    T* pData;
    unsigned int Size;
    unsigned int Reserved;
};

template <class T>
void DepthUpdateArrayPOD<T>::Link(unsigned int index, T* pnext, T val)
{
    if (index >= Reserved && !grow(index + 1))
        return;
    *pnext = pData[index];
    pData[index] = val;
    if (Size < index + 1)
        Size = index + 1;
}

template void DepthUpdateArrayPOD<ContextImpl::Entry::PropagateNode*>::Link(unsigned int, ContextImpl::Entry::PropagateNode**, ContextImpl::Entry::PropagateNode*);

} }
}   // namespace ns_Scaleform_Render_DepthUpdateArrayPOD_Link

// @f4 0x14213fdd0  Scaleform/render/Render_Context.cpp:563
namespace ns_Scaleform_Render_ContextImpl_Snapshot_Merge {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp, Snapshot::Merge
// src: PC_PDB_2019 0x14213fdd0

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
    T* GetFirst() const { return (T*)Root.pNext; }
    T* GetNext(const T* p) const { return p->pNext; }
    bool IsNull(const T* p) const { return (p == (const T*)&Root); }
    bool IsEmpty() const { return Root.pNext == (const T*)&Root; }
    T* GetLast() const { return (T*)Root.pPrev; }
    void Clear() { Root.pNext = Root.pPrev = (T*)&Root; }
    void PushListToFront(List<T, B>& src)
    {
        if (!src.IsEmpty())
        {
            T* pfirst = src.GetFirst();
            T* plast = src.GetLast();
            src.Clear();
            plast->pNext = Root.pNext;
            pfirst->pPrev = (T*)&Root;
            Root.pNext->pPrev = plast;
            Root.pNext = pfirst;
        }
    }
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
    virtual void* v0c();
    virtual void* v0d();
    virtual void* AllocAutoHeap(const void* thisPtr, unsigned __int64 size, void* info);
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
    virtual ~EntryData();
    virtual void ConstructCopy();
    virtual void CopyTo(void* pdest) const;
    virtual void ReleaseNodes() const;
    virtual void Destroy();
};

class EntryChange;

class Entry {
public:
    union { Entry* pPrev; EntryChange* pChange; };
    union { Entry* pNext; UPInt RefCount; };
    EntryData* pNative;
    void* pRenderer;
    Entry* pParent;
    void* PNode[2];

    EntryChange* GetChange() const { return pChange; }
    void SetChange(EntryChange* p) { pChange = p; }
    EntryData* GetNative() const { return (EntryData*)(((UPInt)pNative) & ~UPInt(1)); }
};

struct List2 {
    Entry Root;
    bool IsEmpty() const { return Root.pNext == &Root; }
    Entry* GetFirst() const { return Root.pNext; }
    Entry* GetLast() const { return Root.pPrev; }
    void Clear() { Root.pNext = Root.pPrev = &Root; }
    void PushListToFront(List2& src)
    {
        if (!src.IsEmpty())
        {
            Entry* pfirst = src.GetFirst();
            Entry* plast = src.GetLast();
            src.Clear();
            plast->pNext = Root.pNext;
            pfirst->pPrev = &Root;
            Root.pNext->pPrev = plast;
            Root.pNext = pfirst;
        }
    }
};

enum { Change_Context_NewNode = 0x80000000 };

class EntryChange {
public:
    Entry* pNode;
    union {
        unsigned ChangeBits;
        EntryChange* pNextFreeNode;
    };
    bool IsNewNode() const { return (ChangeBits & Change_Context_NewNode) != 0; }
};

enum { PageEntryCount = 72 };

struct SnapshotPage : public ListNode<SnapshotPage> {
    EntryPage* pEntryPage;
    SnapshotPage* pOlderSnapshotPage;
    SnapshotPage* pNewerSnapshotPage;
    EntryData* pData[PageEntryCount];

    bool IsDestroyed(unsigned index) const { return *((UPInt*)(void*)&pData[index]) & 1; }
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
    SnapshotPage* GetSnapshotPage() const { return pPage->pSnapshotPage; }
    EntryData* GetData() const { return pPage->pSnapshotPage->pData[Index]; }
    EntryData* GetCleanData() const { return pPage->pSnapshotPage->GetCleanData(Index); }
    void SetData_KeepDestroyedBit(EntryData* arg) { pPage->pSnapshotPage->SetData_KeepDestroyedBit(Index, arg); }
    bool IsDestroyed() const { return pPage->pSnapshotPage->IsDestroyed(Index); }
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
private:
    Page* pPages;
    Page* pLast;

    void ensureCountAvailable(unsigned count)
    {
        if (!pLast)
        {
            pLast = pPages = (Page*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(Page), 0);
            pLast->pNext = 0;
            pLast->Count = 0;
        }
        else if ((pLast->Count + count) > ItemsPerPage)
        {
            Page* plast = pLast;
            pLast = (Page*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(Page), 0);
            plast->pNext = pLast;
            pLast->pNext = 0;
            pLast->Count = 0;
        }
    }
public:
    Page* GetFirstPage() const { return pPages; }
    C* AddItem()
    {
        ensureCountAvailable(1);
        C* pitem = &pLast->Items[pLast->Count];
        pLast->Count++;
        return pitem;
    }
};

typedef PagedItemBuffer<EntryChange, (0x400 - 16) / sizeof(EntryChange)> ChangeBuffer;

class HeapNode : public ListNode<HeapNode> {};

class Snapshot : public ListNode<Snapshot> {
public:
    Context* pContext;
    List<SnapshotPage> SnapshotPages;
    ChangeBuffer Changes;
    EntryChange* pFreeChangeNodes;
    List<Entry> PropagateEntrys;
    List2 DestroyedNodes;
    bool ForceUpdateImagesFlag;
    List<HeapNode> Heaps;

    EntryChange* AddChangeItem(Entry* pentry, unsigned changeBits);
    void Merge(Snapshot* pold);
};

EntryChange* Snapshot::AddChangeItem(Entry* pentry, unsigned changeBits)
{
    EntryChange* pnode;

    if (pFreeChangeNodes)
    {
        pnode = pFreeChangeNodes;
        pFreeChangeNodes = pFreeChangeNodes->pNextFreeNode;
    }
    else
    {
        pnode = Changes.AddItem();
    }

    pnode->pNode = pentry;
    pnode->ChangeBits = changeBits;
    return pnode;
}

void Snapshot::Merge(Snapshot* pold)
{
    ChangeBuffer::Page* poldPage = pold->Changes.GetFirstPage();
    while (poldPage)
    {
        unsigned iitem;
        for (iitem = 0; iitem < poldPage->GetSize(); iitem++)
        {
            EntryChange& change = poldPage->GetItem(iitem);
            if (!change.pNode)
                continue;

            EntryRef entryRef(change.pNode);
            SnapshotPage* poldSSPage = entryRef.GetSnapshotPage()->pOlderSnapshotPage;
            EntryData* oldEntryData = poldSSPage->pData[entryRef.GetIndex()];

            if (entryRef.GetData() != oldEntryData)
            {
                if (!change.IsNewNode())
                {
                    if (entryRef.GetCleanData() == oldEntryData)
                    {
                        oldEntryData->CopyTo(change.pNode->GetNative());
                        entryRef.SetData_KeepDestroyedBit(change.pNode->GetNative());
                    }
                    oldEntryData->Destroy();
                }

                if (change.pNode->GetChange() && !entryRef.IsDestroyed())
                {
                    change.pNode->GetChange()->ChangeBits |=
                        (change.ChangeBits & ~Change_Context_NewNode);
                }
            }
            else
            {
                AddChangeItem(change.pNode, change.ChangeBits);
            }
        }
        poldPage = poldPage->pNext;
    }

    if (pold->ForceUpdateImagesFlag)
        ForceUpdateImagesFlag = pold->ForceUpdateImagesFlag;

    DestroyedNodes.PushListToFront(pold->DestroyedNodes);
    Heaps.PushListToFront(pold->Heaps);
}

}}}
}   // namespace ns_Scaleform_Render_ContextImpl_Snapshot_Merge

// @f4 0x142140070  Scaleform/render/Render_Context.cpp:797
namespace ns_Scaleform_Render_ContextImpl_RenderNotify_NewCapture {
struct RenderNotify
{
    RenderNotify* prev;
    RenderNotify* next;
};

struct Context
{
    char pad00[0x88];
    RenderNotify* unk88;
    char pad90[0x10];
    RenderNotify nodeA0;
};

void Scaleform_Render_ContextImpl_RenderNotify_NewCapture(RenderNotify* node, Context* context)
{
    if (context->unk88 != node)
    {
        context->unk88 = node;

        RenderNotify* next = node->next;
        RenderNotify* self = &context->nodeA0;

        self->prev = next;
        self->next = (RenderNotify*)&node->next;

        node->next->next = self;
        node->next = self;
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_RenderNotify_NewCapture

// @f4 0x1421400b0  Scaleform/render/Render_Context.cpp:1383
bool Scaleform_Render_ContextImpl_Context_nextCapture_LockScope(void* self, void** out, void* arg, int flags);
void Scaleform_Render_ContextImpl_Context_nextCapture_NotifyChanges(void* self, void* found, void* arg);

bool Scaleform_Render_ContextImpl_Context_NextCapture(void* self, void* arg, int flags)
{
    void* found = 0;
    bool result = Scaleform_Render_ContextImpl_Context_nextCapture_LockScope(self, &found, arg, flags);
    if (found != 0)
        Scaleform_Render_ContextImpl_Context_nextCapture_NotifyChanges(self, found, arg);
    return result;
}

// @f4 0x142140390  Scaleform/render/Render_Context.cpp:428
namespace ns_Scaleform_Render_ContextImpl_EntryTable_NextSnapshot {
namespace Scaleform {

struct AllocInfo;
class MemoryHeap {
public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    // These three heap methods precede CreateHeap in the interface.
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void SetLimitHandler(LimitHandler*);
    virtual void SetLimit(size_t);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t, const AllocInfo*);
    virtual void* Alloc(size_t, size_t, const AllocInfo*);
};


template<class T> struct ListNode {
    T* pPrev;
    T* pNext;
};
template<class T, class Base> class List {
public:
    Base Root;
};
template<class T, class Accessor> class List2 {
    T Root;
};

namespace Render {
class TreeCacheNode;
namespace ContextImpl {
class Context;
class Snapshot;
class EntryData;
struct EntryPage;
struct EntryChange;
struct EntryListAccessor;

// Member names outside EntryTable are inferred from page and list operations.
class Entry {
    union { EntryChange* pChange; Entry* pPrev; };
    union { size_t RefCount; Entry* pNext; };
    EntryData* pNative;
    TreeCacheNode* pRenderData;
    Entry* pParent;
    struct PropagateNode : ListNode<PropagateNode> {} Propagate;
};

struct EntryPageBase : ListNode<EntryPage> {};
struct SnapshotPage : ListNode<SnapshotPage> {
    EntryPage* pEntryPage;
    SnapshotPage* pOlder;
    SnapshotPage* pNewer;
    EntryData* pData[72]; // One data pointer for each entry in the page.

    static SnapshotPage* Clone(MemoryHeap* heap, SnapshotPage* source)
    {
        SnapshotPage* page = static_cast<SnapshotPage*>(heap->Alloc(sizeof(SnapshotPage), 16, 0));
        if (!page)
            return 0;
        page->pPrev = 0;
        page->pNext = 0;
        page->pEntryPage = source->pEntryPage;
        page->pOlder = source;
        page->pNewer = 0;
        memcpy(page->pData, source->pData, sizeof(page->pData));
        source->pNewer = page;
        return page;
    }
};

struct EntryPage : EntryPageBase {
    unsigned UseCount;
    Snapshot* pSnapshot;
    SnapshotPage* pSnapshotPage;
};

class EntryTable {
    Context* pContext;
    MemoryHeap* pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    List2<Entry, EntryListAccessor> FreeNodes;
    Snapshot* pActiveSnapshot;
public:
    void NextSnapshot(Snapshot* pnewSnapshot);
};

// src: PC_PDB_2019 0x142140390
void EntryTable::NextSnapshot(Snapshot* pnewSnapshot)
{
    for (EntryPage* page = EntryPages.Root.pNext; page != &EntryPages.Root; page = page->pNext) {
        page->pSnapshotPage = SnapshotPage::Clone(pHeap, page->pSnapshotPage);
        page->pSnapshot = pnewSnapshot;
    }
    pActiveSnapshot = pnewSnapshot;
}

} } }
}   // namespace ns_Scaleform_Render_ContextImpl_EntryTable_NextSnapshot

// @f4 0x142140500  Scaleform/render/Render_Context.h:558
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ContextImpl_ContextCaptureNotify_OnCapture() {
}

// @f4 0x142140510  Scaleform/render/Render_Context.h:561
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ContextImpl_ContextCaptureNotify_OnNextCapture() {
}

// @f4 0x142140520  Scaleform/render/Render_Context.h:565
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ContextImpl_ContextCaptureNotify_OnShutdown() {
}

// @f4 0x142140a80  Scaleform/render/Render_Context.cpp:831
namespace ns_Scaleform_Render_ContextImpl_RenderNotify_ReleaseAllContextData {
struct RenderNotify;
struct Object2;
struct ContextNode;
struct Context;
struct ContextLock;

struct RenderNotify
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    ContextNode* m10; // +0x10
    void ReleaseAllContextData();
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct ContextNode
{
    uint8_t pad0[0x10];
    Context* m10; // +0x10
};

struct Context
{
    uint8_t pad0[0x70];
    ContextLock* m70; // +0x70
};

struct ContextLock
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
void Scaleform_Render_ContextImpl_Context_shutdownRendering_NoLock(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void RenderNotify::ReleaseAllContextData()
{
    Object2* sub = (Object2*)&m8;
    if (sub->m8 != sub)
    {
        void* value2;
        ContextLock* value3;
        do
        {
            value2 = m10->m10;
            value3 = m10->m10->m70;
            EnterCriticalSection(&m10->m10->m70->m10);
            Scaleform_Render_ContextImpl_Context_shutdownRendering_NoLock(value2);
            LeaveCriticalSection(&value3->m10);
        } while (sub->m8 != sub);
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_RenderNotify_ReleaseAllContextData

// @f4 0x142140b20  Scaleform/render/Render_Context.cpp:1452
namespace ns_Scaleform_Render_ContextImpl_Context_RemoveCaptureNotify {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* criticalSection);

namespace Scaleform {

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~static_cast<uintptr_t>(0));
        pNext = reinterpret_cast<T*>(~static_cast<uintptr_t>(0));
    }
};

struct Lock
{
    uint64_t cs00;
    uint64_t cs08;
    uint64_t cs10;
    uint64_t cs18;
    uint64_t cs20;

    void DoLock() { EnterCriticalSection(&cs00); }
    void Unlock() { LeaveCriticalSection(&cs00); }

    struct Locker
    {
        Lock* pLock;
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

namespace Render {
namespace ContextImpl {

class Context;

struct ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    virtual ~ContextCaptureNotify() {}
    Context* pOwnedContext;
};

struct ContextLock
{
    uint64_t unk00;
    uint64_t unk08;
    Lock LockObject;
};

class Context
{
public:
    uint64_t pHeap;
    void* CreateThreadId;
    uint64_t table00;
    uint64_t table08;
    uint64_t table10;
    uint64_t table18;
    uint64_t table20;
    uint64_t table28;
    uint64_t table30;
    uint64_t table38;
    uint64_t table40;
    uint64_t table48;
    uint64_t table50;
    uint64_t table58;
    ContextLock* pCaptureLock;

    void RemoveCaptureNotify(ContextCaptureNotify* notify);
};

// src: PC_PDB_2019 0x142140b20
void Context::RemoveCaptureNotify(ContextCaptureNotify* notify)
{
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
}   // namespace ns_Scaleform_Render_ContextImpl_Context_RemoveCaptureNotify

// @f4 0x142140ba0  Scaleform/render/Render_Context.cpp:319
namespace ns_Scaleform_Render_ContextImpl_EntryPage_RemoveEntriesFromList {
// src: PC_PDB_2019 0x142140ba0

namespace Scaleform
{
    namespace Render
    {
        namespace ContextImpl
        {
            class Entry;
            struct EntryListAccessor;

            template <class T, class Accessor>
            class List2;

            // One link of an intrusive list: its neighbours and the payload that
            // follows them.
            struct ListLink
            {
                ListLink* pNext;        // +0x00
                ListLink* pPrev;        // +0x08
                char m_pad0[0x28];      // +0x10
            };

            class EntryPage
            {
            public:
                void RemoveEntriesFromList(List2<Entry, EntryListAccessor>* plist);

            private:
                char m_pad0[0x38];       // +0x00
                ListLink m_lists[72];    // +0x38
            };
        }
    }
}

void Scaleform::Render::ContextImpl::EntryPage::RemoveEntriesFromList(
    Scaleform::Render::ContextImpl::List2<Scaleform::Render::ContextImpl::Entry,
                                          Scaleform::Render::ContextImpl::EntryListAccessor>* plist)
{
    for (unsigned int i = 0; i < 72; ++i)
    {
        ListLink* pLink = &m_lists[i];
        pLink->pNext->pPrev = pLink->pPrev;
        pLink->pPrev->pNext = pLink->pNext;
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryPage_RemoveEntriesFromList

// @f4 0x142140c90  Scaleform/render/Render_Context.cpp:139
namespace ns_Scaleform_Render_ContextImpl_Snapshot_RemoveFromPropagate {
struct Entry;
struct PropagateNode;
struct Object3;

struct Entry
{
    uint8_t pad0[0x28];
    PropagateNode* PNode_pPrev; // +0x28
    Object3* m30; // +0x30
};

struct PropagateNode
{
    uint8_t pad0[0x8];
    void* pNext; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};


int Scaleform_Render_ContextImpl_Snapshot_RemoveFromPropagate(void* apArg1, Entry* e)
{
    e->PNode_pPrev->pNext = e->m30;
    e->m30->m0 = e->PNode_pPrev;
    e->m30 = 0;
    e->PNode_pPrev = 0;
    return 0;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Snapshot_RemoveFromPropagate

// @f4 0x142140cc0  Scaleform/kernel/sf_list.h:49
void Scaleform_ListNode_RemoveNode_RenderNotify(int64_t *self)
{
  *(int64_t *)(*self + 8) = self[1];
  *(int64_t *)self[1] = *self;
  *self = -1;
  self[1] = -1;
  return;
}

// @f4 0x142140cf0  Scaleform/kernel/sf_list.h:49
void Scaleform_ListNode_Scaleform_Render_ContextImpl_EntryPageBase_RemoveNode(int64_t *self)
{
  *(int64_t *)(*self + 8) = self[1];
  *(int64_t *)self[1] = *self;
  *self = -1;
  self[1] = -1;
  return;
}

// @f4 0x142140d20  Scaleform/kernel/sf_list.h:49
void Scaleform_ListNode_RemoveNode_RTHandle(int64_t *self)
{
  *(int64_t *)(*self + 0x18) = self[1];
  *(int64_t *)(self[1] + 0x10) = *self;
  *self = -1;
  self[1] = -1;
  return;
}

// @f4 0x142140d50  Scaleform/kernel/sf_list.h:49
void Scaleform_ListNode_RemoveNode_Snapshot(int64_t *self)
{
  *(int64_t *)(*self + 8) = self[1];
  *(int64_t *)self[1] = *self;
  *self = -1;
  self[1] = -1;
  return;
}

// @f4 0x142140d80  Scaleform/kernel/sf_list.h:49
void Scaleform_ListNode_RemoveNode_Entry(int64_t *self)
{
  *(int64_t *)(*self + 8) = self[1];
  *(int64_t *)self[1] = *self;
  *self = -1;
  self[1] = -1;
  return;
}

// @f4 0x142140db0  Scaleform/kernel/sf_list.h:49
void Scaleform_ListNode_Scaleform_Render_ContextImpl_SnapshotPage_RemoveNode(int64_t *self)
{
  *(int64_t *)(*self + 8) = self[1];
  *(int64_t *)self[1] = *self;
  *self = -1;
  self[1] = -1;
  return;
}

// @f4 0x142140de0  Scaleform/kernel/sf_list.h:49
void Scaleform_ListNode_RemoveNode_ContextCaptureNotify(int64_t *self)
{
  *(int64_t *)(*self + 0x10) = self[1];
  *(int64_t *)(self[1] + 8) = *self;
  *self = -1;
  self[1] = -1;
  return;
}

// @f4 0x142140ea0  Scaleform/render/Render_Context.cpp:1435
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_ContextImpl_Context_SetCaptureThreadId() {
}

// @f4 0x142140eb0  Scaleform/render/Render_Context.h:302
namespace ns_Scaleform_Render_ContextImpl_Entry_SetChange {
namespace Scaleform {
namespace Render {
namespace ContextImpl {

struct EntryChange;

class Entry {
public:
    EntryChange* pChange;

    void SetChange(EntryChange* p);
};

// src: PC_PDB_2019 0x142140eb0
void Entry::SetChange(EntryChange* p) {
    pChange = p;
}

}  // namespace ContextImpl
}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_ContextImpl_Entry_SetChange

// @f4 0x142140ec0  Scaleform/render/Render_Context.cpp:192
void Scaleform_Render_ContextImpl_EntryRef_SetData_KeepDestroyedBit(int64_t *self,uint64_t arg)
{
  uint64_t *value1;
  uint32_t value2;
  int64_t value3;

  value2 = *(uint32_t *)(self + 1);
  value3 = *(int64_t *)(*self + 0x20);
  value1 = (uint64_t *)(value3 + 0x28 + (uint64_t)value2 * 8);
  *value1 = *value1 & 1;
  value1 = (uint64_t *)(value3 + 0x28 + (uint64_t)value2 * 8);
  *value1 = *value1 | arg;
  return;
}

// @f4 0x142140ee0  Scaleform/render/Render_Context.h:657
struct FlagsArray
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t flags[1];
};

void Scaleform_Render_ContextImpl_SnapshotPage_SetData_KeepDestroyedBit(FlagsArray* obj, uint32_t index, uint64_t value)
{
    obj->flags[index] &= 1;
    obj->flags[index] |= value;
}

// @f4 0x142140ef0  Scaleform/kernel/sf_list.h:356
// Store the next-entry link on the given list node.
void Scaleform_List2_SetNext(BSSimpleList<void*>* self, BSSimpleList<void*>* what) {
    self->m_pkNext = what;
}

// @f4 0x142140f00  Scaleform/render/Render_Context.h:339
// An entry in the context's doubly linked list. The list link occupies the
// first two pointer-sized words, with the forward link at offset 8.
struct FUN_Entry {
    void* pPrev;
    void* pNext;
    void* pNative;
    void* pRenderer;
    void* pParent;
    void* pChange;
    void* PNode;
};

// Point the entry's forward link at the supplied entry.
void Scaleform_Render_ContextImpl_EntryListAccessor_SetNext(FUN_Entry* self, FUN_Entry* what)
{
    self->pNext = what;
}

// @f4 0x142140f10  Scaleform/kernel/sf_list.h:355
namespace ns_Scaleform_List2_SetPrev {
// src: PC_PDB_2019 0x142140f10
namespace Scaleform { namespace Render { namespace ContextImpl { class Entry; } } }
namespace Scaleform {
namespace Render {
namespace ContextImpl {
class EntryListAccessor {
public:
    static void SetPrev(class Scaleform::Render::ContextImpl::Entry *, class Scaleform::Render::ContextImpl::Entry *);
};
}
}
}

void Scaleform::Render::ContextImpl::EntryListAccessor::SetPrev(class Scaleform::Render::ContextImpl::Entry * self, class Scaleform::Render::ContextImpl::Entry * what)
{
    *reinterpret_cast<class Scaleform::Render::ContextImpl::Entry **>(const_cast<char*>(reinterpret_cast<const char*>(self))) = what;
}
}   // namespace ns_Scaleform_List2_SetPrev

// @f4 0x142140f20  Scaleform/render/Render_Context.h:338
namespace ns_Scaleform_Render_ContextImpl_EntryListAccessor_SetPrev {
struct Entry
{
    __int64 f;
};

void Scaleform_Render_ContextImpl_EntryListAccessor_SetPrev(Entry* self, __int64 what)
{
    self->f = what;
}
}   // namespace ns_Scaleform_Render_ContextImpl_EntryListAccessor_SetPrev

// @f4 0x142140f30  Scaleform/render/Render_Context.h:313
namespace ns_Scaleform_Render_ContextImpl_Entry_SetRenderDataAsBAD {
struct Entry;

struct Entry
{
    uint8_t pad0[0x18];
    __int64 m18; // +0x18
    void SetRenderDataAsBAD();
};


void Entry::SetRenderDataAsBAD()
{
    m18 = 0xbad;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Entry_SetRenderDataAsBAD

// @f4 0x142140f40  Scaleform/render/Render_Context.cpp:1209
#pragma push_macro("WIN32_LEAN_AND_MEAN")
namespace ns_Scaleform_Render_ContextImpl_Context_Shutdown {
#define WIN32_LEAN_AND_MEAN

namespace Scaleform {

// src: PC_PDB_2019 for type names. Field names describe their inferred roles.
class MemoryHeap;
class AcquireInterface {
public:
    virtual ~AcquireInterface();
};

class RefCountImpl {
public:
    virtual ~RefCountImpl();

private:
    int RefCount;
};

class Waitable : public RefCountImpl {
public:
    virtual ~Waitable();

private:
    struct HandlerArray;
    HandlerArray* pHandlers;
};

class Mutex : public Waitable, public AcquireInterface {
private:
    class AlreadyLockedAcquireInterface : public AcquireInterface {
        Mutex* pMutex;
    };

    class MutexImpl;
    MutexImpl* pImpl;
    AlreadyLockedAcquireInterface AlreadyLocked;
};

class WaitCondition {
    class WaitConditionImpl;
    WaitConditionImpl* pImpl;
};

class Event : public Waitable {
public:
    Event(bool initialState, bool multiWait);
    virtual ~Event();
    bool Wait(unsigned delay = INFINITE);

private:
    Mutex StateMutex;
    WaitCondition StateWaitCondition;
    bool State;
    bool Temporary;
};

// Placement construction and destruction of the event.
extern void Scaleform_Event_ctor(Event* event, bool initialState, bool multiWait);
extern void Scaleform_Event_dtor(Event* event);

// src: PC_PDB_2019 List and ListNode names, circular intrusive list links.
template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;

    void RemoveNode() {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~uintptr_t(0));
        pNext = reinterpret_cast<T*>(~uintptr_t(0));
    }
};

template <class T, class B = T>
class List {
public:
    T* GetFirst() const { return Root.pNext; }
    static T* GetNext(const T* node) { return node->pNext; }
    bool IsNull(const T* node) const { return node == static_cast<const T*>(&Root); }
    bool IsEmpty() const {
        const T* end = static_cast<const T*>(&Root);
        return Root.pNext == end;
    }

private:
    ListNode<B> Root;
};

namespace Render {

// src: PC_PDB_2019 ThreadCommand and ThreadCommandQueue names.
class ThreadCommand {
public:
    virtual ~ThreadCommand();
    virtual void Execute();
};

class ThreadCommandQueue {
public:
    virtual ~ThreadCommandQueue();
    virtual bool PushThreadCommand(ThreadCommand* command);
};

namespace ContextImpl {

// src: PC_PDB_2019 type names. The supporting field names are inferred from their roles.
class Context;
class Snapshot;
class RenderNotify;
struct EntryPage;

class Entry {
public:
    void clearHasRTHandle() { RenderDataAndFlags &= ~uintptr_t(1); }

private:
    void* pNative;
    Entry* pParent;
    uintptr_t RenderDataAndFlags;
};

class EntryTable {
    MemoryHeap* pHeap;
    Context* pContext;
    Snapshot* pActiveSnapshot;
    List<EntryPage> Pages;
    List<EntryPage> FreePages;
    List<Entry> FreeEntries;
    List<Entry> DestroyedEntries;
    size_t EntryCount;
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify> {
public:
    virtual ~ContextCaptureNotify();
    virtual void OnCapture();
    virtual void OnNextCapture(RenderNotify* renderer);
    virtual void OnShutdown(bool waitFlag);
};

class ContextLock : public RefCountImpl {
public:
    virtual ~ContextLock();

    void Lock() { EnterCriticalSection(&CaptureLock); }
    void Unlock() { LeaveCriticalSection(&CaptureLock); }

private:
    CRITICAL_SECTION CaptureLock;

public:
    Context* pContext;
};

class RenderNotify {
public:
    virtual ~RenderNotify();

    struct ContextNode : ListNode<ContextNode> {
        Context* pContext;
    };

private:
    friend class Context;
    List<ContextNode> ActiveContexts;
    ThreadCommandQueue* pCommandQueue;
    ThreadCommand ServiceCommand;
};

class RTHandle {
public:
    struct HandleData : RefCountImpl, ListNode<HandleData> {
        virtual ~HandleData();

        enum HandleState {
            PreCapture,
            Valid,
            Dead
        };

        ContextLock* pContextLock;
        HandleState State;
        Entry* pEntry;
    };
};

class CaptureLockScope {
public:
    explicit CaptureLockScope(ContextLock* lock) : pLock(lock) { pLock->Lock(); }
    ~CaptureLockScope() { pLock->Unlock(); }

private:
    ContextLock* pLock;
};

// src: PC_PDB_2019 Context layout and member names.
class Context {
public:
    void Shutdown(bool waitFlag);

private:
    void handleFinalizingSnaphot();
    void shutdownRendering_NoLock();

    void clearRTHandleList() {
        while (!RTHandleList.IsEmpty()) {
            RTHandle::HandleData* handle = RTHandleList.GetFirst();
            handle->RemoveNode();
            Entry* entry = handle->pEntry;
            handle->State = RTHandle::HandleData::Dead;
            if (entry)
                entry->clearHasRTHandle();
            handle->pEntry = nullptr;
        }
    }

    MemoryHeap* pHeap;
    void* CreateThreadId;
    EntryTable Table;
    ContextLock* pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify* pRenderer;
    bool MultiThreadedUse;
    bool NextCaptureCalledInFrame;
    volatile bool CaptureCalled;
    volatile bool DIChangesRequired;
    volatile bool ShutdownRequested;
    Event* volatile pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot* pSnapshots[4];
    uint64_t SnapshotFrameIds[4];
    uint64_t FinalizedFrameId;
};

// src: PC_PDB_2019 0x142140f40
void Context::Shutdown(bool waitFlag) {
    for (ContextCaptureNotify* notify = CaptureNotifyList.GetFirst();
         !CaptureNotifyList.IsNull(notify);) {
        ContextCaptureNotify* next = CaptureNotifyList.GetNext(notify);
        notify->OnShutdown(waitFlag);
        notify = next;
    }
    DIChangesRequired = false;

    for (;;) {
        bool wait = false;
        {
            ContextLock* lock = pCaptureLock;
            lock->Lock();
            handleFinalizingSnaphot();
            ShutdownRequested = true;
            if (waitFlag) {
                if (pRenderer != nullptr) {
                    if (MultiThreadedUse != false)
                        wait = true;
                    else
                        shutdownRendering_NoLock();
                }
                if (!wait) {
                    clearRTHandleList();
                    pCaptureLock->pContext = nullptr;
                }
            }
            lock->Unlock();
        }

        if (!wait)
            return;

        std::aligned_storage<sizeof(Event), __alignof(Event)>::type eventStorage;
        Event* waitEvent = reinterpret_cast<Event*>(&eventStorage);
        Scaleform_Event_ctor(waitEvent, false, false);
        {
            ContextLock* lock = pCaptureLock;
            lock->Lock();
            if (pRenderer != nullptr) {
                pShutdownEvent = waitEvent;
                if (pRenderer->pCommandQueue)
                    pRenderer->pCommandQueue->PushThreadCommand(&pRenderer->ServiceCommand);
            } else {
                wait = false;
            }
            lock->Unlock();
        }
        if (wait)
            waitEvent->Wait();
        Scaleform_Event_dtor(waitEvent);
    }
}

} // namespace ContextImpl
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_ContextImpl_Context_Shutdown
#pragma pop_macro("WIN32_LEAN_AND_MEAN")

// @f4 0x142141100  Scaleform/render/Render_Context.cpp:1467
namespace ns_Scaleform_Render_ContextImpl_Context_ShutdownRendering {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void Scaleform_Render_ContextImpl_Context_shutdownRendering_NoLock(uint64_t);

void Scaleform_Render_ContextImpl_Context_ShutdownRendering(int64_t self)
{
  int64_t value1;

  value1 = *(int64_t *)(self + 0x70);
  EnterCriticalSection((void *)(value1 + 0x10));
  Scaleform_Render_ContextImpl_Context_shutdownRendering_NoLock((uint64_t)(self));
                     LeaveCriticalSection((void *)(value1 + 0x10));
  return;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_ShutdownRendering

// @f4 0x142141140  Scaleform/render/Render_Context.cpp:270
// src: PC_PDB_2019 0x142141140
struct PropNode
{
    void* prev;
    void* next;
};

struct PageHeader
{
    unsigned char pad[0x18];
    void* owner;
};

struct ListOwner
{
    unsigned char pad[0x40];
    PropNode* head;
};

void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(void* self)
{
    PropNode* node = reinterpret_cast<PropNode*>(static_cast<char*>(self) + 0x28);
    uintptr_t page = reinterpret_cast<uintptr_t>(self) & ~uintptr_t(0xfff);
    PageHeader* header = reinterpret_cast<PageHeader*>(page);
    ListOwner* lists = reinterpret_cast<ListOwner*>(header->owner);

    PropNode** slot = &lists->head;
    node->prev = *slot;
    node->next = slot;
    (*slot)->next = node;
    *slot = node;
}

// @f4 0x142141170  Scaleform/render/Render_Context.h:280
unsigned int Scaleform_Render_ContextImpl_Entry_badRenderData() { return 0xbad; }

// @f4 0x142141180  Scaleform/render/Render_Context.h:275
namespace ns_Scaleform_Render_ContextImpl_Entry_clearHasRTHandle {
// src: PC_PDB_2019 0x142141180
namespace Scaleform { namespace Render { namespace ContextImpl {

class Entry
{
protected:
    void clearHasRTHandle();

private:
    unsigned char _pad0[0x10];
    unsigned __int64 _flags;      // offset 0x10
    unsigned char _pad1[0x20];
};

void Entry::clearHasRTHandle()
{
    _flags &= ~static_cast<unsigned __int64>(1);
}

}}}
}   // namespace ns_Scaleform_Render_ContextImpl_Entry_clearHasRTHandle

// @f4 0x142141190  Scaleform/render/Render_Context.cpp:997
namespace ns_Scaleform_Render_ContextImpl_Context_clearRTHandle {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ListNode
    {
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pPrev = reinterpret_cast<T*>(UPInt(-1));
            pNext = reinterpret_cast<T*>(UPInt(-1));
        }

        T* pPrev;
        T* pNext;
    };

    template<class T, class B = T>
    class List
    {
    public:
        T* GetFirst() const { return (T*)Root.pNext; }
        bool IsNull(const T* p) const { return p == (const T*)&Root; }

        ListNode<B> Root;
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    namespace Render { namespace ContextImpl
    {
        class EntryData;
        class Context;

        class Entry
        {
        public:
            enum { HasRTHandle = 1 };

            void ClearHasRTHandle()
            {
                pNative = reinterpret_cast<EntryData*>(reinterpret_cast<UPInt>(pNative) & ~UPInt(HasRTHandle));
            }

            Entry*     pPrev;
            Entry*     pNext;
            EntryData* pNative;
        };

        class RTHandle
        {
        public:
            enum HandleState
            {
                State_Valid,
                State_Captured,
                State_Dead
            };

            class HandleData : public RefCountImplCore, public ListNode<HandleData>
            {
            public:
                Context*    pContext;
                HandleState State;
                Entry*      pEntry;
            };
        };

        class Context
        {
        private:
            void clearRTHandle(Entry* entry);

            void*    pHeap;
            void*    CreateThreadId;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
            uint64_t unk68;
            void*    pCaptureLock;
            uint64_t unk78;
            uint64_t unk80;
            void*    pRenderer;
            bool     MultiThreadedUse;
            bool     NextCaptureCalledInFrame;
            bool     CaptureCalled;
            bool     DIChangesRequired;
            bool     ShutdownRequested;
            void*    pShutdownEvent;
            uint64_t unkA0;
            uint64_t unkA8;
            uint64_t unkB0;
            List<RTHandle::HandleData> RTHandleList;
        };

        // src: PC_PDB_2019 0x142141190
        void Context::clearRTHandle(Entry* entry)
        {
            RTHandle::HandleData* data = RTHandleList.GetFirst();
            while (!RTHandleList.IsNull(data))
            {
                if (data->pEntry == entry)
                {
                    data->RemoveNode();
                    data->State = RTHandle::State_Dead;
                    data->pEntry = 0;
                    entry->ClearHasRTHandle();
                    return;
                }
                data = data->pNext;
            }
        }
    } }
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_clearRTHandle

// @f4 0x142141200  Scaleform/render/Render_Context.cpp:1017
namespace ns_Scaleform_Render_ContextImpl_Context_clearRTHandleList {
namespace Scaleform {

template<class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pNext = pPrev = (T*)-1;
    }
};

template<class T, class B = T>
class List
{
public:
    ListNode<B> Root;
    T* GetFirst() { return Root.pNext; }
    bool IsNull(const T* p) const { return p == static_cast<const T*>(&Root); }
    bool IsEmpty() const { return IsNull(Root.pNext); }
};

namespace Render { namespace ContextImpl {

struct HandleTarget { uint8_t pad[0x10]; uint64_t flags; };

struct HandleDataBase { uint64_t pad[2]; };

struct HandleData : public HandleDataBase, public ListNode<HandleData>
{
    uint64_t pad20;
    uint32_t State;
    uint32_t pad2c;
    HandleTarget* pObject;

    void Unbind()
    {
        State = 2;
        if (pObject)
            pObject->flags &= ~(uint64_t)1;
        pObject = 0;
    }
};

class Context
{
public:
    void clearRTHandleList();
    uint8_t pad[0xb8];
    List<HandleData, HandleData> RTHandleList;
};

// src: PC_PDB_2019 0x142141200
void Context::clearRTHandleList()
{
    while (!RTHandleList.IsEmpty())
    {
        HandleData* h = RTHandleList.GetFirst();
        h->RemoveNode();
        h->Unbind();
    }
}

}}
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_clearRTHandleList

// @f4 0x142141270  Scaleform/render/Render_Context.cpp:916
namespace ns_Scaleform_Render_ContextImpl_Context_createEntryHelper {
struct Context;
struct EntryData;
struct MemoryHeap;
struct Entry;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Context
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xb7];
    void* mc8; // +0xc8
    Entry* createEntryHelper(EntryData* apArg2);
};

struct EntryData
{
    virtual void vf0() throw();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5() throw();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf10();
    virtual void vf9();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Entry
{
    void* m0; // +0x0
    __int64 m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned char m28; // +0x28
};

struct Object5
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x18];
    Object7* m18; // +0x18
};

struct Object7
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

struct Object8
{
    Object9* m0; // +0x0
};

struct Object9
{
    char pad0[0x8];
    void* m8; // +0x8
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void* Scaleform_Render_ContextImpl_Snapshot_AddChangeItem(void*, Entry*, unsigned int);
Entry* Scaleform_Render_ContextImpl_EntryTable_AllocEntry(void*, void*) throw();
Entry* Context::createEntryHelper(EntryData* pdata)
{
    if (pdata == 0)
    {
        return 0;
    }
    Entry* result = (Entry*)(Scaleform_Render_ContextImpl_EntryTable_AllocEntry(&m10, pdata));
    if (!result)
    {
        pdata->vf4();
        Scaleform_Memory_pGlobalHeap->vf12(pdata);
        return 0;
    }
    (&result->m0)[0] = (Scaleform_Render_ContextImpl_Snapshot_AddChangeItem((mc8), result, 0x80000000));
    (&result->m10)[0] = pdata;
    result->m8 = 1;
    result->m18 = 0;
    result->m20 = 0;
    Object5* sub;
    sub = (Object5*)&result->m28;
    sub->m8 = 0;
    Object6* sub2 = (Object6*)(0xfffffffffffff000 & ((unsigned __int64)result));
    sub->m0 = 0;
    Object8* value7;
    value7 = (Object8*)&sub2->m18->m40;
    sub->m0 = sub2->m18->m40;
    sub->m8 = value7;
    value7->m0->m8 = sub;
    (&value7->m0)[0] = (Object9*)sub;
    return result;
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_createEntryHelper

// @f4 0x1421414d0  Scaleform/render/Render_Context.cpp:980
namespace ns_Scaleform_Render_ContextImpl_Context_destroyNativeNodes {
struct Object1478a0;

struct Node
{
    Node* prev;
    Node* next;
    uintptr_t taggedObject;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct EntryData
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
};

struct MemoryHeap
{
    virtual void unk00(EntryData* object) = 0;
    virtual void unk08(EntryData* object) = 0;
    virtual void unk10(EntryData* object) = 0;
    virtual void unk18(EntryData* object) = 0;
    virtual void unk20(EntryData* object) = 0;
    virtual void unk28(EntryData* object) = 0;
    virtual void unk30(EntryData* object) = 0;
    virtual void unk38(EntryData* object) = 0;
    virtual void unk40(EntryData* object) = 0;
    virtual void unk48(EntryData* object) = 0;
    virtual void unk50(EntryData* object) = 0;
    virtual void unk58(EntryData* object) = 0;
    virtual void unk60(EntryData* object) = 0;
};

extern Object1478a0* Scaleform_Memory_pGlobalHeap;

struct Table
{
    uint8_t unk00[0x28];
    void* slots[1];
};

struct Block
{
    uint8_t unk00[0x10];
    uint32_t refCount;
    uint8_t unk14[0x0c];
    Table* table;
    uint8_t unk28[0x10];
    Node nodes[1];
};

struct Context
{
    uint8_t unk00[0x10];
    Node* links[4];
    Node tail;
    void destroyNativeNodes(Node* source);
};

void Scaleform_Render_ContextImpl_EntryTable_FreeEntryPage(Node** head, Block* block);

void Context::destroyNativeNodes(Node* destroyList)
{
    Node* node = destroyList->next;
    if (node == destroyList)
        return;

    Node** head = &links[0];

    while (node != destroyList)
    {
        node->prev->next = node->next;
        node->next->prev = node->prev;

        ((EntryData*)(node->taggedObject & ~(uintptr_t)1))->unk20();
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60((EntryData*)(node->taggedObject & ~(uintptr_t)1));
        node->taggedObject = 0;

        Node* tail = (Node*)(head + 4);
        node->next = tail->next;
        node->prev = tail;
        tail->next->prev = node;
        tail->next = node;

        Block* block = (Block*)((uintptr_t)node & ~(uintptr_t)0xFFF);
        uint32_t index = (uint32_t)(node - block->nodes);
        block->table->slots[index] = nullptr;
        if (--block->refCount == 0)
            Scaleform_Render_ContextImpl_EntryTable_FreeEntryPage(head, block);

        node = destroyList->next;
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_destroyNativeNodes

// @f4 0x1421415d0  Scaleform/render/Render_Context.cpp:940
namespace ns_Scaleform_Render_ContextImpl_Context_destroySnapshot {
namespace Scaleform {
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void CreateHeap();
    virtual void SetGranularity();
    virtual void* AllocAligned();
    virtual void* AllocAutoHeap();
    virtual void* AllocAutoHeapAligned();
    virtual void* Alloc();
    virtual void* Realloc();
    virtual void Free(void* buffer);
};

namespace Render {
namespace ContextImpl {
class Entry;
struct EntryListAccessor;
struct EntryPage;

class EntryData {
public:
    virtual ~EntryData();
    virtual void* Clone();
    virtual void Assign();
    virtual void Propagate();
    virtual void ReleaseNodes() const;
};
struct SnapshotPage;

struct SnapshotPageLink {
    SnapshotPage* previous;
    SnapshotPage* next;
};

struct SnapshotPage : SnapshotPageLink {
    EntryPage* owner;
    SnapshotPage* previousVersion;
    SnapshotPage* nextVersion;
    EntryData* data[1];
};

class Entry {
public:
    EntryData* GetSnapshotData() const;

private:
    unsigned char state[0x38];
};

struct EntryPage {
    unsigned char header[0x30];
    SnapshotPage* snapshot;
    Entry entries[1];
};

inline EntryData* Entry::GetSnapshotData() const {
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(0xfff));
    const ptrdiff_t offset = reinterpret_cast<const char*>(this) - reinterpret_cast<const char*>(page);
    const unsigned int index =
        static_cast<unsigned int>((offset - ptrdiff_t(offsetof(EntryPage, entries))) / ptrdiff_t(sizeof(Entry)));
    return page->snapshot->data[index];
}

struct EntryChange {
    Entry* entry;
    unsigned int flags;

    bool SkipsRelease() const { return ((flags >> 31) & 1) != 0; }
};

struct ChangePage {
    ChangePage* next;
    unsigned int count;
    EntryChange entries[63];
};
}
}

template <class T, class Accessor>
class List2 {
    void* head;
    void* tail;
};

namespace Render {
namespace ContextImpl {
class Snapshot {
public:
    ~Snapshot();

    unsigned char state[0x18];
    SnapshotPageLink pages;
    ChangePage* firstChangePage;
    unsigned char changeBufferState[0x20];
    List2<Entry, EntryListAccessor> destroyedEntries;
};
}
}
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {
namespace ContextImpl {
class Context {
private:
    void destroyNativeNodes(List2<Entry, EntryListAccessor>& entries);
    void destroySnapshot(Snapshot* snapshot);
};

// src: PC_PDB_2019 0x1421415d0
void Context::destroySnapshot(Snapshot* p) {
    if (!p)
        return;

    for (SnapshotPage* page = p->pages.next; page != &p->pages; page = page->next) {
        if (page->owner)
            page->owner->snapshot = page;
    }
    for (ChangePage* page = p->firstChangePage; page; page = page->next) {
        for (unsigned int index = 0; index < page->count; ++index) {
            const EntryChange& change = page->entries[index];
            Entry* entry = change.entry;
            if (entry && !change.SkipsRelease())
                entry->GetSnapshotData()->ReleaseNodes();
        }
    }
    destroyNativeNodes(p->destroyedEntries);
    p->~Snapshot();
    Scaleform_Memory_pGlobalHeap->Free(p);
}
}
}
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_destroySnapshot

// @f4 0x142141700  Scaleform/render/render_containers.h:607
namespace ns_Scaleform_Render_PagedItemBuffer_ensureCountAvailable_ContextImpl {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Page
{
    Page* next;
    uint32_t count;
    uint8_t unknown00c[0x3f4];
};

struct PagedItemBuffer
{
    Page* first;
    Page* current;
    void ensureCountAvailable(uint32_t count);
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual Page* unknown070(void* object, uint32_t size, uint32_t flags);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void PagedItemBuffer::ensureCountAvailable(uint32_t count)
{
    Page* page = current;
    if (page == NULL)
    {
        page = Scaleform_Memory_pGlobalHeap->unknown070(this, 0x400, 0);
        first = page;
        current = page;
    }
    else
    {
        uint32_t needed = page->count + count;
        if (needed <= 0x3f)
            return;
        Page* memory = Scaleform_Memory_pGlobalHeap->unknown070(this, 0x400, 0);
        current = memory;
        page->next = memory;
        page = current;
    }
    page->next = NULL;
    current->count = 0;
}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_ensureCountAvailable_ContextImpl

// @f4 0x142141780  Scaleform/render/render_containers.h:627
namespace ns_Scaleform_Render_PagedItemBuffer_freePages_ContextImpl {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x142141780
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3(); virtual void V4();
    virtual void V5(); virtual void V6(); virtual void V7(); virtual void V8(); virtual void V9();
    virtual void V10(); virtual void V11();
    virtual void Free(void* p); // slot 12 (+0x60)
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Memory::pGlobalHeap

namespace Scaleform { namespace Render {

struct VertexElement { unsigned int Offset; unsigned int Attribute; };

template <class T, int PageSize> class PagedItemBuffer
{
    struct Page
    {
        Page* pNext;
        unsigned int Count;
        T Items[PageSize];
    };
    Page* pPages;
    Page* pLastPage;
    void freePages(bool keepLast);
};

template <>
void PagedItemBuffer<VertexElement, 32>::freePages(bool keepLast)
{
    Page* page = pPages;
    Page* prev = 0;
    while (page)
    {
        if (prev)
            Scaleform_Memory_pGlobalHeap->Free(prev);
        prev = page;
        page = page->pNext;
    }
    if (prev)
    {
        if (keepLast)
            prev->Count = 0;
        else
        {
            Scaleform_Memory_pGlobalHeap->Free(prev);
            prev = 0;
        }
    }
    pPages = prev;
    pLastPage = prev;
}

}}
}   // namespace ns_Scaleform_Render_PagedItemBuffer_freePages_ContextImpl

// @f4 0x142141880  Scaleform/render/Render_Context.cpp:276
namespace ns_Scaleform_Render_ContextImpl_Entry_getWritableData {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t Scaleform_Render_ContextImpl_Snapshot_AddChangeItem(uint64_t, uint64_t, uint64_t);

uint64_t Scaleform_Render_ContextImpl_Entry_getWritableData(int64_t *self,uint32_t changeBits)
{
  uint32_t *value1;
  int64_t value2;
  uint64_t value3;
  int64_t value4;
  uint64_t value5;

  value5 = (uint64_t)self & 0xfffffffffffff000;
  value2 = *(int64_t *)(value5 + 0x20) +
          ((int64_t)((int64_t)self + (-0x38 - value5)) / 0x38 & 0xffffffffU) * 8;
  if (*self == 0) {
    value4 = *(int64_t *)(value5 + 0x18);
    value3 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value2 + 0x28) + 8)))((uint64_t)(*(int64_t **)(value2 + 0x28)), (uint64_t)(*(int64_t *)(value4 + 0x98) + 0x10));
    *(uint64_t *)(value2 + 0x28) = value3;
    value4 = Scaleform_Render_ContextImpl_Snapshot_AddChangeItem((uint64_t)(value4), (uint64_t)(self), (uint64_t)(changeBits));
    *self = value4;
  }
  else {
    value1 = (uint32_t *)(*self + 8);
    *value1 = *value1 | changeBits;
  }
  return *(uint64_t *)(value2 + 0x28);
}
}   // namespace ns_Scaleform_Render_ContextImpl_Entry_getWritableData

// @f4 0x142141930  Scaleform/render/render_containers.h:1044
namespace ns_Scaleform_Render_DepthUpdateArrayPOD_grow {
struct Object1478a0;

struct MemoryHeap {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void** unk50(uint64_t sizeBytes, uint32_t flags) = 0;
    virtual void unk58() = 0;
    virtual void unk60(void* ptr) = 0;
};

struct GrowableArray {
    void** data;
    uint32_t count;
    uint32_t size;
    MemoryHeap* allocator;
    void* fillValue;
    void* inlineData[1];
};

extern Object1478a0* Scaleform_Memory_pGlobalHeap;

bool Scaleform_Render_DepthUpdateArrayPOD_grow(GrowableArray* array, uint32_t depth)
{
    uint32_t aligned = (depth + 0x1f) & ~0x1fu;
    void** newData = array->allocator->unk50((uint64_t)aligned * 8, 0);
    if (!newData)
        return false;

    memcpy(newData, array->data, (uint64_t)array->count * 8);

    uint32_t fillCount = aligned - array->count;
    for (uint32_t i = 0; i < fillCount; ++i)
        newData[array->count + i] = array->fillValue;

    void** oldData = array->data;
    if (oldData != array->inlineData)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(oldData);

    array->data = newData;
    array->size = depth;
    return true;
}
}   // namespace ns_Scaleform_Render_DepthUpdateArrayPOD_grow

// @f4 0x1421419e0  Scaleform/render/Render_Context.cpp:1159
namespace ns_Scaleform_Render_ContextImpl_Context_handleFinalizingSnaphot {
// src: PC_PDB_2019 0x1421419e0 (function name, class names)
// src: PDB 1.10.155 (members, helper names, layouts, base classes, template arguments, virtual slots)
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

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (operator delete)
    template <int Stat>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (members)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    // src: PDB 1.10.155 (member)
    template <class T, class Accessor>
    class List2
    {
    public:
        T Root;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, Page with its members, GetSize and GetItem, GetFirstPage)
        template <class T, int PageSize>
        class PagedItemBuffer
        {
        public:
            struct Page
            {
                unsigned int GetSize() const { return Count; }
                T& GetItem(unsigned int index) { return Items[index]; }

                Page* pNext;
                unsigned int Count;
                T Items[PageSize];
            };

            Page* GetFirstPage() const { return pPages; }

            Page* pPages;
            Page* pLast;
        };

        namespace ContextImpl
        {
            class Entry;
            struct EntryListAccessor;
            struct SnapshotPage;

            // src: PDB 1.10.155 (slots)
            class EntryData
            {
            public:
                virtual ~EntryData();
                virtual void unknown008();
                virtual void unknown010();
                virtual void unknown018();
                virtual void Destroy() = 0;
            };

            // src: PDB 1.10.155 (members, IsNewNode)
            class EntryChange
            {
            public:
                // the top bit marks a node created in this snapshot
                bool IsNewNode() const { return (ChangeBits & 0x80000000) != 0; }

                Entry* pNode;
                union
                {
                    unsigned int ChangeBits;
                    uint8_t unknown008[0x8];
                };
            };

            // src: PDB 1.10.155 (members, GetNative)
            class Entry
            {
            public:
                EntryData* GetNative() const { return pNative; }

                uint8_t unknown000[0x10];
                EntryData* pNative;
                uint8_t unknown018[0x20];
            };

            // src: PDB 1.10.155 (base, members, SetData_KeepDestroyedBit, GetCleanData)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                // the lowest bit of an item marks it destroyed and stays as it was
                void SetData_KeepDestroyedBit(unsigned int index, EntryData* arg)
                {
                    pData[index] = (EntryData*)(((unsigned __int64)arg & ~(unsigned __int64)1) | ((unsigned __int64)pData[index] & 1));
                }
                EntryData* GetCleanData(unsigned int index) { return (EntryData*)((unsigned __int64)pData[index] & ~(unsigned __int64)1); }

                uint8_t unknown010[0x8];
                SnapshotPage* pOlderSnapshotPage;
                SnapshotPage* pNewerSnapshotPage;
                EntryData* pData[72];
            };

            // src: PDB 1.10.155 (base, members)
            struct EntryPageBase : public ListNode<EntryPageBase>
            {
                uint8_t unknown010[0x10];
                SnapshotPage* pSnapshotPage;
                SnapshotPage* pDisplaySnapshotPage;
                SnapshotPage* pTempPage;
            };

            // src: PDB 1.10.155 (base, member)
            struct EntryPage : public EntryPageBase
            {
                Entry Entries[72];
            };

            // src: PDB 1.10.155 (members, constructor, GetIndex, GetDisplaySnapshotPage, GetCleanData, SetData_KeepDestroyedBit)
            class EntryRef
            {
            public:
                // entry pages are 4 KB aligned: the page is the entry's address rounded down
                EntryRef(const Entry* pentry)
                {
                    pPage = (EntryPage*)((unsigned __int64)pentry & ~(unsigned __int64)(0x1000 - 1));
                    Index = unsigned(pentry - &pPage->Entries[0]);
                }

                unsigned int GetIndex() const { return Index; }
                SnapshotPage* GetDisplaySnapshotPage() const { return pPage->pDisplaySnapshotPage; }
                EntryData* GetCleanData() const { return pPage->pSnapshotPage->GetCleanData(Index); }
                void SetData_KeepDestroyedBit(EntryData* arg) { pPage->pSnapshotPage->SetData_KeepDestroyedBit(Index, arg); }

            private:
                EntryPage* pPage;
                unsigned int Index;
            };

            class Context;

            // src: PDB 1.10.155 (bases, members, destructor)
            class Snapshot : public ListNode<Snapshot>, public NewOverrideBase<69>
            {
            public:
                ~Snapshot();

                Context* pContext;
                uint8_t unknown018[0x10];
                PagedItemBuffer<EntryChange, 63> Changes;
                uint8_t unknown038[0x18];
                List2<Entry, EntryListAccessor> DestroyedNodes;
            };

            // src: PDB 1.10.155 (members, handleFinalizingSnaphot, destroyNativeNodes)
            class Context
            {
            public:
                uint8_t unknown000[0xc8];
                Snapshot* pSnapshots[4];
                unsigned __int64 SnapshotFrameIds[4];
                unsigned __int64 FinalizedFrameId;

            private:
                void destroyNativeNodes(List2<Entry, EntryListAccessor>& nodes);
                void handleFinalizingSnaphot();
            };

            void Context::handleFinalizingSnaphot()
            {
                // index 3 is the snapshot being finalized
                if (pSnapshots[3])
                {
                    Snapshot* snapshot = pSnapshots[3];

                    // destroy every finalized change item, pointing kept entries at their native data first
                    PagedItemBuffer<EntryChange, 63>::Page* page = pSnapshots[3]->Changes.GetFirstPage();
                    while (page)
                    {
                        for (unsigned int i = 0; i < page->GetSize(); i++)
                        {
                            EntryChange& change = page->GetItem(i);
                            if (!change.pNode || change.IsNewNode())
                            {
                                continue;
                            }

                            Entry* entry = change.pNode;
                            EntryRef ref(entry);
                            unsigned int index = ref.GetIndex();

                            SnapshotPage* olderPage = ref.GetDisplaySnapshotPage()->pOlderSnapshotPage;
                            if (olderPage->pData[index] == ref.GetCleanData())
                            {
                                // unchanged since the finalize: the native data is the newest
                                ref.SetData_KeepDestroyedBit(entry->GetNative());
                            }

                            olderPage->pData[index]->Destroy();
                        }
                        page = page->pNext;
                    }

                    // the deleted nodes' native memory goes too
                    destroyNativeNodes(snapshot->DestroyedNodes);
                    delete snapshot;
                    pSnapshots[3] = 0;
                    FinalizedFrameId = SnapshotFrameIds[3];
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_handleFinalizingSnaphot

// @f4 0x142141d20  Scaleform/render/Render_Context.cpp:1394
namespace ns_Scaleform_Render_ContextImpl_Context_nextCapture_NotifyChanges {
namespace Scaleform {
template <class T>
class Ptr {
public:
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;

    void RemoveNode() {
        T* previous = pPrev;
        previous->pNext = pNext;
        T* next = pNext;
        next->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(-1);
        pNext = reinterpret_cast<T*>(-1);
    }
};

struct RefCountImplCore {
    virtual ~RefCountImplCore();
    unsigned int RefCount;
};

template <class T, class Base>
class List {
public:
    T* GetFirst() { return Root.pNext; }
    T* GetEnd() { return static_cast<T*>(&Root); }

private:
    ListNode<Base> Root;
};

template <class T, class Accessor>
class List2 {
public:
    T* GetFirst() { return Root.pNext; }
    bool IsNull(const T* node) const { return node == reinterpret_cast<const T*>(this); }
    static T* GetNext(T* node) { return Accessor::GetNext(node); }

private:
    ListNode<T> Root;
};

namespace Render {
template <class T, unsigned int ItemsPerPage>
class PagedItemBuffer {
private:
    class Page;
    Page* pFirst;
    Page* pLast;
};

namespace ContextImpl {
class Context;
class EntryChange;
class Entry;

class Lock {
    CRITICAL_SECTION Section;

public:
    class Locker {
    public:
        explicit Locker(Lock* lock) : pLock(lock) { EnterCriticalSection(&pLock->Section); }
        ~Locker() { LeaveCriticalSection(&pLock->Section); }

    private:
        Lock* pLock;
    };
};

class ContextLock : RefCountImplCore {
public:
    Lock CaptureLock;
};

class Entry {
public:
    bool HasRTHandle() const { return (RefCount & 1) != 0; }
    void ClearRTHandleFlag() { RefCount &= ~size_t(1); }
    void SetRenderDataAsBAD() { pRenderData = reinterpret_cast<void*>(0xbad); }

    Entry* pPrev;
    Entry* pNext;

private:
    size_t RefCount;
    void* pRenderData;
};

struct EntryListAccessor {
    static Entry* GetNext(Entry* entry) { return entry->pNext; }
};

class RTHandle {
public:
    struct HandleData : RefCountImplCore, ListNode<HandleData> {
        virtual ~HandleData();
        Ptr<ContextLock> pLock;
        enum StateType { State_PreCapture, State_Valid, State_Dead } State;
        Entry* pEntry;
    };
};

class Snapshot {
public:
    unsigned char SnapshotPagesAndLinks[0x28];
    PagedItemBuffer<EntryChange, 63> Changes;
    EntryChange* pFreeChangeNodes;
    unsigned char PropagateEntrys[0x10];
    List2<Entry, EntryListAccessor> DestroyedNodes;
    unsigned char DestroyedNodeState[0x28];
    bool ForceUpdateImagesFlag;
};

class RenderNotify {
public:
    virtual ~RenderNotify();
    virtual void NewCapture(Context* context, bool hasChanges);
    virtual void ContextReleased(Context* context);
    virtual void ServiceQueues();
    virtual void EntryChanges(Context& context, PagedItemBuffer<EntryChange, 63>& changes, bool forceUpdateImages);
    virtual void EntryDestroy(Entry* entry);
};

class Context {
private:
    void nextCapture_NotifyChanges(Snapshot* displaySnapshot, RenderNotify* pnotify);
    void clearRTHandle(Entry* entry);

    unsigned char CaptureState[0x70];
    Ptr<ContextLock> pCaptureLock;
    unsigned char RenderState[0x40];
    List<RTHandle::HandleData, RTHandle::HandleData> RTHandleList;
};

inline void Context::clearRTHandle(Entry* entry) {
    for (RTHandle::HandleData* handle = RTHandleList.GetFirst(); handle != RTHandleList.GetEnd(); handle = handle->pNext) {
        if (handle->pEntry == entry) {
            handle->RemoveNode();
            handle->State = RTHandle::HandleData::State_Dead;
            handle->pEntry = nullptr;
            entry->ClearRTHandleFlag();
            break;
        }
    }
}

// src: PC_PDB_2019 0x142141d20
void Context::nextCapture_NotifyChanges(Snapshot* displaySnaphot, RenderNotify* pnotify) {
    if (!displaySnaphot)
        return;

    pnotify->EntryChanges(*this, displaySnaphot->Changes, displaySnaphot->ForceUpdateImagesFlag);
    Entry* entry = displaySnaphot->DestroyedNodes.GetFirst();
    displaySnaphot->ForceUpdateImagesFlag = false;
    List2<Entry, EntryListAccessor>& destroyedNodes = displaySnaphot->DestroyedNodes;
    if (!destroyedNodes.IsNull(entry)) {
        do {
            pnotify->EntryDestroy(entry);
            entry->SetRenderDataAsBAD();
            entry = destroyedNodes.GetNext(entry);
        } while (!destroyedNodes.IsNull(entry));

        Entry* handleEntry = displaySnaphot->DestroyedNodes.GetFirst();
        Lock::Locker locker(&pCaptureLock->CaptureLock);
        do {
            if (handleEntry->HasRTHandle())
                clearRTHandle(handleEntry);
            handleEntry = destroyedNodes.GetNext(handleEntry);
        } while (!destroyedNodes.IsNull(handleEntry));
    }
}
}
}
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_nextCapture_NotifyChanges

// @f4 0x142141e60  Scaleform/render/Render_Context.cpp:1484
namespace ns_Scaleform_Render_ContextImpl_Context_shutdownRendering_NoLock {
struct Context;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct RenderNotify;

struct Context
{
    uint8_t pad0[0x88];
    RenderNotify* pRenderer;
    uint8_t pad90[0x8];
    void* volatile m98;
    uint8_t pada0[0x38];
    Object2* md8;
    void shutdownRendering_NoLock();
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18;
    uint8_t pad19[0x7];
    void* m20;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x50];
    unsigned char m50;
};

struct Object5
{
    void* m0;
};

struct RenderNotify
{
    virtual void vf0();
    virtual void NewCapture();
    virtual void* ContextReleased(Context*);
    virtual void ServiceQueues();
    virtual void EntryChanges();
    virtual void EntryDestroy();
    virtual void* EntryFlush(void*);
};

extern "C" void Scaleform_Event_SetEvent(void*);

void Context::shutdownRendering_NoLock()
{
    if (pRenderer != 0)
    {
        Object2* value = md8;
        if (value != 0)
        {
            void* value2 = value->m20;
            void* value3 = &value->m18;
            if (value2 != value3)
            {
                Object3* cur = (Object3*)value2;
                Object5* value9;
                do
                {
                    value9 = (Object5*)cur->m10;
                    if (cur->m10 != 0)
                    {
                        void* value5 = &cur->m10->m50;
                        Object5* cur2 = (Object5*)value5;
                        __int64 cur3 = 0x48;
                        do
                        {
                            if ((unsigned __int64)cur2->m0 != 0xbad && cur2->m0 != 0)
                            {
                                pRenderer->EntryFlush((uint8_t*)cur2 - 0x18);
                            }
                            cur2 = (Object5*)((uint8_t*)cur2 + 0x38);
                            cur3 = cur3 - 1;
                        } while ((cur3) != 0);
                        value9 = cur2;
                    }
                    cur = (Object3*)cur->m8;
                } while (cur != value3);
            }
            pRenderer->ContextReleased(this);
            if (m98 != 0)
            {
                Scaleform_Event_SetEvent(m98);
                m98 = 0;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_shutdownRendering_NoLock
