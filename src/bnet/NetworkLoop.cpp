// Functions of bnet/NetworkLoop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <memory>
#include <type_traits>
#include <windows.h>
#include <vector>
#include <intrin.h>
#include <stdexcept>
#include <bitset>
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x1425f4770
namespace ns_bnet_NetworkLoop_GetSleepTime {
struct Obj {
    char m_pad_0x0[0xd448];
    int m_value;
};

int bnet_NetworkLoop_GetSleepTime(Obj* self) { return self->m_value; }
}   // namespace ns_bnet_NetworkLoop_GetSleepTime

// @f4 0x1425f4790
// src: PDB 1.10.155 0x1425f4790
struct Src { char pad[0xd588]; uint32_t value; uint8_t has; };

struct Opt { volatile uint32_t value; uint8_t has; };
Opt* bnet_NetworkLoop_GetThreadId(Src* src, Opt* out) {
    Opt tmp[2]; tmp[0].value = 0;
    out->has = src->has;
    if (src->has) out->value = src->value;
    return out;
}

// @f4 0x1425f5f80
// Reasoned: sets the busy flag at 0xd468; returns the previous value.
struct bnet_NetworkLoop_Terminate_Object
{
    long bnet_NetworkLoop_Terminate();

    uint8_t       unk0000[0xd468];
    volatile long busy; // 0xd468
};

long bnet_NetworkLoop_Terminate_Object::bnet_NetworkLoop_Terminate()
{
    return _InterlockedExchange(&busy, 1);
}

// @f4 0x142646380
namespace ns_bnet_NetworkLoop_ctor {
namespace bnet
{
namespace ta
{
struct ThreadSafe;
struct ErrorPropagation;
}

class Job
{
public:
    virtual ~Job();
private:
    unsigned char state[0x10];
};

class IJobCollection
{
public:
    virtual void CancelJobs() = 0;
};

namespace _detail
{
class Composite : public Job, public IJobCollection
{
private:
    unsigned char collectionState[0x158];
};

template <class ThreadPolicy>
class implComposite : public Composite
{
};
}

template <class ThreadPolicy>
class Composite : public _detail::implComposite<ThreadPolicy>
{
public:
    Composite();
    ~Composite();
    void CancelJobs();
};

template <class ThreadPolicy, class ErrorPolicy>
class Sequence : public Composite<ThreadPolicy>
{
};

class IHttpConnectionProvider
{
public:
    virtual void* GetConnection() = 0;
    ~IHttpConnectionProvider();
};

class ConnectionSettings;
class ConnectionSettingsTable;
const ConnectionSettings* bnet_ConnectionInfo_GetServer(const ConnectionSettingsTable* settings, int index);

struct ConnectionStorage
{
    void* first;
    void* last;
    void* limit;
    size_t count;
    unsigned char inlineStorage[0xd200];

    ConnectionStorage() : first(0), last(0), limit(0), count(0) {}
    ~ConnectionStorage();
};

// src: RTTI bnet::NetworkLoop
class NetworkLoop : public Sequence<ta::ThreadSafe, ta::ErrorPropagation>,
                    public IHttpConnectionProvider
{
public:
    NetworkLoop(const ConnectionSettingsTable& settings, uint32_t workerCount,
                const std::bitset<20>& enabled, void* context,
                void* const& onConnect, void* const& onDisconnect);
    ~NetworkLoop();
    void* GetConnection();

private:
    size_t FetchOrAdd(const ConnectionSettings* settings);

    ConnectionStorage connections;
    std::bitset<20> enabledConnections;
    size_t connectionIndices[20];
    uint32_t workerCount;
    void* context;
    void* onConnect;
    void* onDisconnect;
    struct LoopState {
        long pending;
        void* activeConnection;
        unsigned char connectionState[8];
        void* waitingConnection;
        bool stopping;
        LoopState() {
            _InterlockedExchange(&pending, 0);
            activeConnection = 0;
            waitingConnection = 0;
            stopping = false;
        }
    } loopState;
    unsigned char networkState[0xf8];
    struct StopFlag {
        unsigned char pad[4];
        bool stopped;
        StopFlag() : stopped(false) {}
        ~StopFlag();
    } stopFlag;
};

NetworkLoop::NetworkLoop(const ConnectionSettingsTable& settings, uint32_t workerCount,
                         const std::bitset<20>& enabled, void* context,
                         void* const& onConnect, void* const& onDisconnect)
    : enabledConnections(enabled), workerCount(workerCount), context(context),
      onConnect(onConnect), onDisconnect(onDisconnect)
{
    _InterlockedExchange(&loopState.pending, 0);

    size_t* connection = connectionIndices;
    size_t index = 0;
    do
    {
        if (enabled.test(index))
            *connection = FetchOrAdd(bnet_ConnectionInfo_GetServer(&settings, static_cast<int>(index)));
        else
            *connection = static_cast<size_t>(-1);
        // Q14: Advance the index before the corresponding output slot.
        ++index;
        ++connection;
    } while (index < enabled.size());
}
}
}   // namespace ns_bnet_NetworkLoop_ctor

// @f4 0x142646560
namespace ns_bnet_NetworkLoop_dtor {
// src: RTTI 0x142646560 (vtables in the code)
// The destructor of a bnet job that is also a bnet::IHttpConnectionProvider: clears its active flag, destroys its
// connection container, resets the provider interface, destroys the job queue, then runs the base destructor.

// bnet::IHttpConnectionProvider vftable
extern const void* const bnet_IHttpConnectionProvider_vftable[];
// bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> vftable
extern const void* const bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable[];

// `eh vector destructor iterator'
void eh_vector_destructor_iterator(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apDtor)(void*));
// the destructor of one queue slot
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job(void* apSlot);
// the base destructor
void bnet_detail_Composite_dtor(void* apThis);

namespace bnet {

// src: RTTI (the job base part, destroyed out of line)
struct HttpJobBase {
    ~HttpJobBase() { bnet_detail_Composite_dtor(this); }

    char unk000[0xe8];
};

// src: RTTI (bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>>, vftable only)
struct IProducerConsumerQueueJob {
    ~IProducerConsumerQueueJob() { pVftable = bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable; }

    const void* const* pVftable;   // 00
};

// One slot of the queue (0x40 bytes).
struct JobQueueSlot {
    char Storage[0x40];
};

// src: RTTI (the fixed two-slot producer/consumer job queue)
struct JobQueue : public IProducerConsumerQueueJob {
    ~JobQueue() { eh_vector_destructor_iterator(Slots, sizeof(JobQueueSlot), 2, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job); }

    void* pHead;              // 08
    JobQueueSlot Slots[2];    // 10
};

struct CompositeJobBase : public HttpJobBase, public JobQueue {
};

// src: RTTI (bnet::IHttpConnectionProvider, vftable only)
struct IHttpConnectionProvider {
    ~IHttpConnectionProvider() { pVftable = bnet_IHttpConnectionProvider_vftable; }

    const void* const* pVftable;   // 00
};

struct ConnectionListBase;
struct ConnectionList;
void std_vector_Tidy_NetworkLoop(ConnectionListBase* apList);   // the list's base destructor
void bnet_impl_FixedVector_ClearStaticBuffer_NetworkLoop(ConnectionList* apList);   // clear when empty
void std_vector_clear_NetworkLoop(ConnectionList* apList);   // clear when not empty

// src: RTTI (the list's storage, destroyed out of line)
struct ConnectionListBase {
    ~ConnectionListBase() { std_vector_Tidy_NetworkLoop(this); }

    void* pBegin;   // 00
    void* pEnd;     // 08
    void* pLast;    // 10
    void* pExtra;   // 18
};

// src: RTTI (the provider's connection list)
struct ConnectionList : public ConnectionListBase {
    ~ConnectionList()
    {
        if (pBegin == pEnd)
            bnet_impl_FixedVector_ClearStaticBuffer_NetworkLoop(this);
        else
            std_vector_clear_NetworkLoop(this);
        pExtra = 0;
    }
};

// src: RTTI (the job that provides HTTP connections)
class HttpConnectionJob : public CompositeJobBase, public IHttpConnectionProvider {
public:
    __forceinline ~HttpConnectionJob()
    {
        if (bActive)
            bActive = false;
    }

    void bnet_NetworkLoop_dtor();

    ConnectionList Connections;           // 180
    char unk1a0[0xd58c - 0x1a0];
    bool bActive;                         // d58c
};

// The destructor body (the target has no symbol of its own).
void HttpConnectionJob::bnet_NetworkLoop_dtor()
{
    this->HttpConnectionJob::~HttpConnectionJob();
}

}
}   // namespace ns_bnet_NetworkLoop_dtor

// @f4 0x142646710
extern void bnet_HttpConnection_dtor(void*);
extern void bnet_ConnectionInfo_Server_dtor(void*);
extern void FreeDefaultAlignedAllocation(void*);

struct Member_bnet_NetworkLoop_Connection_scalar_deleting_dtor {
    ~Member_bnet_NetworkLoop_Connection_scalar_deleting_dtor() { bnet_HttpConnection_dtor(this); }
};
struct Base_bnet_NetworkLoop_Connection_scalar_deleting_dtor {
    ~Base_bnet_NetworkLoop_Connection_scalar_deleting_dtor() { bnet_ConnectionInfo_Server_dtor(this); }
};
struct Object_bnet_NetworkLoop_Connection_scalar_deleting_dtor : Base_bnet_NetworkLoop_Connection_scalar_deleting_dtor {
    char pad[0xa68];
    Member_bnet_NetworkLoop_Connection_scalar_deleting_dtor member;
    ~Object_bnet_NetworkLoop_Connection_scalar_deleting_dtor() {}
};

void* bnet_NetworkLoop_Connection_scalar_deleting_dtor(Object_bnet_NetworkLoop_Connection_scalar_deleting_dtor* obj, int flags)
{
    obj->~Object_bnet_NetworkLoop_Connection_scalar_deleting_dtor();
    if (flags & 1)
        FreeDefaultAlignedAllocation(obj);
    return obj;
}

// @f4 0x142646920
struct Guard;
struct Record { unsigned __int64 field00; unsigned __int64 field08; unsigned int field10; long count; };
extern void bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(Record*,Guard*);
extern bool bnet_detail_Composite_DoIsCompleted(Record*);
extern void bnet_impl_WinSRWMutex_unlock_shared(void*);
struct Guard { void* lock; Guard(Record* object) { bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(object,this); } ~Guard() { if(lock) bnet_impl_WinSRWMutex_unlock_shared(lock); } };
bool bnet_JobProcessorCollection_DoIsCompleted(Record* object) {
 bool result;
 { Guard guard(object); result=bnet_detail_Composite_DoIsCompleted(object); }
 return result && _InterlockedOr(&object->count,0) != 0;
}

// @f4 0x142646990
namespace ns_bnet_NetworkLoop_DoPump {
extern "C"
{
    extern const char str_empty[];
    size_t bnet_impl_StringUtil_CodePointLength_char(const char* apStr);
}

namespace bnet
{
    namespace _impl
    {
        template <typename T>
        class StdAllocator
        {
        };

        namespace _detail
        {
            struct NoHeapPolicy
            {
            };

            template <typename CharT, size_t CAPACITY, int UNK1, int UNK2, typename AllocT>
            class FixedString
            {
            public:
                void Clear()
                {
                    m_length = 0;
                    m_buffer[0] = '\0';
                }

                void Assign(const CharT* apStr)
                {
                    Clear();
                    Append(apStr, bnet_impl_StringUtil_CodePointLength_char(apStr));
                }

                NoHeapPolicy m_policy;
                size_t m_length;
                CharT m_buffer[CAPACITY];

            private:
                void Append(const CharT* apStr, size_t aLen);
            };
        }
    }

    class ITimer
    {
    public:
        virtual ~ITimer();
        virtual void vfunc_08();
        virtual void vfunc_10();
        virtual void vfunc_18();
        virtual void vfunc_20();
        virtual int64_t GetTime();
    };

    struct TaskHandle
    {
        typedef void (*DeleterFn)(void*);

        void* m_pObject;
        DeleterFn m_pDeleter;

        TaskHandle(TaskHandle& arOther)
            : m_pObject(arOther.m_pObject)
            , m_pDeleter(arOther.m_pDeleter)
        {
            arOther.m_pObject = 0;
            arOther.m_pDeleter = 0;
        }

        ~TaskHandle()
        {
            if (m_pDeleter)
            {
                m_pDeleter(m_pObject);
            }
        }
    };

    class ITaskQueue
    {
    public:
        virtual TaskHandle Pop();
    };

    class ITaskDispatcher
    {
    public:
        virtual void Dispatch(TaskHandle aTask);
    };

    struct ChannelSub
    {
        uint64_t m_field00;
        uint64_t m_field08;
        uint64_t m_field10;
    };

    struct TransportChunk
    {
        uint64_t m_w0;
        uint64_t m_w1;
        uint64_t m_w2;
        uint64_t m_w3;
        uint64_t m_w4;
        uint64_t m_w5;
        uint64_t m_w6;
        uint64_t m_w7;
    };

    struct ChannelEntry
    {
        TransportChunk m_chunks[41];
        uint64_t m_tail0;
        uint64_t m_tail1;
        uint64_t m_tail2;
        uint64_t m_tail3;
        uint64_t m_tail4;
        ChannelSub m_sub;
    };

    struct ChannelVector
    {
        ChannelEntry* Begin()
        {
            return (m_pHeapBegin != m_pHeapEnd) ? m_pHeapBegin : m_inline;
        }

        ChannelEntry* End()
        {
            return (m_pHeapBegin != m_pHeapEnd) ? (m_pHeapBegin + m_count) : (m_inline + m_count);
        }

        ChannelEntry* m_pHeapBegin;
        ChannelEntry* m_pHeapEnd;
        ChannelEntry* m_pHeapCapacity;
        size_t m_count;
        ChannelEntry m_inline[20];
    };

    struct PendingStatus
    {
        uint64_t m_code;
        _impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> > m_message;
    };

    class NetworkLoop
    {
    public:
        virtual void vfunc_00();
        virtual void vfunc_08();
        virtual void DoPump();
        virtual void vfunc_18();
        virtual void vfunc_20();
        virtual bool IsRunning();
        virtual void vfunc_30();
        virtual ITimer* GetTimer();

        uint64_t m_unk08;
        uint32_t m_unk10;
        std::atomic<int32_t> m_pauseState;
        ITaskDispatcher m_dispatcher;
        uint64_t m_unk20;
        uint64_t m_unk28;
        uint64_t m_unk30;
        int64_t m_timeOffset;
        TransportChunk m_headerChunks[5];
        ChannelVector m_channels;
        TransportChunk m_tailChunks[2];
        uint64_t m_tailA;
        uint64_t m_tailB;
        uint64_t m_tailC;
        uint64_t m_tailD;
        uint64_t m_tailE;
        uint64_t m_tailF;
        ITaskQueue* m_pQueue;
        uint64_t m_statusSink;
        uint64_t m_eventSink;
        std::atomic<int32_t> m_flushFlag;
        uint32_t m_padD46C;
        PendingStatus m_pendingStatus;
    };
}

extern "C"
{
    void bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_DoPump(bnet::NetworkLoop* apLoop);
    void bnet_Job_Abort(bnet::NetworkLoop* apLoop);
    void bnet_OnInternalError_operator_call(void* apSink, bnet::PendingStatus* apStatus);
    void bnet_HttpConnection_Close(bnet::ChannelSub* apSub);
    void bnet_OnInternalTermination_operator_call(void* apEventSink);
}

void bnet::NetworkLoop::DoPump()
{
    if (m_pauseState.load() == 0)
    {
        ITimer* pTimer = GetTimer();
        int64_t timeOffset = m_timeOffset;
        if (pTimer->GetTime() + timeOffset == 0)
        {
            TaskHandle task = m_pQueue->Pop();
            if (task.m_pObject)
            {
                m_dispatcher.Dispatch(task);
            }
        }
    }

    bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_DoPump(this);

    if (m_flushFlag.load() != 0)
    {
        bnet_Job_Abort(this);
    }

    PendingStatus& rStatus = m_pendingStatus;
    if (rStatus.m_code != 0)
    {
        bnet_OnInternalError_operator_call(&m_statusSink, &rStatus);
        rStatus.m_code = 0;
        rStatus.m_message.Assign(str_empty);
    }

    if (IsRunning())
    {
        for (ChannelEntry* pIt = m_channels.Begin(), *pEnd = m_channels.End(); pIt != pEnd; ++pIt)
        {
            bnet_HttpConnection_Close(&pIt->m_sub);
        }
        bnet_OnInternalTermination_operator_call(&m_eventSink);
    }
}
}   // namespace ns_bnet_NetworkLoop_DoPump

// @f4 0x142646b50
// Does nothing (an empty override or callback).
void bnet_NetworkLoop_DoSetError()
{
}

// @f4 0x142647040
namespace ns_bnet_NetworkLoop_GetPlatformInfo {
struct Obj { char m_pad[1]; };
Obj* bnet_NetworkLoop_GetPlatformInfo(Obj* self) { return (Obj*)(self + 0xd2f4); }
}   // namespace ns_bnet_NetworkLoop_GetPlatformInfo

// @f4 0x142647080
namespace ns_bnet_NetworkLoop_GetServerInfo {
extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;

void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int level, const char* message);

namespace bnet {

struct Server {
    char data[0xa80];
};

class NetworkLoop {
public:
    virtual bool IsActive(int index);

    Server* first;              // 0x08
    Server* last;               // 0x10
    char pad18[0x28 - 0x18];
    Server inlineServer;        // 0x28
    char pad[0xd230 - 0x28 - sizeof(Server)];
    int64_t serverIndex[8];     // 0xd230

    Server* Begin() { return first == last ? &inlineServer : first; }

    Server* GetServerInfo(int index);
};

Server* NetworkLoop::GetServerInfo(int index)
{
    if (!IsActive(index)) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log_bnet_BdkNetworkLogT_char(5, "Server not activated");
        return Begin();
    }
    int64_t slot = serverIndex[index];
    Server* base = first;
    return base != last ? base + slot : &inlineServer + slot;
}
}
}   // namespace ns_bnet_NetworkLoop_GetServerInfo

// @f4 0x142647130
struct Object
{
    bool bnet_NetworkLoop_IsSystemActive(int position) const;

    uint8_t        unk00[0xd228];
    std::bitset<20> flags; // 0xd228
};

// Tests one of the object's 20 flags (throws out_of_range past the end).
bool Object::bnet_NetworkLoop_IsSystemActive(int position) const
{
    return flags.test(position);
}

// @f4 0x142647180
namespace ns_bnet_NetworkLoop_OnConnectionFailure {
namespace bnet
{
// src: reasoned names from the connection reset and setup calls.
struct ConnectionSlot;

struct HttpConnectionState
{
    void* session;
    void* connection;
    bool secure;

    void bnet_HttpConnection_Close();
    bool bnet_HttpConnection_Connect(ConnectionSlot& slot, const uint32_t* settings);
};

struct ConnectionSlot
{
    std::aligned_storage<0xa68, 8>::type connectionData;
    HttpConnectionState state;
};

struct ConnectionSlots
{
    std::vector<ConnectionSlot> heapSlots;
    size_t inlineSlotCount;
    ConnectionSlot inlineSlots[20];

    ConnectionSlot& operator[](size_t slot)
    {
        return !heapSlots.empty() ? heapSlots[slot] : inlineSlots[slot];
    }
};

// src: RTTI for NetworkLoop; reasoned name for its connection provider interface.
class NetworkLoopConnectionProvider
{
public:
    virtual bool bnet_NetworkLoop_OnConnectionFailure(void* request, int index);

private:
    ConnectionSlots slots;
    uint32_t activeSlots;
    int64_t slotIndices[20];
    std::aligned_storage<0x24, 4>::type connectionPolicy;
    uint32_t settings;
};
}

bool bnet::NetworkLoopConnectionProvider::bnet_NetworkLoop_OnConnectionFailure(void*, int index)
{
    ConnectionSlot& connection = slots[slotIndices[index]];
    HttpConnectionState& state = slots[slotIndices[index]].state;
    state.bnet_HttpConnection_Close();
    return state.bnet_HttpConnection_Connect(connection, &settings);
}
}   // namespace ns_bnet_NetworkLoop_OnConnectionFailure

// @f4 0x142647220
struct OwnedPayload
{
    void* pObject;
    void (*pDeleter)(void*);

    OwnedPayload(OwnedPayload&& arOther)
        : pObject(arOther.pObject)
        , pDeleter(arOther.pDeleter)
    {
        arOther.pObject = nullptr;
        arOther.pDeleter = nullptr;
    }

    ~OwnedPayload()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = nullptr;
    }

private:
    OwnedPayload(const OwnedPayload&);
};

void bnet_detail_Composite_Push(void* apSelf, OwnedPayload aPayload);

void bnet_NetworkLoop_Push(void* apSelf, OwnedPayload aPayload)
{
    std::atomic<int>* pState = reinterpret_cast<std::atomic<int>*>(reinterpret_cast<char*>(apSelf) - 4);
    if (pState->load() != 0)
        return;
    bnet_detail_Composite_Push(apSelf, std::move(aPayload));
}
