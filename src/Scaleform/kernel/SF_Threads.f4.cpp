// Functions of Scaleform/kernel/SF_Threads in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <new>
#include <stddef.h>
#include <stdint.h>

// @f4 0x14203b840  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Waitable_HandlerArray_operator_assign {
namespace Scaleform {

struct AllocInfo;
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, void* sysAlloc);
    virtual void DestroyArena(uint64_t arena);
    virtual bool ArenaIsEmpty(uint64_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(uint64_t newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(uint64_t size, const AllocInfo* info);
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, uint64_t newSize);
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class Lock {
public:
    ~Lock();
    char cs[40];
};

struct HandlerStruct { void* Handler; void* pUserData; };

struct HandlerArrayData {
    ~HandlerArrayData() { if (Data) Scaleform_Memory_pGlobalHeap->Free(Data); }
    HandlerStruct* Data;
    uint64_t Size;
    uint64_t Policy;
};

class Waitable {
public:
    struct HandlerArray {
        void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
        void Release() { if (_InterlockedDecrement(&RefCount) == 0) delete this; }

        volatile long RefCount;
        HandlerArrayData Handlers;
        Lock HandlersLock;
    };
};

template <class C>
class Ptr {
public:
    const Ptr<C>& operator=(C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    C* pObject;
};

// src: PC_PDB_2019 0x14203b840
template class Ptr<Waitable::HandlerArray>;

}
}   // namespace ns_Scaleform_Ptr_Scaleform_Waitable_HandlerArray_operator_assign

// @f4 0x14203b930  Scaleform/kernel/SF_Threads.cpp:770
namespace ns_Scaleform_Semaphore_operator_inc {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Value (Kernel/SF_Threads.h:574).
// src: PC_PDB_2019 0x14203b930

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
     virtual bool    TryAcquire();
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
public:
    typedef void (*WaitHandler)(void* pdata);
protected:
    class   HandlerStruct
    {
    };
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
        typedef ArrayConstPolicy<0, 16, true> SizePolicyType;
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
     int           operator ++ (int);
};
}
namespace Scaleform {
int         Semaphore::operator ++ (int)
{
    Mutex::Locker  lock(&ValueMutex);
    while (Value >= MaxValue)
        ValueWaitCondition.Wait(&ValueMutex);
    Value++;
    return Value;
}
}
}   // namespace ns_Scaleform_Semaphore_operator_inc

// @f4 0x14203b9a0  Scaleform/kernel/SF_Threads.cpp:780
namespace ns_Scaleform_Semaphore_operator_dec {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171), ExchangeAdd_Sync (Kernel/SF_Atomic.h:651), ExchangeAdd_Sync (Kernel/SF_Atomic.h:710), ExchangeAdd_NoSync (Kernel/SF_Atomic.h:713), Value (Kernel/SF_Threads.h:574).
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on operator= (Kernel/SF_RefCount.h:450).
// src: PC_PDB_2019 0x14203b9a0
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
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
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
     void    Notify();
};
class Semaphore : public Waitable, public AcquireInterface
{
protected:
    int             MaxValue;
    volatile int    Value;
    mutable Mutex   ValueMutex;
    WaitCondition   ValueWaitCondition;
public:
     int           operator -- (int);
};
}
namespace Scaleform {
// @f4-second-body 0x14203da70
void    Waitable::HandlerArray::Release()
{
    if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
        delete this;
}
int         Semaphore::operator -- (int)
{
    ValueMutex.DoLock();
    if (Value > 0)
        Value--;
    ValueWaitCondition.Notify();
    CallableHandlers handlers;
    GetCallableHandlers(&handlers);
    ValueMutex.Unlock();
    handlers.CallWaitHandlers();
    return Value;
}
}
}   // namespace ns_Scaleform_Semaphore_operator_dec

// @f4 0x14203ba60  Scaleform/kernel/SF_Threads.cpp:795
namespace ns_Scaleform_Semaphore_operator_add_assign {
namespace Scaleform {

class Mutex
{
public:
    void DoLock();
    void Unlock();
    char data[0x28];

    class Locker
    {
    public:
        Locker(Mutex* pmutex) : pMutex(pmutex) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
        Mutex* pMutex;
    };
};

class WaitCondition
{
public:
    bool Wait(Mutex* pmutex, unsigned delay);
    char data[8];
};

class Semaphore
{
public:
    virtual ~Semaphore();
    int operator+=(int count);

    char pad08[0x18];
    int MaxValue;
    volatile int Value;
    Mutex ValueMutex;
    WaitCondition ValueWaitCondition;
};

// src: PC_PDB_2019 0x14203ba60
int Semaphore::operator+=(int count)
{
    Mutex::Locker lock(&ValueMutex);
    while (Value + count > MaxValue)
        ValueWaitCondition.Wait(&ValueMutex, 0xFFFFFFFF);
    Value += count;
    return Value;
}

}
}   // namespace ns_Scaleform_Semaphore_operator_add_assign

// @f4 0x14203bad0  Scaleform/kernel/SF_Threads.cpp:805
namespace ns_Scaleform_Semaphore_operator_sub_assign {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171), ExchangeAdd_Sync (Kernel/SF_Atomic.h:651), ExchangeAdd_Sync (Kernel/SF_Atomic.h:710), ExchangeAdd_NoSync (Kernel/SF_Atomic.h:713), Value (Kernel/SF_Threads.h:574).
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on operator= (Kernel/SF_RefCount.h:450).
// src: PC_PDB_2019 0x14203bad0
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
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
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
class Semaphore : public Waitable, public AcquireInterface
{
protected:
    int             MaxValue;
    volatile int    Value;
    mutable Mutex   ValueMutex;
    WaitCondition   ValueWaitCondition;
public:
     int           operator -= (int count);
};
}
namespace Scaleform {
// @f4-second-body 0x14203da70
void    Waitable::HandlerArray::Release()
{
    if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
        delete this;
}
int         Semaphore::operator -= (int count)
{
    ValueMutex.DoLock();
    if ((Value - count) >= 0)
        Value = Value - count;
    else
        Value = 0;
    ValueWaitCondition.NotifyAll();
    CallableHandlers handlers;
    GetCallableHandlers(&handlers);
    ValueMutex.Unlock();
    handlers.CallWaitHandlers();
    return Value;
}
}
}   // namespace ns_Scaleform_Semaphore_operator_sub_assign

// @f4 0x14203c470  Scaleform/kernel/SF_Threads.cpp:329
namespace ns_Scaleform_AcquireInterface_MultipleWaitHandler {
// The engine heap (Scaleform::Memory::pGlobalHeap); its Free() is vtable slot 12 (offset 0x60).
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

struct MemoryHeap {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Free(void* block) {}
};

namespace Scaleform {

// Smart pointer that keeps a reference on the object it holds.  // src: PDB 1.10.155 Scaleform::Ptr
template <class T>
class Ptr {
public:
    Ptr() : pObject(0) {}
    Ptr(T* pobj) : pObject(pobj) { if (pObject) pObject->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }
    Ptr& operator=(T* pobj) { if (pobj) pobj->AddRef(); pObject = pobj; return *this; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
private:
    T* pObject;
};

// Two-stage resource acquisition interface.  // src: PDB 1.10.155
class AcquireInterface {
public:
    virtual ~AcquireInterface() { }
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

// Platform critical section.  // src: PDB 1.10.155
class Lock {
public:
    ~Lock();
private:
    unsigned __int64 criticalSection[0x05];
};

// Mutex of a waitable object.  // src: PDB 1.10.155
class Mutex {
public:
    void DoLock();
    void Unlock();
private:
    unsigned __int64 impl[0x05];
};

// Condition variable of a waitable object.  // src: PDB 1.10.155
class WaitCondition {
public:
    void NotifyAll();
private:
    unsigned __int64 impl[0x01];
};

// Base of an object other threads wait on.  // src: PDB 1.10.155
class Waitable {
public:
    struct HandlerStruct {
        void* pHandler;
        void* pUserData;
    };

    // Ref-counted list of wait handlers; outlives the waitable object.
    // src: PDB 1.10.155 Scaleform::Waitable::HandlerArray
    struct HandlerArray {
        volatile long RefCount;      // 0x00
        HandlerStruct* pHandlerList; // 0x08
        unsigned __int64 Size;       // 0x10
        unsigned __int64 Capacity;   // 0x18
        Lock HandlersLock;           // 0x20

        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
        void CallWaitHandlers();

        // Drops a reference; the last one destroys the list and frees it.
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
            {
                this->~HandlerArray();
                if (pHandlerList != 0)
                    ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Free(pHandlerList);
                ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Free(this);
            }
        }
    };

    // Handle used to reach the handlers once the object may already be gone.
    class CallableHandlers {
        friend class Waitable;
        Ptr<HandlerArray> pArray;
    public:
        CallableHandlers() { }
        void CallWaitHandlers() { if (pArray) pArray->CallWaitHandlers(); }
    };
public:
    virtual ~Waitable();
    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
    void CallWaitHandlers();
    void GetCallableHandlers(CallableHandlers* ph) { if (pHandlers) ph->pArray = pHandlers; }
private:
    volatile long RefCount;       // 0x08
    unsigned char pad0C[0x04];    // 0x0C
    HandlerArray* pHandlers;      // 0x10
};

// Event whose wait state lasts until the next waiter is released.  // src: PDB 1.10.155
class Event : public Waitable, public AcquireInterface {
    volatile bool State;              // 0x20
    volatile bool Temporary;          // 0x21
    Mutex StateMutex;                 // 0x28
    WaitCondition StateWaitCondition; // 0x50
public:
    // Sets the event for one release and wakes the waiting threads.
    void PulseEvent()
    {
        StateMutex.DoLock();
        State = 1;
        Temporary = 1;
        StateWaitCondition.NotifyAll();

        // Must AddRef the handlers before unlocking.
        CallableHandlers handlers;
        GetCallableHandlers(&handlers);
        StateMutex.Unlock();
        handlers.CallWaitHandlers();
    }
};

// Work item a multi-object wait runs from.  // src: PDB 1.10.155 SF_Threads.cpp
struct AcquireInterface_AcquireDesc {
    Waitable** pWaitList;            // 0x00
    unsigned WaitCount;              // 0x08
    unsigned char pad0C[0x04];       // 0x0C
    Event* pEvent;                   // 0x10
    AcquireInterface** pAcquireList; // 0x18
};

// Wakes the waiters of a multi-object wait once every object can be acquired.
// src: PC_PDB_2019 0x14203c470
void AcquireInterface_MultipleWaitHandler(void* pdata)
{
    AcquireInterface_AcquireDesc* pdesc = (AcquireInterface_AcquireDesc*)pdata;

    // If at least a single object cannot be acquired, fail
    for (unsigned i = 0; i < pdesc->WaitCount; i++)
        if (!pdesc->pAcquireList[i]->CanAcquire())
            return;
    // All resources can be acquired, signal the event
    pdesc->pEvent->PulseEvent();
}

}
}   // namespace ns_Scaleform_AcquireInterface_MultipleWaitHandler

// @f4 0x14203c550  Scaleform/kernel/SF_Threads.cpp:425
namespace ns_Scaleform_AcquireInterface_OneOfMultipleWaitHandler {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171), ExchangeAdd_Sync (Kernel/SF_Atomic.h:651), ExchangeAdd_Sync (Kernel/SF_Atomic.h:710), ExchangeAdd_NoSync (Kernel/SF_Atomic.h:713), Temporary (Kernel/SF_Threads.h:522).
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on operator= (Kernel/SF_RefCount.h:450).
// src: PC_PDB_2019 0x14203c550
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
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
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
     virtual bool    CanAcquire();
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
     virtual bool  IsSignaled() const;
     virtual AcquireInterface* GetAcquireInterface();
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
// @f4-second-body 0x14203da70
void    Waitable::HandlerArray::Release()
{
    if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
        delete this;
}
struct AcquireInterface_AcquireDesc
{
    Waitable**              pWaitList;
    unsigned                WaitCount;
    Event*                  pEvent;
};
void AcquireInterface_OneOfMultipleWaitHandler(void* pdata)
{
    AcquireInterface_AcquireDesc* pdesc = (AcquireInterface_AcquireDesc*)pdata;
    for(unsigned i=0; i<pdesc->WaitCount; i++)
        if (pdesc->pWaitList[i]->GetAcquireInterface()->CanAcquire())
        {
            pdesc->pEvent->PulseEvent();
            break;
        }
}
// @f4-second-body 0x14203d8f0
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
}   // namespace ns_Scaleform_AcquireInterface_OneOfMultipleWaitHandler

// @f4 0x14203d170  Scaleform/kernel/SF_Threads.cpp:47
namespace ns_Scaleform_Waitable_AddWaitHandler {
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
}   // namespace ns_Scaleform_Waitable_AddWaitHandler

// @f4 0x14203d340  Scaleform/kernel/SF_Threads.cpp:95
namespace ns_Scaleform_Waitable_HandlerArray_CallWaitHandlers {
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
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* __stdcall Alloc(UPInt size, const AllocInfo& info)                ;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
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
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, "c:\\users\\chaosen3\\f4decomp\\ext\\scaleform_gfx_4328\\src\\kernel\\SF_Array.h", 137);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "c:\\users\\chaosen3\\f4decomp\\ext\\scaleform_gfx_4328\\src\\kernel\\SF_Array.h", 142);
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
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, "c:\\users\\chaosen3\\f4decomp\\ext\\scaleform_gfx_4328\\src\\kernel\\SF_Array.h", 161);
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
}   // namespace ns_Scaleform_Waitable_HandlerArray_CallWaitHandlers

// @f4 0x14203d7f0  Scaleform/kernel/SF_Threads.cpp:682
namespace ns_Scaleform_Semaphore_ObtainSemaphore {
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
}   // namespace ns_Scaleform_Semaphore_ObtainSemaphore

// @f4 0x14203d8f0  Scaleform/kernel/SF_Threads.cpp:599
namespace ns_Scaleform_Event_PulseEvent {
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
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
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
}   // namespace ns_Scaleform_Event_PulseEvent

// @f4 0x14203dad0  Scaleform/kernel/SF_Threads.cpp:736
namespace ns_Scaleform_Semaphore_ReleaseSemaphore {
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
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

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
                Scaleform_Memory_pGlobalHeap->Free(Data);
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

            void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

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
}   // namespace ns_Scaleform_Semaphore_ReleaseSemaphore

// @f4 0x14203dc00  Scaleform/kernel/SF_Threads.cpp:321
namespace ns_Scaleform_AcquireInterface_AcquireDesc_RemoveHandlers {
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
extern "C" extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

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
                    Scaleform_Memory_pGlobalHeap->Free(Data);
                    Data = 0;
                }
                Capacity = 0;
            }
            else
            {
                newCapacity = (newCapacity + 15) / 16 * 16;
                if (Data)
                    Data = (HandlerStruct*)Scaleform_Memory_pGlobalHeap->Realloc(Data,
                                                    sizeof(HandlerStruct) * newCapacity);
                else
                    Data = (HandlerStruct*)Scaleform_Memory_pGlobalHeap->Alloc(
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
}   // namespace ns_Scaleform_AcquireInterface_AcquireDesc_RemoveHandlers

// @f4 0x14203e000  Scaleform/kernel/SF_Threads.cpp:574
namespace ns_Scaleform_Event_SetEvent {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171), ExchangeAdd_Sync (Kernel/SF_Atomic.h:651), ExchangeAdd_Sync (Kernel/SF_Atomic.h:710), ExchangeAdd_NoSync (Kernel/SF_Atomic.h:713), Temporary (Kernel/SF_Threads.h:522).
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on operator= (Kernel/SF_RefCount.h:450).
// src: PC_PDB_2019 0x14203e000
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
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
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
     void  SetEvent();
};
}
namespace Scaleform {
void    Waitable::HandlerArray::Release()
{
    if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
        delete this;
}
void    Event::SetEvent()
{
    StateMutex.DoLock();
    State       = 1;
    Temporary   = 0;
    StateWaitCondition.NotifyAll();
    CallableHandlers handlers;
    GetCallableHandlers(&handlers);
    StateMutex.Unlock();
    handlers.CallWaitHandlers();
}
}
}   // namespace ns_Scaleform_Event_SetEvent

// @f4 0x14203e0d0  Scaleform/kernel/SF_Threads.cpp:826
namespace ns_Scaleform_Semaphore_TryAcquire {
namespace Scaleform
{

// Wait never returns for this delay value.
const unsigned SF_WAIT_INFINITE = 0xffffffff;

// Reference-counted base of the Scaleform waitable objects.
class RefCountBase
{
public:
    virtual ~RefCountBase();

protected:
    int RefCount;
};

class HandlerArray;

// Two-stage acquisition interface shared by the waitable objects.
class AcquireInterface
{
public:
    virtual ~AcquireInterface() { }

    // Test if an object can be acquired
    virtual bool CanAcquire();
    // Capture the resource; TryAcquireCommit confirms the ownership
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

class Waitable : public RefCountBase
{
public:
    typedef void (*WaitHandler)(void* pdata);

protected:
    // Handler array, only allocated if multiWait was requested
    HandlerArray* pHandlers;

public:
    Waitable(bool enable);
    virtual ~Waitable();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
};

// Millisecond clock, used to bound a timed wait.
class Timer
{
public:
    static unsigned GetTicksMs();
};

class MutexImpl;

class Mutex : public Waitable, public AcquireInterface
{
    MutexImpl* pImpl;

public:
    Mutex(bool recursive = 1, bool multiWait = 0);
    ~Mutex();

    void DoLock();
    bool TryLock();
    void Unlock();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();

    // Locker class: used for automatic locking of a mutex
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

class WaitConditionImpl;

class WaitCondition
{
    WaitConditionImpl* pImpl;

public:
    WaitCondition();
    ~WaitCondition();

    // Wait on a condition: returns 1 if the condition was signaled
    bool Wait(Mutex* pmutex, unsigned delay = SF_WAIT_INFINITE);
    void Notify();
    void NotifyAll();
};

// A semaphore can be acquired by more than one thread at a time.
class Semaphore : public Waitable, public AcquireInterface
{
protected:
    // Semaphore value, its mutex and the wait condition
    int             MaxValue;
    volatile int    Value;
    mutable Mutex   ValueMutex;
    WaitCondition   ValueWaitCondition;

public:
    // Constructor/destructor
    Semaphore(int maxValue = 1, bool multiWait = 0);
    ~Semaphore();

    // Get current value and max
    int GetMaxValue() const;
    int GetValue() const;
    int GetAvailable() const;

    // Obtains multiple value of a semaphore.
    // Returns 0 if query failed (count > max value error or timeout)
    // Delay is specified in milliseconds (1/1000 of a second).
    bool ObtainSemaphore(int count = 1, unsigned delay = SF_WAIT_INFINITE)
    {
        if (count > MaxValue)
            return 0;

        Mutex::Locker  lock(&ValueMutex);

        // If value in range, done
        if ((Value + count) <= MaxValue)
        {
            Value += count;
            return 1;
        }

        // If delay == 0, return immediately
        if (delay == 0)
            return 0;

        // If infinite wait, special loop
        if (delay == SF_WAIT_INFINITE)
        {
            while ((Value + count) > MaxValue)
                ValueWaitCondition.Wait(&ValueMutex);
            Value += count;
            return 1;
        }

        // More complicated version of wait needs to take time into account
        unsigned    adjustedDelay = delay;
        unsigned    dt = Timer::GetTicksMs();

        while(ValueWaitCondition.Wait(&ValueMutex, adjustedDelay))
        {
            // If value in range, done
            if ((Value + count) <= MaxValue)
            {
                Value += count;
                return 1;
            }

            unsigned delta = (unsigned)(Timer::GetTicksMs() - dt);
            // If time has passed, fail
            if (delta >= delay)
                break;
            adjustedDelay = delay - delta;
        }

        // Time-out occurred
        return 0;
    }

    // Release semaphore values
    // Returns success code
    bool ReleaseSemaphore(int count = 1);

    // Waitable implementation
    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    // Acquire interface implementation
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

// src: PC_PDB_2019 0x14203e0d0
bool Semaphore::TryAcquire()
{
    return ObtainSemaphore(1, 0);
}

}
}   // namespace ns_Scaleform_Semaphore_TryAcquire

// @f4 0x14203e130  Scaleform/kernel/SF_Threads.cpp:899
#pragma push_macro("SF_WAIT_INFINITE")
namespace ns_Scaleform_SemaphoreWaitableIncrement_TryAcquire {
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: volatile is copied from the library's own declaration: Value (Kernel/SF_Threads.h:574).
// src: PC_PDB_2019 0x14203e130
// Note: SF_WAIT_INFINITE is the library's own #define, copied unmodified from Src/Kernel/SF_Threads.h:42.
// Note: Semaphore::ObtainSemaphore is the library's unmodified text, Src/Kernel/SF_Threads.cpp:681-730 (kept as the second body).
#define SF_WAIT_INFINITE       0xFFFFFFFF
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
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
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
}
namespace Scaleform {
class   AcquireInterface
{
public:
     virtual bool    TryAcquire();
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

    // If value in range, done
    if ((Value + count) <= MaxValue)
    {
        Value += count;
        return 1;
    }

    // If delay == 0, return immediately
    if (delay == 0)
        return 0;

    // If infinite wait, special loop
    if (delay == SF_WAIT_INFINITE)
    {
        while ((Value + count) > MaxValue)
            ValueWaitCondition.Wait(&ValueMutex);
        Value += count;
        return 1;
    }

    // More complicated version of wait needs to take time into account
    unsigned    adjustedDelay = delay;
    UInt32      dt = Timer::GetTicksMs();

    while(ValueWaitCondition.Wait(&ValueMutex, adjustedDelay))
    {
        // If value in range, done
        if ((Value + count) <= MaxValue)
        {
            Value += count;
            return 1;
        }

        unsigned delta = (unsigned)(Timer::GetTicksMs() - dt);
        // If time has passed, fail
        if (delta >= delay)
            break;
        adjustedDelay = delay - delta;
    }

    // Time-out occurred
    return 0;
}
class SemaphoreWaitableIncrement : public Waitable, public AcquireInterface
{
    Semaphore*  pSemaphore;
    int         Count;
public:
    virtual bool                TryAcquire();
};
bool        SemaphoreWaitableIncrement::TryAcquire()
{
    if (!pSemaphore) return 0;
    return pSemaphore->ObtainSemaphore(Count, 0);
}
}
}   // namespace ns_Scaleform_SemaphoreWaitableIncrement_TryAcquire
#pragma pop_macro("SF_WAIT_INFINITE")

// @f4 0x14203e1d0  Scaleform/kernel/SF_Threads.cpp:830
namespace ns_Scaleform_Semaphore_TryAcquireCancel {
// src: PC_PDB_2019 0x14203e1d0 (function name)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types)
// Written after the Scaleform GFx 4.3 source (Semaphore's acquire-interface override and the waitable's handler array).
// The library declares the smart pointer's operations forced inline (SF_INLINE); written as __forceinline.
namespace Scaleform
{
    // src: PDB 1.10.155 (class MemoryHeap, the virtual Free slot; the earlier slots are the heap's own)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t id, void* sysAlloc) = 0;
        virtual void DestroyArena(size_t id) = 0;
        virtual bool ArenaIsEmpty(size_t id) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
        virtual void SetLimitHandler(void* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, size_t align, const void* info) = 0;
        virtual void* Alloc(size_t size, const void* info) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class Lock: the critical section, its destructor)
    class Lock
    {
    public:
        ~Lock();

        uint8_t cs[0x28];
    };

    // src: PDB 1.10.155 (class Mutex, size 0x28; the lock and unlock calls)
    class Mutex
    {
    public:
        void DoLock();
        void Unlock();

        uint8_t unknown000[0x28];
    };

    // src: PDB 1.10.155 (class WaitCondition: one implementation pointer)
    class WaitCondition
    {
    public:
        void Notify();
        void NotifyAll();

        void* pImpl;
    };

    // src: PDB 1.10.155 (class template Ptr)
    template <class T>
    class Ptr
    {
    public:
        __forceinline Ptr() : pObject(0) {}
        __forceinline ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        __forceinline Ptr<T>& operator=(T* psrc)
        {
            if (psrc)
                psrc->AddRef();
            if (pObject)
                pObject->Release();
            pObject = psrc;
            return *this;
        }

        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (class AcquireInterface, the acquire virtuals)
    class AcquireInterface
    {
    public:
        virtual ~AcquireInterface();
        virtual bool CanAcquire();
        virtual bool TryAcquire();
        virtual bool TryAcquireCommit();
        virtual bool TryAcquireCancel();
    };

    // src: PDB 1.10.155 (struct HandlerStruct, a handler and its user data)
    struct HandlerStruct
    {
        void (*Handler)(void*);
        void* pUserData;
    };

    // src: PDB 1.10.155 (class template Array, size 0x18: data, size and the policy's capacity)
    template <class T>
    class Array
    {
    public:
        ~Array()
        {
            if (Data)
                Scaleform_Memory_pGlobalHeap->Free(Data);
        }

        T* Data;
        size_t Size;
        size_t Capacity;
    };

    // src: PDB 1.10.155 (class template NewOverrideBase: the class-wide delete goes to the global heap)
    template <int id>
    struct NewOverrideBase
    {
        static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    // src: PDB 1.10.155 (class template AtomicValueBase and AtomicInt: the volatile value and the exchange-add the code uses)
    template <class T>
    class AtomicValueBase
    {
    public:
        volatile T Value;
    };

    template <class T>
    class AtomicInt : public AtomicValueBase<T>
    {
    public:
        T ExchangeAdd_Sync(T val) { return _InterlockedExchangeAdd(&this->Value, val); }
        T ExchangeAdd_NoSync(T val) { return _InterlockedExchangeAdd(&this->Value, val); }
        T operator++(int) { return ExchangeAdd_Sync((T)1); }
    };

    // src: PDB 1.10.155 (class RefCountImplCore: the virtual destructor and the count)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class Waitable: the shared count from its base and the handler array pointer)
    class Waitable : public RefCountImplCore
    {
    public:
        // src: PDB 1.10.155 (struct HandlerArray, size 0x48)
        struct HandlerArray : public NewOverrideBase<2>
        {
            void AddRef() { RefCount++; }
            void Release();
            void CallWaitHandlers();

            AtomicInt<long> RefCount;
            Array<HandlerStruct> Handlers;
            Lock HandlersLock;
        };

        class CallableHandlers
        {
        public:
            void CallWaitHandlers()
            {
                if (pArray)
                    pArray->CallWaitHandlers();
            }

            Ptr<HandlerArray> pArray;
        };

        void GetCallableHandlers(CallableHandlers* ph)
        {
            if (pHandlers)
                ph->pArray = pHandlers;
        }

        virtual ~Waitable();
        virtual bool IsSignaled() const;
        virtual AcquireInterface* GetAcquireInterface();

        HandlerArray* pHandlers;
    };

    // src: PDB 1.10.155 (class Semaphore, size 0x58)
    class Semaphore : public Waitable, public AcquireInterface
    {
    public:
        bool ReleaseSemaphore(int count);
        virtual bool TryAcquireCancel();

        int MaxValue;
        volatile int Value;
        Mutex ValueMutex;
        WaitCondition ValueWaitCondition;
    };

    // src: PC_PDB_2019 0x14203dad0 (function name)
    // @f4-second-body 0x14203dad0
    bool Semaphore::ReleaseSemaphore(int count)
    {
        if (count == 0)
            return 1;

        ValueMutex.DoLock();

        if ((Value - count) >= 0)
            Value = Value - count;
        else
            Value = 0;

        if (count == 1)
            ValueWaitCondition.Notify();
        else
            ValueWaitCondition.NotifyAll();

        Waitable::CallableHandlers handlers;
        GetCallableHandlers(&handlers);
        ValueMutex.Unlock();
        handlers.CallWaitHandlers();
        return 1;
    }

    // src: PC_PDB_2019 0x14203da70 (function name)
    // @f4-second-body 0x14203da70
    void Waitable::HandlerArray::Release()
    {
        if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
            delete this;
    }

    bool Semaphore::TryAcquireCancel()
    {
        return ReleaseSemaphore(1);
    }
}
}   // namespace ns_Scaleform_Semaphore_TryAcquireCancel

// @f4 0x14203e320  Scaleform/kernel/SF_Threads.cpp:541
namespace ns_Scaleform_Event_Wait {
namespace Scaleform {

class Mutex {
public:
    char pad00[0x28];
    void DoLock();
    void Unlock();

    struct Locker {
        Mutex* pMutex;
        Locker(Mutex* m) : pMutex(m) { pMutex->DoLock(); }
        ~Locker() { pMutex->Unlock(); }
    };
};

class WaitCondition {
public:
    bool Wait(Mutex* pmutex, unsigned int delay);
};

class Event {
public:
    char pad00[0x20];
    volatile bool State; // +0x20
    volatile bool Temporary; // +0x21
    char pad22[6];
    Mutex StateMutex; // +0x28
    WaitCondition StateWaitCondition; // +0x50

    bool LocalWait(unsigned int delay);
};

bool Event::LocalWait(unsigned int delay) {
    Mutex::Locker lock(&StateMutex);
    if (delay != 0) {
        if (delay != 0xFFFFFFFFu) {
            if (!State) {
                StateWaitCondition.Wait(&StateMutex, delay);
            }
        } else {
            while (!State) {
                StateWaitCondition.Wait(&StateMutex, 0xFFFFFFFFu);
            }
        }
    }
    bool s = State;
    if (Temporary) {
        Temporary = false;
        State = false;
    }
    return s;
}

}
}   // namespace ns_Scaleform_Event_Wait

// @f4 0x14203e3c0  Scaleform/kernel/SF_Threads.cpp:154
namespace ns_Scaleform_Waitable_Wait {
// Note: volatile is copied from the library's own declaration: ExchangeAdd_NoSync (Kernel/SF_Atomic.h:171), ExchangeAdd_NoSync (Kernel/SF_Atomic.h:713), RefCount (Kernel/SF_RefCount.h:70), State (Kernel/SF_Threads.h:521), Temporary (Kernel/SF_Threads.h:522).
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.cpp (Waitable::Wait, Event, Waitable)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Atomic.h:171,713
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_RefCount.h:70
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Threads.h:521-522
// src: PC_PDB_2019 0x14203e3c0

namespace Scaleform {

typedef size_t              UPInt;
typedef long                SInt32;
typedef unsigned long       UInt32;

struct AtomicOpsRawBase
{
    struct FullSync {};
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
    typedef typename Ops::T         T;
    typedef typename Ops::T*        PT;
public:
    inline static C ExchangeAdd_NoSync(volatile C* p, C val) { return (C)Ops::ExchangeAdd_NoSync((PT)p, (T)val); }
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
    inline T ExchangeAdd_NoSync(T val) { return Ops::ExchangeAdd_NoSync(&this->Value, val); }
};

class Lock
{
public:
    ~Lock();
};

class Timer
{
public:
    static UInt32 __stdcall GetTicksMs();
};

enum StatBasicValues
{
    StatGroup_Default  = 0,
    StatGroup_Core     = 16,
    Stat_Mem           = StatGroup_Default + 1,
    Stat_Default_Mem   = Stat_Mem + 1,
    StatHeap_Start     = StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};

template<class T>
struct ListNode
{
};

class SysAllocBase
{
};

class SysAllocPaged : public SysAllocBase
{
};

struct AllocInfo
{
};

class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc {};
    struct LimitHandler {};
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

class Memory
{
public:
    static MemoryHeap* Scaleform_Memory_pGlobalHeap;
    static void __stdcall Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template<int Stat>
class NewOverrideBase
{
public:
    void operator delete(void* p) { Scaleform::Memory::Free(p); }
};

class RefCountImplCore
{
protected:
    volatile int RefCount;
public:
    inline RefCountImplCore() : RefCount(1) { }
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

template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
public:
    static void Free(void* p)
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
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template<class T, int SID = Stat_Default_Mem>
struct AllocatorGH : AllocatorBaseGH<SID>, ConstructorMov<T> {};

template<int MinCapacity = 0, int Granularity = 4, bool NeverShrink = false>
struct ArrayConstPolicy
{
};

template<class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    ValueType* Data;
    UPInt      Size;
    SizePolicy Policy;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
};

template<class ArrayData>
class ArrayBase
{
protected:
    ArrayData Data;
};

template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayConstPolicy<> >
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};

class AcquireInterface
{
public:
    virtual ~AcquireInterface() { }
};

class Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
public:
    typedef void (*WaitHandler)(void* pdata);
protected:
    class HandlerStruct
    {
    };
    struct HandlerArray : public NewOverrideBase<Stat_Default_Mem>
    {
        typedef ArrayConstPolicy<0, 16, true> SizePolicyType;
        typedef Array<HandlerStruct, Stat_Default_Mem, SizePolicyType> HandlerArrayType;
        AtomicInt<SInt32> RefCount;
        HandlerArrayType  Handlers;
        Lock              HandlersLock;
        inline void Release();
    };
    HandlerArray* pHandlers;
public:
    inline Waitable(bool enable);
    inline virtual ~Waitable();
    bool AddWaitHandler(WaitHandler handler, void* pdata);
    bool RemoveWaitHandler(WaitHandler handler, void* pdata);
    bool Wait(unsigned delay = 0xFFFFFFFF);
    virtual bool IsSignaled() const;
};

class Mutex : public Waitable, public AcquireInterface
{
    friend class MutexImpl;
    MutexImpl* pImpl;
public:
    Mutex(bool recursive = 1, bool multiWait = 0);
    ~Mutex();
    void DoLock();
    void Unlock();
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex)
        {
            pMutex = pmutex;
            pMutex->DoLock();
        }
        ~Locker()
        {
            pMutex->Unlock();
        }
    };
};

class WaitCondition
{
public:
    WaitCondition();
    ~WaitCondition();
    bool Wait(Mutex* pmutex, unsigned delay = 0xFFFFFFFF);
};

class Event : public Waitable, public AcquireInterface
{
    volatile bool State;
    volatile bool Temporary;
    mutable Mutex StateMutex;
    WaitCondition StateWaitCondition;
public:
    inline Event(bool setInitially = 0, bool multiWait = 0);
    inline ~Event();
    inline bool Wait(unsigned delay = 0xFFFFFFFF);
};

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

inline void Waitable::HandlerArray::Release()
{
    if ((RefCount.ExchangeAdd_NoSync(-1) - 1) == 0)
        delete this;
}

struct Waitable_SingleWaitData
{
    Waitable* pWaitable;
    Event*    pEvent;
    Waitable_SingleWaitData(Waitable* pwaitable, Event* pevent)
        : pWaitable(pwaitable), pEvent(pevent)
    { }
};

void Waitable_SingleWaitHandler(void* hdata);

bool Waitable::Wait(unsigned delay)
{
    if (IsSignaled())
        return 1;
    if (delay == 0)
        return 0;

    Event                   event;
    Waitable_SingleWaitData waitData(this, &event);
    if (!AddWaitHandler(Waitable_SingleWaitHandler, &waitData))
        return 0;
    if (IsSignaled())
    {
        RemoveWaitHandler(Waitable_SingleWaitHandler, &waitData);
        return 1;
    }

    bool     result = 0;
    UInt32   dt = 0;
    unsigned adjustedDelay = delay;
    if (delay != 0xFFFFFFFF)
        dt = Timer::GetTicksMs();

    while (event.Wait(adjustedDelay))
    {
        if (IsSignaled())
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

    RemoveWaitHandler(Waitable_SingleWaitHandler, &waitData);
    return result;
}

inline Event::Event(bool setInitially, bool multiWait)
    : Waitable(multiWait)
{
    State     = setInitially;
    Temporary = 0;
}

inline Event::~Event()
{
}

inline bool Event::Wait(unsigned delay)
{
    Mutex::Locker lock(&StateMutex);
    switch (delay)
    {
        case 0:
            break;
        case 0xFFFFFFFF:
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
        State     = 0;
    }
    return state;
}

}
}   // namespace ns_Scaleform_Waitable_Wait
