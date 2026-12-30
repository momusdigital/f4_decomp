// Functions of bnet/Network in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <assert.h>
#include <intrin.h>
#include <type_traits>
#include <winsock2.h>
#include <memory>
#include <vector>
#include <string.h>
#include <utility>
#include <windows.h>
#include <stdexcept>
#include <algorithm>
#include <cstring>
#include <stdint.h>
#include <atomic>
#include "BSSpinLock.h"
#include <bitset>
#include "BSTArray.h"
#include <thr/xtimec.h>
#include <random>
#include <stdlib.h>
#include <stdio.h>

// @f4 0x1425b0330
// src: REASONED writes the address of the selected field and returns the output pointer.
const uint8_t** WriteFieldAddressAt3B0ToOutput0(const uint8_t* fields, const uint8_t** output) {
    output[0] = fields + 944;
    return output;
}

// @f4 0x1425f22b0
namespace ns_bnet_Network_dtor {
// bnet_Network_dtor: destructor of bnet::Network.
// src: RTTI ??_R0?AVNetwork@bnet@@@8 0x1438b66b0 (vtables bound in the symbol map)

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

void bnet_Network_ThreadContainer_Join(void* pObj);
void bnet_impl_Mutex_dtor(void* pCriticalSection);
void bnet_ConnectionInfo_Server_dtor(void* pItem);
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job(void* pItem);
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_BaseCallback(void* pItem);
void bnet_impl_Array_dtor_NetworkLoop(void* pObj);
void eh_vector_destructor_iterator(void* pArray, size_t uiSize, int iCount, void (*pDtor)(void*));

struct Holder
{
    uint8_t data[0xa0];
    ~Holder();
};

struct HolderOwner : Holder
{
    ~HolderOwner() { bnet_Network_ThreadContainer_Join(this); }
};

struct CriticalSectionBox
{
    CRITICAL_SECTION cs;
    ~CriticalSectionBox() { bnet_impl_Mutex_dtor(this); }
};

struct RefCountedObject
{
    virtual void Unk0();
    virtual void DeleteThis();
    uint32_t uiUnk08;
    long lRefCount;

    long DecRefCount()
    {
        long lNew = _InterlockedDecrement(&lRefCount);
        if (lNew == 0)
            DeleteThis();
        return lNew;
    }
};

struct RefPtr
{
    void* pObject;
    RefCountedObject* p;
    ~RefPtr()
    {
        if (p)
            p->DecRefCount();
    }
};

struct CallbackSlot
{
    void* pArg;
    void (*pFunc)(void*);
    ~CallbackSlot()
    {
        if (pFunc)
            pFunc(pArg);
        pArg = 0;
    }
};

struct PtrVector
{
    void* pBegin;
    void* pEnd;
    void* pCap;
    uint64_t uiUnk30;
    ~PtrVector()
    {
        if (pBegin != pEnd)
            pEnd = pBegin;
        uiUnk30 = 0;
        if (pBegin) {
            bnet_impl_detail_ToValue_ctor_helper_address(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
};

struct WsaGuard
{
    uint8_t bInitialized;
    ~WsaGuard()
    {
        if (bInitialized) {
            WSACleanup();
            bInitialized = 0;
        }
    }
};

struct Flag448
{
    uint64_t uiValue;
    uint8_t bFlag;
    ~Flag448()
    {
        if (bFlag)
            bFlag = 0;
    }
};

namespace bnet
{
    namespace _impl
    {
        template <class T> struct OneToManyObserver
        {
            virtual ~OneToManyObserver();
            uint8_t data[0x178];
        };
    }
    class ConfigurationEntry;
    class Job;
    class BaseCallback;
    template <class T> class UniquePtr { };

    struct IHeap { virtual void unk0(); ~IHeap() {} };
    struct FreeLessHeap : IHeap { virtual ~FreeLessHeap(); uint8_t data[0x20]; };

    struct HeapOwner : IHeap
    {
        FreeLessHeap m_heap;
    };

    template <class T> struct IDispenser { virtual void unk0(); ~IDispenser() {} };
    struct IHttpConnectionProvider { virtual void unk0(); ~IHttpConnectionProvider() {} };
    struct IJobCollection { virtual void unk0(); ~IJobCollection() {} };

    template <class T> struct IProducerConsumerQueue
    {
        virtual void unk0();
        uint64_t uiUnk08;
        ~IProducerConsumerQueue() {}
    };

    struct JobSlots
    {
        uint8_t data[0x80];
        ~JobSlots() { eh_vector_destructor_iterator(data, 0x40, 2, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job); }
    };

    struct CallbackSlots
    {
        uint8_t data[0x80];
        ~CallbackSlots() { eh_vector_destructor_iterator(data, 0x40, 2, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_BaseCallback); }
    };

    struct JobQueue : IProducerConsumerQueue<UniquePtr<Job> >
    {
        JobSlots m_slots;
        uint64_t uiUnk90;
    };

    struct CallbackQueue : IProducerConsumerQueue<UniquePtr<BaseCallback> >
    {
        CallbackSlots m_slots;
    };

    struct ItemArray
    {
        uint8_t data[0xd020];
        ~ItemArray() { eh_vector_destructor_iterator(data, 0xa68, 20, bnet_ConnectionInfo_Server_dtor); }
    };

    struct UnkD558
    {
        uint8_t data[0xd058];
        ~UnkD558() { bnet_impl_Array_dtor_NetworkLoop(this); }
    };

    // The observer of the configuration.
    struct ConfigurationObserver
    {
        _impl::OneToManyObserver<ConfigurationEntry> m_base;
        ~ConfigurationObserver() {}
    };

    struct Network : IDispenser<Job>, IHttpConnectionProvider, IJobCollection
    {
        ~Network();
        PtrVector m_vec;                          // 0x18
        uint8_t unk38[0x348];                     // 0x38
        CriticalSectionBox m_cs380;               // 0x380
        WsaGuard m_wsa;                           // 0x3a8
        uint8_t pad3a9[7];
        CallbackQueue m_callbackQueue;            // 0x3b0
        Flag448 m_flag448;                        // 0x448
        JobQueue m_jobQueue;                      // 0x450
        CriticalSectionBox m_cs4e8;               // 0x4e8
        ItemArray m_items;                        // 0x510
        uint8_t unkD530[0x28];
        UnkD558 m_unkD558;                        // 0xd558
        CallbackSlot m_callback;                  // 0x1a5b0
        uint8_t unk1a5c0[0x10];
        HolderOwner m_holder;                     // 0x1a5d0
        HeapOwner m_heap;                         // 0x1a670
        ConfigurationObserver m_observer; // 0x1a6a0
        RefPtr m_ref;                             // 0x1a828
        uint8_t unk1a830[0xf0];
        CriticalSectionBox m_cs1a920;             // 0x1a920
    };
    Network::~Network() { bnet_Network_ThreadContainer_Join(&m_holder); }
}
}   // namespace ns_bnet_Network_dtor

// @f4 0x1425f4230
namespace ns_bnet_Network_GetConnection {
extern "C" void* bnet_Network_GetConnectionProvider(void* self);

extern "C" void bnet_Network_GetConnection(void* self, uint32_t a, uint32_t b)
{
    void* obj = bnet_Network_GetConnectionProvider(reinterpret_cast<uint8_t*>(self) - 8);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn)(void*, uint32_t, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vtable[1]);
    fn(obj, a, b);
}
}   // namespace ns_bnet_Network_GetConnection

// @f4 0x1425f4570
class bnet_Network_GetPlatformInfo_Main
{
public:
    virtual void Unk000();
    uint8_t unk08[0x170];
};

class bnet_Network_GetPlatformInfo_Interface
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Run(); // 0x18
};

class bnet_Network_GetPlatformInfo_Impl : public bnet_Network_GetPlatformInfo_Main, public bnet_Network_GetPlatformInfo_Interface
{
};

// Reasoned: runs the implementation (0x1a5a0) through its interface base.
struct bnet_Network_GetPlatformInfo_Owner
{
    void bnet_Network_GetPlatformInfo();

    uint8_t             unk00[0x1a5a0];
    bnet_Network_GetPlatformInfo_Impl* impl; // 0x1a5a0
};

void bnet_Network_GetPlatformInfo_Owner::bnet_Network_GetPlatformInfo()
{
    bnet_Network_GetPlatformInfo_Interface* iface = impl;
    iface->Run();
}

// @f4 0x1425f4670
namespace ns_bnet_Network_GetSecurityFunctions {
void bnet_impl_Mutex_lock(CRITICAL_SECTION* apCriticalSection);
void bnet_impl_Mutex_unlock(CRITICAL_SECTION* apCriticalSection);

namespace bnet
{
namespace _impl
{
// src: RTTI (V?$StdAllocator@X@_impl@bnet@@ in std_shared_ptr_Resetp_SECURITY_FUNCTION_TABLE_A / std_shared_ptr_Resetp_HINSTANCE_MemoryDeleter).
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
};

// src: RTTI (U?$MemoryDeleter@$$CBU_SECURITY_FUNCTION_TABLE_A@@@_impl@bnet@@ in std_shared_ptr_Resetp_SECURITY_FUNCTION_TABLE_A).
template <class T>
struct MemoryDeleter
{
    void operator()(T*) const {}
};
}  // namespace _impl

class Network;

typedef std::aligned_storage<0xf0, 8>::type SecurityFunctionTableStorage;

// Stand-in for std::shared_ptr<HMODULE> matching VS2012 _Ptr_base layout and calling std_shared_ptr_Resetp_HINSTANCE_MemoryDeleter (_Resetp).
class SecurityModulePtr
{
public:
    SecurityModulePtr() : m_pModule(0), m_pRep(0) {}
    SecurityModulePtr(std::nullptr_t, _impl::MemoryDeleter<HMODULE> akDeleter, _impl::StdAllocator<void> akAllocator)
        : m_pModule(0), m_pRep(0)
    {
        std_shared_ptr_Resetp_HINSTANCE_MemoryDeleter(0, akDeleter, akAllocator);
    }
    SecurityModulePtr(SecurityModulePtr&& arOther) throw() : m_pModule(0), m_pRep(0)
    {
        if (this != &arOther)
            Swap(arOther);
    }
    SecurityModulePtr& operator=(SecurityModulePtr&& arOther) throw()
    {
        SecurityModulePtr(static_cast<SecurityModulePtr&&>(arOther)).Swap(*this);
        return *this;
    }
    ~SecurityModulePtr() throw()
    {
        if (m_pRep)
            m_pRep->_Decref();
    }
    void Swap(SecurityModulePtr& arOther)
    {
        std::swap(m_pRep, arOther.m_pRep);
        std::swap(m_pModule, arOther.m_pModule);
    }
    HMODULE* get() const { return m_pModule; }

    void std_shared_ptr_Resetp_HINSTANCE_MemoryDeleter(HMODULE* apModule, _impl::MemoryDeleter<HMODULE> akDeleter, _impl::StdAllocator<void> akAllocator);

    HMODULE* m_pModule;
    std::_Ref_count_base* m_pRep;
};

// Stand-in for std::weak_ptr<HMODULE> matching VS2012 _Ptr_base layout and calling std_weak_ptr_HINSTANCE_lock (lock).
class SecurityModuleWeakPtr
{
public:
    SecurityModulePtr std_weak_ptr_HINSTANCE_lock() const;
    bool expired() const { return !m_pRep || m_pRep->_Expired(); }
    SecurityModuleWeakPtr& operator=(const SecurityModulePtr& arModule)
    {
        if (arModule.m_pRep)
            arModule.m_pRep->_Incwref();
        if (m_pRep)
            m_pRep->_Decwref();
        m_pRep = arModule.m_pRep;
        m_pModule = arModule.m_pModule;
        return *this;
    }

    HMODULE* m_pModule;
    std::_Ref_count_base* m_pRep;
};

// Stand-in for std::shared_ptr<const SecurityFunctionTableA> calling std_shared_ptr_Resetp_SECURITY_FUNCTION_TABLE_A (_Resetp) and std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Reset0 (_Reset0).
class SecurityTablePtr
{
public:
    SecurityTablePtr(std::nullptr_t, _impl::MemoryDeleter<const SecurityFunctionTableStorage> akDeleter,
                     _impl::StdAllocator<void> akAllocator)
        : m_pTable(0), m_pRep(0)
    {
        std_shared_ptr_Resetp_SECURITY_FUNCTION_TABLE_A(0, akDeleter, akAllocator);
    }
    SecurityTablePtr(const SecurityModulePtr& arOwner, const SecurityFunctionTableStorage* apTable)
        : m_pTable(0), m_pRep(0)
    {
        if (arOwner.m_pRep)
            arOwner.m_pRep->_Incref();
        std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Reset0(apTable, arOwner.m_pRep);
    }
    ~SecurityTablePtr() throw()
    {
        if (m_pRep)
            m_pRep->_Decref();
    }

private:
    void std_shared_ptr_Resetp_SECURITY_FUNCTION_TABLE_A(const SecurityFunctionTableStorage* apTable,
                       _impl::MemoryDeleter<const SecurityFunctionTableStorage> akDeleter,
                       _impl::StdAllocator<void> akAllocator);
    void std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Reset0(const SecurityFunctionTableStorage* apTable, std::_Ref_count_base* apRep);

    const SecurityFunctionTableStorage* m_pTable;
    std::_Ref_count_base* m_pRep;
};

// Closure for the lambda bnet_Network_GetSecurityFunctions_helper that loads or locks the cached Security.dll module.
struct SecurityModuleLoader
{
    SecurityModulePtr bnet_Network_GetSecurityFunctions_helper() const;

    Network* m_pSelf;
};

// RAII lock over a CRITICAL_SECTION, calling bnet_impl_Mutex_lock (EnterCriticalSection) and bnet_impl_Mutex_unlock (LeaveCriticalSection).
class CriticalSectionLock
{
public:
    explicit CriticalSectionLock(CRITICAL_SECTION* apSection) : m_pSection(apSection)
    {
        if (m_pSection)
            bnet_impl_Mutex_lock(m_pSection);
    }
    ~CriticalSectionLock() throw()
    {
        if (m_pSection)
            bnet_impl_Mutex_unlock(m_pSection);
    }

private:
    CRITICAL_SECTION* m_pSection;
};

// src: RTTI (??_7Network@bnet@@6B... and ??1Network@bnet@@QEAA@XZ, which destroys the mutex at +0x1a920 and weak_ptr at +0x1a820).
class Network
{
public:
    SecurityTablePtr GetSecurityFunctionTable();
    SecurityModulePtr bnet_Network_LoadSecurity();

    std::aligned_storage<0x1a820, 8>::type unk000;
    SecurityModuleWeakPtr m_kSecurityModule;
    SecurityFunctionTableStorage m_kSecurityTable;
    CRITICAL_SECTION m_kSecurityModuleMutex;
};

// Returns the cached Security.dll module handle, loading it under m_kSecurityModuleMutex if expired.
// Q14: defined in this file as bnet_Network_GetSecurityFunctions_helper and moving through kModule on every return path so the compiler sees the
// hidden return slot does not escape, keeping kModule.m_pRep in rbx across std_Ptr_base_SECURITY_FUNCTION_TABLE_A_Reset0 as the original lambda does.
SecurityModulePtr SecurityModuleLoader::bnet_Network_GetSecurityFunctions_helper() const
{
    SecurityModulePtr kModule = m_pSelf->m_kSecurityModule.std_weak_ptr_HINSTANCE_lock();
    if (kModule.get())
        return static_cast<SecurityModulePtr&&>(kModule);
    CriticalSectionLock kLock(&m_pSelf->m_kSecurityModuleMutex);
    if (!m_pSelf->m_kSecurityModule.expired())
    {
        kModule = m_pSelf->m_kSecurityModule.std_weak_ptr_HINSTANCE_lock();
        return static_cast<SecurityModulePtr&&>(kModule);
    }
    kModule = m_pSelf->bnet_Network_LoadSecurity();
    if (!kModule.get())
    {
        kModule = SecurityModulePtr(nullptr, _impl::MemoryDeleter<HMODULE>(), _impl::StdAllocator<void>());
        return static_cast<SecurityModulePtr&&>(kModule);
    }
    m_pSelf->m_kSecurityModule = kModule;
    return static_cast<SecurityModulePtr&&>(kModule);
}

// src: reasoned name (bnet::Network from RTTI; returns aliasing shared_ptr<const SecurityFunctionTableA> kept alive by
// the Security.dll HMODULE loaded via InitSecurityInterfaceA in bnet_Network_LoadSecurity).
SecurityTablePtr Network::GetSecurityFunctionTable()
{
    const SecurityModuleLoader kLoader = { this };
    SecurityModulePtr kModule = kLoader.bnet_Network_GetSecurityFunctions_helper();
    if (!kModule.get())
        return SecurityTablePtr(nullptr, _impl::MemoryDeleter<const SecurityFunctionTableStorage>(),
                                _impl::StdAllocator<void>());
    return SecurityTablePtr(kModule, &m_kSecurityTable);
}
}  // namespace bnet
}   // namespace ns_bnet_Network_GetSecurityFunctions

// @f4 0x1425f4740
class bnet_Network_GetServerInfo_Main
{
public:
    virtual void Unk000();
    uint8_t unk08[0x170];
};

class bnet_Network_GetServerInfo_Interface
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Run(); // 0x10
};

class bnet_Network_GetServerInfo_Impl : public bnet_Network_GetServerInfo_Main, public bnet_Network_GetServerInfo_Interface
{
};

// Reasoned: runs the implementation (0x1a5a0) through its interface base.
struct bnet_Network_GetServerInfo_Owner
{
    void bnet_Network_GetServerInfo();

    uint8_t             unk00[0x1a5a0];
    bnet_Network_GetServerInfo_Impl* impl; // 0x1a5a0
};

void bnet_Network_GetServerInfo_Owner::bnet_Network_GetServerInfo()
{
    bnet_Network_GetServerInfo_Interface* iface = impl;
    iface->Run();
}

// @f4 0x1425f4a80
class bnet_Network_IsSystemActive_Main
{
public:
    virtual void Unk000();
    uint8_t unk08[0x170];
};

class bnet_Network_IsSystemActive_Interface
{
public:
    virtual void Run(); // 0x00
};

class bnet_Network_IsSystemActive_Impl : public bnet_Network_IsSystemActive_Main, public bnet_Network_IsSystemActive_Interface
{
};

// Reasoned: runs the implementation (0x1a5a0) through its interface base.
struct bnet_Network_IsSystemActive_Owner
{
    void bnet_Network_IsSystemActive();

    uint8_t             unk00[0x1a5a0];
    bnet_Network_IsSystemActive_Impl* impl; // 0x1a5a0
};

void bnet_Network_IsSystemActive_Owner::bnet_Network_IsSystemActive()
{
    bnet_Network_IsSystemActive_Interface* iface = impl;
    iface->Run();
}

// @f4 0x1425f5470
namespace ns_bnet_Network_OnConnectionFailure {
extern "C" void* bnet_Network_GetConnectionProvider(void* self);

extern "C" void bnet_Network_OnConnectionFailure(void* self, uint32_t a, uint32_t b)
{
    void* obj = bnet_Network_GetConnectionProvider(static_cast<uint8_t*>(self) - 8);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void(*Fn)(void*, uint32_t, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vtable[4]);
    fn(obj, a, b);
}
}   // namespace ns_bnet_Network_OnConnectionFailure

// @f4 0x1425f5500
namespace ns_bnet_Network_Pick {
void bnet_impl_Mutex_lock(void* mutex);   // bnet::_impl::Mutex::lock
void bnet_impl_Mutex_unlock(void* mutex);   // bnet::_impl::Mutex::unlock
void std_vector_clear_UniquePtr(void* list);    // std::vector<bnet::UniquePtr<bnet::Job>,...>::clear

namespace bnet
{
class Job;

// src: PDB 1.10.155
template <class T>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    UniquePtr(UniquePtr& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter)
    {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }
    ~UniquePtr() { if (m_ptr) m_deleter(m_ptr); }

    T* m_ptr;
    void (*m_deleter)(T*);
};

// bnet::UniquePtr<bnet::Job> as a returned value, named after its destructor.
class bnet_UniquePtr_bnet_Job_dtor
{
public:
    bnet_UniquePtr_bnet_Job_dtor() : m_ptr(0), m_deleter(0) {}
    bnet_UniquePtr_bnet_Job_dtor(UniquePtr<Job>& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter)
    {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }
    ~bnet_UniquePtr_bnet_Job_dtor();

    Job* m_ptr;
    void (*m_deleter)(Job*);
};
typedef bnet_UniquePtr_bnet_Job_dtor JobPtr;

// Element storage of the job queue: a standard three-pointer vector of
// UniquePtr<Job>.  // src: reasoned
template <class T>
class JobList
{
public:
    UniquePtr<T>* m_begin;
    UniquePtr<T>* m_end;
    UniquePtr<T>* m_capacity;

    size_t size() const { return (size_t)(m_end - m_begin); }
    UniquePtr<T>& operator[](size_t index) { return m_begin[index]; }
};

namespace _impl
{
class Mutex
{
public:
    unsigned char m_reserved[0x28];
};

// Holds the queue's mutex for as long as the guard lives.  // src: reasoned
class ScopedLock
{
public:
    ScopedLock(Mutex* mutex) : m_mutex(mutex) { if (m_mutex) bnet_impl_Mutex_lock(m_mutex); }
    ~ScopedLock() { if (m_mutex) bnet_impl_Mutex_unlock(m_mutex); }

private:
    Mutex* m_mutex;
};

// The job store at Network+0x450: slot 0 empties the store, slot 2 hands out
// its element vector.  // src: reasoned
class JobQueue
{
public:
    virtual void clear();
    virtual void reserved();
    virtual JobList<Job>* items();

private:
    unsigned char m_reserved[0x88];
};
} // namespace _impl

// src: PDB 1.10.155
class Network
{
public:
    virtual JobPtr Pick();

private:
    unsigned char m_reserved[0x448];
    _impl::JobQueue m_queue;
    unsigned __int64 m_next;
    _impl::Mutex m_mutex;
};

// src: PDB 1.10.155  bnet::Network::Pick
JobPtr Network::Pick()
{
    _impl::ScopedLock lock(&m_mutex);

    if (m_next >= m_queue.items()->size())
    {
        std_vector_clear_UniquePtr(m_queue.items());
        m_next = 0;
        m_queue.clear();
    }

    JobList<Job>* items = m_queue.items();
    if (items->m_begin == items->m_end)
        return JobPtr();

    return JobPtr((*items)[m_next++]);
}
} // namespace bnet
}   // namespace ns_bnet_Network_Pick

// @f4 0x1425f5a30
namespace ns_bnet_Network_PushInternalError {
struct Object
{
    uint8_t unk00[0x18];
    void* workArea;
    uint8_t unk20[0x360];
    void* lockArea;
};

void bnet_impl_Mutex_lock(void* lockArea);
void bnet_impl_Mutex_unlock(void* lockArea);
void bnet_impl_FixedVector_push_back_BNetErrorResult(void* workArea, void* arg);

struct Guard
{
    void* lockArea;

    Guard(void* lock) : lockArea(lock)
    {
        if (lockArea != 0)
            bnet_impl_Mutex_lock(lockArea);
    }

    ~Guard()
    {
        if (lockArea != 0)
            bnet_impl_Mutex_unlock(lockArea);
    }
};

void bnet_Network_PushInternalError(Object* object, void* arg)
{
    Guard guard(&object->lockArea);
    bnet_impl_FixedVector_push_back_BNetErrorResult(&object->workArea, arg);
}
}   // namespace ns_bnet_Network_PushInternalError

// @f4 0x1425f5f30
namespace ns_bnet_Network_Terminate {
struct Element
{
    uint8_t unknown000[0xd468];
    long unknownd468;
    uint8_t unknownd46c[0x124];
};

struct Object
{
    uint8_t unknown000[0x1a5a0];
    uint64_t count;
    Element* elements;
    uint8_t unknown1a5b0[0x1c];
    long unknown1a5cc;
};

void bnet_Network_Terminate(Object* object)
{
    InterlockedExchange(&object->unknown1a5cc, 1);
    for (uint64_t i = 0; i < object->count; ++i)
        InterlockedExchange(&object->elements[i].unknownd468, 1);
}
}   // namespace ns_bnet_Network_Terminate

// @f4 0x1425fae40
struct Node
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual Node* unknown010();
    virtual void unknown018();
    virtual bool unknown020();
};

struct BigObject
{
    uint8_t unknown000[0x450];
    SubObject unknown450;
};

bool bnet_Network_HasOpenJobs(BigObject* object)
{
    SubObject* sub = &object->unknown450;
    if (sub->unknown020())
    {
        Node* node = sub->unknown010();
        if (node->unknown000 == node->unknown008)
            return false;
    }
    return true;
}

// @f4 0x1425fcbc0
// Reasoned: atomically reads the flag (0x1a5cc) and returns whether it is set.
struct bnet_Network_IsTerminationRequested_Object
{
    bool bnet_Network_IsTerminationRequested();

    uint8_t       unk00[0x1a5cc];
    volatile long flag; // 0x1a5cc
};

bool bnet_Network_IsTerminationRequested_Object::bnet_Network_IsTerminationRequested()
{
    return _InterlockedOr(&flag, 0) != 0;
}

// @f4 0x142647ee0
struct SettingValueResult
{
    unsigned __int64 value;
    unsigned char flag;
    unsigned char pad[7];
};

struct SettingValueSource
{
    unsigned char pad[0x440];
    unsigned __int64 value;
    unsigned char flag;
};

struct ZeroCell
{
    volatile int value;
    int a;
    int b;
};

// src: bnet_Network_GetHttpRequestTimeout
SettingValueResult* bnet_Network_GetHttpRequestTimeout(SettingValueSource* source, SettingValueResult* result)
{
    ZeroCell cell;
    cell.value = 0;
    result->flag = source->flag;
    if (source->flag != 0)
        result->value = source->value;
    return result;
}

// @f4 0x14264bd60
uint32_t bnet_Network_IsSslCertificateIgnored(const void* self)
{
    return *(static_cast<const unsigned char*>(self) + 0x1a6d0);
}

// @f4 0x14267f4d0
struct Obj { char m_pad[1]; };
Obj* bnet_Network_GetDelayDistribution(Obj* self) { return (Obj*)(self + 0x1a810); }

// @f4 0x14267f860
uint32_t bnet_Network_IsSimulatedNetworkFailuresEnabled(const void* self)
{
    return *(static_cast<const unsigned char*>(self) + 0x1a7f8);
}

// @f4 0x1426b6520
struct Manager
{
    uint8_t unknown000[0x1a5c8];
    std::atomic<uint32_t> flag;
    uint8_t unknown1a5cc[0x8c];
    uint64_t limit;
    uint8_t unknown1a660[8];
    std::atomic<uint32_t> counter;
};

void bnet_Network_OnLoopTerminated(Manager* manager)
{
    manager->counter.fetch_add(1);
    if (manager->counter.load() >= manager->limit)
        manager->flag.store(1);
}
