// Functions of bnet/Network in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <vector>
#include <chrono>
#include <type_traits>
#include <stdint.h>
#include <thread>
#include <new>
#include <utility>
#include <string.h>
#include <algorithm>

// @f4 0x1425f12a0
namespace ns_bnet_Network_ctor {
extern const char str_One_or_more_Network_thread_creation_fail[];
extern "C" __declspec(dllimport) __int64 _Xtime_get_ticks();
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
extern const char *bnet_Network_MAX_PUMP_EXECUTION_TIME_MS_DYN_VAR_NAME;
extern void bnet_impl_Mutex_lock(void *), bnet_impl_Mutex_unlock(void *);
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char *);
extern void bnet_impl_detail_FixedString_Append_char_256_0_uint64(void *, const char *, size_t);
extern void bnet_impl_detail_FixedString_Append_char_257_0(void *, const char *);
extern void bnet_impl_FixedVector_push_back_BNetErrorResult(void *, const void *);
extern void bnet_Network_JobThread(void *);
extern void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_BaseCallback(void *), bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_BaseCallback(void *);
extern void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_Job(void *), bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job(void *);
typedef void (*SlotOperation)(void *);
extern void eh_vector_constructor_iterator(void *, size_t, int, SlotOperation, SlotOperation);
extern const void *bnet_ProducerConsumerQueue_vftable_BaseCallback[], *bnet_ProducerConsumerQueue_vftable_Job[];

extern void bnet_impl_Mutex_dtor(void *);
extern void bnet_Network_PlatformNetworkHandler_dtor(void *);
extern void bnet_Network_NetworkLoopArrayAllocator_dtor(void *);
extern void bnet_impl_Array_dtor_NetworkLoop(void *);
extern void bnet_SDKInternalErrorCB_dtor(void *);
extern void bnet_Network_ThreadContainer_dtor(void *);
extern void bnet_AcquirableFreeLessHeap_dtor(void *);
extern void std_weak_ptr_HINSTANCE_dtor(void *);
extern void bnet_impl_FixedVector_dtor_BNetErrorResult(void *);
extern void bnet_Optional_std_chrono_duration_int64_std_ratio_1_1000_1_dtor(void *);
extern void bnet_ConfigurationVariable_int_dtor(void *);

extern void bnet_IDispenser_bnet_Job_dtor(void *);
extern void bnet_IHttpConnectionProvider_dtor(void *);
extern void bnet_IJobCollection_dtor(void *);
namespace bnet {
class ConnectionInfo;
class SDKTerminatedCB;
class Job;
template <class T> class __declspec(novtable) IDispenser {
  public:
    ~IDispenser() { bnet_IDispenser_bnet_Job_dtor(this); }
    virtual T *Dispense() = 0;
};
class __declspec(novtable) IHttpConnectionProvider {
  public:
    ~IHttpConnectionProvider() { bnet_IHttpConnectionProvider_dtor(this); }
    virtual void *GetConnection() = 0;
};
class __declspec(novtable) IJobCollection {
  public:
    ~IJobCollection() { bnet_IJobCollection_dtor(this); }
    virtual void AddJob(Job *) = 0;
};

struct OptionalCount {
    size_t count;
    bool present;
    ~OptionalCount() { bnet_Optional_std_chrono_duration_int64_std_ratio_1_1000_1_dtor(this); }
};

struct FixedText {
    void *allocator;
    size_t size;
    char buffer[256];
    FixedText(const char *s) : size(0) {
        buffer[0] = 0;
        bnet_impl_detail_FixedString_Append_char_256_0_uint64(this, s, bnet_impl_StringUtil_CodePointLength_char(s));
    }
};
struct EndpointPath {
    void *allocator;
    size_t size;
    char buffer[261];
    // Q14: Bind the source pointer before clearing the destination.
    EndpointPath(const char *const &path) : size(0) {
        buffer[0] = 0;
        bnet_impl_detail_FixedString_Append_char_257_0(this, path);
    }
};
struct Error {
    size_t code;
    FixedText message;
};
struct Errors {
    void *first, *last, *limit;
    size_t count;
    char storage[0x348];
    Errors() : first(0), last(0), limit(0), count(0) {}
    ~Errors() { bnet_impl_FixedVector_dtor_BNetErrorResult(this); }
};
struct Rate {
    double seconds;
    Rate(double value) : seconds(value) {}
};
class BNetOption {
  public:
    char options[0x14];
    int m_systemActivationSettings;
    char settings[0x18];
    unsigned m_jobThreadCount;
    size_t getLoopCount() const { return m_jobThreadCount; }
    char alignMasks[4];
    char m_threadAffinities[0x108];
    char m_threadPriorities[0x88];
    int m_threadSleepTime;
    char socketOptions[0x24];
    bool m_ignoreSslCertificate;
    char platformOptions[0x2f];
    char persistentUserIdText[0x108];
    bool m_enableSimulatedNetworkFailures;
    double m_requestFailureRate, m_requestDelayRate;
    struct Bounds {
        double min, max;
        Bounds(double lo, double hi) : min(lo), max(hi) {}
    } bounds;
    OptionalCount GetHttpRequestTimeout() const;
};
struct bnet_impl_Mutex_ctor_ {
    char criticalSection[40];
    // The constructor initializes one critical section and reads no second argument.
    bnet_impl_Mutex_ctor_();
    ~bnet_impl_Mutex_ctor_() { bnet_impl_Mutex_dtor(this); }
};
struct Guard {
    bnet_impl_Mutex_ctor_ *mutex;
    Guard(bnet_impl_Mutex_ctor_ *m) : mutex(m) {
        if (mutex)
            bnet_impl_Mutex_lock(mutex);
    }
    ~Guard() {
        if (mutex)
            bnet_impl_Mutex_unlock(mutex);
    }
};
class Network;
struct SocketRuntime_bnet_Network_PlatformNetworkHandler_ctor {
    bool initialized;
    SocketRuntime_bnet_Network_PlatformNetworkHandler_ctor(const BNetOption &, const void *, Network *const &);
    ~SocketRuntime_bnet_Network_PlatformNetworkHandler_ctor() { bnet_Network_PlatformNetworkHandler_dtor(this); }
};
template <bool Jobs> struct QueueBase {
    const void *const *vtable;
    ~QueueBase();
};
template <bool Jobs> struct Queue : QueueBase<Jobs> {
    unsigned index;
    struct Buffer {
        int64_t storage[8];
    } buffers[2];
    Queue() {
        this->vtable = Jobs ? bnet_ProducerConsumerQueue_vftable_Job : bnet_ProducerConsumerQueue_vftable_BaseCallback;
        index = 0;
        eh_vector_constructor_iterator(buffers, sizeof(Buffer), 2, Jobs ? bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_Job : bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_BaseCallback,
                      Jobs ? bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job : bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_BaseCallback);
    }
    ~Queue();
};
struct LoopContext_bnet_ConnectionInfo_ctor {
    char slots[0xd028];
    LoopContext_bnet_ConnectionInfo_ctor(const void *);
    ~LoopContext_bnet_ConnectionInfo_ctor() { bnet_Network_NetworkLoopArrayAllocator_dtor(this); }
};
struct LoopContext : LoopContext_bnet_ConnectionInfo_ctor {
    int mode, threads;
    Network *jobs, *connections, *callbacks;
    LoopContext(const void *slots, const BNetOption &config, Network *network)
        : LoopContext_bnet_ConnectionInfo_ctor(slots), mode(config.m_systemActivationSettings),
          threads(config.m_threadSleepTime), jobs(network), connections(network), callbacks(network) {}
};
struct bnet_impl_Array_ctor_NetworkLoop_ {
    char state[0xd058];
    bnet_impl_Array_ctor_NetworkLoop_(size_t, const LoopContext &);
    ~bnet_impl_Array_ctor_NetworkLoop_() { bnet_impl_Array_dtor_NetworkLoop(this); }
};
class SDKInternalErrorCB {
  public:
    void *service, *deleter;
    SDKInternalErrorCB(SDKInternalErrorCB &&rhs) : service(rhs.service), deleter(rhs.deleter) {
        rhs.service = 0;
        rhs.deleter = 0;
    }
    ~SDKInternalErrorCB() { bnet_SDKInternalErrorCB_dtor(this); }
};
template <class T> struct NetworkAllocator : std::allocator<T> {
    template <class U> struct rebind {
        typedef NetworkAllocator<U> other;
    };
    void deallocate(T *p, size_t) { bnet_impl_detail_ToValue_ctor_helper(p); }
};
template <class T> struct ThreadVector {
    std::vector<T, NetworkAllocator<T>> dynamic;
    size_t count;
    T local[4];
    ~ThreadVector() {
        if (!dynamic.empty())
            dynamic.clear();
        count = 0;
    }
};
struct bnet_Network_ThreadContainer_ThreadOptions_ctor_FixedVector_ {
    ThreadVector<size_t> masks;
    ThreadVector<int> priorities;
    bnet_Network_ThreadContainer_ThreadOptions_ctor_FixedVector_(const void *, const void *);
};
struct ThreadEntry {
    char handle[0x18];
    size_t error;
};
static __forceinline const ThreadEntry *findError(const ThreadEntry *first, const ThreadEntry *last) {
    while (first != last && !first->error)
        ++first;
    return first;
}
struct ThreadRange {
    size_t count;
    ThreadEntry *entries;
    ThreadEntry *begin() const { return entries; }
    ThreadEntry *end() const { return entries + count; }
};
struct bnet_Network_ThreadContainer_ctor_ {
    char state[0x88];
    size_t count;
    ThreadEntry *entries;
    // Q14: Keep the scan and error reporting in the same scope.
    __forceinline void checkErrors(Errors &errors, bnet_impl_Mutex_ctor_ &errorsLock) const {
        const ThreadRange view = {count, entries};
        const ThreadEntry *it = findError(view.begin(), view.end());
        if (it != view.end()) {
            Error error = {it->error, str_One_or_more_Network_thread_creation_fail};
            Guard guard(&errorsLock);
            bnet_impl_FixedVector_push_back_BNetErrorResult(&errors, &error);
        }
    }
    bnet_Network_ThreadContainer_ctor_(void (*)(void *), bnet_impl_Array_ctor_NetworkLoop_ *,
                                  const bnet_Network_ThreadContainer_ThreadOptions_ctor_FixedVector_ &);
    ~bnet_Network_ThreadContainer_ctor_() { bnet_Network_ThreadContainer_dtor(this); }
};
struct AtomicCount {
    std::atomic<long> value;
    AtomicCount() : value(0) {}
    void reset() { value.store(0); }
};
struct AcquirableFreeLessHeap {
    size_t state[6];
    explicit AcquirableFreeLessHeap(size_t);
    ~AcquirableFreeLessHeap() { bnet_AcquirableFreeLessHeap_dtor(this); }
};
template <class T> struct ConfigurationVariable {
    size_t state[5];
    ConfigurationVariable(const char *, T);
    ~ConfigurationVariable() { bnet_ConfigurationVariable_int_dtor(this); }
};
struct WeakService {
    void *object, *control;
    WeakService() : object(0), control(0) {}
    ~WeakService() { std_weak_ptr_HINSTANCE_dtor(this); }
};
class Network : public IDispenser<Job>, public IHttpConnectionProvider, public IJobCollection {
    virtual Job *Dispense();
    virtual void *GetConnection();
    virtual void AddJob(Job *);
    Errors errors;
    bnet_impl_Mutex_ctor_ errorsLock;
    SocketRuntime_bnet_Network_PlatformNetworkHandler_ctor sockets;
    Queue<false> callbackQueue;
    OptionalCount configuredCount;
    Queue<true> jobQueue;
    void *currentJob;
    bnet_impl_Mutex_ctor_ jobsLock;
    LoopContext context;
    bnet_impl_Array_ctor_NetworkLoop_ loop;
    SDKInternalErrorCB service;
    SDKTerminatedCB *user;
    AtomicCount stopping, stopped;
    bnet_Network_ThreadContainer_ctor_ workers;
    AtomicCount active;
    AcquirableFreeLessHeap heap;
    ConfigurationVariable<int> maxRetries;
    Queue<false> *callbacks;
    bool enableCallbacks;
    AtomicCount pending;
    int64_t startTicks;
    EndpointPath endpoint;
    bool simulateFailures;
    Rate requestFailureRate, requestDelayRate;
    BNetOption::Bounds bounds;
    WeakService cached;
    char cachedState[0xf0];
    bnet_impl_Mutex_ctor_ cacheLock;

  public:
    Network(ConnectionInfo &&connectionInfo, const BNetOption &config, SDKInternalErrorCB &&service,
            SDKTerminatedCB *user);
};

// src: PC_PDB_2019 0x1425f12a0
Network::Network(ConnectionInfo &&connectionInfo, const BNetOption &config, SDKInternalErrorCB &&other,
                 SDKTerminatedCB *opaque)
    : sockets(config, &connectionInfo, this), configuredCount(config.GetHttpRequestTimeout()), currentJob(0),
      context(&connectionInfo, config, this), loop(config.getLoopCount(), context),
      service(static_cast<SDKInternalErrorCB &&>(other)), user(opaque),
      workers(bnet_Network_JobThread, &loop,
              bnet_Network_ThreadContainer_ThreadOptions_ctor_FixedVector_(config.m_threadAffinities, config.m_threadPriorities)),
      heap(0x300000), maxRetries(bnet_Network_MAX_PUMP_EXECUTION_TIME_MS_DYN_VAR_NAME, 10), callbacks(&callbackQueue),
      enableCallbacks(config.m_ignoreSslCertificate), startTicks(_Xtime_get_ticks()),
      endpoint(config.persistentUserIdText), simulateFailures(config.m_enableSimulatedNetworkFailures),
      requestFailureRate(config.m_requestFailureRate), requestDelayRate(config.m_requestDelayRate),
      bounds(config.bounds.min, config.bounds.max) {
    stopping.reset();
    stopped.reset();
    workers.checkErrors(errors, errorsLock);
}
}
}   // namespace ns_bnet_Network_ctor

// @f4 0x1425f38a0
namespace ns_bnet_Network_CheckSendHeartbeat {
namespace bnet
{
enum BNetError : int;

namespace _impl
{
class AsyncOperation;
template <class Operation, class Error> class Observable;

// src: Release symbol in the executable.
template <class Subject> class Observer
{
public:
    ~Observer() { Release(); }
    void Release();

private:
    std::aligned_storage<0x20, 8>::type state;
};
}

typedef _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > OperationObserver;
}

// src: Reasoned names from the session checks and periodic dispatch.
typedef std::chrono::system_clock EventClock;
typedef std::chrono::duration<double> DispatchInterval;

struct EventDispatchState
{
    DispatchInterval bnet_InternalBNet_GetHeartbeatInterval();

    std::aligned_storage<0x1b088, 8>::type connectionState;
    void* activeSession;
    std::aligned_storage<0x8c, 4>::type sessionState;
    bool enabled;
    std::aligned_storage<0x169b, 1>::type serviceState;
    EventClock::time_point lastPoll;
    std::atomic<int> sessionMode;
    std::aligned_storage<0x14, 4>::type eventState;
    const char* sessionName;
    const char* sessionNameCapacity;
    const char* sessionNameEnd;
    const char* sessionNameLimit;
    char emptySessionName;

    const char* SessionName() const
    {
        return sessionNameEnd == sessionName ? &emptySessionName : sessionName;
    }

    size_t DispatchMode() const
    {
        return 1 + static_cast<size_t>(sessionMode.load() != 0);
    }
};

extern EventDispatchState* bnet_g_bnet;

// src: Reasoned names from callback creation and the operation observer.
struct DispatchCallback
{
    std::aligned_storage<0x450, 16>::type callbackStorage;
};

struct DispatchCompletion {};

DispatchCallback* bnet_MakeCallback_lambda_9399aef1(DispatchCallback* callback, const DispatchCompletion& completion);
bnet::OperationObserver bnet_EventLog_LogHeartbeat(size_t mode, const char* sessionName, DispatchCallback* callback);

// src: Reasoned names from the dispatch timestamp.
struct EventDispatcher
{
    void bnet_Network_CheckSendHeartbeat();

    std::aligned_storage<0x1a6d8, 8>::type dispatcherState;
    EventClock::time_point lastDispatch;
};

// src: Reasoned identification from the clock and session checks.
void EventDispatcher::bnet_Network_CheckSendHeartbeat()
{
    const EventClock::time_point now = EventClock::now();
    EventDispatchState* state = bnet_g_bnet;
    if (state->enabled && state->activeSession)
    {
        if (now > lastDispatch + state->bnet_InternalBNet_GetHeartbeatInterval())
        {
            DispatchCompletion completion;
            DispatchCallback storage;
            DispatchCallback* callback = bnet_MakeCallback_lambda_9399aef1(&storage, completion);
            try
            {
                bnet_EventLog_LogHeartbeat(bnet_g_bnet->DispatchMode(), bnet_g_bnet->SessionName(), callback);
            }
            catch (...)
            {
                throw;
            }
            lastDispatch = now;
        }
        state = bnet_g_bnet;
    }
    state->lastPoll = EventClock::now();
}
}   // namespace ns_bnet_Network_CheckSendHeartbeat

// @f4 0x1425f4290
namespace ns_bnet_Network_GetConnectionProvider {
// src: reasoned names from the identifier lookup and fallback.
struct EntryIdentifier
{
    std::aligned_storage<sizeof(uint32_t), 4>::type valueStorage;
    bool present;

    ~EntryIdentifier() { present = false; }

    bool operator==(uint32_t identifier) const
    {
        return present ? *reinterpret_cast<const uint32_t*>(&valueStorage) == identifier : false;
    }
};

struct EntryPayload;

struct LookupEntry
{
    std::aligned_storage<0x178, 8>::type metadata;
    std::aligned_storage<0xD418, 8>::type payload;

    EntryIdentifier bnet_NetworkLoop_GetThreadId() const;
};

struct EntryCatalog
{
    std::aligned_storage<0x1A5A0, 8>::type catalogState;
    size_t entryCount;
    LookupEntry* entries;

    EntryPayload* bnet_Network_GetConnectionProvider(uint32_t identifier);
};

void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int level, const char* message);

extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char str_No_connection_provider_running_on_reques[];

// src: reasoned identifier lookup with first-entry fallback.
EntryPayload* EntryCatalog::bnet_Network_GetConnectionProvider(uint32_t identifier)
{
    LookupEntry* entry = entries;
    LookupEntry* end = entry + entryCount;
    for (; entry != end; ++entry) {
        if (entry->bnet_NetworkLoop_GetThreadId() == identifier) {
            return entry ? reinterpret_cast<EntryPayload*>(&entry->payload) : nullptr;
        }
    }

    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0)
        bnet_Logger_Log_bnet_BdkNetworkLogT_char(5, str_No_connection_provider_running_on_reques);

    LookupEntry* fallback = entries;
    return fallback ? reinterpret_cast<EntryPayload*>(&fallback->payload) : nullptr;
}
}   // namespace ns_bnet_Network_GetConnectionProvider

// @f4 0x1425f4ae0
namespace ns_bnet_Network_JobThread {
struct WaitObj {
    uint8_t pad0[0xd448];
    int32_t sleepMs;
};

extern "C" bool bnet_Job_Pump(WaitObj*);

extern "C" void bnet_Network_JobThread(WaitObj* self) {
    while (!bnet_Job_Pump(self)) {
        std::this_thread::sleep_for(std::chrono::milliseconds(self->sleepMs));
    }
}
}   // namespace ns_bnet_Network_JobThread

// @f4 0x1425f5090
namespace ns_bnet_Network_LogStartup {
struct Object
{
    uint8_t pad0[0x1b088];
    void*       m1b088;
    uint8_t pad1b090[0x8c];
    unsigned char m1b11c;
};

extern Object* bnet_g_bnet;

// The text the request is made from. Its destructor has nothing to do.
struct RequestText
{
    virtual ~RequestText() {}

    uint8_t data[1096];
};

RequestText bnet_MakeCallback_lambda_d7c73fab(void*);

struct Request;
void bnet_impl_Observer_Release(Request*);

// Sent as soon as it is made.
struct Request
{
    Request(int kind, const RequestText& text);
    ~Request() { bnet_impl_Observer_Release(this); }

    uint8_t data[32];
};


void bnet_Network_LogStartup()
{
    uint64_t tmp;
    if (bnet_g_bnet->m1b11c != 0 && bnet_g_bnet->m1b088 != 0)
    {
        Request(1, bnet_MakeCallback_lambda_d7c73fab(&tmp));
    }
}
}   // namespace ns_bnet_Network_LogStartup

// @f4 0x1425f5610
namespace ns_bnet_Network_Pump {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);   // the library's deallocator
extern void* (*bnet_impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

namespace bnet {

enum LoggerSeverity {
    kLoggerSeverity_Error = 4
};

class BdkMemoryLogT;

// The library's logger.
class Logger {
public:
    template <class T>
    static void Log(LoggerSeverity aeSeverity, const char* apCategory, ...);
};

}  // namespace bnet

extern void* bnet_Logger_s_logFct;          // the log sink, when one is set
extern int bnet_Logger_s_minSeverity;            // the most severe level that is logged
extern int bnet_Logger_s_maxDetail;            // the logging threshold
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];   // the library's log category

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(bnet_impl_Memory_s_allocator(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { bnet_impl_detail_ToValue_ctor_helper(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (apWhere) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { if (apWhere)
            apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail {

// Text kept in place only (no heap part).
template <class T, int N, int B1, int B2, class TAllocator>
class FixedString {
public:
    FixedString() : uiLength(0) { acBuffer[0] = 0; }
    FixedString(FixedString&& arOther) : uiLength(0) {
        acBuffer[0] = 0;
        Append(arOther.acBuffer, arOther.uiLength);
        arOther.Clear();
    }
    FixedString& operator=(const FixedString& arOther) {
        Clear();
        Append(arOther.acBuffer, arOther.uiLength);
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
    }

private:
    void Append(const T* apText, unsigned __int64 auiLength);

    unsigned __int64 uiReserved;
    unsigned __int64 uiLength;
    T acBuffer[N];
};

// Appends text, keeping what does not fit out and the terminator in place.
template <class T, int N, int B1, int B2, class TAllocator>
void FixedString<T, N, B1, B2, TAllocator>::Append(const T* apText, unsigned __int64 auiLength)
{
    if (!apText) {
        if (auiLength && bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= kLoggerSeverity_Error && bnet_Logger_s_maxDetail >= 0)
            Logger::Log<BdkMemoryLogT>(kLoggerSeverity_Error, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        return;
    }
    if (!auiLength)
        return;
    const unsigned __int64 uiFree = N - 1 - uiLength;
    const unsigned __int64 uiCopy = std::min(uiFree, auiLength);
    memcpy(acBuffer + uiLength, apText, uiCopy);
    uiLength += uiCopy;
    acBuffer[uiLength] = 0;
}

}  // namespace _detail

// A critical section.
struct Mutex {
    void lock();   // Lock
    void unlock();   // Unlock

    unsigned char acData[0x28];
};

// Holds a mutex for its lifetime.
class MutexLock {
public:
    explicit MutexLock(Mutex* apMutex) : pMutex(apMutex) {
        if (pMutex)
            pMutex->lock();
    }
    ~MutexLock() {
        if (pMutex)
            pMutex->unlock();
    }

private:
    Mutex* pMutex;
};

}  // namespace _impl

// An error code with its message.
struct BNetErrorInfo {
    BNetErrorInfo(BNetErrorInfo&& arOther) : uiCode(arOther.uiCode), kMessage(std::move(arOther.kMessage)) {}
    BNetErrorInfo& operator=(const BNetErrorInfo& arOther) {
        uiCode = arOther.uiCode;
        kMessage = arOther.kMessage;
        return *this;
    }

    unsigned __int64 uiCode;
    _impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> > kMessage;
};

}  // namespace bnet

// FixedVector<BNetErrorInfo, 1>: the heap vector, the count and one error in place.
struct ErrorQueue {
    bnet::BNetErrorInfo* begin() { return !kHeap.empty() ? &*kHeap.begin() : reinterpret_cast<bnet::BNetErrorInfo*>(acStatic); }
    bool empty() const { return uiCount == 0; }
    bnet::BNetErrorInfo* bnet_impl_FixedVector_erase_2(bnet::BNetErrorInfo* apWhere);   // erase

    std::vector<bnet::BNetErrorInfo, bnet::_impl::StdAllocator<bnet::BNetErrorInfo> > kHeap;
    unsigned __int64 uiCount;
    unsigned char acStatic[sizeof(bnet::BNetErrorInfo)];
};

// An error that may be set.
struct OptionalError {
    OptionalError& operator=(const bnet::BNetErrorInfo& arError) {
        bHasValue = true;
        kValue = arError;
        return *this;
    }

    bool bHasValue;
    bnet::BNetErrorInfo kValue;
};

// The listener told about each error.
class ErrorListener {
public:
    virtual void Reserved0();
    virtual void OnError();

    void SetError(const bnet::BNetErrorInfo& arError) { kError = arError; }

    unsigned __int64 uiReserved;
    OptionalError kError;             // 0x10
    unsigned __int64 uiLastErrorCode;           // 0x130
};

// A queued job.
class Job {
public:
    virtual void Reserved0();
    virtual void Run();
};

// A queued job with the function that disposes of it.
struct JobEntry {
    JobEntry(JobEntry&& arOther) : pJob(arOther.pJob), pDeleter(arOther.pDeleter) {
        arOther.pJob = 0;
        arOther.pDeleter = 0;
    }
    ~JobEntry() {
        if (pDeleter)
            pDeleter(pJob);
        pJob = 0;
    }
    JobEntry& operator=(JobEntry&& arOther) {
        std::swap(pDeleter, arOther.pDeleter);
        std::swap(pJob, arOther.pJob);
        if (arOther.pDeleter)
            arOther.pDeleter(arOther.pJob);
        arOther.pJob = 0;
        return *this;
    }
    Job* operator->() const { return pJob; }

    Job* pJob;
    void (*pDeleter)(Job* apJob);
};

typedef std::vector<JobEntry, bnet::_impl::StdAllocator<JobEntry> > JobList;

// Where the jobs come from.
class JobQueue {
public:
    virtual void Fill();
    virtual void Reserved1();
    virtual JobList& GetJobs();
    virtual void Reserved3();
    virtual bool IsEmpty();
};

struct TerminatedCallback;
void bnet_SDKTerminatedCB_Call(TerminatedCallback* apCallback);

// The network: errors, jobs and shutdown.
struct Network {
    void bnet_Network_Pump();
    void bnet_Network_LogStartup();   // starts the log
    void bnet_Network_CheckSendHeartbeat();   // the regular update

    unsigned char acReserved0[0x18];
    ErrorQueue kErrors;               // 0x18
    unsigned char acReserved150[0x230];
    bnet::_impl::Mutex kErrorMutex;             // 0x380
    unsigned char acReserved3a8[8];
    JobQueue kJobs;                   // 0x3b0
    unsigned char acReserved3b8[0x1a1f8];
    ErrorListener* pListener;         // 0x1a5b0
    unsigned char acReserved1a5b8[8];
    TerminatedCallback* pTerminated;  // 0x1a5c0
    std::atomic<int> kTerminated;               // 0x1a5c8
    unsigned char acReserved1a5cc[0xf4];
    int iJobTimeLimit;                          // 0x1a6c0
    unsigned char acReserved1a6c4[0x10];
    std::atomic<int> kLogStarted;               // 0x1a6d4
};

// src: reasoned name 0x1425f5610: one pump of the network: hands out queued errors, runs jobs for a while, then updates.
void Network::bnet_Network_Pump()
{
    {
        bnet::_impl::MutexLock kLock(&kErrorMutex);
        while (!kErrors.empty()) {
            bnet::BNetErrorInfo kError(std::move(*kErrors.begin()));
            kErrors.bnet_impl_FixedVector_erase_2(kErrors.begin());
            if (pListener) {
                pListener->uiLastErrorCode = kError.uiCode;
                pListener->SetError(kError);
                pListener->OnError();
            }
        }
    }
    if (kLogStarted.exchange(1) == 0)
        bnet_Network_LogStartup();
    if (!kJobs.IsEmpty()) {
        const std::chrono::system_clock::time_point kStart = std::chrono::system_clock::now();
        if (kJobs.GetJobs().empty())
            kJobs.Fill();
        JobList& kList = kJobs.GetJobs();
        while (!kList.empty()) {
            JobEntry kJob(std::move(kList.front()));
            kList.erase(kList.begin());
            kJob->Run();
            if (std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now() - kStart).count() >= iJobTimeLimit)
                break;
        }
    }
    if (kTerminated.fetch_or(0))
        bnet_SDKTerminatedCB_Call(pTerminated);
    else
        bnet_Network_CheckSendHeartbeat();
}
}   // namespace ns_bnet_Network_Pump
