// src/f4staging/f4blk_142030000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x14203d170
namespace f4m_14203d170 {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorGH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
struct _RTL_CRITICAL_SECTION { void* DebugInfo; long LockCount; long RecursionCount; void* OwningThread; void* LockSemaphore; uint64_t SpinCount; };
}
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(Scaleform::_RTL_CRITICAL_SECTION* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(Scaleform::_RTL_CRITICAL_SECTION* cs);
namespace Scaleform {
class Mutex {
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
    _RTL_CRITICAL_SECTION cs;
};
class Waitable {
public:
    typedef void (*WaitHandler)(void* pdata);
    class HandlerStruct {
    public:
        HandlerStruct(WaitHandler h, void* pd) : Handler(h), pUserData(pd) {}
        HandlerStruct(const HandlerStruct& o) : Handler(o.Handler), pUserData(o.pUserData) {}
        WaitHandler Handler;
        void* pUserData;
    };
    struct HandlerArray {
        int RefCount;   // 00
        ArrayData<HandlerStruct, AllocatorGH<HandlerStruct, 2>, ArrayConstPolicy<0, 16, true> > Handlers;   // 08
        Mutex HandlersLock;   // 20
    };
    bool AddWaitHandler(WaitHandler handler, void* pdata);
    uint64_t unk00;
    uint64_t unk08;
    HandlerArray* pHandlers;   // 10
};
}

using namespace Scaleform;

// src: PC_PDB_2019 0x14203d170
bool Waitable::AddWaitHandler(WaitHandler handler, void* pdata) {
    if (!pHandlers)
        return false;
    Mutex::Locker lock(&pHandlers->HandlersLock);
    pHandlers->Handlers.PushBack(HandlerStruct(handler, pdata));
    return true;
}
}   // namespace f4m_14203d170

// @f4 0x14203d340
namespace f4m_14203d340 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14203d340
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
class AtomicInt : public AtomicValueBase<T>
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
    static void* __stdcall Alloc(UPInt size, const AllocInfo& info)                ;
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
};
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
public:
    enum { StatId = SID };
    static void*   Alloc(const void*, UPInt size, const char*, unsigned)
    {
        return Memory::Alloc(size, AllocInfo(StatId, 0, 0));
    }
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
    static void Construct(void* p, const T& source);
    static void ConstructArray(void* p, UPInt count, const T* psource);
    static void Destruct(T* p);
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() ;
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
    typedef ArrayConstPolicy<MinCapacity, Granularity, NeverShrink> SelfType;
    ArrayConstPolicy(const SelfType&) : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool  NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity()    const      { return Capacity; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase(const SizePolicy& p)
        : Data(0), Size(0), Policy(p) {}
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
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    typedef ArrayData    <T, Allocator, SizePolicy>     SelfType;
    ArrayData(const SelfType& a)
        : BaseType(a.Policy) { Append(a.Data, a.Size); }
    void Append(const ValueType other[], UPInt count)
    {
        if (count)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, this->Size + count);
            Allocator::ConstructArray(this->Data + oldSize, count, other);
        }
    }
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
}
namespace Scaleform {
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
        HandlerStruct();
    };
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
        typedef ArrayConstPolicy<0, 16, true> SizePolicyType;
        typedef Array<HandlerStruct, Stat_Default_Mem, SizePolicyType> HandlerArrayType;
        AtomicInt<SInt32>       RefCount;
        HandlerArrayType        Handlers;
        Lock                    HandlersLock;
         void  CallWaitHandlers();
    };
};
}
namespace Scaleform {
void    Waitable::HandlerArray::CallWaitHandlers()
{
    Lock::Locker lock(&HandlersLock);
    UPInt size = Handlers.GetSize();
    if (size == 0)
        return;
    if (size == 1)
    {
        HandlerStruct hs(Handlers[0]);
        Handlers[0].Handler(Handlers[0].pUserData);
    }
    else
    {
        HandlerArrayType handlersCopy(Handlers);
        for(UPInt i=0; i<handlersCopy.GetSize(); i++)
            handlersCopy[i].Handler(handlersCopy[i].pUserData);
    }
}
}
}   // namespace f4m_14203d340

// @f4 0x14203d7f0
namespace f4m_14203d7f0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Value (Kernel/SF_Threads.h:574).
// src: PC_PDB_2019 0x14203d7f0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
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
}
namespace Scaleform {
struct AllocInfo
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
class RefCountImplCore
{
protected:
    int    RefCount;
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
};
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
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
    class   HandlerStruct
    {
    };
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
        typedef ArrayConstPolicy<0, 16, true> SizePolicyType;
    };
    HandlerArray*      pHandlers;
public:
     virtual AcquireInterface* GetAcquireInterface();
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
public:
     bool    Wait(Mutex *pmutex, unsigned delay = 0xFFFFFFFF);
};
class Semaphore : public Waitable, public AcquireInterface
{
protected:
    int             MaxValue;
    volatile int    Value;
    mutable Mutex   ValueMutex;
    WaitCondition   ValueWaitCondition;
public:
     bool  ObtainSemaphore(int count = 1, unsigned delay = 0xFFFFFFFF);
};
}
namespace Scaleform {
bool        Semaphore::ObtainSemaphore(int count, unsigned delay)
{
    if (count > MaxValue)
        return 0;
    Mutex::Locker  lock(&ValueMutex);
    if ((Value + count) <= MaxValue)
    {
        Value += count;
        return 1;
    }
    if (delay == 0)
        return 0;
    if (delay == 0xFFFFFFFF)
    {
        while ((Value + count) > MaxValue)
            ValueWaitCondition.Wait(&ValueMutex);
        Value += count;
        return 1;
    }
    unsigned    adjustedDelay = delay;
    UInt32      dt = Timer::GetTicksMs();
    while(ValueWaitCondition.Wait(&ValueMutex, adjustedDelay))
    {
        if ((Value + count) <= MaxValue)
        {
            Value += count;
            return 1;
        }
        unsigned delta = (unsigned)(Timer::GetTicksMs() - dt);
        if (delta >= delay)
            break;
        adjustedDelay = delay - delta;
    }
    return 0;
}
}
}   // namespace f4m_14203d7f0

// @f4 0x14203d8f0
namespace f4m_14203d8f0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171), ExchangeAdd_Sync (Kernel/SF_Atomic.h:651), ExchangeAdd_Sync (Kernel/SF_Atomic.h:710), ExchangeAdd_NoSync (Kernel/SF_Atomic.h:713), Temporary (Kernel/SF_Threads.h:522).
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on operator= (Kernel/SF_RefCount.h:450).
// src: PC_PDB_2019 0x14203d8f0
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef long                SInt32;
}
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
    typedef typename O::FullSync    O_FullSync;
    inline static O_T   ExchangeAdd_Sync(volatile O_T* p, O_T val)             { O_FullSync    sync; (sync); return AtomicOpsRaw_DefImpl<O>::ExchangeAdd_NoSync(p, val); }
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
    inline static C     ExchangeAdd_Sync(volatile C* p, C val)          { C2T_union u; u.c = val; u.t = Ops::ExchangeAdd_Sync((PT)p, u.t); return u.c; }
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
    inline T     ExchangeAdd_Sync(T val)            { return Ops::ExchangeAdd_Sync(&this->Value, val); }
    inline T     ExchangeAdd_NoSync(T val)          { return Ops::ExchangeAdd_NoSync(&this->Value, val); }
    inline T operator ++ (int)   { return ExchangeAdd_Sync((T)1); }
};
class Lock
{
public:
    ~Lock();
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
    static MemoryHeap *DAT_146577eb0;
    static void         __stdcall Free(void *p)                    { return DAT_146577eb0->Free(p); }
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
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    __forceinline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
public:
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
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<int MinCapacity=0, int Granularity=4, bool NeverShrink=false>
struct ArrayConstPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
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
class   AcquireInterface
{
public:
     virtual ~AcquireInterface() ;
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
protected:
    class   HandlerStruct
    {
    };
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
        typedef ArrayConstPolicy<0, 16, true> SizePolicyType;
        typedef Array<HandlerStruct, Stat_Default_Mem, SizePolicyType> HandlerArrayType;
        AtomicInt<SInt32>       RefCount;
        HandlerArrayType        Handlers;
        Lock                    HandlersLock;
        void    AddRef()    { RefCount++; }
         void  Release();
         void  CallWaitHandlers();
    };
    HandlerArray*      pHandlers;
public:
    class  CallableHandlers
    {
        friend class Waitable;
        Ptr<HandlerArray>  pArray;
    public:
        inline void         CallWaitHandlers() { if (pArray) pArray->CallWaitHandlers(); }
    };
    inline  void            GetCallableHandlers(CallableHandlers *ph) { if (pHandlers) ph->pArray = pHandlers; }
};
class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;
    MutexImpl  *pImpl;
public:
     void  DoLock();
     void  Unlock();
};
class WaitCondition
{
public:
     void    NotifyAll();
};
class Event : public Waitable, public AcquireInterface
{
    bool   State;
    volatile bool   Temporary;
    mutable Mutex   StateMutex;
    WaitCondition   StateWaitCondition;
public:
     void  PulseEvent();
};
}
namespace Scaleform {
void    Waitable::HandlerArray::Release()
{
    if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
        delete this;
}
void    Event::PulseEvent()
{
    StateMutex.DoLock();
    State       = 1;
    Temporary   = 1;
    StateWaitCondition.NotifyAll();
    CallableHandlers handlers;
    GetCallableHandlers(&handlers);
    StateMutex.Unlock();
    handlers.CallWaitHandlers();
}
}
}   // namespace f4m_14203d8f0

// @f4 0x14203dad0
namespace f4m_14203dad0 {
namespace Scaleform
{
    // Only the slot this unit calls is named; Free is the thirteenth virtual function.
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unk08();
        virtual void unk10();
        virtual void unk18();
        virtual void unk20();
        virtual void unk28();
        virtual void unk30();
        virtual void unk38();
        virtual void unk40();
        virtual void unk48();
        virtual void unk50();
        virtual void unk58();
        virtual void Free(void* ptr);  // 60
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class Lock
    {
    public:
        ~Lock();

        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
    };

    class Mutex
    {
    public:
        void DoLock();
        void Unlock();

        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
    };

    class WaitCondition
    {
    public:
        void Notify();
        void NotifyAll();

        void* unk00;
    };

    // Q14: Ptr's members are __forceinline, as Scaleform's SF_INLINE is in its MSVC release builds; operator= must
    // inline into ReleaseSemaphore for the game's bytes.
    template <class C>
    class Ptr
    {
    protected:
        C* pObject;

    public:
        __forceinline Ptr() : pObject(0) {}
        __forceinline ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        __forceinline const Ptr<C>& operator=(C* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }

        __forceinline operator C*() const { return pObject; }
        __forceinline C* operator->() const { return pObject; }
    };

    // The handler list's storage (an ArrayLH of handler records in the SDK).
    struct HandlerStorage
    {
        void* Data;       // 00
        size_t Size;      // 08
        size_t Capacity;  // 10

        ~HandlerStorage()
        {
            if (Data)
                DAT_146577eb0->Free(Data);
        }
    };

    class Waitable
    {
    public:
        struct HandlerArray
        {
            volatile long RefCount;  // 00
            HandlerStorage Handlers; // 08
            Lock HandlersLock;       // 20

            void operator delete(void* p) { DAT_146577eb0->Free(p); }

            void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
            void Release()
            {
                if ((_InterlockedExchangeAdd(&RefCount, -1) - 1) == 0)
                    delete this;
            }

            void CallWaitHandlers();
        };

        class CallableHandlers
        {
            friend class Waitable;
            Ptr<HandlerArray> pArray;

        public:
            void CallWaitHandlers()
            {
                if (pArray)
                    pArray->CallWaitHandlers();
            }
        };

        virtual ~Waitable();

        void GetCallableHandlers(CallableHandlers* ph)
        {
            if (pHandlers)
                ph->pArray = pHandlers;
        }

        volatile long RefCount;   // 08
        HandlerArray* pHandlers;  // 10
    };

    class AcquireInterface
    {
    public:
        virtual ~AcquireInterface();
    };

    class Semaphore : public Waitable, public AcquireInterface
    {
    public:
        bool ReleaseSemaphore(int count);

        int MaxValue;                      // 20
        volatile int Value;                // 24
        Mutex ValueMutex;                  // 28
        WaitCondition ValueWaitCondition;  // 50
    };

    // src: PC_PDB_2019 0x14203dad0
    bool Semaphore::ReleaseSemaphore(int count)
    {
        if (count == 0)
            return true;

        ValueMutex.DoLock();

        if ((Value - count) >= 0)
            Value -= count;
        else
            Value = 0;

        if (count == 1)
            ValueWaitCondition.Notify();
        else
            ValueWaitCondition.NotifyAll();

        CallableHandlers handlers;
        GetCallableHandlers(&handlers);
        ValueMutex.Unlock();

        handlers.CallWaitHandlers();
        return true;
    }
}
}   // namespace f4m_14203dad0

// @f4 0x14203dc00
namespace f4m_14203dc00 {
// f4_common.h pulls <string.h>, which declares memmove as an import thunk; the
// game links the CRT into the image, so memmove is a direct call here and the
// routine is declared by hand instead.

extern "C" void*    memmove(void* dest, const void* src, size_t count);

// The Windows SDK headers are not available here, so the kernel32 entry points
// used by the Scaleform lock are declared by hand.
struct CRITICAL_SECTION
{
    void*   DebugBody;
    long    LockCount;
    long    RecursionCount;
    void*   OwningThread;
    void*   LockingThread;
    void*   LockEvent;
};

extern "C"
{
__declspec(dllimport) void EnterCriticalSection(CRITICAL_SECTION* cs);
__declspec(dllimport) void LeaveCriticalSection(CRITICAL_SECTION* cs);
}

namespace Scaleform
{

typedef uintptr_t UPInt;

// The heap interface as the game build lays it out: the free entry of the
// vtable sits at offset 0x60.
class MemoryHeap
{
public:
    virtual         ~MemoryHeap();

    virtual void    CreateArena(unsigned arena, void* sysAlloc);
    virtual void    DestroyArena(unsigned arena);
    virtual bool    ArenaIsEmpty(unsigned arena);

    virtual MemoryHeap* CreateHeap(const char* name);

    virtual void    SetLimitHandler(void* handler);
    virtual void    SetLimit(UPInt newLimit);

    virtual void    AddRef();
    virtual void    Release();

    virtual void*   Alloc(UPInt size, const void* info);
    virtual void*   Alloc(UPInt size, UPInt align, const void* info);
    virtual void*   Realloc(void* oldPtr, UPInt newSize);
    virtual void    Free(void* ptr);
};

// The global heap the allocation macros go through; unnamed in the symbol map.
extern "C" extern MemoryHeap* DAT_146577eb0;

// Lock is the simplest mutual-exclusion lock; unlike Mutex it cannot be waited on.
class Lock
{
    CRITICAL_SECTION cs;

public:
    Lock(unsigned spinCount = 0);
    ~Lock();

    // Locking functions.
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    // Locker class, used for automatic locking
    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

class Event;
class AcquireInterface;

// Reference-counted base of the Scaleform waitable objects.
class RefCountBase
{
public:
    virtual ~RefCountBase();

protected:
    int RefCount;
};

class Waitable : public RefCountBase
{
public:
    typedef void (*WaitHandler)(void* pdata);

protected:
    // A registered wait handler and the object waiting on it.
    class HandlerStruct
    {
    public:
        WaitHandler Handler;
        void*       pUserData;

        // Default constructor - only used in garray.
        HandlerStruct()
        {
            Handler   = 0;
            pUserData = 0;
        }
        HandlerStruct(WaitHandler h, void* pd)
        {
            Handler   = h;
            pUserData = pd;
        }

        bool operator == (const HandlerStruct &src) const
        {
            return (Handler == src.Handler) && (pUserData == src.pUserData);
        }
    };

    // The handler buffer keeps its capacity separately, and this array policy
    // never shrinks on its own.
    struct HandlerArrayType
    {
        HandlerStruct*  Data;
        UPInt           Size;
        UPInt           Capacity;

        UPInt GetSize() const                 { return Size; }
        HandlerStruct& operator [] (UPInt i)  { return Data[i]; }

        // Make the buffer hold newCapacity elements. The array policy never
        // shrinks, so a buffer that is already large enough is kept as it is;
        // growing rounds the capacity up to the policy granularity of 16.
        void Reserve(UPInt newCapacity)
        {
            if (newCapacity < Capacity)
                return;

            if (newCapacity == 0)
            {
                if (Data)
                {
                    DAT_146577eb0->Free(Data);
                    Data = 0;
                }
                Capacity = 0;
            }
            else
            {
                newCapacity = (newCapacity + 15) / 16 * 16;
                if (Data)
                    Data = (HandlerStruct*)DAT_146577eb0->Realloc(Data,
                                                    sizeof(HandlerStruct) * newCapacity);
                else
                    Data = (HandlerStruct*)DAT_146577eb0->Alloc(
                                                    sizeof(HandlerStruct) * newCapacity, 0);
                Capacity = newCapacity;
            }
        }

        // Growing or dropping elements goes through Reserve; the size is only
        // written once the buffer is in its final state.
        void Resize(UPInt newSize)
        {
            if (newSize < Size)
            {
                if (newSize < (Capacity >> 1))
                    Reserve(newSize);
            }
            else if (newSize > Capacity)
            {
                Reserve(newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        void Clear() { Resize(0); }

        void RemoveAt(UPInt index)
        {
            if (Size == 1)
            {
                Clear();
            }
            else
            {
                memmove(Data + index, Data + index + 1,
                        sizeof(HandlerStruct) * (Size - index - 1));
                Size--;
            }
        }
    };

    // Handler array and lock are allocated in a separate ref-counted object.
    struct HandlerArray
    {
        int             RefCount;
        HandlerArrayType Handlers;
        Lock             HandlersLock;
    };

    // Handler array, only allocated if multiWait was requested.
    HandlerArray* pHandlers;

public:
    Waitable(bool enable);
    virtual ~Waitable();

    // Register a handler to be notified when the wait is finished.
    bool RemoveWaitHandler(WaitHandler handler, void* pdata)
    {
        if (!pHandlers)
            return 0;

        HandlerStruct   hs(handler, pdata);
        bool            result = 0;
        Lock::Locker    lock(&pHandlers->HandlersLock);

        // Find and erase the element
        for (unsigned i = 0; i < pHandlers->Handlers.GetSize(); i++)
            if (pHandlers->Handlers[i] == hs)
            {
                pHandlers->Handlers.RemoveAt(i);
                result = 1;
                break;
            }
        return result;
    }
};

// Structure that describes a multi-object acquire, used to install the
// handlers of a wait on every object involved.
struct AcquireInterface_AcquireDesc
{
    Waitable**          pWaitList;
    unsigned            WaitCount;
    Event*              pEvent;
    AcquireInterface**  pAcquireList;

    bool    AddHandlers(Waitable::WaitHandler handler);
    void    RemoveHandlers(Waitable::WaitHandler handler);
};

// src: PC_PDB_2019 0x14203dc00
void    AcquireInterface_AcquireDesc::RemoveHandlers(Waitable::WaitHandler handler)
{
    // Remove handlers from all waitable objects
    for (unsigned i = 0; i < WaitCount; i++)
        pWaitList[i]->RemoveWaitHandler(handler, this);
}

}
}   // namespace f4m_14203dc00
