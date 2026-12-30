// Functions of bnet/NetworkLoop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <utility>
#include <cstdint>

// @f4 0x142646b60
namespace ns_bnet_NetworkLoop_DoStart {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
extern void *bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity, bnet_Logger_s_maxDetail;
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int, const char *, ...);
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char *);
extern size_t bnet_impl_StringUtil_CodePointLength_wchar_t(const wchar_t *);

namespace bnet {
template <class T> class HeapAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef HeapAllocator<U> other;
  };
  HeapAllocator() {}
  template <class U> HeapAllocator(const HeapAllocator<U> &) {}
  T *allocate(size_t count);
  void deallocate(T *memory, size_t) { bnet_impl_detail_ToValue_ctor_helper(memory); }
};

struct FixedString;
extern void bnet_impl_detail_FixedString_Append_256_uint64(FixedString *, const char *, size_t);
extern void bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_Set_uint64(FixedString *, const wchar_t *, size_t);
// The storage of an empty string.
struct StringStorage {
  std::vector<char, HeapAllocator<char>> heap;
  size_t length;
  char buffer[256];

  StringStorage() : length(0) {
    buffer[0] = 0;
    heap.clear();
  }
};
struct FixedString : StringStorage {
  const char *data() const { return heap.capacity() ? heap.data() : buffer; }
  FixedString() {}
  void append(const char *text) {
    bnet_impl_detail_FixedString_Append_256_uint64(this, text, bnet_impl_StringUtil_CodePointLength_char(text));
  }
  FixedString(const wchar_t *text) {
    bnet_impl_FixedString_256_1_1_bnet_impl_StdAllocator_char_Set_uint64(this, text, bnet_impl_StringUtil_CodePointLength_wchar_t(text) + 1);
  }
  void append(const FixedString &text) {
    bnet_impl_detail_FixedString_Append_256_uint64(this, text.data(), text.length);
  }
};
struct StatusMessage {
  size_t capacity, length;
  char buffer[256];
  void assign(const char *text);
};
extern void bnet_impl_detail_FixedString_Append_char_256_0_uint64(StatusMessage *, const char *, size_t);
__forceinline void StatusMessage::assign(const char *text) {
  length = 0;
  buffer[0] = 0;
  if (!text) {
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
      bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
    return;
  }
  bnet_impl_detail_FixedString_Append_char_256_0_uint64(this, text, bnet_impl_StringUtil_CodePointLength_char(text));
}
struct EndpointConfig;
struct HttpConnection {
  void *session;
  void *handle;
  unsigned char secure;
  uint64_t Connect(const EndpointConfig &, unsigned *);
};
struct EndpointConfig {
  std::vector<wchar_t, HeapAllocator<wchar_t>> heap;
  size_t length;
  wchar_t name[256];
  char connectionData[0x20];
  unsigned short port;
  unsigned char secure;
  int state;
  const wchar_t *address() const {
    return heap.capacity() > 0 ? heap.data() : name;
  }
};
struct Endpoint {
  EndpointConfig config;
  char requestData[0xa68 - 0x248];
  HttpConnection connection;
};
struct EndpointCollection {
  std::vector<Endpoint, HeapAllocator<Endpoint>> endpoints;
  size_t count;
  Endpoint local[20];
  Endpoint *begin() { return !endpoints.empty() ? endpoints.data() : local; }
  Endpoint *end() {
    return !endpoints.empty() ? endpoints.data() + count : local + count;
  }
};
struct ConnectionJob {
  virtual ~ConnectionJob();
  virtual void start();
  virtual void cancel();
  virtual void update();
  virtual void report(uint64_t);
  char jobState[0x178];
  EndpointCollection connections;
  char service[0xd46c - 0x1a0 - 20 * 0xa80];
  unsigned options;
  uint64_t lastError;
  StatusMessage message;
};
extern void bnet_Job_DoStart(ConnectionJob *);

} // namespace bnet
void bnet_NetworkLoop_DoStart(bnet::ConnectionJob *job) {
  using namespace bnet;
  bnet_Job_DoStart(job);
  for (Endpoint *p = job->connections.begin(), *end = job->connections.end();
       p != end; ++p) {
    if (p->config.state != 0)
      continue;
    uint64_t error = p->connection.Connect(p->config, &job->options);
    if (error) {
      job->report(error);
      FixedString message;
      message.append("Could not connect to ");
      message.append(FixedString(p->config.address()));
      const char *text = message.data();
      job->lastError = error;
      job->message.assign(text);
    }
  }
}
}   // namespace ns_bnet_NetworkLoop_DoStart

// @f4 0x142646db0
namespace ns_bnet_NetworkLoop_FetchOrAdd {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);   // the library's deallocator
extern void* (*bnet_impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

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
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

typedef std::vector<char, bnet::_impl::StdAllocator<char> > CharVector;

// A FixedString: the heap vector, the length and the characters in place.
template <unsigned N>
struct Text {
    CharVector kHeap;
    unsigned __int64 uiLength;
    char acBuffer[N];
};

// The map's IdentityRecord (0xa68 bytes): its strings; the copy constructor is out of line.
struct LocalIdentityRecord {
    LocalIdentityRecord(const LocalIdentityRecord& arOther);

    Text<0x100> kFirst;    // 0x000
    Text<0x100> kSecond;   // 0x120
    unsigned __int64 uiValue;        // 0x240
    Text<0x800> kThird;    // 0x248
};

unsigned char* InitializeFields0And8And10(unsigned char* apFields);   // the map's name for the extra part's constructor
void bnet_HttpConnection_dtor(unsigned char* apFields);                                      // its destructor

// The extra part of an entry: three fields, built and released out of line.
struct EntryExtra {
    EntryExtra() { InitializeFields0And8And10(reinterpret_cast<unsigned char*>(this)); }
    ~EntryExtra() { bnet_HttpConnection_dtor(reinterpret_cast<unsigned char*>(this)); }

    void* apFields[3];
};

// One 0xa80-byte entry: the identity and its extra part.
struct IdentityEntry {
    explicit IdentityEntry(const LocalIdentityRecord& arRecord) : kRecord(arRecord) {}

    LocalIdentityRecord kRecord;   // 0x000
    EntryExtra kExtra;        // 0xa68
};

bool bnet_ConnectionInfo_Server_operator_eq(const IdentityEntry* apEntry, const LocalIdentityRecord& arRecord);   // whether the entry is the identity

// A FixedVector of entries: the heap vector, the count and the entries in place.
struct EntryVector {
    IdentityEntry& operator[](unsigned __int64 auiIndex) { return !kHeap.empty() ? kHeap[auiIndex] : acStatic[auiIndex]; }
    unsigned __int64 size() const { return uiCount; }
    void bnet_impl_FixedVector_push_back_NetworkLoop(const IdentityEntry& arEntry);   // push_back

    std::vector<IdentityEntry, bnet::_impl::StdAllocator<IdentityEntry> > kHeap;
    unsigned __int64 uiCount;
    IdentityEntry acStatic[1];
};

// The owner of the identity list.
struct IdentityList {
    unsigned __int64 bnet_NetworkLoop_FetchOrAdd(const LocalIdentityRecord& arRecord);

    unsigned char acHeader[0x180];
    EntryVector kEntries;   // 0x180
};

// src: reasoned name 0x142646db0: the index of the entry for an identity, added at the end when it is new.
unsigned __int64 IdentityList::bnet_NetworkLoop_FetchOrAdd(const LocalIdentityRecord& arRecord) {
    for (unsigned __int64 i = 0; i < kEntries.size(); ++i) {
        if (bnet_ConnectionInfo_Server_operator_eq(&kEntries[i], arRecord))
            return i;
    }
    kEntries.bnet_impl_FixedVector_push_back_NetworkLoop(IdentityEntry(arRecord));
    return kEntries.size() - 1;
}
}   // namespace ns_bnet_NetworkLoop_FetchOrAdd

// @f4 0x142646f20
namespace ns_bnet_NetworkLoop_GetConnection {
struct ConnectionItem
{
    uint8_t unk00[0xa68];
    void* target;
    uint8_t unkA70[0x10];
};

struct LookupResult
{
    uint32_t id;
    uint8_t flag;
};

struct ConnectionHolder
{
    virtual bool unk00(int index) = 0;
    ConnectionItem* begin;
    ConnectionItem* end;
    uint64_t unk18;
    uint64_t unk20;
    ConnectionItem inlineElements[1];
    uint8_t unkAA8[0xc788];
    uint64_t indexArray[1];
};

extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;

extern "C" LookupResult* bnet_NetworkLoop_GetThreadId(void* context, uint64_t* out);
extern "C" void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int level, const char* message);

static inline void logWarning(const char* message)
{
    if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0)
        bnet_Logger_Log_bnet_BdkNetworkLogT_char(5, message);
}

static inline ConnectionItem* findItem(ConnectionHolder* holder, uint64_t itemIndex)
{
    if (holder->begin != holder->end)
        return holder->begin + itemIndex;
    return holder->inlineElements + itemIndex;
}

void* bnet_NetworkLoop_GetConnection(ConnectionHolder* holder, uint32_t checkId, int index)
{
    uint8_t local[8];
    LookupResult* info = bnet_NetworkLoop_GetThreadId((uint8_t*)holder - 0x178, (uint64_t*)local);

    bool bad = true;
    if (info->flag)
        bad = (checkId != info->id);
    if (bad)
        logWarning("Getting connection from another thread");

    if (!holder->unk00(index))
    {
        logWarning("Server not activated");
        return &findItem(holder, 0)->target;
    }
    else
    {
        uint64_t itemIndex = holder->indexArray[index];
        return &findItem(holder, itemIndex)->target;
    }
}
}   // namespace ns_bnet_NetworkLoop_GetConnection
