// src/f4staging/f4blk_142030000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <stddef.h>
#include <new>

// @f4 0x14203c760
namespace f4m_14203c760 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171), ExchangeAdd_NoSync (Kernel/SF_Atomic.h:713), RefCount (Kernel/SF_RefCount.h:70), State (Kernel/SF_Threads.h:521), Temporary (Kernel/SF_Threads.h:522).
// src: PC_PDB_2019 0x14203c760
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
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
    T  Value;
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
    static MemoryHeap *pGlobalHeap;
    static void* __stdcall Alloc(UPInt size)                                       { return pGlobalHeap->Alloc(size); }
    static void         __stdcall Free(void *p)                    { return pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
public:
              void operator delete(void *p) { ; Scaleform::Memory::Free((p)); }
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
    static void*   Alloc(const void*, UPInt size, const char*, unsigned);
    static void*   Realloc(void *p, UPInt newSize, const char*, unsigned);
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
        memmove(dst, src, count * sizeof(T));
    }
    static bool IsMovable() ;
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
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
     static  bool    AcquireMultipleObjects(Waitable** waitList, unsigned waitCount,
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
struct AcquireInterface_AcquireList
{
    AcquireInterface** pList;
    AcquireInterface*  StaticList[32];
    AcquireInterface_AcquireList(Waitable** pwaitList, unsigned waitCount)
    {
        pList = (waitCount>32) ? (AcquireInterface**)
                Scaleform::Memory::Alloc((sizeof(AcquireInterface*) * waitCount)) : StaticList;
        for(unsigned i=0; i<waitCount; i++)
            pList[i] = pwaitList[i]->GetAcquireInterface();
    }
    ~AcquireInterface_AcquireList()
    {
        if (pList != StaticList)
            Scaleform::Memory::Free((pList));
    }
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
void AcquireInterface_MultipleWaitHandler(void* pdata);
bool AcquireInterface_TryAcquireAll(AcquireInterface** pacquireList, unsigned waitCount);
bool    AcquireInterface::AcquireMultipleObjects(Waitable** pwaitList, unsigned waitCount, unsigned delay)
{
    AcquireInterface_AcquireList   acquireList(pwaitList, waitCount);
    if (AcquireInterface_TryAcquireAll(acquireList.pList, waitCount))
        return 1;
    if (delay == 0)
        return 0;
    Event                           event;
    AcquireInterface_AcquireDesc    acquireDesc(pwaitList, waitCount, &event, acquireList.pList);
    if (!acquireDesc.AddHandlers(AcquireInterface_MultipleWaitHandler))
        return 0;
    if (AcquireInterface_TryAcquireAll(acquireList.pList, waitCount))
    {
        acquireDesc.RemoveHandlers(AcquireInterface_MultipleWaitHandler);
        return 1;
    }
    bool        result = 0;
    UInt32      dt = 0;
    unsigned    adjustedDelay = delay;
    if (delay != 0xFFFFFFFF)
        dt = Timer::GetTicksMs();
    while (event.Wait(adjustedDelay))
    {
        if (AcquireInterface_TryAcquireAll(acquireList.pList, waitCount))
        {
            result = 1;
            break;
        }
        if (delay != 0xFFFFFFFF)
        {
            unsigned delta = (unsigned)(Timer::GetTicksMs() - dt);
            if (delta >= delay)
                break;
            adjustedDelay = delay - delta;
        }
    }
    acquireDesc.RemoveHandlers(AcquireInterface_MultipleWaitHandler);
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
}   // namespace f4m_14203c760

// @f4 0x14203cc50
#pragma push_macro("SF_WAIT_INFINITE")
namespace f4m_14203cc50 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp:463, AcquireInterface::AcquireOneOfMultipleObjects
// src: PC_PDB_2019 0x14203cc50

#define SF_WAIT_INFINITE 0xFFFFFFFF // src: Kernel/SF_Threads.h:42

namespace Scaleform {

typedef size_t UPInt; // src: Kernel/SF_Types.h
typedef long SInt32; // src: Kernel/SF_Types.h

// src: Kernel/SF_Atomic.h (AtomicOpsRaw/AtomicOps/AtomicInt, reduced to the exchange-add used here)
struct AtomicOpsRawBase
{
    struct FullSync { };
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    typedef LONG T;
    typedef T* InterlockTPtr;
    inline static T ExchangeAdd_NoSync(volatile T* p, T val) { return _InterlockedExchangeAdd((InterlockTPtr)p, val); }
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
    typedef typename O::T O_T;
    typedef typename O::FullSync O_FullSync;
    inline static O_T ExchangeAdd_Sync(volatile O_T* p, O_T val) { O_FullSync sync; (sync); return AtomicOpsRaw_DefImpl<O>::ExchangeAdd_NoSync(p, val); }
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
    typedef AtomicOpsRaw<sizeof(C)> Ops;
    typedef typename Ops::T T;
    typedef typename Ops::T* PT;
    union C2T_union { C c; T t; };
public:
    inline static C ExchangeAdd_Sync(volatile C* p, C val) { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_Sync((PT)p, u.t); return u.c; }
    inline static C ExchangeAdd_NoSync(volatile C* p, C val) { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_NoSync((PT)p, u.t); return u.c; }
};
template<class T>
class AtomicValueBase
{
protected:
    typedef AtomicOps<T> Ops;
public:
    T Value;
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
public:
    inline T ExchangeAdd_Sync(T val) { return Ops::ExchangeAdd_Sync(&this->Value, val); }
    inline T ExchangeAdd_NoSync(T val) { return Ops::ExchangeAdd_NoSync(&this->Value, val); }
    inline T operator ++ (int) { return ExchangeAdd_Sync((T)1); }
};

// src: Kernel/SF_Atomic.h:927 (Lock, Win32 CRITICAL_SECTION form at :973, DoLock/Unlock at :981)
class Lock
{
    CRITICAL_SECTION cs;
public:
    Lock(unsigned spinCount = 0);
    ~Lock();
    inline void DoLock() { ::EnterCriticalSection(&cs); }
    inline void Unlock() { ::LeaveCriticalSection(&cs); }
    class Locker
    {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

enum StatBasicValues
{
    StatGroup_Default = 0,
    StatGroup_Core = 16,
    Stat_Mem = StatGroup_Default + 1,
    Stat_Default_Mem = Stat_Mem + 1,
    StatHeap_Start = StatGroup_Core,
    Stat_MaxId = 64 << 6,
    Stat_EntryCount = 512,
    HeapId_Default = 1
};

// src: Kernel/SF_AllocInfo.h:33 (shipping form at :56)
struct AllocInfo
{
    unsigned StatId;
    AllocInfo() : StatId(Stat_Default_Mem) { }
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId) { }
    AllocInfo(const AllocInfo& src) : StatId(src.StatId) { }
};

class SysAllocPaged;

// src: Kernel/SF_MemoryHeap.h:84 (virtual order reduced to the allocation functions)
template<class T>
struct ListNode
{
};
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
    virtual ~MemoryHeap();
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
};

} // Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0; // src: Scaleform::Memory::pGlobalHeap, Kernel/SF_Memory.h:107

namespace Scaleform {

// src: Kernel/SF_Memory.h:104 (global-heap wrappers, reduced to Alloc/Realloc/Free)
class Memory
{
public:
    static void* __stdcall Alloc(UPInt size, const AllocInfo& info) { return DAT_146577eb0->Alloc(size, &info); }
    static void* __stdcall Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void __stdcall Free(void* p) { DAT_146577eb0->Free(p); }
};

// src: Kernel/SF_Memory.h:221 (NewOverrideBase, reduced to operator delete)
template<int Stat>
class NewOverrideBase
{
public:
    enum { StatType = Stat };
    void operator delete(void* p) { Memory::Free(p); }
};

// src: Kernel/SF_RefCount.h:67
class RefCountImplCore
{
protected:
    volatile int RefCount; // src: Kernel/SF_RefCount.h:70
public:
    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
    int GetRefCount() const { return RefCount; }
};

// src: Kernel/SF_RefCount.h:143
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: Kernel/SF_RefCount.h:194
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() { }
};

// src: Kernel/SF_RefCount.h:241
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
    RefCountBase() : RefCountBaseStatImpl<RefCountImpl, Stat>() { }
};

} // Scaleform

namespace Scaleform {

// src: Kernel/SF_Allocator.h:218 (shipping forms at :237)
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
public:
    enum { StatId = SID };
    static void* Alloc(const void*, UPInt size, const char*, unsigned)
    {
        return Memory::Alloc(size, AllocInfo(StatId, 0, 0));
    }
    static void* Realloc(void* p, UPInt newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }
    static void Free(void* p)
    {
        if (p)
            Memory::Free(p);
    }
};

// src: Kernel/SF_Allocator.h:313
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p)
    {
        ::new(p) T;
    }
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    template<class S>
    static void ConstructAlt(void* p, const S& source)
    {
        ::new(p) T(source);
    }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void ConstructArray(void* p, UPInt count, const T& source)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata, source);
    }
    static void ConstructArray(void* p, UPInt count, const T* psource)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata, *psource++);
    }
    static void Destruct(T* p)
    {
        p->~T();
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count)
    {
        memmove(dst, src, count * sizeof(T));
    }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count)
    {
        memmove(dst, src, count * sizeof(T));
    }
    static bool IsMovable() { return true; }
};

// src: Kernel/SF_Allocator.h:462
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH : AllocatorBaseGH<SID>, ConstructorMov<T> {};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) { }
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) { }
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool NeverShrinking() const { return 0; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// src: Kernel/SF_Array.h:54
template<int MinCapacity = 0, int Granularity = 4, bool NeverShrink = false>
struct ArrayConstPolicy
{
    typedef ArrayConstPolicy<MinCapacity, Granularity, NeverShrink> SelfType;
    ArrayConstPolicy() : Capacity(0) { }
    ArrayConstPolicy(const SelfType&) : Capacity(0) { }
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};

// src: Kernel/SF_Array.h:78 (Reserve and ResizeNoConstruct at :111)
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;
    typedef SizePolicy SizePolicyType;
    typedef ArrayDataBase<T, Allocator, SizePolicy> SelfType;

    ArrayDataBase()
        : Data(0), Size(0), Policy() { }

    ArrayDataBase(const SizePolicy& p)
        : Data(0), Size(0), Policy(p) { }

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
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, __FILE__, __LINE__);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, __FILE__, __LINE__);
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
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, __FILE__, __LINE__);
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

    ValueType* Data;
    UPInt Size;
    SizePolicy Policy;
};

// src: Kernel/SF_Array.h:208
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef T ValueType;
    typedef Allocator AllocatorType;
    typedef SizePolicy SizePolicyType;
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef ArrayData<T, Allocator, SizePolicy> SelfType;

    ArrayData()
        : BaseType() { }

    ArrayData(int size)
        : BaseType() { Resize(size); }

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

// src: Kernel/SF_Array.h:418
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;
    typedef typename ArrayData::AllocatorType AllocatorType;
    typedef typename ArrayData::SizePolicyType SizePolicyType;
    typedef ArrayBase<ArrayData> SelfType;

    ArrayBase()
        : Data() { }
    ArrayBase(int size)
        : Data(size) { }
    ArrayBase(const SelfType& a)
        : Data(a.Data) { }

    UPInt GetSize() const { return Data.Size; }
    bool IsEmpty() const { return Data.Size == 0; }
    UPInt GetCapacity() const { return Data.GetCapacity(); }

    void Clear() { Data.Resize(0); }
    void Resize(UPInt newSize) { Data.Resize(newSize); }

    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }

    void PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }

    void RemoveAt(UPInt index)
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
    ArrayData Data;
};

// src: Kernel/SF_Array.h:791
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
public:
    typedef T ValueType;
    typedef AllocatorGH<T, SID> AllocatorType;
    typedef SizePolicy SizePolicyType;
    typedef Array<T, SID, SizePolicy> SelfType;
    typedef ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> > BaseType;

    Array() : BaseType() { }
    Array(int size) : BaseType(size) { }
};

} // Scaleform

namespace Scaleform {

class Waitable;
class MutexImpl;
class WaitConditionImpl;

// src: Kernel/SF_Threads.h:228
class AcquireInterface
{
public:
    virtual ~AcquireInterface() { }
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
    static bool AcquireMultipleObjects(Waitable** waitList, unsigned waitCount,
                                       unsigned delay = SF_WAIT_INFINITE);
    static int AcquireOneOfMultipleObjects(Waitable** waitList, unsigned waitCount,
                                           unsigned delay = SF_WAIT_INFINITE);
};

// src: Kernel/SF_Threads.h:294
class Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
public:
    typedef void (*WaitHandler)(void* pdata);
protected:
    // src: Kernel/SF_Threads.h:302
    class HandlerStruct
    {
    public:
        WaitHandler Handler;
        void* pUserData;

        HandlerStruct()
        {
            Handler = 0;
            pUserData = 0;
        }
        HandlerStruct(WaitHandler h, void* pd)
        {
            Handler = h;
            pUserData = pd;
        }
        HandlerStruct(const HandlerStruct& src)
        {
            Handler = src.Handler;
            pUserData = src.pUserData;
        }
        HandlerStruct& operator = (const HandlerStruct& src)
        {
            Handler = src.Handler;
            pUserData = src.pUserData;
            return *this;
        }
        bool operator == (const HandlerStruct& src)
        {
            return (Handler == src.Handler) && (pUserData == src.pUserData);
        }
    };

    // src: Kernel/SF_Threads.h:344
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
        typedef ArrayConstPolicy<0, 16, true> SizePolicyType;
        typedef Array<HandlerStruct, Stat_Default_Mem, SizePolicyType> HandlerArrayType;

        AtomicInt<SInt32> RefCount;
        HandlerArrayType Handlers;
        Lock HandlersLock;

        HandlerArray() { RefCount.Value = 1; }

        void AddRef() { RefCount++; }
        void Release()
        {
            if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
                delete this;
        }
    };

    HandlerArray* pHandlers;
public:
    // src: Kernel/SF_Threads.cpp:30
    Waitable(bool enable) : RefCountBase<Waitable, Stat_Default_Mem>()
    {
        pHandlers = enable ? new HandlerArray : 0;
    }

    // src: Kernel/SF_Threads.cpp:40
    virtual ~Waitable()
    {
        if (pHandlers)
            pHandlers->Release();
    }

    bool AddWaitHandler(WaitHandler handler, void* pdata);
    bool RemoveWaitHandler(WaitHandler handler, void* pdata);

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
};

// src: Kernel/SF_Threads.h:428
class Mutex : public Waitable, public AcquireInterface
{
    MutexImpl* pImpl;
public:
    Mutex(bool recursive = 1, bool multiWait = 0);
    virtual ~Mutex();
    void DoLock();
    void Unlock();
    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
    // src: Kernel/SF_Threads.h:465
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex)
            { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()
            { pMutex->Unlock(); }
    };
};

// src: Kernel/SF_Threads.h:493
class WaitCondition
{
    WaitConditionImpl* pImpl;
public:
    WaitCondition();
    ~WaitCondition();
    bool Wait(Mutex* pmutex, unsigned delay = SF_WAIT_INFINITE);
    void Notify();
    void NotifyAll();
};

// src: Kernel/SF_Threads.h:518
class Event : public Waitable, public AcquireInterface
{
    volatile bool State; // src: Kernel/SF_Threads.h:521
    volatile bool Temporary; // src: Kernel/SF_Threads.h:522
    mutable Mutex StateMutex;
    WaitCondition StateWaitCondition;
public:
    // src: Kernel/SF_Threads.cpp:527
    Event(bool setInitially = 0, bool multiWait = 0)
        : Waitable(multiWait)
    {
        State = setInitially;
        Temporary = 0;
    }
    // src: Kernel/SF_Threads.cpp:535
    virtual ~Event()
    {
    }
    bool Wait(unsigned delay = SF_WAIT_INFINITE);
    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

// src: Kernel/SF_Timer.h (Timer::GetTicksMs)
class Timer
{
public:
    static unsigned long GetTicksMs();
};

} // Scaleform

namespace Scaleform {

// src: Kernel/SF_Threads.cpp:256
struct AcquireInterface_AcquireDesc
{
    Waitable** pWaitList;
    unsigned WaitCount;
    Event* pEvent;
    AcquireInterface** pAcquireList;

    AcquireInterface_AcquireDesc(Waitable** pwaitList, unsigned waitCount, Event* pevent, AcquireInterface** pacquireList = 0)
    {
        pWaitList = pwaitList;
        WaitCount = waitCount;
        pEvent = pevent;
        pAcquireList = pacquireList;
    }

    bool AddHandlers(Waitable::WaitHandler handler);
    void RemoveHandlers(Waitable::WaitHandler handler);
};

void AcquireInterface_OneOfMultipleWaitHandler(void* pdata);
int AcquireInterface_TryAcquireOne(Waitable** pwaitList, unsigned waitCount);

// src: Kernel/SF_Threads.cpp:46 (shipping form; the debug log is compiled out)
// @f4-second-body 0x14203d170
bool Waitable::AddWaitHandler(WaitHandler handler, void* pdata)
{
    if (!pHandlers)
    {
        return 0;
    }

    HandlerStruct hs(handler, pdata);
    Lock::Locker lock(&pHandlers->HandlersLock);
    pHandlers->Handlers.PushBack(hs);
    return 1;
}

// src: Kernel/SF_Threads.cpp:67
// @f4-second-body 0x14203dd20
bool Waitable::RemoveWaitHandler(WaitHandler handler, void* pdata)
{
    if (!pHandlers)
        return 0;

    HandlerStruct hs(handler, pdata);
    bool result = 0;
    Lock::Locker lock(&pHandlers->HandlersLock);

    for (unsigned i = 0; i < pHandlers->Handlers.GetSize(); i++)
        if (pHandlers->Handlers[i] == hs)
        {
            pHandlers->Handlers.RemoveAt(i);
            result = 1;
            break;
        }
    return result;
}

// src: Kernel/SF_Threads.cpp:304
// @f4-second-body 0x14203d0b0
bool AcquireInterface_AcquireDesc::AddHandlers(Waitable::WaitHandler handler)
{
    for (unsigned i = 0; i < WaitCount; i++)
    {
        if (!pWaitList[i]->AddWaitHandler(handler, this))
        {
            while (i > 0)
                pWaitList[--i]->RemoveWaitHandler(handler, this);
            return 0;
        }
    }
    return 1;
}

// src: Kernel/SF_Threads.cpp:443
// @f4-second-body 0x14203c6f0
int AcquireInterface_TryAcquireOne(Waitable** pwaitList, unsigned waitCount)
{
    unsigned i;
    for (i = 0; i < waitCount; i++)
    {
        AcquireInterface* pi = pwaitList[i]->GetAcquireInterface();
        if (pi->TryAcquire())
        {
            pi->TryAcquireCommit();
            return (int)i;
        }
    }
    return -1;
}

// src: Kernel/SF_Threads.cpp:540
// @f4-second-body 0x14203e320
bool Event::Wait(unsigned delay)
{
    Mutex::Locker lock(&StateMutex);

    switch (delay)
    {
        case 0:
            break;

        case SF_WAIT_INFINITE:
            while (!State)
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
        Temporary = 0;
        State = 0;
    }
    return state;
}

// src: Kernel/SF_Threads.cpp:463
int AcquireInterface::AcquireOneOfMultipleObjects(Waitable** pwaitList, unsigned waitCount, unsigned delay)
{
    int result = AcquireInterface_TryAcquireOne(pwaitList, waitCount);

    if (result != -1)
        return result;
    if (delay == 0)
        return -1;

    Event event;
    AcquireInterface_AcquireDesc acquireDesc(pwaitList, waitCount, &event);
    if (!acquireDesc.AddHandlers(AcquireInterface_OneOfMultipleWaitHandler))
        return 0;

    result = AcquireInterface_TryAcquireOne(pwaitList, waitCount);
    if (result != -1)
    {
        acquireDesc.RemoveHandlers(AcquireInterface_OneOfMultipleWaitHandler);
        return result;
    }

    unsigned dt = 0;
    unsigned adjustedDelay = delay;
    if (delay != SF_WAIT_INFINITE)
        dt = Timer::GetTicksMs();

    if ((result = AcquireInterface_TryAcquireOne(pwaitList, waitCount)) == -1)
        while (event.Wait(adjustedDelay))
        {
            if ((result = AcquireInterface_TryAcquireOne(pwaitList, waitCount)) != -1)
                break;

            if (delay != SF_WAIT_INFINITE)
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

} // namespace Scaleform
}   // namespace f4m_14203cc50
#pragma pop_macro("SF_WAIT_INFINITE")
