// src/f4staging/f4blk_142640000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <bitset>
#include <intrin.h>
#include <vector>
#include <atomic>

// @f4 0x142646000
namespace f4m_142646000 {
// std::_Uninit_move<bnet::NetworkLoop::Connection *, bnet::NetworkLoop::Connection *,
//     bnet::_impl::StdAllocator<bnet::NetworkLoop::Connection>,
//     bnet::NetworkLoop::Connection>(...)  // src: PDB 1.10.155
//
// Copies a range of Connection objects into raw storage. A Connection is a
// 0xa68-byte ConnectionInfo::Server followed by an 0x18-byte HttpConnection, and
// both members own resources, so an element is copy-constructed member by member
// and the members already standing are torn down if a later one cannot be built.
//
// Each member type is named after the constructor that builds it, so a copy of
// one member is a call to that address.

// bnet::ConnectionInfo::Server  // src: PDB 1.10.155
struct _FUN_142643f80_Server
{
    unsigned char bytes[0xa68];

    _FUN_142643f80_Server(const _FUN_142643f80_Server &);
    ~_FUN_142643f80_Server();
};

// bnet::HttpConnection  // src: PDB 1.10.155
struct _FUN_14267d190_HttpConnection
{
    unsigned char bytes[0x18];

    _FUN_14267d190_HttpConnection(const _FUN_14267d190_HttpConnection &);
    ~_FUN_14267d190_HttpConnection();
};

struct Connection
{
    _FUN_142643f80_Server server;
    _FUN_14267d190_HttpConnection http;
};

// the allocator's destroy of one element that is already built
void FUN_142646180(void *allocator, Connection *element);

Connection *FUN_142646000(Connection *first, Connection *last, Connection *dest, void *allocator)
{
    Connection *next = dest;   // first element not yet built, for the cleanup below

    try
    {
        for (; first != last; ++dest, ++first)
            ::new ((void *)dest) Connection(*first);
    }
    catch (...)
    {
        for (; next != dest; ++next)
            FUN_142646180(allocator, next);
        throw;
    }

    return dest;
}
}   // namespace f4m_142646000

// @f4 0x142646080
namespace f4m_142646080 {
// FUN_142646080: passes its four arguments on to FUN_142646000 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142646080 {
};

void FUN_142646000(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142646080 a_tag);

void FUN_142646080(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142646080 tag;
    FUN_142646000(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142646080

// @f4 0x1426460c0
namespace f4m_1426460c0 {
struct _FUN_142643f80 {
    _FUN_142643f80(const _FUN_142643f80& other);
    ~_FUN_142643f80();
    uint8_t data[0xa68];
};

struct _FUN_14267d190 {
    _FUN_14267d190(const _FUN_14267d190& other);
    uint8_t data[8];
};

struct CompositeRecord {
    _FUN_142643f80 head;
    _FUN_14267d190 tail;
};

// src: reasoned name 0x1426460c0
void ConstructCompositeRecord(void* /*allocator*/, CompositeRecord* dst, const CompositeRecord& src) {
    new (dst) CompositeRecord(src);
}
}   // namespace f4m_1426460c0

// @f4 0x142646120
namespace f4m_142646120 {
class Base_FUN_142643f80
{
public:
    Base_FUN_142643f80(const Base_FUN_142643f80& other);
    ~Base_FUN_142643f80();
    char data[0xa68];
};

class Member_FUN_14267d190
{
public:
    Member_FUN_14267d190(const Member_FUN_14267d190& other);
    char data[0x20];
};

class Object_1426477e0 : public Base_FUN_142643f80
{
public:
    Object_1426477e0(const Object_1426477e0& other) : Base_FUN_142643f80(other), member(other.member) {}
    Member_FUN_14267d190 member;    // 0xa68
};

void FUN_142646120(void* unused, Object_1426477e0* dest, const Object_1426477e0& source)
{
    ::new ((void*)dest) Object_1426477e0(source);
}
}   // namespace f4m_142646120

// @f4 0x142646180
namespace f4m_142646180 {
// Destroys a NetworkLoop::Connection; the server part is a member at offset 0.

void FUN_14267d1d0(void* self);
void FUN_1425f24f0(void* self);

namespace bnet
{
namespace ConnectionInfo
{
class Server
{
public:
    ~Server()
    {
        FUN_1425f24f0(this);
    }
};
}

class HttpConnection
{
public:
    ~HttpConnection()
    {
        FUN_14267d1d0(this);
    }
};

namespace NetworkLoop
{
struct Connection
{
    ConnectionInfo::Server server;
    uint8_t unk_0000[0xa67];
    HttpConnection httpConnection;
};
}
}

void FUN_142646180(void* self, bnet::NetworkLoop::Connection* connection)
{
    if (connection)
        connection->~Connection();
}
}   // namespace f4m_142646180

// @f4 0x1426461c0
namespace f4m_1426461c0 {
extern void FUN_14267d1d0(void*);
extern void FUN_1425f24f0(void*);

struct SubObject
{
    ~SubObject() { FUN_14267d1d0(this); }
};

struct BaseObject
{
    ~BaseObject() { FUN_1425f24f0(this); }
};

struct Object : BaseObject
{
    uint8_t pad0[0xa68];
    SubObject sub;
    ~Object() { }
};

void FUN_1426461c0(void* apFirst, Object* apObject)
{
    if (apObject == 0)
        return;
    apObject->~Object();
}
}   // namespace f4m_1426461c0

// @f4 0x1426462f0
namespace f4m_1426462f0 {
namespace bnet
{
    // First member (0xA68 bytes), moved by its own move constructor.
    struct Payload_1426462f0
    {
        Payload_1426462f0(Payload_1426462f0&& arOther) { FUN_142643f80(this, &arOther); }
        ~Payload_1426462f0();

        static Payload_1426462f0* FUN_142643f80(Payload_1426462f0* apThis, Payload_1426462f0* apOther);

        char m_data[0xA68];
    };

    // Second member: an owned buffer {begin, end, flag} whose move leaves the source empty.
    namespace FUN_14267d190
    {
        struct OwnedBuffer
        {
            OwnedBuffer(OwnedBuffer&& arOther);
            ~OwnedBuffer();

            void* m_begin;      // 00
            void* m_end;        // 08
            bool m_owned;       // 10
        };
    }
    typedef FUN_14267d190::OwnedBuffer OwnedBuffer_1426462f0;

    // src: reasoned name (unknown bnet record: move constructor of its two members)
    struct Record_1426462f0
    {
        Record_1426462f0(Record_1426462f0&& arOther);

        Payload_1426462f0 m_payload;        // 000
        OwnedBuffer_1426462f0 m_buffer;     // A68
    };

    Record_1426462f0::Record_1426462f0(Record_1426462f0&& arOther)
        : m_payload(static_cast<Payload_1426462f0&&>(arOther.m_payload)),
          m_buffer(static_cast<OwnedBuffer_1426462f0&&>(arOther.m_buffer))
    {
    }
}
}   // namespace f4m_1426462f0

// @f4 0x142646340
namespace f4m_142646340 {
unsigned char* InitializeFields0And8And10_14267d1c0(unsigned char* p);

struct Base_FUN_142644040
{
    Base_FUN_142644040();
    ~Base_FUN_142644040();
    char pad[0xa68];
};

struct Derived_FUN_142646340 : Base_FUN_142644040
{
    Derived_FUN_142646340();
    unsigned char fields[0x20];
};

Derived_FUN_142646340::Derived_FUN_142646340()
{
    InitializeFields0And8And10_14267d1c0(fields);
}
}   // namespace f4m_142646340

// @f4 0x142646380
namespace f4m_142646380 {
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
const ConnectionSettings* FUN_1426454e0(const ConnectionSettingsTable* settings, int index);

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
    size_t FUN_142646db0(const ConnectionSettings* settings);

    ConnectionStorage connections;
    std::bitset<20> enabledConnections;
    size_t connectionIndices[20];
    uint32_t workerCount;
    void* context;
    void* onConnect;
    void* onDisconnect;
    // LoopState and StopFlag names/grouping are inferred from the constructor cleanup; bnet::NetworkLoop layout is not in the PDB.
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
            *connection = FUN_142646db0(FUN_1426454e0(&settings, static_cast<int>(index)));
        else
            *connection = static_cast<size_t>(-1);
        // Q14: Advance the index before the corresponding output slot.
        ++index;
        ++connection;
    } while (index < enabled.size());
}
}
}   // namespace f4m_142646380

// @f4 0x1426464e0
namespace f4m_1426464e0 {
struct CompositeEntryStorage;
void FUN_142647590(CompositeEntryStorage*);
struct CompositeEntryStorage {
    void* begin;
    void* end;
    void* capacityEnd;
    ~CompositeEntryStorage() { FUN_142647590(this); }
};

struct CompositeEntryList {
    CompositeEntryStorage heap;
    size_t inlineSize;
    ~CompositeEntryList();
};
void FUN_142646790(CompositeEntryList*);
void FUN_142647770(CompositeEntryList*);

// src: reasoned from inline and heap element destruction followed by storage release
CompositeEntryList::~CompositeEntryList() {
    if (heap.begin == heap.end)
        FUN_142646790(this);
    else
        FUN_142647770(this);
    inlineSize = 0;
}
}   // namespace f4m_1426464e0

// @f4 0x142646520
namespace f4m_142646520 {
void FUN_142647590();

void FUN_142646520(void)
{
    FUN_142647590();
    return;
}
}   // namespace f4m_142646520

// @f4 0x142646530
namespace f4m_142646530 {
void FUN_14267d1d0(void*);
void FUN_1425f24f0(void*);

struct Base
{
    ~Base()
    {
        FUN_1425f24f0(this);
    }
};

struct Member
{
    ~Member()
    {
        FUN_14267d1d0(this);
    }
};

struct Connection
{
    Base base;
    unsigned char pad[0xa67];
    Member fieldA68;

    ~Connection()
    {
    }
};

void FUN_142646530(Connection* connection)
{
    connection->~Connection();
}
}   // namespace f4m_142646530

// @f4 0x142646560
namespace f4m_142646560 {
// src: RTTI 0x142646560 (vtables in the code)
// The destructor of a bnet job that is also a bnet::IHttpConnectionProvider: clears its active flag, destroys its
// connection container, resets the provider interface, destroys the job queue, then runs the base destructor.

// bnet::IHttpConnectionProvider vftable
extern const void* const DAT_14304cb18[];
// bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> vftable
extern const void* const DAT_143043068[];

// `eh vector destructor iterator'
void FUN_1429372a8(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apDtor)(void*));
// the destructor of one queue slot
void FUN_1425afd50(void* apSlot);
// the base destructor
void FUN_1425ec3a0(void* apThis);

namespace bnet {

// src: RTTI (the job base part, destroyed out of line)
struct HttpJobBase {
    ~HttpJobBase() { FUN_1425ec3a0(this); }

    char unk000[0xe8];
};

// src: RTTI (bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>>, vftable only)
struct IProducerConsumerQueueJob {
    ~IProducerConsumerQueueJob() { pVftable = DAT_143043068; }

    const void* const* pVftable;   // 00
};

// One slot of the queue (0x40 bytes).
struct JobQueueSlot {
    char Storage[0x40];
};

// src: RTTI (the fixed two-slot producer/consumer job queue)
struct JobQueue : public IProducerConsumerQueueJob {
    ~JobQueue() { FUN_1429372a8(Slots, sizeof(JobQueueSlot), 2, FUN_1425afd50); }

    void* pHead;              // 08
    JobQueueSlot Slots[2];    // 10
};

struct CompositeJobBase : public HttpJobBase, public JobQueue {
};

// src: RTTI (bnet::IHttpConnectionProvider, vftable only)
struct IHttpConnectionProvider {
    ~IHttpConnectionProvider() { pVftable = DAT_14304cb18; }

    const void* const* pVftable;   // 00
};

struct ConnectionListBase;
struct ConnectionList;
void FUN_142647590(ConnectionListBase* apList);   // the list's base destructor
void FUN_142646790(ConnectionList* apList);   // clear when empty
void FUN_142647770(ConnectionList* apList);   // clear when not empty

// src: RTTI (the list's storage, destroyed out of line)
struct ConnectionListBase {
    ~ConnectionListBase() { FUN_142647590(this); }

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
            FUN_142646790(this);
        else
            FUN_142647770(this);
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

    void FUN_142646560();

    ConnectionList Connections;           // 180
    char unk1a0[0xd58c - 0x1a0];
    bool bActive;                         // d58c
};

// The destructor body (the target has no symbol of its own).
void HttpConnectionJob::FUN_142646560()
{
    this->HttpConnectionJob::~HttpConnectionJob();
}

}
}   // namespace f4m_142646560

// @f4 0x142646610
namespace f4m_142646610 {
struct FUN_142646610;
void FUN_1425f35b0(FUN_142646610* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_142646610
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_142646610();
};

FUN_142646610::FUN_142646610() :
	bFlag(false)
{
	FUN_1425f35b0(this);
}
}   // namespace f4m_142646610

// @f4 0x142646640
namespace f4m_142646640 {
struct FUN_142646640;
void FUN_1425f35b0(FUN_142646640* apThis);

struct Ptr
{
	void* p;
	Ptr() : p(0) {}
};

struct FUN_142646640
{
	char pad00[8];
	Ptr kData;
	bool bFlag;
	FUN_142646640();
};

FUN_142646640::FUN_142646640() :
	bFlag(false)
{
	FUN_1425f35b0(this);
}
}   // namespace f4m_142646640

// @f4 0x1426466b0
namespace f4m_1426466b0 {
struct BnetBuffer_1426466b0;
void FUN_142594590(BnetBuffer_1426466b0* self, const char* data, size_t size);
struct BnetBuffer_1426466b0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_1426466b0& Append(const BnetBuffer_1426466b0& o);
};
BnetBuffer_1426466b0& BnetBuffer_1426466b0::Append(const BnetBuffer_1426466b0& o) { size_t n = o.size; FUN_142594590(this, o.Data(), n); return *this; }
}   // namespace f4m_1426466b0

// @f4 0x1426466e0
namespace f4m_1426466e0 {
void FUN_142594520(void* apThis);

void* FUN_1426466e0(void* apThis)
{
	FUN_142594520(apThis);
	return apThis;
}
}   // namespace f4m_1426466e0

// @f4 0x142646710
namespace f4m_142646710 {
extern void FUN_14267d1d0(void*);
extern void FUN_1425f24f0(void*);
extern void FreeDefaultAlignedAllocation(void*);

struct Member_FUN_142646710 {
    ~Member_FUN_142646710() { FUN_14267d1d0(this); }
};
struct Base_FUN_142646710 {
    ~Base_FUN_142646710() { FUN_1425f24f0(this); }
};
struct Object_FUN_142646710 : Base_FUN_142646710 {
    char pad[0xa68];
    Member_FUN_142646710 member;
    ~Object_FUN_142646710() {}
};

void* FUN_142646710(Object_FUN_142646710* obj, int flags)
{
    obj->~Object_FUN_142646710();
    if (flags & 1)
        FreeDefaultAlignedAllocation(obj);
    return obj;
}
}   // namespace f4m_142646710

// @f4 0x142646760
namespace f4m_142646760 {
void FUN_142646560(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142646760(void* apArg1, int apArg2)
{
    FUN_142646560(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142646760

// @f4 0x142646790
namespace f4m_142646790 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

struct FixedString256
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[256];
};

struct FixedString260
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[260];
};

struct FixedString2048
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[2048];
};
}

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

struct ConnectionList
{
    void* m_first;
    void* m_last;
    void* m_end;

    void FUN_14267d1d0();

    ~ConnectionList() { FUN_14267d1d0(); }
};

struct ConnectionServer
{
    bnet::FixedString256 m_first;
    bnet::FixedString260 m_second;
    bnet::FixedString2048 m_third;
};

struct Connection
{
    ConnectionServer m_server;
    ConnectionList m_list;
};

typedef std::vector<Connection, bnet::_impl::StdAllocator<Connection> > ConnectionVec;

struct ConnectionVector : ConnectionVec
{
    unsigned __int64 m_size;
    unsigned char m_buffer[53760];

    void FUN_142646790();
};

void ConnectionVector::FUN_142646790()
{
    for (size_t i = 0; i < m_size; ++i)
        ((Connection*)m_buffer)[i].~Connection();
}
}   // namespace f4m_142646790

// @f4 0x142646870
namespace f4m_142646870 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_142646870 {
    uint8_t raw[0xa80];
};

struct DynArray_142646870;
extern void FUN_1426473e0(DynArray_142646870* self, size_t count);
extern void FUN_142647a00(DynArray_142646870* self, const Elem_142646870& val);
extern void FUN_142646790(DynArray_142646870* self);

struct DynArray_142646870 {
    Elem_142646870* m_first;
    Elem_142646870* m_last;
    Elem_142646870* m_end;
    size_t m_inlineSize;
    Elem_142646870 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_142646870::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x18618618618618ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426473e0(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_142647a00(this, m_inlineBuf[i]);
    }
    FUN_142646790(this);
}
}   // namespace f4m_142646870

// @f4 0x142646920
namespace f4m_142646920 {
struct Guard;
struct Record { unsigned __int64 field00; unsigned __int64 field08; unsigned int field10; long count; };
extern void FUN_1425faf10(Record*,Guard*);
extern bool FUN_1425ecc30(Record*);
extern void FUN_142649b60(void*);
struct Guard { void* lock; Guard(Record* object) { FUN_1425faf10(object,this); } ~Guard() { if(lock) FUN_142649b60(lock); } };
bool FUN_1425fac00(Record* object) {
 bool result;
 { Guard guard(object); result=FUN_1425ecc30(object); }
 return result && _InterlockedOr(&object->count,0) != 0;
}
}   // namespace f4m_142646920

// @f4 0x142646990
namespace f4m_142646990 {
extern "C"
{
    extern const char DAT_142c4bb83[];
    size_t FUN_14259b740(const char* apStr);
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
                    Append(apStr, FUN_14259b740(apStr));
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
        virtual void FUN_142646990();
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
    void FUN_1426175e0(bnet::NetworkLoop* apLoop);
    void FUN_1426427e0(bnet::NetworkLoop* apLoop);
    void FUN_142645d70(void* apSink, bnet::PendingStatus* apStatus);
    void FUN_14267d240(bnet::ChannelSub* apSub);
    void FUN_1426b64d0(void* apEventSink);
}

void bnet::NetworkLoop::FUN_142646990()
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

    FUN_1426175e0(this);

    if (m_flushFlag.load() != 0)
    {
        FUN_1426427e0(this);
    }

    PendingStatus& rStatus = m_pendingStatus;
    if (rStatus.m_code != 0)
    {
        FUN_142645d70(&m_statusSink, &rStatus);
        rStatus.m_code = 0;
        rStatus.m_message.Assign(DAT_142c4bb83);
    }

    if (IsRunning())
    {
        for (ChannelEntry* pIt = m_channels.Begin(), *pEnd = m_channels.End(); pIt != pEnd; ++pIt)
        {
            FUN_14267d240(&pIt->m_sub);
        }
        FUN_1426b64d0(&m_eventSink);
    }
}
}   // namespace f4m_142646990

// @f4 0x142646b50
namespace f4m_142646b50 {
// Does nothing (an empty override or callback).
void FUN_142646b50()
{
}
}   // namespace f4m_142646b50
