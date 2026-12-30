// Functions of Scaleform/render/Render_DrawableImage_Queue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <Windows.h>

// @f4 0x1423f49d0  Scaleform/render/Render_DrawableImage_Queue.cpp:217
#pragma push_macro("SF_NOVTABLE")
namespace ns_Scaleform_Render_DICommandQueue_dtor {
#define SF_NOVTABLE __declspec(novtable)

// Scaleform::Render::DICommandQueue vftable (unnamed in the symbol map)
extern const void* const Scaleform_Render_DICommandQueue_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
// Scaleform::RefCountImplCore::~RefCountImplCore (unnamed in the symbol map)
void Scaleform_RefCountImplCore_dtor(void* pthis);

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
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    class Lock
    {
    public:
        ~Lock();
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

    class Mutex
    {
    public:
        virtual ~Mutex();

        void* unk08[4];
    };

    class WaitCondition
    {
    public:
        ~WaitCondition();

        void* pImpl;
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
        T* GetFirst() const { return Root.pNext; }
        bool IsEmpty() const { return Root.pNext == (const T*)&Root; }

        ListNode<B> Root;
    };

    namespace Render
    {
        class DICommandSet;
        class ThreadCommandQueue;

        class DrawableImage
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void Release();
        };

        struct DIQueuePage : public ListNode<DIQueuePage>
        {
        };

        // stand-in for RefCountBase<DICommandQueue,2>: its core destructor is out of line and unnamed
        class SF_NOVTABLE DICommandQueueBase
        {
        public:
            virtual ~DICommandQueueBase() { Scaleform_RefCountImplCore_dtor(this); }

            int RefCount;
        };

        class SF_NOVTABLE DICommandQueue : public DICommandQueueBase, public ListNode<DICommandQueue>
        {
        public:
            enum
            {
                DICQueue_Free = 3,
                DICQueue_Count = 4
            };

            class ExecuteCommand : public RefCountVImpl
            {
            };

            virtual ~DICommandQueue();

            Mutex CommandSetMutex;
            WaitCondition CommandSetWC;
            DICommandSet* pRTCommands;
            Ptr<DrawableImage> pCPUModifiedImageList;
            Ptr<DrawableImage> pGPUModifiedImageList;
            ThreadCommandQueue* pRTCommandQueue;
            Lock QueueLock;
            Ptr<ExecuteCommand> ExecuteCmd;
            List<DIQueuePage> Queues[DICQueue_Count];
            unsigned CaptureFrameId;
            unsigned FreePageCount;
            unsigned AllocPageCount;
        };

        // src: PC_PDB_2019 0x1423f49d0
        DICommandQueue::~DICommandQueue()
        {
            *reinterpret_cast<const void* const**>(this) = Scaleform_Render_DICommandQueue_vftable;
            Lock::Locker lock(&QueueLock);
            while (!Queues[DICQueue_Free].IsEmpty())
            {
                DIQueuePage* page = Queues[DICQueue_Free].GetFirst();
                page->RemoveNode();
                Scaleform_Memory_pGlobalHeap->Free(page);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommandQueue_dtor
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x1423f4e40  Scaleform/render/Render_DrawableImage_Queue.cpp:476
namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_Execute {
namespace Scaleform
{

class Mutex
{
public:
    void DoLock();
    void Unlock();

    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex) { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };

private:
    char _pad[0x28];
};

class WaitCondition
{
public:
    void NotifyAll();

private:
    void* _pImpl;
};

class Event
{
public:
    void SetEvent();

private:
    char _pad[0x58];
};

struct ListNode
{
    ListNode* pPrev;
    ListNode* pNext;
};

class List
{
public:
    List() { Root.pNext = Root.pPrev = &Root; }

    bool IsEmpty() const { return Root.pNext == &Root; }

    ListNode* GetFirst() { return Root.pNext; }
    ListNode* GetLast() { return Root.pPrev; }

    void Clear() { Root.pNext = Root.pPrev = &Root; }

    void PushListToBack(List& src)
    {
        if (!src.IsEmpty())
        {
            ListNode* pfirst = src.GetFirst();
            ListNode* plast = src.GetLast();
            src.Clear();
            plast->pNext = &Root;
            pfirst->pPrev = Root.pPrev;
            Root.pPrev->pNext = pfirst;
            Root.pPrev = plast;
        }
    }

private:
    ListNode Root;
};

namespace Render
{

struct HAL { };
struct Renderer2D { };
struct TextureManager { };
typedef void* ThreadId;

struct Interfaces
{
    TextureManager* pTextureManager;
    HAL* pHAL;
    Renderer2D* pRenderer2D;
    ThreadId RenderThreadID;

    Interfaces() : pTextureManager(0), pHAL(0), pRenderer2D(0), RenderThreadID(0) { }
};

class ThreadCommand
{
public:
    virtual void Execute() = 0;

    int RefCount;
    char _pad00c[0x4];
};

class ThreadCommandQueue
{
public:
    virtual ~ThreadCommandQueue() { }
    virtual void PushThreadCommand(ThreadCommand* command) { }
    virtual void GetRenderInterfaces(Interfaces* p) { }
};

struct DICommandContext
{
    Renderer2D* pR2D;
    HAL* pHAL;

    DICommandContext(ThreadCommandQueue* rtQueue)
    {
        Interfaces i;
        if (!rtQueue)
            return;
        rtQueue->GetRenderInterfaces(&i);
        pR2D = i.pRenderer2D;
        pHAL = i.pHAL;
    }
};

enum DICommandSetType
{
    DICommand_All,
    DICommand_Displaying
};

class DICommandQueue;

class DICommandSet
{
    friend class DICommandQueue;

public:
    DICommandSet(DICommandQueue* queue) : pQueue(queue) { }

    void ExecuteCommandsRT(DICommandContext& context);

private:
    DICommandQueue* pQueue;
    List QueueList;
};

class DICommandQueue
{
public:
    enum DIQueueType
    {
        DIQueue_Active,
        DIQueue_Captured,
        DIQueue_Displaying,
        DIQueue_Free,
        DIQueue_Item_Count
    };

    class ExecuteCommand : public ThreadCommand
    {
    public:
        ExecuteCommand(DICommandQueue* queue) : pQueue(queue) { }

        virtual void Execute();

    private:
        DICommandQueue* pQueue;
        Event ExecuteDone;
    };

private:
    void popCommandSet(DICommandSet* cmdSet, DICommandSetType type)
    {
        Mutex::Locker mlock(&CommandSetMutex);
        cmdSet->QueueList.PushListToBack(Queues[DIQueue_Displaying]);
        if (type == DICommand_All)
        {
            cmdSet->QueueList.PushListToBack(Queues[DIQueue_Captured]);
            cmdSet->QueueList.PushListToBack(Queues[DIQueue_Active]);
        }
    }

    char _pad000[0x20];
    Mutex CommandSetMutex;
    WaitCondition CommandSetWC;
    DICommandSet* pRTCommands;
    char _pad058[0x10];
    ThreadCommandQueue* pRTCommandQueue;
    char _pad070[0x30];
    List Queues[DIQueue_Item_Count];
};

}

}

void Scaleform_RefCountImpl_Release(void* pRefCounted);  // Scaleform::RefCountVImpl::Release

// src: PC_PDB_2019 0x1423f4e40
void Scaleform::Render::DICommandQueue::ExecuteCommand::Execute()
{
    DICommandContext context(pQueue->pRTCommandQueue);
    DICommandSet cmdSet(pQueue);

    pQueue->popCommandSet(&cmdSet, DICommand_All);
    pQueue->pRTCommands = &cmdSet;
    cmdSet.ExecuteCommandsRT(context);

    {
        Mutex::Locker mlock(&pQueue->CommandSetMutex);
        pQueue->pRTCommands = 0;
        pQueue->CommandSetWC.NotifyAll();
    }

    Scaleform_RefCountImpl_Release(pQueue);
    ExecuteDone.SetEvent();
    Scaleform_RefCountImpl_Release(this);
}
}   // namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_Execute

// @f4 0x1423f57c0  Scaleform/render/Render_DrawableImage_Queue.cpp:407
namespace ns_Scaleform_Render_DICommandQueue_ExecuteNextCapture {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_Queue.cpp, DICommandQueue::ExecuteNextCapture
// src: PC_PDB_2019 0x1423f57c0

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

class Mutex
{
public:
    char data[40];
    void DoLock();
    void Unlock();
    class Locker
    {
    public:
        Mutex *pMutex;
        Locker(Mutex *pmutex)
            { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()
            { pMutex->Unlock(); }
    };
};

class WaitCondition
{
public:
    void NotifyAll();
    void* pImpl;
};

class Lock
{
public:
    char cs[40];
    inline void DoLock() { EnterCriticalSection(cs); }
    inline void Unlock() { LeaveCriticalSection(cs); }
    class Locker
    {
    public:
        Lock *pLock;
        inline Locker(Lock *plock)
            { pLock = plock; pLock->DoLock(); }
        inline ~Locker()
            { pLock->Unlock(); }
    };
};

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

    void Clear()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }

    const ValueType* GetFirst() const { return Root.pNext; }
    const ValueType* GetLast () const { return Root.pPrev; }
          ValueType* GetFirst()       { return Root.pNext; }
          ValueType* GetLast ()       { return Root.pPrev; }

    bool IsEmpty()                   const { return Root.pVoidNext == (const T*)(const B*)&Root; }

    void PushListToBack(List<T>& src)
    {
        if (!src.IsEmpty())
        {
            ValueType* pfirst = src.GetFirst();
            ValueType* plast  = src.GetLast();
            src.Clear();
            plast->pNext   = (ValueType*)&Root;
            pfirst->pPrev  = Root.pPrev;
            Root.pPrev->pNext = pfirst;
            Root.pPrev        = plast;
        }
    }

    ListNode<B> Root;
};

namespace Render {

class HAL;
class Renderer2D;
class TextureManager;

struct Interfaces
{
    TextureManager* pTextureManager;
    HAL*            pHAL;
    Renderer2D*     pRenderer2D;
    UPInt           RenderThreadID;

    Interfaces(TextureManager* pmanager = 0, HAL* hal = 0, Renderer2D* r2d = 0, UPInt rtid = 0)
        : pTextureManager(pmanager), pHAL(hal), pRenderer2D(r2d), RenderThreadID(rtid)
    { }
    Interfaces(const Interfaces& other)
        : pTextureManager(other.pTextureManager), pHAL(other.pHAL),
          pRenderer2D(other.pRenderer2D), RenderThreadID(other.RenderThreadID)
    { }
};

class ThreadCommandQueue
{
public:
    virtual ~ThreadCommandQueue();
    virtual void Slot1();
    virtual void GetRenderInterfaces(Interfaces* p);
};

struct DICommandContext
{
    Renderer2D*     pR2D;
    HAL*            pHAL;

    DICommandContext(ThreadCommandQueue* rtQueue)
    {
        Interfaces i;
        if ( !rtQueue )
            return;
        rtQueue->GetRenderInterfaces(&i);
        pR2D = i.pRenderer2D;
        pHAL = i.pHAL;
    }
};

struct DIQueuePage : public ListNode<DIQueuePage>
{
    char Buffer[512 - 16];
    unsigned Offset;
    unsigned CaptureFrameId;
};

enum DICommandSetType
{
    DICommand_All,
    DICommand_Displaying
};

class DICommandQueue;

class DICommandSet
{
public:
    DICommandSet(DICommandQueue* queue)
        : pQueue(queue)
    { }

    void ExecuteCommandsRT(DICommandContext& context);

    DICommandQueue*     pQueue;
    List<DIQueuePage>   QueueList;
};

class ContextImpl
{
public:
    class RenderNotify
    {
    public:
        virtual ~RenderNotify();
        char pad[0x10];
        ThreadCommandQueue* pRTCommandQueue;
    };
};

class DICommandQueue
{
public:
    enum DIQueueType
    {
        DIQueue_Active,
        DIQueue_Captured,
        DIQueue_Displaying,
        DIQueue_Free,
        DIQueue_Item_Count
    };

    void ExecuteNextCapture(ContextImpl::RenderNotify* pnotify);
    void popCommandSet(DICommandSet* cmdSet, DICommandSetType type);

    char                pad0[0x20];
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    void*               pCPUModifiedImageList;
    void*               pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
    void*               ExecuteCmd;
    List<DIQueuePage>   Queues[DIQueue_Item_Count];
};

void DICommandQueue::popCommandSet(DICommandSet* cmdSet, DICommandSetType type)
{
    Mutex::Locker mlock(&CommandSetMutex);

    cmdSet->QueueList.PushListToBack(Queues[DIQueue_Displaying]);
    if (type == DICommand_All)
    {
        cmdSet->QueueList.PushListToBack(Queues[DIQueue_Captured]);
        cmdSet->QueueList.PushListToBack(Queues[DIQueue_Active]);
    }
}

void DICommandQueue::ExecuteNextCapture(ContextImpl::RenderNotify* pnotify)
{
    if (!pRTCommandQueue && pnotify)
        pRTCommandQueue = pnotify->pRTCommandQueue;

    DICommandContext context(pRTCommandQueue);
    DICommandSet     cmdSet(this);

    {
        Mutex::Locker mlock(&CommandSetMutex);

        Lock::Locker lock(&QueueLock);
        Queues[DIQueue_Displaying].PushListToBack(Queues[DIQueue_Captured]);
        popCommandSet(&cmdSet, DICommand_Displaying);
        pRTCommands = &cmdSet;
    }

    cmdSet.ExecuteCommandsRT(context);

    {
        Mutex::Locker mlock(&CommandSetMutex);
        pRTCommands = 0;
        CommandSetWC.NotifyAll();
    }
}

}}
}   // namespace ns_Scaleform_Render_DICommandQueue_ExecuteNextCapture

// @f4 0x1423f5a40  Scaleform/render/Render_DrawableImage_Queue.cpp:68
namespace ns_Scaleform_Render_DICommand_ExecuteSWOnAddCommand {
// src: PC_PDB_2019 0x1423f5a40 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, arrow access)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (member, DoLock, Unlock, Locker)
    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        CRITICAL_SECTION cs;
    };

    namespace Render
    {
        class TextureManager;
        class HAL;
        class Renderer2D;

        // src: PDB 1.10.155 (members, constructor)
        struct Interfaces
        {
            Interfaces() : pTextureManager(0), pHAL(0), pRenderer2D(0), RenderThreadID(0) {}

            TextureManager* pTextureManager;
            HAL* pHAL;
            Renderer2D* pRenderer2D;
            void* RenderThreadID;
        };

        // src: PDB 1.10.155 (virtual slots)
        class ThreadCommandQueue
        {
        public:
            virtual ~ThreadCommandQueue();
            virtual void PushThreadCommand(void* command) = 0;
            virtual void GetRenderInterfaces(Interfaces* result);
        };

        // src: PDB 1.10.155 (members, constructor from a render-thread queue)
        struct DICommandContext
        {
            DICommandContext(ThreadCommandQueue* queue)
            {
                Interfaces found;
                if (!queue)
                    return;
                queue->GetRenderInterfaces(&found);
                pR2D = found.pRenderer2D;
                pHAL = found.pHAL;
            }

            Renderer2D* pR2D;
            HAL* pHAL;
        };

        // src: PDB 1.10.155 (enum values)
        class ImageBase
        {
        public:
            enum ImageType
            {
                Type_DrawableImage = 6
            };
        };

        // src: PDB 1.10.155 (virtual slots, size)
        class Image
        {
        public:
            virtual ~Image();
            virtual void AddRef();
            virtual void Release();
            virtual ImageBase::ImageType GetImageType() const;

            uint8_t unknown008[0x20];
        };

        // src: PDB 1.10.155 (member, constructor, operator[])
        struct DISourceImages
        {
            DISourceImages() { memset(pImages, 0, sizeof(pImages)); }

            Image* operator[](unsigned index) const { return pImages[index]; }

            Image* pImages[2];
        };

        // src: PDB 1.10.155 (member)
        class DICommandQueue
        {
        public:
            uint8_t unknown000[0x70];
            Lock QueueLock;
        };

        // src: PDB 1.10.155 (member, GetQueue)
        class DrawableImageContext
        {
        public:
            ThreadCommandQueue* GetQueue() const { return pRTCommandQueue; }

            uint8_t unknown000[0x150];
            ThreadCommandQueue* pRTCommandQueue;
        };

        // src: PDB 1.10.155 (members, base class, GetContext, isMappedWithEmptyQueue, addToCPUModifiedList)
        class DrawableImage : public Image
        {
        public:
            DrawableImageContext* GetContext() const { return pContext.pObject; }

        protected:
            friend class DICommand;
            bool isMappedWithEmptyQueue() const;
            void addToCPUModifiedList();

        public:

            uint8_t unknown028[0x28];
            Ptr<DICommandQueue> pQueue;
            uint8_t unknown058[0x58];
            Ptr<DrawableImageContext> pContext;
        };

        // src: PDB 1.10.155 (virtual slots, member, enum values, executeSWHelper)
        class DICommand
        {
        public:
            enum RenderCaps
            {
                RC_CPU_Return = 0x10,
                RC_CPU_NoModify = 0x20
            };

            virtual ~DICommand();
            virtual int GetType() const = 0;
            virtual unsigned GetCPUCaps() const = 0;
            virtual unsigned GetRenderCaps() const;
            virtual unsigned GetSize() const = 0;
            virtual unsigned GetSourceImages(DISourceImages* result) const;

            bool ExecuteSWOnAddCommand(DrawableImage* i) const;

        protected:
            bool executeSWHelper(DICommandContext& context, DrawableImage* i, DISourceImages& sources,
                                 unsigned count) const;

        public:
            Ptr<DrawableImage> pImage;
        };

        bool DICommand::ExecuteSWOnAddCommand(DrawableImage* i) const
        {
            unsigned renderFlags = GetRenderCaps();
            // Only a command that must hand back a value runs at once on this thread.
            if ((renderFlags & RC_CPU_Return) == 0)
                return false;

            DISourceImages sources;
            unsigned count = GetSourceImages(&sources);

            Lock::Locker guard(&i->pQueue->QueueLock);

            if (!i->isMappedWithEmptyQueue())
                return false;

            for (unsigned n = 0; n < 2; ++n)
            {
                if (sources[n] && sources[n]->GetImageType() == ImageBase::Type_DrawableImage)
                {
                    if (!static_cast<DrawableImage*>(sources[n])->isMappedWithEmptyQueue())
                        return false;
                }
            }

            DICommandContext context(i->GetContext()->GetQueue());
            executeSWHelper(context, i, sources, count);

            if ((renderFlags & RC_CPU_NoModify) == 0)
                i->addToCPUModifiedList();
            return true;
        }
    }
}
}   // namespace ns_Scaleform_Render_DICommand_ExecuteSWOnAddCommand

// @f4 0x1423f60e0  Scaleform/render/Render_DrawableImage_Queue.cpp:157
namespace ns_Scaleform_Render_DICommand_executeSWHelper {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_Queue.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423f60e0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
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
protected:
    typedef AtomicOps<T> Ops;
public:
    T  Value;
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
public:
    inline T     ExchangeAdd_NoSync(T val)          { return Ops::ExchangeAdd_NoSync(&this->Value, val); }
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
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
}}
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
struct ImagePlane
{
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
    ImagePlane()
        : Width(0), Height(0), Pitch(0), DataSize(0), pData(0) { }
};
class Palette
{
    mutable AtomicInt<int> RefCount;
public:
    void Release()  { if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0) Scaleform::Memory::Free((this)); }
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    UByte       LevelCount;
    UInt16      RawPlaneCount;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
    void    freePlanes();
public:
    ImageData()
        : Format(Image_None), Use(0), Flags(0), LevelCount(0), RawPlaneCount(1),
          pPlanes(&Plane0) { }
    ~ImageData()
    {
        freePlanes();
    }
};
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
}
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
}}}
namespace Scaleform { namespace Render {
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
    friend struct DICommand;
public:
    static bool             MapImageSource(ImageData* data, ImageBase* i);
protected:
    ImageData& getMappedData();
    void addToCPUModifiedList();
};
}}
namespace Scaleform { namespace Render {
enum DICommandType
{
    DICommandType_Map,
    DICommandType_Unmap,
    DICommandType_CreateTexture,
    DICommandType_Clear,
    DICommandType_ApplyFilter,
    DICommandType_Draw,
    DICommandType_CopyChannel,
    DICommandType_CopyPixels,
    DICommandType_ColorTransform,
    DICommandType_Compare,
    DICommandType_FillRect,
    DICommandType_FloodFill,
    DICommandType_GetColorBoundsRect,
    DICommandType_GetPixel32,
    DICommandType_GetPixels,
    DICommandType_Histogram,
    DICommandType_HitTest,
    DICommandType_Merge,
    DICommandType_Noise,
    DICommandType_PaletteMap,
    DICommandType_PerlinNoise,
    DICommandType_PixelDissolve,
    DICommandType_SetPixel32,
    DICommandType_SetPixels,
    DICommandType_Scroll,
    DICommandType_Threshold,
    DICommandType_Count
};
struct DICommandContext
{
};
struct DISourceImages
{
    static const unsigned MaximumSources = 2;
    Image* pImages[MaximumSources];
    Image* operator [] (unsigned i) const
    {
        return pImages[i];
    }
};
struct DICommand
{
    enum RenderCaps
    {
        RC_CPU           = 0x01,
        RC_GPU           = 0x02,
        RC_GPUPreference = 0x04,
        RC_GPU_NoRT      = 0x08,
        RC_CPU_Return    = 0x10,
        RC_CPU_NoModify  = 0x20,
    };
    virtual ~DICommand() ;
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const = 0;
    virtual unsigned GetSourceImages(DISourceImages*) const ;
    virtual void     ExecuteHW(DICommandContext&) const ;
    virtual void     ExecuteSW(DICommandContext& context,
                               ImageData& dest, ImageData** psrc = 0) const;
protected:
    bool     executeSWHelper(DICommandContext& context,
                             DrawableImage* i,
                             DISourceImages& images,
                             unsigned imageCount) const;
};
}}
namespace Scaleform { namespace Render {
bool DICommand::executeSWHelper(DICommandContext& context,
                                DrawableImage* di,
                                DISourceImages& images,
                                unsigned imageCount) const
{
    ImageData& destData = di->getMappedData();
    if (imageCount)
    {
        ImageData idata[2];
        ImageData* ipdata[2] = { 0, 0 };
        if (images[0] && !DrawableImage::MapImageSource(&idata[0], images[0]))
            return false;
        else
            ipdata[0] = &idata[0];
        if (images[1] && !DrawableImage::MapImageSource(&idata[1], images[1]))
            return false;
        else
            ipdata[1] = &idata[1];
        ExecuteSW(context, destData, &ipdata[0]);
    }
    else
    {
        ExecuteSW(context, destData, 0);
    }
    if ((GetRenderCaps() & RC_CPU_NoModify) == 0)
        di->addToCPUModifiedList();
    return true;
}
}}
}   // namespace ns_Scaleform_Render_DICommand_executeSWHelper

// @f4 0x1423f63e0  Scaleform/render/Render_DrawableImage_Queue.cpp:323
namespace ns_Scaleform_Render_DICommandQueue_notifyCommandSetFinished {
class Mutex {
public:
    struct Locker {
        Mutex* mutex;
        Locker(Mutex* m) : mutex(m) { mutex->DoLock(); }
        ~Locker() { mutex->Unlock(); }
    };

public:
    void DoLock();
    void Unlock();
};

struct WaitCondition {
    void* object;

    void Scaleform_WaitCondition_NotifyAll();
};

struct DICommandQueue {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    Mutex lock;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    WaitCondition handle;

    void Scaleform_Render_DICommandQueue_notifyCommandSetFinished(void** result);
};

// Clears the result and releases the held resource under the slot lock.
void DICommandQueue::Scaleform_Render_DICommandQueue_notifyCommandSetFinished(void** pcommands)
{
    Mutex::Locker locker(&lock);
    *pcommands = 0;
    handle.Scaleform_WaitCondition_NotifyAll();
}
}   // namespace ns_Scaleform_Render_DICommandQueue_notifyCommandSetFinished

// @f4 0x1423f6520  Scaleform/render/Render_DrawableImage_Queue.cpp:330
namespace ns_Scaleform_Render_DICommandQueue_updateCPUModifiedImagesRT {
namespace Scaleform {

class Lock {
    CRITICAL_SECTION Section;

public:
    class Locker {
        Lock* pLock;

    public:
        explicit Locker(Lock* lock) : pLock(lock) { EnterCriticalSection(&lock->Section); }
        ~Locker() { LeaveCriticalSection(&pLock->Section); }
    };
};

template <class T> class Ptr {
    T* pObject;

public:
    Ptr() : pObject(nullptr) {}
    Ptr(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    void Clear()
    {
        if (pObject)
            pObject->Release();
        pObject = nullptr;
    }
};

namespace Render {
class DICommandQueue;

class DrawableImage {
    friend class DICommandQueue;
    unsigned char imageState[0x3c];
    unsigned State;
    unsigned char renderTargets[0x50];
    Ptr<DrawableImage> pNextCPUModified;
    enum StateFlags { CpuModified = 8 };

public:
    virtual ~DrawableImage();
    virtual void AddRef();
    virtual void Release();

protected:
    void updateRenderTargetRT();
};

class DICommandQueue {
    unsigned char queueState[0x58];
    Ptr<DrawableImage> pCPUModifiedImageList;
    Ptr<DrawableImage> pGPUModifiedImageList;
    void* pRenderThreadQueue;
    Lock QueueLock;

protected:
    void updateCPUModifiedImagesRT();
};

// src: PC_PDB_2019 0x1423f6520
void DICommandQueue::updateCPUModifiedImagesRT()
{
    Lock::Locker lock(&QueueLock);
    Ptr<DrawableImage> current;
    Ptr<DrawableImage> image(pCPUModifiedImageList);
    pCPUModifiedImageList.Clear();
    while (image) {
        current = image;
        image->updateRenderTargetRT();
        image = image->pNextCPUModified;
        current->pNextCPUModified.Clear();
        current->State &= ~DrawableImage::CpuModified;
    }
}

}
}
}   // namespace ns_Scaleform_Render_DICommandQueue_updateCPUModifiedImagesRT

// @f4 0x1423f6610  Scaleform/render/Render_DrawableImage_Queue.cpp:352
namespace ns_Scaleform_Render_DICommandQueue_updateGPUModifiedImagesRT {
namespace Scaleform
{
	class Lock
	{
	public:
		CRITICAL_SECTION cs;

		void DoLock() { EnterCriticalSection(&cs); }
		void Unlock() { LeaveCriticalSection(&cs); }

		class Locker
		{
		public:
			Lock* pLock;

			Locker(Lock* lock)
			{
				pLock = lock;
				pLock->DoLock();
			}
			~Locker() { pLock->Unlock(); }
		};
	};

	class Mutex
	{
	public:
		CRITICAL_SECTION cs;
	};

	class WaitCondition
	{
	public:
		void* pImpl;
	};

	template <class C> class Ptr
	{
	public:
		C* pObject;

		Ptr() : pObject(0) {}
		Ptr(C* object)
		{
			if (object)
				object->AddRef();
			pObject = object;
		}
		Ptr(const Ptr& other)
		{
			if (other.pObject)
				other.pObject->AddRef();
			pObject = other.pObject;
		}
		~Ptr()
		{
			if (pObject)
				pObject->Release();
		}
		Ptr& operator=(const Ptr& other)
		{
			if (other.pObject)
				other.pObject->AddRef();
			if (pObject)
				pObject->Release();
			pObject = other.pObject;
			return *this;
		}
		Ptr& operator=(C* object)
		{
			if (object)
				object->AddRef();
			if (pObject)
				pObject->Release();
			pObject = object;
			return *this;
		}
		C* operator->() const { return pObject; }
		operator C*() const { return pObject; }
	};

	template <class C, int Stat> class RefCountBase
	{
	public:
		int RefCount;

		virtual ~RefCountBase() {}
		virtual void AddRef();
		virtual void Release();
	};

	template <class T> struct ListNode
	{
		T* pPrev;
		T* pNext;
	};

	namespace Render
	{
		class DICommandSet;
		class ThreadCommandQueue;

		class DrawableImage : public RefCountBase<DrawableImage, 2>
		{
		public:
			unsigned& ImageFlags() { return *(unsigned*)((char*)this + 0x44); }
			Ptr<DrawableImage>& GPUModifiedNext() { return *(Ptr<DrawableImage>*)((char*)this + 0xa0); }

			enum
			{
				Flag_GPUModified = 0x10
			};

		protected:
			friend class DICommandQueue;
			void updateStagingTargetRT();
		};

		class DICommandQueue : public RefCountBase<DICommandQueue, 2>, public ListNode<DICommandQueue>
		{
		public:
			Mutex CommandSetMutex;
			WaitCondition CommandSetWC;
			DICommandSet* pRTCommands;
			Ptr<DrawableImage> pCPUModifiedImageList;
			Ptr<DrawableImage> pGPUModifiedImageList;
			ThreadCommandQueue* pRTCommandQueue;
			Lock QueueLock;

		protected:
			void updateGPUModifiedImagesRT();
		};

		// src: PC_PDB_2019 0x1423f6610
		void DICommandQueue::updateGPUModifiedImagesRT()
		{
			Lock::Locker scopeLock(&QueueLock);
			Ptr<DrawableImage> image;
			Ptr<DrawableImage> next = pGPUModifiedImageList;
			pGPUModifiedImageList = 0;
			while (next)
			{
				image = next;
				image->updateStagingTargetRT();
				next = image->GPUModifiedNext();
				image->GPUModifiedNext() = 0;
				image->ImageFlags() &= ~DrawableImage::Flag_GPUModified;
			}
		}
	}
}
}   // namespace ns_Scaleform_Render_DICommandQueue_updateGPUModifiedImagesRT
