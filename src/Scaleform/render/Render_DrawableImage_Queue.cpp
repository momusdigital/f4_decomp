// Functions of Scaleform/render/Render_DrawableImage_Queue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include "shared/Matrix3x4.h"

// @f4 0x1423f46c0  Scaleform/kernel/SF_RefCount.h:409
struct Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_Queue_Object {
    void* vtable;
};


extern "C" Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_Queue_Object** Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_Queue(Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_Queue_Object** out, Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_Queue_Object** src)
{
    Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_Queue_Object* obj = *src;
    if (obj != nullptr) {
        typedef void (*ReleaseFn)(Scaleform_Ptr_Scaleform_Render_DrawableImage_ctor_Render_DrawableImage_Queue_Object*);
        ReleaseFn fn = *reinterpret_cast<ReleaseFn*>(reinterpret_cast<uint8_t*>(obj->vtable) + 8);
        fn(obj);
    }
    *out = *src;
    return out;
}

// @f4 0x1423f4790  Scaleform/render/Render_DrawableImage_Queue.h:88
namespace ns_Scaleform_Render_DICommandContext_ctor {
struct DICommandContext {
    void* unk00;
    void* unk08;
};

extern "C" DICommandContext* Scaleform_Render_DICommandContext_ctor(DICommandContext* self, void* rtQueue)
{
    uint64_t i[4] = { 0, 0, 0, 0 };
    if (rtQueue != nullptr) {
        void** vtable = *reinterpret_cast<void***>(rtQueue);
        typedef void (*Fn)(void*, void*);
        Fn fn = reinterpret_cast<Fn>(vtable[2]);
        fn(rtQueue, i);
        self->unk00 = reinterpret_cast<void*>(i[2]);
        self->unk08 = reinterpret_cast<void*>(i[1]);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_DICommandContext_ctor

// @f4 0x1423f47f0  Scaleform/render/Render_DrawableImage_Queue.cpp:213
namespace ns_Scaleform_Render_DICommandQueue_ctor {
// src: reasoned, reference-counted object dispatch tables
struct VTable;
extern const VTable Scaleform_RefCountImplCore_vftable;
extern const VTable Scaleform_Render_DICommandQueue_vftable;
extern const VTable Scaleform_Render_DICommandQueue_ExecuteCommand_vftable;

namespace Scaleform
{
// src: RTTI
class RefCountImplCore
{
public:
    RefCountImplCore() throw() : pVTable(&Scaleform_RefCountImplCore_vftable), RefCount(1) {}
    ~RefCountImplCore() throw();

protected:
    const VTable* pVTable;

private:
    volatile int RefCount;
};

// src: PC_PDB_2019 0x1423f47f0
template <class T, int Stat>
class RefCountBase : public RefCountImplCore
{
protected:
    RefCountBase(const VTable& table) throw()
    {
        pVTable = &table;
    }
};

template <class T>
struct ListNode
{
    ListNode<T>* pPrev;
    ListNode<T>* pNext;
};

template <class T, class Node>
class List
{
public:
    List() throw()
    {
        Root.pPrev = &Root;
        Root.pNext = &Root;
    }

private:
    ListNode<Node> Root;
};

template <class T>
class Ptr
{
public:
    Ptr(T* ptr = 0) throw() : pObject(ptr) {}

private:
    T* pObject;
};

// src: PC_PDB_2019 0x14203b420
class Waitable : public RefCountImplCore
{
    class HandlerArray;
    HandlerArray* pHandlers;
};

// src: RTTI
class AcquireInterface
{
    const VTable* pAcquireVTable;
};

// src: PC_PDB_2019 0x14203e9b0
class Mutex : public Waitable, public AcquireInterface
{
public:
    Mutex(bool recursive, bool initiallyLocked) throw();
    ~Mutex() throw();

private:
    class MutexImpl;
    MutexImpl* pImpl;
};

// src: PC_PDB_2019 0x14203ed20
class WaitCondition
{
public:
    WaitCondition() throw();
    ~WaitCondition() throw();

private:
    class WaitConditionImpl;
    WaitConditionImpl* pImpl;
};

// src: PC_PDB_2019 0x14211e2e0
class Lock
{
public:
    Lock(unsigned int spinCount) throw();
    ~Lock() throw();

private:
    // src: reasoned, native critical section layout
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uintptr_t SpinCount;
};

// src: PC_PDB_2019 0x14203b1e0
class Event : public Waitable, public AcquireInterface
{
public:
    Event(bool state, bool manualReset) throw();

private:
    Mutex StateMutex;
    WaitCondition StateWaitCondition;
    bool State;
    bool Temporary;
};

// src: reasoned, allocation interface
struct AllocInfo;
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* AllocSysDirect(size_t size);
    virtual void FreeSysDirect(void* ptr, size_t size);
    virtual MemoryHeap* GetAllocHeap(const void* ptr);
    virtual void* Realloc(void* oldPtr, size_t size);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) throw();
    virtual void* Alloc(size_t size, const AllocInfo* info) throw();
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
namespace Render
{
class DICommandSet;
struct DIQueuePage;
class DrawableImage;
class ThreadCommandQueue;

namespace ContextImpl
{
class Context;

// src: PC_PDB_2019 0x1423f47f0
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    const VTable* pNotifyVTable;
    Context* pContext;
};
}

// src: PC_PDB_2019 0x1423f47f0
class DrawableImageContext : public RefCountBase<DrawableImageContext, 2>,
                             public ContextImpl::ContextCaptureNotify
{
    ContextImpl::Context* RContext;
    char RContextBacking[272];
    ContextImpl::Context* pControlContext;

public:
    ThreadCommandQueue* pRTCommandQueue;
};

// src: PC_PDB_2019 0x142138c40
class ThreadCommand : public RefCountBase<ThreadCommand, 2>
{
protected:
    ThreadCommand(const VTable& table) throw() : RefCountBase(table) {}
};

// src: PC_PDB_2019 0x1423f47f0
class DICommandQueue : public RefCountBase<DICommandQueue, 2>, public ListNode<DICommandQueue>
{
public:
    DICommandQueue(DrawableImageContext* dicontext) throw();

private:
    // src: PC_PDB_2019 0x1423f4950
    class ExecuteCommand : public ThreadCommand
    {
    public:
        ExecuteCommand(DICommandQueue* queue) throw()
            : ThreadCommand(Scaleform_Render_DICommandQueue_ExecuteCommand_vftable), pQueue(queue), CompletionEvent(false, false)
        {
        }

        static void* operator new(size_t size) throw()
        {
            return Scaleform_Memory_pGlobalHeap->Alloc(size, 0);
        }

    private:
        DICommandQueue* pQueue;
        Event CompletionEvent;
    };

    Mutex CommandSetMutex;
    WaitCondition CommandSetWC;
    DICommandSet* pRTCommands;
    Ptr<DrawableImage> pCPUModifiedImageList;
    Ptr<DrawableImage> pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock QueueLock;
    Ptr<ExecuteCommand> ExecuteCmd;
    List<DIQueuePage, DIQueuePage> Queues[4];
    unsigned int CaptureFrameId;
    unsigned int FreePageCount;
    unsigned int AllocPageCount;
};

// src: PC_PDB_2019 0x1423f47f0
DICommandQueue::DICommandQueue(DrawableImageContext* dicontext) throw()
    : RefCountBase(Scaleform_Render_DICommandQueue_vftable),
      CommandSetMutex(true, false),
      pRTCommands(0),
      pRTCommandQueue(dicontext->pRTCommandQueue),
      QueueLock(0),
      ExecuteCmd(new ExecuteCommand(this)),
      CaptureFrameId(0),
      FreePageCount(0),
      AllocPageCount(0)
{
}
}
}
}   // namespace ns_Scaleform_Render_DICommandQueue_ctor

// @f4 0x1423f4950  Scaleform/render/Render_DrawableImage_Queue.h:341
namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_ctor {
extern uint8_t Scaleform_RefCountImplCore_vftable;
extern uint8_t Scaleform_Render_DICommandQueue_ExecuteCommand_vftable;

void Scaleform_Event_ctor(void* sub, uint32_t first, uint32_t second);

struct Event {
    uint64_t unk00;
    uint64_t unk08;
};

struct ExecuteCommand {
    void* vtable;
    volatile uint32_t refCount;
    uint32_t unk0c;
    void* arg;
    Event sub;
};

ExecuteCommand* Scaleform_Render_DICommandQueue_ExecuteCommand_ctor(ExecuteCommand* self, void* queue)
{
    self->arg = queue;
    self->vtable = &Scaleform_RefCountImplCore_vftable;
    self->refCount = 1;
    self->vtable = &Scaleform_Render_DICommandQueue_ExecuteCommand_vftable;
    Scaleform_Event_ctor(&self->sub, 0, 0);
    return self;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_ctor

// @f4 0x1423f4ad0
namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_dtor {
// Scaleform_Render_DICommandQueue_ExecuteCommand_dtor: runs Scaleform_Event_dtor on its part at +0x18, then Scaleform_RefCountImplCore_dtor on itself.
// src: reasoned (name unknown)
struct Event {
    uint64_t unk00;  // 00

    void Scaleform_Event_dtor();
};

struct ExecuteCommand {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Event part;  // 18

    void Scaleform_RefCountImplCore_dtor();
    void Scaleform_Render_DICommandQueue_ExecuteCommand_dtor();
};

void ExecuteCommand::Scaleform_Render_DICommandQueue_ExecuteCommand_dtor()
{
    part.Scaleform_Event_dtor();
    Scaleform_RefCountImplCore_dtor();
}
}   // namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_dtor

// @f4 0x1423f4b30
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_DICommandQueue {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void* apThis);

void* Scaleform_RefCountBase_scalar_deleting_dtor_DICommandQueue(void* apThis, unsigned int auiFlags)
{
	Scaleform_RefCountImplCore_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_DICommandQueue

// @f4 0x1423f4b70
namespace ns_Scaleform_Render_DICommandQueue_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_DICommandQueue_dtor(void* apThis);

void* Scaleform_Render_DICommandQueue_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_Render_DICommandQueue_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_scalar_deleting_dtor

// @f4 0x1423f4bb0
namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_scalar_deleting_dtor {
// Saves and restores state around the target object's deferred operations.
// The two helpers are the game's own routines at their bound addresses.
extern "C" void Scaleform_Event_dtor(void* field, int flag);
extern "C" void Scaleform_RefCountImplCore_dtor(void* object);

// A listener with a notification virtual at vtable slot 12 (src: RTTI/vtable).
class MemoryHeap {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Notify(void* object) = 0;
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The target object: a small state block whose flag word sits at offset 0x18.
struct ExecuteCommand {
    char unk00[0x18];  // 0x00
    int  flag;         // 0x18
};

ExecuteCommand* Scaleform_Render_DICommandQueue_ExecuteCommand_scalar_deleting_dtor(ExecuteCommand* object, int flag)
{
    Scaleform_Event_dtor(&object->flag, flag);
    Scaleform_RefCountImplCore_dtor(object);
    if (flag & 1) {
        Scaleform_Memory_pGlobalHeap->Notify(object);
    }
    return object;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_scalar_deleting_dtor

// @f4 0x1423f4c40  Scaleform/render/Render_DrawableImage_Queue.cpp:528
struct Scaleform_Render_ExecuteCommandsRTSceneManagement_CloseScene_Struct {
    void* unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
};

extern "C" void Scaleform_Render_ExecuteCommandsRTSceneManagement_CloseScene(Scaleform_Render_ExecuteCommandsRTSceneManagement_CloseScene_Struct* self)
{
    if (self->unk08 != 0) {
        if (self->unk09 == 0) {
            void* obj = self->unk00;
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtable[6])(obj);
        }
        if (self->unk0a != 0) {
            void* obj = self->unk00;
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtable[9])(obj);
        }
    }
}

// @f4 0x1423f4c80  Scaleform/render/Render_DrawableImage_Queue.cpp:455
namespace ns_Scaleform_Render_DICommandQueue_DiscardCommands {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_Queue.cpp, DICommandQueue::DiscardCommands
// src: PC_PDB_2019 0x1423f4c80

class IMemoryHeap {
public:
    virtual void* v00(); virtual void* Size(); virtual void* GetMemoryStats(); virtual void* ContainsBlockImpl();
    virtual void* AllocateAlignImpl(); virtual void* DeallocateAlignImpl(); virtual void* TryAllocateImpl(); virtual void* GetName();
    virtual void* Allocate(); virtual void* Deallocate(); virtual void* PointerInHeap(); virtual void* TotalSize();
    virtual void Free(void* memory);
};
extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned char UByte;

class Mutex
{
public:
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

    void    RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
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

class DrawableImage;

struct DICommand
{
    virtual ~DICommand() { }
    virtual int GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
    virtual unsigned GetSize() const = 0;
    virtual unsigned GetSourceImages(void*) const { return 0; }
    virtual void     ExecuteHW(void*) const { }
    virtual void     ExecuteSW(void*, void*, void** = 0) const { }
    virtual void     ExecuteDiscard() { }
    void* pImage;
};

template<class T>
inline void Destruct(T *pobj)
{
    pobj->~T();
}

struct DIQueuePage : public ListNode<DIQueuePage>
{
    enum { BufferSize = 512 - 16 };
    UByte        Buffer[BufferSize];
    unsigned     Offset;
    unsigned     CaptureFrameId;

    DICommand* getFirst()
    {
        return Offset ? ((DICommand*)Buffer) : 0;
    }
    DICommand* getNext(DICommand* prevCommand)
    {
        UPInt   commandSize = prevCommand->GetSize();
        UByte*  next = ((UByte*)prevCommand) + commandSize;
        if (next >= (Buffer + Offset))
            return 0;
        return (DICommand*)next;
    }

    DICommand* destroyAndGetNext(DICommand* prevCommand)
    {
        DICommand* next = getNext(prevCommand);
        Destruct(prevCommand);
        return next;
    }

    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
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

    DICommandQueue*     pQueue;
    List<DIQueuePage>   QueueList;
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

    void DiscardCommands();
    void popCommandSet(DICommandSet* cmdSet, DICommandSetType type);

    char                pad0[0x20];
    Mutex               CommandSetMutex;
    char                pad1[0xa0 - 0x21];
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

void DICommandQueue::DiscardCommands()
{
    DICommandSet cmdSet(this);

    popCommandSet(&cmdSet, DICommand_All);
    while(!cmdSet.QueueList.IsEmpty())
    {
        DIQueuePage* page = cmdSet.QueueList.GetFirst();
        page->RemoveNode();
        DICommand* cmd = page->getFirst();
        while (cmd)
        {
            cmd->ExecuteDiscard();
            cmd = page->destroyAndGetNext(cmd);
        }
        delete page;
    }
}

}}
}   // namespace ns_Scaleform_Render_DICommandQueue_DiscardCommands

// @f4 0x1423f4fe0  Scaleform/render/Render_DrawableImage_Queue.cpp:442
namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait {
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);
extern "C" void Scaleform_Event_Wait(void* self, int value);
extern "C" void Scaleform_Event_ResetEvent(void* self);

struct DICommandQueue {
    uint8_t unk00[0x68];
    void* ptr68;
    uint8_t unk70[0x28];
    void* ptr98;
};

extern "C" void Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait(DICommandQueue* self)
{
    Scaleform_RefCountImpl_AddRef(self);
    Scaleform_RefCountImpl_AddRef(self->ptr98);
    void* obj = self->ptr68;
    void* arg = self->ptr98;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[1])(obj, arg);
    void* p = self->ptr98;
    Scaleform_Event_Wait(reinterpret_cast<uint8_t*>(p) + 0x18, -1);
    Scaleform_Event_ResetEvent(reinterpret_cast<uint8_t*>(p) + 0x18);
}
}   // namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommandsAndWait

// @f4 0x1423f5940  Scaleform/render/Render_DrawableImage_Queue.cpp:122
namespace ns_Scaleform_Render_DICommand_ExecuteRT {
typedef uint64_t vfunc_t(...);

namespace Scaleform {
namespace Render {
class DICommand;
struct DICommandContext;
class DICommandQueue;
struct DISourceImages;
class DrawableImage;
}
}
namespace Scaleform {
namespace Render {
class DICommand {
public:
    void ExecuteRT(Scaleform::Render::DICommandContext & context) const;
protected:
    bool executeSWHelper(Scaleform::Render::DICommandContext &, Scaleform::Render::DrawableImage *, Scaleform::Render::DISourceImages &, unsigned int) const;
};
class DICommandQueue {
    friend class Scaleform::Render::DICommand;
protected:
    void updateCPUModifiedImagesRT();
    void updateGPUModifiedImagesRT();
};
class DrawableImage {
    friend class Scaleform::Render::DICommand;
protected:
    void addToGPUModifiedListRT();
    bool isMapped() const;
    bool mapTextureRT(bool);
    void unmapTextureRT();
};
}
}

// src: PC_PDB_2019 0x1423f5940
void Scaleform::Render::DICommand::ExecuteRT(Scaleform::Render::DICommandContext & context) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&context;
    uint8_t *v1;
    uint8_t v2;
    bool v3;
    uint32_t v4;
    uint32_t v5;

    v2 = (uint8_t)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x18)))(self));
    if ((v2 & 5) == 1) {
        struct { uint64_t f0; uint64_t f1; } images;
        ((Scaleform::Render::DICommandQueue *)(*(uint8_t **)(*(int64_t *)(self + 8) + 0x50)))->updateGPUModifiedImagesRT();
        images.f0 = 0;
        images.f1 = 0;
        v4 = (*(uint32_t (**)(uint8_t *, uint64_t *))(*(int64_t *)self + 0x28))(self,&images.f0);
        v3 = ((Scaleform::Render::DrawableImage *)(*(uint8_t **)(self + 8)))->isMapped();
        if (!v3) {
            v1 = *(uint8_t **)(self + 8);
            v5 = (*(uint32_t (**)(uint8_t *))(*(int64_t *)self + 0x18))(self);
            v3 = ((Scaleform::Render::DrawableImage *)(v1))->mapTextureRT((bool)((uint8_t)(v5 >> 5) & 1));
            if (!v3) {
                return;
            }
        }
        ((Scaleform::Render::DICommand *)(self))->executeSWHelper(*(Scaleform::Render::DICommandContext *)(a1), (Scaleform::Render::DrawableImage *)(*(uint8_t **)(self + 8)), *(Scaleform::Render::DISourceImages *)((uint8_t *)&images.f0), v4);
    }
    else {
        ((Scaleform::Render::DICommandQueue *)(*(uint8_t **)(*(int64_t *)(self + 8) + 0x50)))->updateCPUModifiedImagesRT();
        v1 = *(uint8_t **)(self + 8);
        ((Scaleform::Render::DrawableImage *)(v1))->unmapTextureRT();
        (*(void (**)(uint8_t *, uint8_t *))(*(int64_t *)self + 0x30))(self,a1);
        v2 = (*(uint8_t (**)(uint8_t *))(*(int64_t *)self + 0x18))(self);
        if ((v2 & 10) == 2) {
            ((Scaleform::Render::DrawableImage *)(v1))->addToGPUModifiedListRT();
            return;
        }
    }
    return;
}
}   // namespace ns_Scaleform_Render_DICommand_ExecuteRT

// @f4 0x1423f5c00  Scaleform/render/Render_DrawableImage_Queue.cpp:37
namespace ns_Scaleform_Render_DICommand_GetRenderCaps {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_Queue.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423f5c00
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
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
class AtomicPtr : public AtomicValueBase<T*>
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
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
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
class Event : public Waitable, public AcquireInterface
{
};
typedef void* ThreadId;
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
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
}}
namespace Scaleform { namespace Render {
class Color
{
public:
    inline Color(UInt32 raw32)                                                ;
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
template<class C>
class StrideArray
{
};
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
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render {
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
class TextureManager;
class HAL;
class Renderer2D;
struct Interfaces
{
    TextureManager* pTextureManager;
    HAL*            pHAL;
    Renderer2D*     pRenderer2D;
    ThreadId        RenderThreadID;
    Interfaces(TextureManager* pmanager = 0, HAL* hal = 0, Renderer2D* r2d = 0, ThreadId rtid = 0)
        : pTextureManager(pmanager), pHAL(hal), pRenderer2D(r2d), RenderThreadID(rtid)
    { }
};
class ThreadCommandQueue
{
public:
	virtual ~ThreadCommandQueue() ;
    virtual void PushThreadCommand(ThreadCommand* command) = 0;
    virtual void GetRenderInterfaces(Render::Interfaces* p);
};
}}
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
    UInt32      Width, Height;
    UPInt       Pitch;
    UPInt       DataSize;
    UByte*      pData;
};
class Palette
{
};
class ImageData
{
public:
    ImageFormat Format;
    unsigned    Use;
    UByte       Flags;
    ImagePlane* pPlanes;
    Ptr<Palette> pPalette;
private:
    ImagePlane  Plane0;
};
class Image;
class Texture : public RefCountBase<Texture, StatRender_TextureManager_Mem>, public ListNode<Texture>
{
};
class ImageUpdateSync
{
};
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
protected:
    AtomicPtr<Texture> pTexture;
    ImageUpdateSync*   pUpdateSync;
    Matrix2F*          pInverseMatrix;
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class EntryChange;
class ContextLock : public RefCountBase<ContextLock, StatRender_Context_Mem>
{
};
class RTHandle
{
    friend class Context;
    struct HandleData : public RefCountBase<HandleData, StatRender_Context_Mem>,
                        public ListNode<HandleData>
    {
    };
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
class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
};
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    Context* pOwnedContext;
public:
    virtual ~ContextCaptureNotify();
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
enum SnapshotState
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalizing,
    SS_Total_States
};
class Context
{
private:
    MemoryHeap*       pHeap;
    ThreadId          CreateThreadId;
    EntryTable        Table;
    Ptr<ContextLock>  pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify*   pRenderer;
    bool            MultiThreadedUse;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot*   pSnapshots[SS_Total_States];
    UInt64      SnapshotFrameIds[SS_Total_States];
    UInt64      FinalizedFrameId;
};
}}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform { namespace Render {
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
}}
namespace Scaleform { namespace Render {
class RenderBuffer : public NewOverrideBase<StatRender_TextureManager_Mem>, public RefCountVImpl
{
    friend class RenderBufferManager;
};
class RenderTarget : public RenderBuffer
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImageContext : public RefCountBase<DrawableImageContext, Stat_Default_Mem>,
                             public ContextCaptureNotify
{
public:
    ThreadCommandQueue* GetQueue() const { return pRTCommandQueue; }
protected:
    Context*     RContext;
    char         RContextBacking[sizeof(Context)];
    Context*    pControlContext;
    ThreadCommandQueue* pRTCommandQueue;
};
class DrawableImage : public Image, public ListNode<DrawableImage>
{
    friend class  DICommandQueue;
    friend struct DICommand;
public:
    DrawableImageContext*   GetContext() const { return pContext; }
private:
    ImageFormat                 Format;
    ImageSize                   ISize;
    unsigned           DrawableImageState;
    bool                        Transparent;
    Ptr<DICommandQueue>         pQueue;
    ImageData                   MappedData;
    Ptr<DrawableImage>          pCPUModifiedNext;
    Ptr<DrawableImage>          pGPUModifiedNext;
    Ptr<ImageBase>              pDelegateImage;
    Ptr<DrawableImageContext>   pContext;
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
struct PrimitiveFillData
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class RenderQueueItem
{
public:
    class Interface
    {
    };
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
};
class ComplexMesh : public MeshBase
{
};
class MaskPrimitive : public RefCountBase<MaskPrimitive, StatRender_RenderPipeline_Mem>,
                      public RenderQueueItem::Interface
{
};
class CacheablePrimitive : public RefCountBase<CacheablePrimitive, StatRender_RenderPipeline_Mem>,
                           public RenderQueueItem::Interface
{
};
class FilterPrimitive : public CacheablePrimitive
{
};
class BlendPrimitive : public CacheablePrimitive
{
};
}}
namespace Scaleform { namespace Render {
class BundleIterator;
}}
namespace Scaleform { namespace Render {
enum DisplayPass
{
    Display_Prepass =   0x0001,
    Display_Final   =   0x0002,
    Display_All     =   0x0003
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
struct HALInitParams
{
};
class BeginDisplayData : public ListNode<BeginDisplayData>
{
};
class HAL : public RefCountBase<HAL, StatRender_Mem>
{
protected:
    virtual bool initHAL(const HALInitParams& params);
    virtual void initMatrices();
    virtual bool shutdownHAL();
public:
    virtual bool        IsInitialized() const ;
    virtual bool        BeginFrame();
    virtual void        EndFrame();
    virtual void        FinishFrame();
    virtual void        Flush();
    virtual bool        BeginScene();
    virtual bool        EndScene();
    virtual void        beginDisplay(BeginDisplayData* data);
    virtual void        endDisplay();
    virtual void        SetUserMatrix(const Matrix& m) ;
    virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D) ;
    virtual void        CalcHWViewMatrix(unsigned vpFlags, Matrix* pmatrix, const Rect<int>& viewRect, int dx, int dy);
    virtual Matrix2F    GetOrientationMatrix() const ;
    virtual void        updateViewport() = 0;
    virtual void        clearSolidRectangle(const Rect<int>& r, Color color, bool blend) = 0;
    virtual RenderBufferManager* GetRenderBufferManager() const ;
    virtual RenderTarget* GetDefaultRenderTarget();
    virtual RenderTarget* CreateRenderTarget(Texture* texture, bool needsStencil) = 0;
    virtual RenderTarget* CreateTempRenderTarget(const ImageSize& size, bool needsStencil) = 0;
    virtual bool    SetRenderTarget(RenderTarget* target, bool setState = 1) = 0;
    virtual void    PushRenderTarget(const RectF& frameRect, RenderTarget* prt, unsigned flags = 0, Color clearColor = 0) = 0;
    virtual void    PopRenderTarget(unsigned flags = 0) = 0;
    virtual bool    createDefaultRenderBuffer() = 0;
    virtual void    destroyRenderBuffers();
    virtual PrimitiveFill*  CreatePrimitiveFill(const PrimitiveFillData& data);
    virtual bool        IsPrepassRequired() const ;
    virtual void        SetDisplayPass(DisplayPass pass) ;
    virtual DisplayPass GetDisplayPass() const ;
    virtual void        DrawBundleEntries(BundleIterator ibundles, Renderer2DImpl* r2d);
    virtual void        Draw(const RenderQueueItem& item);
    virtual void        DrawProcessedPrimitive(Primitive* pprimitive,
                                               PrimitiveBatch* pstart, PrimitiveBatch *pend) = 0;
    virtual void        DrawProcessedComplexMeshes(ComplexMesh* p,
                                                   const StrideArray<HMatrix> &matrices) = 0;
    virtual void        PushMask_BeginSubmit(MaskPrimitive* primitive);
    virtual void        EndMaskSubmit();
    virtual void        PopMask();
    virtual void          PushBlendMode(BlendPrimitive* prim);
    virtual void          PopBlendMode();
    virtual void          applyBlendModeEnable(bool enabled);
protected:
    virtual void          applyBlendModeImpl(BlendMode mode, bool sourceAc = false, bool forceAc = false) = 0;
    virtual void          applyBlendModeEnableImpl(bool enabled) ;
    virtual bool          shouldRenderTargetBlend(const BlendPrimitive*) const ;
public:
    enum RasterModeType
    {
        RasterMode_Solid,
        RasterMode_Wireframe,
        RasterMode_Point,
        RasterMode_Count,
        RasterMode_Default = RasterMode_Solid
    };
    virtual bool IsRasterModeSupported(RasterModeType mode) const   ;
public:
    virtual void        PrepareCacheable(CacheablePrimitive*, bool unprepare);
    struct FilterStackEntry;
    virtual void        PushFilters(FilterPrimitive*);
    virtual void        PopFilters();
    virtual void        drawUncachedFilter(const FilterStackEntry&)  ;
    virtual void        drawCachedFilter(FilterPrimitive*)           ;
    virtual unsigned    DrawableCommandGetFlags(const DICommand* pcmd) const;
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
    Renderer2D*     pR2D;
    Render::HAL*    pHAL;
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
struct DICommand
{
    virtual ~DICommand() ;
    virtual DICommandType GetType() const = 0;
    virtual unsigned GetCPUCaps() const = 0;
    virtual unsigned GetRenderCaps() const;
protected:
    Ptr<DrawableImage> pImage;
};
}}
namespace Scaleform { namespace Render {
unsigned DICommand::GetRenderCaps() const
{
    unsigned cpuCaps = GetCPUCaps();
    if (!pImage || !pImage->GetContext() || !pImage->GetContext()->GetQueue())
        return cpuCaps;
    DICommandContext cmdCtx(pImage->GetContext()->GetQueue());
    if (!cmdCtx.pHAL)
        return cpuCaps;
    unsigned gpuCaps = cmdCtx.pHAL->DrawableCommandGetFlags(this);
    return gpuCaps | cpuCaps;
}
}}
}   // namespace ns_Scaleform_Render_DICommand_GetRenderCaps

// @f4 0x1423f5cd0  Scaleform/render/Render_DrawableImage_Queue.cpp:375
namespace ns_Scaleform_Render_DICommandQueue_OnCapture {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

namespace Scaleform {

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
    ListNode<B> Root;

    bool IsEmpty() const { return Root.pNext == &Root; }
    T* GetFirst() { return Root.pNext; }
    T* GetLast() { return Root.pPrev; }
    void Clear() { Root.pNext = Root.pPrev = static_cast<T*>(&Root); }
    void PushListBack(List<T, B>& list)
    {
        if (!list.IsEmpty())
        {
            T* first = list.GetFirst();
            T* last = list.GetLast();
            list.Clear();
            last->pNext = static_cast<T*>(&Root);
            first->pPrev = Root.pPrev;
            Root.pPrev->pNext = first;
            Root.pPrev = last;
        }
    }
};

class Mutex
{
public:
    void DoLock() throw();
    void Unlock() throw();

    struct Locker
    {
        explicit Locker(Mutex* pmutex) throw() { pM = pmutex; pM->DoLock(); }
        ~Locker() throw() { pM->Unlock(); }
        Mutex* pM;
    };
    char data[0x28];
};

class WaitCondition
{
public:
    bool Wait(Mutex* pmutex, unsigned delay = 0xFFFFFFFF) throw();
    void* pImpl;
};

class Lock
{
public:
    void DoLock() { EnterCriticalSection(this); }
    void Unlock() { LeaveCriticalSection(this); }

    struct Locker
    {
        explicit Locker(Lock* plock) throw() { pLock = plock; pLock->DoLock(); }
        ~Locker() throw() { pLock->Unlock(); }
        Lock* pLock;
    };
    char cs[0x28];
};

namespace Render {

class DIQueuePage : public ListNode<DIQueuePage> {};
class DICommandSet;

class DICommandQueue
{
public:
    void OnCapture();

    char pad00[0x20];
    Mutex CommandSetMutex;                      // 0x20
    WaitCondition CommandSetWC;                 // 0x48
    DICommandSet* pRTCommands;                  // 0x50
    char pad58[0x70 - 0x58];
    Lock QueueLock;                             // 0x70
    char pad98[0xa0 - 0x98];
    List<DIQueuePage, DIQueuePage> Queues[4];   // 0xa0
};

// src: PC_PDB_2019 0x1423f5cd0
void DICommandQueue::OnCapture()
{
    Mutex::Locker lock(&CommandSetMutex);
    while (pRTCommands)
        CommandSetWC.Wait(&CommandSetMutex);

    Lock::Locker queueLock(&QueueLock);
    Queues[1].PushListBack(Queues[0]);
}

}
}
}   // namespace ns_Scaleform_Render_DICommandQueue_OnCapture

// @f4 0x1423f5d80  Scaleform/render/Render_DrawableImage_Queue.cpp:387
void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_Render_DICommandQueue_ExecuteNextCapture(void*, void*);
void Scaleform_Render_DICommandQueue_updateCPUModifiedImagesRT(void*);

void Scaleform_Render_DICommandQueue_OnNextCapture(void* apArg1, void* apArg2)
{
    Scaleform_RefCountImpl_AddRef(apArg1, apArg2);
    Scaleform_Render_DICommandQueue_updateCPUModifiedImagesRT(apArg1);
    Scaleform_Render_DICommandQueue_ExecuteNextCapture(apArg1, apArg2);
    Scaleform_RefCountImpl_Release(apArg1);
}

// @f4 0x1423f5dd0  Scaleform/render/Render_DrawableImage_Queue.cpp:510
struct ExecuteCommandsRTSceneManagement {
    void* hal;
    uint8_t SceneHandled;
    uint8_t WasInFrame;
    uint8_t WasInScene;
};

extern "C" void Scaleform_Render_ExecuteCommandsRTSceneManagement_OpenScene(ExecuteCommandsRTSceneManagement* self)
{
    if (self->SceneHandled != 0) {
        return;
    }
    void* obj = self->hal;
    if ((*(static_cast<uint8_t*>(obj) + 0x10) & 4) != 0) {
        self->WasInScene = 1;
        void** vtable = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*)>(vtable[0x50 / 8])(obj);
    }
    obj = self->hal;
    if ((*(static_cast<uint8_t*>(obj) + 0x10) & 2) == 0) {
        void** vtable = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*)>(vtable[0x28 / 8])(obj);
        self->WasInFrame = 0;
    }
    self->SceneHandled = 1;
}

// @f4 0x1423f5e90  Scaleform/render/Render_DrawableImage_Queue.h:347
namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_WaitDoneAndReset {
// Scaleform::Event::Wait // src: PDB 1.10.155
void __fastcall Scaleform_Event_Wait(void* pEvent, int timeout);

// Scaleform::Event::ResetEvent // src: PDB 1.10.155
void __fastcall Scaleform_Event_ResetEvent(void* pEvent);

// ExecuteDone at offset 0x18 (GEvent) // src: PDB 1.10.155
struct ExecuteCommand {
    char pad[0x18];
    char ExecuteDone; // offset 0x18, GEvent object starts here
};

// Scaleform::Render::DICommandQueue::ExecuteCommand::WaitDoneAndReset // src: PDB 1.10.155
void __fastcall Scaleform_Render_DICommandQueue_ExecuteCommand_WaitDoneAndReset(ExecuteCommand* pCmd) {
    void* pExecuteDone = &pCmd->ExecuteDone;
    Scaleform_Event_Wait(pExecuteDone, -1);
    Scaleform_Event_ResetEvent(pExecuteDone);
}
}   // namespace ns_Scaleform_Render_DICommandQueue_ExecuteCommand_WaitDoneAndReset

// @f4 0x1423f5ec0  Scaleform/render/Render_DrawableImage_Queue.cpp:256
namespace ns_Scaleform_Render_DICommandQueue_allocCommandFromPage {
namespace Scaleform {

class Lock {
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    CRITICAL_SECTION cs;
};

namespace Render {

struct DIQueuePage {
    enum {
        BufferSize = 0x1f0
    };

    DIQueuePage* pPrev;
    DIQueuePage* pNext;
    uint8_t Buffer[BufferSize];
    uint32_t DataSize;

    uint32_t GetFreeSize() const {
        return BufferSize - DataSize;
    }

    void* Alloc(unsigned int size) {
        if (size > GetFreeSize()) {
            return nullptr;
        }
        void* p = Buffer + DataSize;
        DataSize += size;
        return p;
    }
};

struct DIQueuePageList {
    DIQueuePage* pPrev;
    DIQueuePage* pNext;

    DIQueuePage* GetLast() const { return pPrev; }
    bool IsNull(const DIQueuePage* p) const {
        return p == reinterpret_cast<const DIQueuePage*>(this);
    }
};

class DICommandQueue {
public:
    void ExecuteCommandsAndWait();

protected:
    DIQueuePage* allocPage();
    void* allocCommandFromPage(unsigned int size, Scaleform::Lock* locked);

    uint8_t pad00[0xa0];
    DIQueuePageList Queues[4];
    uint32_t CaptureFrameId;
    uint32_t FreePageCount;
    uint32_t AllocPageCount;
};

// src: PC_PDB_2019 0x1423f5ec0
void* DICommandQueue::allocCommandFromPage(unsigned int size, Scaleform::Lock* locked) {
    DIQueuePage* page = Queues[0].GetLast();
    if (Queues[0].IsNull(page) || size > page->GetFreeSize()) {
        if (FreePageCount == 0 && AllocPageCount >= 16) {
            locked->Unlock();
            ExecuteCommandsAndWait();
            locked->DoLock();
        }
        page = allocPage();
    }

    if (!page) {
        return nullptr;
    }
    return page->Alloc(size);
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_DICommandQueue_allocCommandFromPage

// @f4 0x1423f5f70  Scaleform/render/Render_DrawableImage_Queue.cpp:278
namespace ns_Scaleform_Render_DICommandQueue_allocPage {
struct DICommandQueue;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct MemoryHeap;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct DICommandQueue
{
    uint8_t pad0[0xa0];
    unsigned char ma0;
    uint8_t pada1[0x2f];
    unsigned char md0;
    uint8_t padd1[0x7];
    Object3* md8;
    uint8_t pade0[0x4];
    int me4;
    void* allocPage();
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object3
{
    Object4* m0;
    Object5* m8;
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object5
{
    void* m0;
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
    virtual void vf12();
    virtual void vf13();
    virtual Object7* vf14(DICommandQueue*, int, void*);
};

struct Object7
{
    uint8_t pad0[0x200];
    void* m200;
};

struct Object8
{
    Object10* m0;
};

struct Object9
{
    void* m0;
    void* m8;
};

struct Object10
{
    uint8_t pad0[0x8];
    void* m8;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void* DICommandQueue::allocPage()
{
    int tmp;
    Object2* sub = (Object2*)&md0;
    Object9* value7;
    if (sub->m8 != sub)
    {
        Object3* value2 = md8;
        md8->m0->m8 = md8->m8;
        value2->m8->m0 = value2->m0;
        (*(__int64*)&value2->m0) = -1;
        (*(__int64*)&value2->m8) = -1;
        --me4;
        value7 = (Object9*)value2;
    }
    else
    {
        tmp = 2;
        Object7* result = (Object7*)(Scaleform_Memory_pGlobalHeap->vf14(this, 0x208, &tmp));
        if (result != 0)
        {
            result->m200 = 0;
            value7 = (Object9*)result;
        }
        else
        {
            value7 = 0;
        }
    }
    Object9* result = value7;
    if (result != 0)
    {
        Object8* sub2 = (Object8*)&ma0;
        void* value10 = sub2->m0;
        result->m8 = sub2;
        result->m0 = value10;
        sub2->m0->m8 = result;
        (&sub2->m0)[0] = (Object10*)result;
    }
    return result;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_allocPage

// @f4 0x1423f6020  Scaleform/render/Render_DrawableImage_Queue.h:217
struct Source {
    virtual void unk00(uint32_t flags);
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual uint32_t unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
};

struct Owner {
    uint8_t unk00[0x10];
    uint8_t buffer[0x1f0];
    uint32_t bufferSize;
};

Source* Scaleform_Render_DIQueuePage_destroyAndGetNext(Owner* owner, Source* source)
{
    uint32_t size = source->unk20();
    uint8_t* end = (uint8_t*)source + size;
    uint8_t* limit = owner->buffer + owner->bufferSize;
    uint8_t* result = end >= limit ? 0 : end;
    source->unk00(0);
    return (Source*)result;
}

// @f4 0x1423f6080  Scaleform/render/Render_DrawableImage_Queue.cpp:190
uint64_t Scaleform_Render_DrawableImage_unmapTextureRT(uint64_t);
class DispatchInterface_29 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t Scaleform_Render_DrawableImage_addToGPUModifiedListRT(uint64_t);

uint8_t Scaleform_Render_DICommand_executeHWHelper(uint64_t self, uint64_t context, uint64_t i)
{
    Scaleform_Render_DrawableImage_unmapTextureRT(i);
    reinterpret_cast<DispatchInterface_29*>(self)->Invoke(context);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_32*>(self)->Invoke();
    if ((static_cast<uint8_t>(callResult3) & 10) != 2) {
        return 1;
    }
    Scaleform_Render_DrawableImage_addToGPUModifiedListRT(i);
    return 1;
}

// @f4 0x1423f6310  Scaleform/render/Render_DrawableImage_Queue.h:206
class BufferRecord
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual uint32_t GetSize() const;  // 20
};

// src: reasoned - the record after a_record in the packed buffer, or null at the end.
struct RecordBuffer
{
	BufferRecord* Scaleform_Render_DIQueuePage_getNext(BufferRecord* a_record) const;

	uint64_t unk000;         // 000
	uint64_t unk008;         // 008
	char     data[0x1F0];    // 010
	uint32_t used;           // 200
};

BufferRecord* RecordBuffer::Scaleform_Render_DIQueuePage_getNext(BufferRecord* a_record) const
{
	char* next = reinterpret_cast<char*>(a_record) + a_record->GetSize();
	return next >= data + used ? 0 : reinterpret_cast<BufferRecord*>(next);
}

// @f4 0x1423f6360  Scaleform/render/Render_DrawableImage_Queue.cpp:236
namespace ns_Scaleform_Render_DICommandQueue_isQueueEmpty_NTS {
struct DICommandQueue {
    uint8_t unk00[0xa0];
    uint8_t unk_a0[0x10];
    uint8_t unk_b0[0x10];
    uint8_t unk_c0[0x10];
};

extern "C" bool Scaleform_Render_DICommandQueue_isQueueEmpty_NTS(DICommandQueue* self)
{
    uint8_t* a = self->unk_c0;
    if (*reinterpret_cast<uint8_t**>(a + 8) != a) {
        goto fail;
    }
    {
        uint8_t* b = self->unk_b0;
        if (*reinterpret_cast<uint8_t**>(b + 8) != b) {
            goto fail;
        }
    }
    {
        uint8_t* c = self->unk_a0;
        if (*reinterpret_cast<uint8_t**>(c + 8) != c) {
            goto fail;
        }
    }
    return true;
fail:
    return false;
}
}   // namespace ns_Scaleform_Render_DICommandQueue_isQueueEmpty_NTS

// @f4 0x1423f6390  Scaleform/render/Render_DrawableImage_Queue.cpp:311
namespace ns_Scaleform_Render_DICommandQueue_lockCommandSetAndWait {
extern "C" void Scaleform_Mutex_DoLock(void* self);
extern "C" void Scaleform_WaitCondition_Wait(void* self, void* src, int32_t count);

struct DICommandQueue {
    uint8_t unk00[0x20];
    uint8_t unk20[0x28];
    uint8_t unk48[0x08];
};

extern "C" void Scaleform_Render_DICommandQueue_lockCommandSetAndWait(DICommandQueue* self, void** pcommands)
{
    Scaleform_Mutex_DoLock(self->unk20);
    while (*pcommands != nullptr) {
        Scaleform_WaitCondition_Wait(self->unk48, self->unk20, -1);
    }
}
}   // namespace ns_Scaleform_Render_DICommandQueue_lockCommandSetAndWait

// @f4 0x1423f6430  Scaleform/render/Render_DrawableImage_Queue.cpp:243
namespace ns_Scaleform_Render_DICommandQueue_popCommandSet {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage_Queue.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423f6430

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
    void Clear()
    {
        Root.pNext = Root.pPrev = (ValueType*)&Root;
    }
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
private:
    ListNode<B> Root;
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
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual ~AcquireInterface() ;
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
protected:
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
    };
    HandlerArray*      pHandlers;
};
class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;
    MutexImpl  *pImpl;
public:
     void  DoLock();
     void  Unlock();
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
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
}}
namespace Scaleform { namespace Render {
class ThreadCommand : public RefCountBase<ThreadCommand, Stat_Default_Mem>
{
};
class ThreadCommandQueue
{
};
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
};
}}
namespace Scaleform { namespace Render {
struct DIQueuePage : public ListNode<DIQueuePage>, public NewOverrideBase<Stat_Default_Mem>
{
};
enum DICommandSetType
{
    DICommand_All,
    DICommand_Displaying
};
class DICommandSet
{
    friend class DICommandQueue;
private:
    DICommandQueue*     pQueue;
    List<DIQueuePage>   QueueList;
};
class DICommandQueue  : public RefCountBase<DICommandQueue, Stat_Default_Mem>,
                        public ListNode<DICommandQueue>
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
    };
protected:
    void            popCommandSet(DICommandSet* cmdSet, DICommandSetType type);
    Mutex               CommandSetMutex;
    WaitCondition       CommandSetWC;
    DICommandSet*       pRTCommands;
    Ptr<DrawableImage>      pCPUModifiedImageList;
    Ptr<DrawableImage>      pGPUModifiedImageList;
    ThreadCommandQueue* pRTCommandQueue;
    Lock                QueueLock;
    Ptr<ExecuteCommand> ExecuteCmd;
    List<DIQueuePage> Queues[DIQueue_Item_Count];
};
}}
namespace Scaleform { namespace Render {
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
}}
}   // namespace ns_Scaleform_Render_DICommandQueue_popCommandSet

// @f4 0x142b36530  Scaleform/kernel/sf_array.h:61
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
