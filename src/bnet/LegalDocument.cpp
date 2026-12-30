// Functions of bnet/LegalDocument in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <utility>
#include <intrin.h>
#include <cstdint>
#include <vector>
#include <new>
#include <xmemory>
#include <memory>
#include <type_traits>

// @f4 0x142652be0
namespace ns_bnet_LegalDocument_dtor {
// bnet::_impl::HttpRequestSlot::~HttpRequestSlot (reasoned name: a 0x128-byte Bethesda.net record kept in the
// stride-0x128 slot ranges whose destroy loops call this; layout reasoned from this destructor): releases the two
// owned callback pointers, then frees the three bnet fixed-string buffers.

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* p);   // the Bethesda.net free function

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::FixedString, reduced): heap text once it no longer fits m_local
    template <unsigned int N>
    class FixedString
    {
    public:
        ~FixedString()
        {
            if (m_begin)
            {
                bnet_impl_detail_ToValue_ctor_helper(m_begin);
                m_begin = 0;
                m_end = 0;
                m_capacity = 0;
            }
        }

        char* m_begin;      // 00
        char* m_end;        // 08
        char* m_capacity;   // 10
        size_t m_length;    // 18
        char m_local[N];    // 20
    };

    // reasoned: a pointer released through the deleter stored next to it
    struct OwnedPointer
    {
        ~OwnedPointer()
        {
            if (m_deleter)
                m_deleter(m_pointer);
            m_pointer = 0;
        }

        void* m_pointer;              // 00
        void (*m_deleter)(void*);     // 08
    };

    class HttpRequestSlot
    {
    public:
        ~HttpRequestSlot();

        void* m_owner;                // 000
        FixedString<72> m_url;        // 008
        FixedString<32> m_method;     // 070
        FixedString<40> m_body;       // 0b0
        OwnedPointer m_request;       // 0f8
        void* m_context;              // 108
        OwnedPointer m_response;      // 110
        void* m_userData;             // 120
    };

    HttpRequestSlot::~HttpRequestSlot()
    {
    }
}
}
}   // namespace ns_bnet_LegalDocument_dtor

// @f4 0x1426bb1d0
namespace ns_bnet_LegalDocument_DownloadContent {
struct Delegate { void* pValue; void* pCallback; };
struct Event { int iCode; Delegate kDelegate; };
class EventSink { public: virtual void Process(Delegate* apDelegate); };
struct ManagerBase { char unk00[0x10]; EventSink kSink; };
struct Source { char unk00[0x120]; char kField[1]; };
extern ManagerBase* bnet_g_bnet;
Source* bnet_LegalDocument_CreateDownloader(void* a, void* b) throw();
Delegate* bnet_impl_UniquePtrFactory_Create_bnet_Job(Delegate* apDelegate, void* aValue) throw();
void bnet_AsyncOperationProxy_ctor_Observable(void* a, void* b) throw();
// src: PC_PDB_2019 0x1426bb1d0
void* bnet_LegalDocument_DownloadContent(void* a, void* b, void* c)
{
    Event e;
    e.iCode = 0;
    Source* p = bnet_LegalDocument_CreateDownloader(a, c);
    ManagerBase* m = bnet_g_bnet;
    Delegate* d = bnet_impl_UniquePtrFactory_Create_bnet_Job(&e.kDelegate, p);
    m->kSink.Process(d);
    bnet_AsyncOperationProxy_ctor_Observable(b, p ? p->kField : 0);
    return b;
}
}   // namespace ns_bnet_LegalDocument_DownloadContent

// @f4 0x1426bb2c0
namespace ns_bnet_LegalDocument_OnChunkDownloaded {
extern const unsigned __int64 bnet_FileChunk_UNKNOWN_SIZE;

namespace bnet_std
{
struct void_t
{
};
}

namespace bnet
{
// The callback passes the error on as a 64-bit value.  // src: PDB 1.10.155
enum BNetError : __int64;

struct HttpResponseInfo
{
    int m_status;
    int m_code;
    char m_serverMessage[544];
    char m_additionalInformation[544];
};

template<class T> class UniquePtr
{
public:
    UniquePtr(UniquePtr&& kOther) : pObject(kOther.pObject), pDeleter(kOther.pDeleter)
    {
        kOther.pObject = 0;
        kOther.pDeleter = 0;
    }
    ~UniquePtr()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = 0;
    }
    T* operator->() const { return pObject; }

    T* pObject;
    void (*pDeleter)(T*);
};

// Slots from the callback base vtable (slot 1 is the call entry point).
class BaseCallback
{
public:
    virtual ~BaseCallback();
    virtual void Call();
};

template<class Result, class Info> class Callback : public BaseCallback
{
public:
    unsigned __int64 m_operationId;
    bool m_dataSet;
    BNetError m_error;
    Info m_status;
};

namespace ta { struct ThreadSafe; }

template<class T> class IProducerConsumerQueue
{
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void Enqueue(T&& kItem);
};

template<class T, class Policy> class ProducerConsumerQueue : public IProducerConsumerQueue<T> {};

namespace _impl
{
template<class T> class StdAllocator
{
};

struct IPool;
struct SharedMutex;

struct PooledBuffer
{
    IPool* m_pool;
    unsigned char* m_buffer;
    unsigned __int64 m_size;
    unsigned __int64 m_allocatedSize;
    bool m_usingPool;

    void resize(unsigned __int64 uiNewSize);
};

namespace _detail
{
template<class Char, unsigned Capacity, bool Overflow, bool Terminate, class Allocator> class FixedString
{
public:
    std::vector<Char> m_dynamicBuffer;
    unsigned __int64 m_length;
    Char m_buffer[Capacity];
};
}

template<unsigned Capacity, bool Overflow, bool Terminate, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, Overflow, Terminate, Allocator>
{
};
}

class IDownloader;

struct FileChunk
{
    IDownloader* m_fileDownloader;
    _impl::SharedMutex* m_fileDownloaderMutex;
    unsigned char* m_buffer;
    unsigned __int64 m_bytesRead;
    unsigned __int64 m_bytesToRead;
    bool m_chunkRequested;

    bool IsDownloadCompleted() const
    {
        if (m_bytesToRead == bnet_FileChunk_UNKNOWN_SIZE)
            return m_bytesRead == 0;
        return m_bytesToRead == 0;
    }

    BNetError GetNextChunk(unsigned char* pucBuffer, unsigned __int64 uiSize);
};

struct LegalDocumentContent
{
    _impl::PooledBuffer m_buffer;
};

// src: PDB 1.10.155 bnet::Network: the callback queue is at 0x3b0.
class Network
{
public:
    char m_unknown000[0x3b0];
    ProducerConsumerQueue<UniquePtr<BaseCallback>, ta::ThreadSafe> callbacks;
};

// src: PDB 1.10.155 bnet::Network instance
extern Network* bnet_g_bnet;

// src: PDB 1.10.155
class LegalDocument
{
    int m_id;
    _impl::FixedString<70, 1, 1, _impl::StdAllocator<char> > m_url;
    _impl::FixedString<32, 1, 1, _impl::StdAllocator<char> > m_type;
    _impl::FixedString<40, 1, 1, _impl::StdAllocator<char> > m_name;
    UniquePtr<LegalDocumentContent> m_docContent;
    bool m_contentDownloaded;
    UniquePtr<Callback<bnet_std::void_t, HttpResponseInfo> > m_contentDownloadCB;
    unsigned __int64 m_totalBytesDownloaded;

public:
    void OnChunkDownloaded(unsigned __int64 uiOperationId, UniquePtr<FileChunk>&& chunk, BNetError error,
        HttpResponseInfo& responseInfo);
};

// src: PDB 1.10.155 0x1426bb2c0 bnet::LegalDocument::OnChunkDownloaded
void LegalDocument::OnChunkDownloaded(unsigned __int64 uiOperationId, UniquePtr<FileChunk>&& chunk,
    BNetError error, HttpResponseInfo& responseInfo)
{
    if (error == BNetError(0))
    {
        m_totalBytesDownloaded += chunk.pObject->m_bytesRead;
        if (chunk->IsDownloadCompleted())
        {
            m_docContent->m_buffer.m_buffer[m_totalBytesDownloaded] = 0;
            m_contentDownloaded = true;
            {
                UniquePtr<BaseCallback> pPosted(
                    reinterpret_cast<UniquePtr<BaseCallback>&&>(m_contentDownloadCB));
                // Q14: the queue address goes through a temporary so the null test is on the address itself.
                struct QRef { IProducerConsumerQueue<UniquePtr<BaseCallback> >* p; } q = { &bnet_g_bnet->callbacks };
                if (q.p)
                    q.p->Enqueue(static_cast<UniquePtr<BaseCallback>&&>(pPosted));
                else
                    pPosted->Call();
            }
        }
        else
        {
            m_docContent->m_buffer.resize(m_totalBytesDownloaded + 51201);
            chunk->GetNextChunk(m_docContent->m_buffer.m_buffer + m_totalBytesDownloaded, 51200);
        }
    }
    else
    {
        m_contentDownloadCB->m_error = error;
        {
            UniquePtr<BaseCallback> pPosted(
                reinterpret_cast<UniquePtr<BaseCallback>&&>(m_contentDownloadCB));
            // Q14: the queue address goes through a temporary so the null test is on the address itself.
            struct QRef { IProducerConsumerQueue<UniquePtr<BaseCallback> >* p; } q = { &bnet_g_bnet->callbacks };
            if (q.p)
                q.p->Enqueue(static_cast<UniquePtr<BaseCallback>&&>(pPosted));
            else
                pPosted->Call();
        }
    }
}
}
}   // namespace ns_bnet_LegalDocument_OnChunkDownloaded

// @f4 0x1426db120
namespace ns_bnet_LegalDocument_ctor_int {
struct FixedStringCopy {
    uint64_t align;
    uint8_t data[0x60];
    FixedStringCopy(FixedStringCopy&&);
    ~FixedStringCopy();
};

struct LocalFixedString {
    uint64_t align;
    uint8_t data[0x40];
    LocalFixedString(LocalFixedString&&);
    ~LocalFixedString();
};

namespace bnet {
namespace _impl {
template <typename T>
class StdAllocator {};

namespace _detail {
template <typename CharT, int Capacity, int A, int B, typename Alloc>
class FixedString {
public:
    uint64_t align;
    uint8_t data[0x18 + Capacity];
    FixedString(FixedString&&);
    ~FixedString();
};
} // namespace _detail
} // namespace _impl
} // namespace bnet

// src: reasoned name 0x1426db120
struct _bnet_LegalDocument_ctor_int {
    uint32_t m_unk00;
    FixedStringCopy m_str08;
    bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> > m_str70;
    LocalFixedString m_strB0;
    uint64_t m_unkF8;
    uint64_t m_unk100;
    uint8_t m_unk108;
    uint64_t m_unk110;
    uint64_t m_unk118;
    uint64_t m_unk120;

    _bnet_LegalDocument_ctor_int(
        uint32_t a1,
        FixedStringCopy&& a2,
        bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >&& a3,
        LocalFixedString&& a4);
};

_bnet_LegalDocument_ctor_int::_bnet_LegalDocument_ctor_int(
    uint32_t a1,
    FixedStringCopy&& a2,
    bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >&& a3,
    LocalFixedString&& a4)
    : m_unk00(a1)
    , m_str08(static_cast<FixedStringCopy&&>(a2))
    , m_str70(static_cast<bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >&&>(a3))
    , m_strB0(static_cast<LocalFixedString&&>(a4))
    , m_unkF8(0)
    , m_unk100(0)
    , m_unk108(0)
    , m_unk110(0)
    , m_unk118(0)
    , m_unk120(0)
{
}
}   // namespace ns_bnet_LegalDocument_ctor_int

// @f4 0x1426db1b0
namespace ns_bnet_LegalDocument_ctor {
// A record's move constructor: three strings moved through their (out-of-line) base move constructors, two owned
// buffers handed over, the rest copied. bnet's strings are thin derived types whose inline move constructor forwards
// to the base; that forwarding is what makes cl set up the destination before the source.
// src: reasoned names (Record, Moved, Buffer); the string move constructors are from
// the shared map.
namespace bnet { namespace _impl { template <class T> class StdAllocator { };
namespace _detail { template <class C, int N, int A, int B, class Alloc> class FixedString {
public: FixedString(FixedString&& other); ~FixedString(); __int64 data[0x40 / 8]; }; }
template <int N, int A, int B, class Alloc> class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public: FixedString(FixedString&& other) : _detail::FixedString<char, N, A, B, Alloc>(static_cast<_detail::FixedString<char, N, A, B, Alloc>&&>(other)) {} };
} }
struct FixedStringCopy { __int64 data[0x68 / 8]; FixedStringCopy(FixedStringCopy&& other); ~FixedStringCopy(); };
struct LocalFixedString { __int64 data[0x48 / 8]; LocalFixedString(LocalFixedString&& other); ~LocalFixedString(); };
struct Buffer { void* begin; void* end;
  Buffer(Buffer&& other) : begin(other.begin), end(other.end) { other.begin = 0; other.end = 0; } };
// A string type that moves through its base's move constructor.
template <class Base> struct Moved : Base {
  Moved(Moved&& other) : Base(static_cast<Base&&>(other)) {} };
template <class T> inline T&& LocalMove(T& v) { return static_cast<T&&>(v); }
struct Record {
  int id;
  Moved<FixedStringCopy> name;
  bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > tag;
  Moved<LocalFixedString> path;
  Buffer first;
  bool flag;
  Buffer second;
  __int64 extra;
  Record(Record&& other);
};
Record::Record(Record&& other)
  : id(other.id), name(LocalMove(other.name)), tag(LocalMove(other.tag)), path(LocalMove(other.path)),
    first(LocalMove(other.first)), flag(other.flag), second(LocalMove(other.second)), extra(other.extra)
{
}
}   // namespace ns_bnet_LegalDocument_ctor
