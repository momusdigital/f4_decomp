// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171), ExchangeAdd_NoSync (Kernel/SF_Atomic.h:713), Value (Kernel/SF_Atomic.h:733), RefCount (Kernel/SF_RefCount.h:70), State (Kernel/SF_Threads.h:521), Temporary (Kernel/SF_Threads.h:522).
// src: PC_PDB_2019 0x14203be90
#include <windows.h>
extern "C" void* __cdecl FUN_142936d6e(void*, const void*, size_t);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
struct AtomicOpsRawBase
{
    struct FullSync {  };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T     ExchangeAdd_NoSync(volatile T* p, T val)         { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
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
    inline static C     ExchangeAdd_NoSync(volatile C* p, C val)        { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    volatile T  Value;
    inline AtomicValueBase()                  ;
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
public:
    inline T     ExchangeAdd_NoSync(T val)          { return Ops::ExchangeAdd_NoSync(&this->Value, val); }
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    ~Lock();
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
class Timer
{
public:
    static UInt32  __stdcall GetTicksMs();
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
    AllocInfo(unsigned statId, const char*, unsigned) ;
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
    static MemoryHeap *DAT_146577eb0;
    static void* __stdcall Alloc(UPInt size)                                       { return DAT_146577eb0->Alloc(size); }
    static void* __stdcall Alloc(UPInt size, const AllocInfo& info)                { return DAT_146577eb0->Alloc(size, &info); }
    static void* __stdcall Realloc(void *p, UPInt newSize)         { return DAT_146577eb0->Realloc(p, newSize); }
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
    void* operator new(UPInt sz) { void *p = Scaleform::Memory::Alloc((sz)); return p; }          void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }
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
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
public:
    enum { StatId = SID };
    static void*   Alloc(const void*, UPInt size, const char*, unsigned)
    {
        return Memory::Alloc(size, AllocInfo(StatId, 0, 0));
    }
    static void*   Realloc(void *p, UPInt newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }
    static void Free(void *p)
    {
        if (p)
            Memory::Free(p);
    }
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void ConstructArray(void* p, UPInt count);
    static void Destruct(T* p)
    {
        p->~T();
        (p);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count)
    {
        FUN_142936d6e(dst, src, count * sizeof(T));
    }
    static bool IsMovable() ;
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const ;
    bool  NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "Src/Kernel/SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "Src/Kernel/SF_Array.h", 142);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "Src/Kernel/SF_Array.h", 161);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef Allocator                                   AllocatorType;
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if(newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    typedef typename ArrayData::AllocatorType   AllocatorType;
    UPInt   GetSize()       const       { return Data.Size;  }
    void    Clear()                     { Data.Resize(0); }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
    void    RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            AllocatorType::Destruct(Data.Data + index);
            AllocatorType::CopyArrayForward(
                Data.Data + index,
                Data.Data + index + 1,
                Data.Size - 1 - index);
            --Data.Size;
        }
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class   Waitable;
class   AcquireInterface
{
public:
     virtual ~AcquireInterface() { }
     virtual bool    CanAcquire();
     virtual bool    TryAcquire();
     virtual bool    TryAcquireCommit();
     static  int     AcquireOneOfMultipleObjects(Waitable** waitList, unsigned waitCount,
                                                          unsigned delay = 0xFFFFFFFF);
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
public:
    typedef void (*WaitHandler)(void* pdata);
protected:
    class   HandlerStruct
    {
    public:
        WaitHandler Handler;
        void*       pUserData;
        HandlerStruct(WaitHandler h, void*  pd)
        {
            Handler     = h;
            pUserData   = pd;
        }
        HandlerStruct(const HandlerStruct &src)
        {
            Handler     = src.Handler;
            pUserData   = src.pUserData;
        }
        bool operator == (const HandlerStruct &src)
        {
            return (Handler == src.Handler) && (pUserData==src.pUserData);
        }
    };
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
        typedef ArrayConstPolicy<0, 16, true> SizePolicyType;
        typedef Array<HandlerStruct, Stat_Default_Mem, SizePolicyType> HandlerArrayType;
        AtomicInt<SInt32>       RefCount;
        HandlerArrayType        Handlers;
        Lock                    HandlersLock;
         void  Release();
    };
    HandlerArray*      pHandlers;
public:
    Waitable(bool enable);
    virtual ~Waitable();
     bool          AddWaitHandler(WaitHandler handler, void*  pdata);
     bool          RemoveWaitHandler(WaitHandler handler, void*  pdata);
     bool          Acquire(unsigned delay = 0xFFFFFFFF);
     virtual bool  IsSignaled() const;
     virtual AcquireInterface* GetAcquireInterface();
};
class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;
    MutexImpl  *pImpl;
public:
     Mutex(bool recursive = 1, bool multiWait = 0);
     ~Mutex();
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
public:
     WaitCondition();
     ~WaitCondition();
     bool    Wait(Mutex *pmutex, unsigned delay = 0xFFFFFFFF);
};
class Event : public Waitable, public AcquireInterface
{
    volatile bool   State;
    volatile bool   Temporary;
    mutable Mutex   StateMutex;
    WaitCondition   StateWaitCondition;
public:
     Event(bool setInitially = 0, bool multiWait = 0);
     ~Event();
     bool  Wait(unsigned delay = 0xFFFFFFFF);
};
}
namespace Scaleform {
inline Waitable::Waitable(bool enable)
 : RefCountBase<Waitable, Stat_Default_Mem>()
{
    pHandlers = enable ? new HandlerArray : 0;
}
inline Waitable::~Waitable()
{
    if (pHandlers)
        pHandlers->Release();
}
inline bool    Waitable::AddWaitHandler(WaitHandler handler, void*  pdata)
{
    if (!pHandlers)
    {
        return 0;
    }
    HandlerStruct   hs(handler, pdata);
    Lock::Locker    lock(&pHandlers->HandlersLock);
    pHandlers->Handlers.PushBack(hs);
    return 1;
}
inline bool    Waitable::RemoveWaitHandler(WaitHandler handler, void*  pdata)
{
    if (!pHandlers)
        return 0;
    HandlerStruct   hs(handler, pdata);
    bool            result = 0;
    Lock::Locker    lock(&pHandlers->HandlersLock);
    for(unsigned i=0; i<pHandlers->Handlers.GetSize(); i++)
        if (pHandlers->Handlers[i] == hs)
        {
            pHandlers->Handlers.RemoveAt(i);
            result = 1;
            break;
        }
    return result;
}
inline void    Waitable::HandlerArray::Release()
{
    if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
        delete this;
}
bool    Waitable::Acquire(unsigned delay)
{
    Waitable*  pw = this;
    return AcquireInterface::AcquireOneOfMultipleObjects(&pw, 1, delay) == 0;
}
struct AcquireInterface_AcquireDesc
{
    Waitable**              pWaitList;
    unsigned                WaitCount;
    Event*                  pEvent;
    AcquireInterface**      pAcquireList;
    AcquireInterface_AcquireDesc(Waitable** pwaitList, unsigned waitCount, Event *pevent, AcquireInterface** pacquireList = 0)
    {
        pWaitList   = pwaitList;
        WaitCount   = waitCount;
        pEvent      = pevent;
        pAcquireList = pacquireList;
    }
    bool    AddHandlers(Waitable::WaitHandler handler);
    void    RemoveHandlers(Waitable::WaitHandler handler);
};
inline bool    AcquireInterface_AcquireDesc::AddHandlers(Waitable::WaitHandler handler)
{
    for(unsigned i=0; i<WaitCount; i++)
    {
        if (!pWaitList[i]->AddWaitHandler(handler, this))
        {
            while(i > 0)
                pWaitList[--i]->RemoveWaitHandler(handler, this);
            return 0;
        }
    }
    return 1;
}
void AcquireInterface_OneOfMultipleWaitHandler(void* pdata);
inline int AcquireInterface_TryAcquireOne(Waitable** pwaitList, unsigned waitCount)
{
    unsigned i;
    for(i=0; i<waitCount; i++)
    {
        AcquireInterface* pi = pwaitList[i]->GetAcquireInterface();
        if (pi->TryAcquire())
        {
            pi->TryAcquireCommit();
            return (int) i;
        }
    }
    return -1;
}
inline int     AcquireInterface::AcquireOneOfMultipleObjects(Waitable** pwaitList, unsigned waitCount, unsigned delay)
{
    int result = AcquireInterface_TryAcquireOne(pwaitList, waitCount);
    if (result !=-1)
        return result;
    if (delay == 0)
        return -1;
    Event                           event;
    AcquireInterface_AcquireDesc    acquireDesc(pwaitList, waitCount, &event);
    if (!acquireDesc.AddHandlers(AcquireInterface_OneOfMultipleWaitHandler))
        return 0;
    result = AcquireInterface_TryAcquireOne(pwaitList, waitCount);
    if (result != -1)
    {
        acquireDesc.RemoveHandlers(AcquireInterface_OneOfMultipleWaitHandler);
        return result;
    }
    UInt32      dt = 0;
    unsigned    adjustedDelay = delay;
    if (delay != 0xFFFFFFFF)
        dt = Timer::GetTicksMs();
    if ((result = AcquireInterface_TryAcquireOne(pwaitList, waitCount)) == -1)
        while (event.Wait(adjustedDelay))
        {
            if ((result = AcquireInterface_TryAcquireOne(pwaitList, waitCount)) != -1)
                break;
            if (delay != 0xFFFFFFFF)
            {
                unsigned delta = (unsigned)(Timer::GetTicksMs() - dt);
                if (delta >= delay)
                    break;
                adjustedDelay = delay - delta;
            }
        }
    acquireDesc.RemoveHandlers(AcquireInterface_OneOfMultipleWaitHandler);
    return result;
}
inline Event::Event(bool setInitially, bool multiWait)
    : Waitable(multiWait)
{
    State   = setInitially;
    Temporary   = 0;
}
inline Event::~Event()
{
}
inline bool    Event::Wait(unsigned delay)
{
    Mutex::Locker lock(&StateMutex);
    switch(delay)
    {
        case 0:
            break;
        case 0xFFFFFFFF:
            while(!State)
                StateWaitCondition.Wait(&StateMutex);
            break;
        default:
            if (!State)
                StateWaitCondition.Wait(&StateMutex, delay);
            break;
    }
    bool state = State;
    if (Temporary)
    {
        Temporary   = 0;
        State       = 0;
    }
    return state;
}
}
