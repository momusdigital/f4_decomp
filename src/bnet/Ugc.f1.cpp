// Functions of bnet/Ugc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x1425e2f70
namespace ns_bnet_Ugc_DownloadContent {
// src: bnet::_impl::Memory::s_allocator symbol at 0x1465a34b8
namespace bnet {
class Allocator
{
public:
    void* (*allocate)(size_t size);
    void (*deallocate)(void* address);
};

namespace _impl {
class Memory
{
    static Allocator s_allocator;

public:
    static void* Allocate(size_t size) { return s_allocator.allocate(size); }
};
}
}

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* address);
extern unsigned char bnet_Ugc_DownloadContent_data;

// src: ??0Handle@@QEAA@PEAUSource@@@Z symbol at 0x1425ada70
struct Source;
class Handle
{
    Source* source;
    uint64_t status;
    void* subscription;

public:
    Handle() : source(0), status(0x7000000000069ULL), subscription(0) {}
    Handle(Source* source);
    ~Handle();
};

// src: ??0BnetRecordEntry@@QEAA@PEBDII@Z symbol at 0x1425e28a0, FixedString cleanup at 0x1425e29f0
template <size_t Capacity>
struct RecordString
{
    char* allocation;
    char* end;
    size_t capacity;
    size_t inlineLength;
    char inlineText[Capacity];

    ~RecordString() throw() // Q14: non-throwing dtor avoids an extra unwind state for Handle
    {
        if (allocation) {
            bnet_impl_detail_ToValue_ctor_helper(allocation);
            allocation = 0;
            end = 0;
            capacity = 0;
        }
    }
};

class BnetRecordEntry
{
    RecordString<16> recordId;
    RecordString<32> version;
    RecordString<16> filename;
    unsigned int fileType;
    unsigned int fileIndex;

public:
    BnetRecordEntry(const char* name, unsigned int type, unsigned int index);
};

// src: RTTI for bnet::DownloadFlow (0x1438b7898) and bnet::Network (0x1438b66b0)
namespace bnet {
class bnet_DownloadFlow_ctor_;
typedef bnet_DownloadFlow_ctor_ DownloadFlow;
}

struct Source
{
    void* listeners;
};

struct Session;
struct DownloadCallback;

class JobDispenser
{
public:
    virtual void Pick() = 0;
};

class HttpConnectionProvider
{
public:
    virtual void Connect() = 0;
};

struct CallbackQueue
{
    void* storage;
};

struct DownloadContext
{
};

class JobPtr
{
    bnet::DownloadFlow* object;
    void (*deleter)(bnet::DownloadFlow*);

public:
    JobPtr(const JobPtr& other);
    ~JobPtr();
};

JobPtr bnet_impl_UniquePtrFactory_Create_bnet_Job(bnet::DownloadFlow* flow);

class IJobCollection
{
public:
    virtual void AddJob(JobPtr job) = 0;
};

struct Network;
extern Network* bnet_g_bnet;

struct Network : JobDispenser, HttpConnectionProvider, IJobCollection
{
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    CallbackQueue callbacks;

    static Network& Get() { return *bnet_g_bnet; }
    virtual void AddJob(JobPtr job);
};

namespace bnet {
struct DownloadFlowState
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
};

class bnet_DownloadFlow_ctor_ : public DownloadFlowState, public Source
{
public:
    bnet_DownloadFlow_ctor_(const DownloadContext* context, unsigned char* allocator,
        HttpConnectionProvider* provider, const Session& session, const BnetRecordEntry& record,
        unsigned int platform, unsigned char* buffer, uint64_t offset, size_t size,
        CallbackQueue* const& callbacks, const DownloadCallback& callback);
};
}


unsigned int bnet_GetCurrentPlatform();

// src: reasoned from caller BSModsManager::OnDownloadBinaryData and bnet::DownloadFlow
Handle DownloadBinaryData(const Session& session, const char* name, unsigned int type,
    unsigned int index, size_t size, unsigned char* buffer, uint64_t offset,
    const DownloadCallback& callback)
{
    DownloadContext context;
    if (index == UINT32_MAX) {
        return Handle();
    }

    BnetRecordEntry record(name, type, index);
    const unsigned int platform = bnet_GetCurrentPlatform();
    Network* network = bnet_g_bnet;
    CallbackQueue* callbacks = &network->callbacks;
    void* memory = bnet::_impl::Memory::Allocate(0x101940);
    // Q14: forwarding locals match the inline Memory::New<DownloadFlow> parameter passing
    const DownloadCallback& completionCallback = callback;
    unsigned char* outputBuffer = buffer;
    const uint64_t downloadOffset = offset;
    const size_t outputSize = size;
    bnet::DownloadFlow* flow = new (memory) bnet::DownloadFlow(&context, &bnet_Ugc_DownloadContent_data,
        network, session, record, platform, outputBuffer, downloadOffset, outputSize, callbacks, completionCallback);
    Network::Get().AddJob(bnet_impl_UniquePtrFactory_Create_bnet_Job(flow));
    return Handle(flow);
}
}   // namespace ns_bnet_Ugc_DownloadContent

// @f4 0x1425e34e0
namespace ns_bnet_Ugc_FollowAuthorFromUserId {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);   // bnet allocation hook
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);     // bnet free hook
extern void* bnet_Logger_s_logFct;              // logger instance
extern int32_t bnet_Logger_s_minSeverity;            // minimum logged severity
extern int32_t bnet_Logger_s_maxDetail;            // meaning unknown, tested against 0 before logging
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];

uint64_t bnet_impl_StringUtil_CodePointLength_char(const char* pText);   // string length

namespace bnet {
enum LoggerSeverity {};    // enumerator names unknown
class BdkMemoryLogT;
class Logger {
public:
    template <class T> static void Log(LoggerSeverity eSeverity, const char* pFormat, ...);
};

namespace _impl {
template <class T> class StdAllocator;

namespace _detail {
// Heap range of the string; used once the text outgrows the inline buffer.
struct CharVector {
    char* pFirst;
    char* pLast;
    char* pEnd;

    CharVector() : pFirst(0), pLast(0), pEnd(0) {}
    ~CharVector() { if (pFirst) bnet_impl_detail_ToValue_ctor_helper(pFirst); }
    uint64_t capacity() const { return pEnd - pFirst; }
};

template <class Char, uint32_t N, bool B1, bool B2, class Allocator>
class FixedString {
public:
    explicit FixedString(const Char* pText) : uiSize(0)
    {
        aStorage[0] = 0;
        kVector.pLast = kVector.pFirst;
        Append(pText);
    }

    void Append(const Char* pText)
    {
        if (!pText) {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                Logger::Log<BdkMemoryLogT>((LoggerSeverity)4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        } else {
            Append(pText, bnet_impl_StringUtil_CodePointLength_char(pText));
        }
    }

    const Char* c_str() const { return kVector.capacity() > 0 ? kVector.pFirst : aStorage; }

private:
    void Append(const Char* pText, uint64_t uiLength);

    CharVector kVector;
    uint64_t uiSize;
    Char aStorage[N];   // real inline buffer
};
}
}

namespace _impl { class AsyncOperation; template <class T> class Observer; }
enum BNetError : int;
}

// The symbol map binds the UgcQueryRequest constructor (0x14263de70, vtable ??_7UgcQueryRequest@bnet@@6B@)
// under this alias with integer parameters.
class LocalC {
public:
    LocalC(__int64 iContext, __int64 iTag, __int64 iPath, int iMode, __int64 iCallback);
};

namespace bnet {
namespace _impl {
template <class T, class E> class Observable { public: virtual ~Observable(); };
template <class T> class Observer {
public:
    ~Observer() { Release(); }
    void Release();
    T* pSource;
    uint64_t uiUnknown08;   // meaning unknown
    void* pSharedBlock;
};
}
typedef _impl::Observable<_impl::AsyncOperation, BNetError> OperationSource;

// src: PC_PDB_2019 0x1425917c0 (AsyncOperationProxy destructor)
class AsyncOperationProxy : public _impl::Observer<OperationSource> {
public:
    _impl::AsyncOperation* pValue;
};

template <class T> class UniquePtr {
public:
    ~UniquePtr()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = 0;
    }
    T* pObject;
    void (*pDeleter)(T*);
};

class Network {
public:
    AsyncOperationProxy Push(UniquePtr<LocalC>& kRequest);
};
}

struct RequestTag {};   // guessed: empty argument passed by address to the request constructor

extern bnet::Network* bnet_g_bnet;   // bnet network singleton
bnet::UniquePtr<LocalC> bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(LocalC* pRequest);

typedef bnet::_impl::_detail::FixedString<char, 1024, true, true, bnet::_impl::StdAllocator<char> > UrlString;

// src: reasoned name 0x1425e34e0, from "/ugc-content/author-follow" and "?user_id=": queues a follow-author request by user id
bnet::AsyncOperationProxy FollowUgcAuthorById(__int64 iContext, const char* pUserId, __int64 iCallback)
{
    UrlString kPath("/ugc-content/author-follow");
    kPath.Append("?user_id=");
    kPath.Append(pUserId);
    const char* pPath = kPath.c_str();
    RequestTag kTag;
    return bnet_g_bnet->Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(new (bnet_impl_Memory_s_allocator(0x22668))
        LocalC(iContext, (__int64)&kTag, (__int64)pPath, 1, iCallback)));
}
}   // namespace ns_bnet_Ugc_FollowAuthorFromUserId

// @f4 0x1425e36a0
namespace ns_bnet_Ugc_FollowAuthorFromUsername {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);   // bnet allocation hook
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);     // bnet free hook
extern void* bnet_Logger_s_logFct;              // logger instance
extern int32_t bnet_Logger_s_minSeverity;            // minimum logged severity
extern int32_t bnet_Logger_s_maxDetail;            // meaning unknown, tested against 0 before logging
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];

uint64_t bnet_impl_StringUtil_CodePointLength_char(const char* pText);   // string length

namespace bnet {
enum LoggerSeverity {};    // enumerator names unknown
class BdkMemoryLogT;
class Logger {
public:
    template <class T> static void Log(LoggerSeverity eSeverity, const char* pFormat, ...);
};

namespace _impl {
template <class T> class StdAllocator;

namespace _detail {
// Heap range of the string; used once the text outgrows the inline buffer.
struct CharVector {
    char* pFirst;
    char* pLast;
    char* pEnd;

    CharVector() : pFirst(0), pLast(0), pEnd(0) {}
    ~CharVector() { if (pFirst) bnet_impl_detail_ToValue_ctor_helper(pFirst); }
    uint64_t capacity() const { return pEnd - pFirst; }
};

template <class Char, uint32_t N, bool B1, bool B2, class Allocator>
class FixedString {
public:
    explicit FixedString(const Char* pText) : uiSize(0)
    {
        aStorage[0] = 0;
        kVector.pLast = kVector.pFirst;
        Append(pText);
    }

    void Append(const Char* pText)
    {
        if (!pText) {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                Logger::Log<BdkMemoryLogT>((LoggerSeverity)4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, "Appending FixedString with nullptr");
        } else {
            Append(pText, bnet_impl_StringUtil_CodePointLength_char(pText));
        }
    }

    const Char* c_str() const { return kVector.capacity() > 0 ? kVector.pFirst : aStorage; }

private:
    void Append(const Char* pText, uint64_t uiLength);

    CharVector kVector;
    uint64_t uiSize;
    Char aStorage[N];   // real inline buffer
};
}
}

namespace _impl { class AsyncOperation; template <class T> class Observer; }
enum BNetError : int;
}

// The symbol map binds the UgcQueryRequest constructor (0x14263de70, vtable ??_7UgcQueryRequest@bnet@@6B@)
// under this alias with integer parameters.
class LocalC {
public:
    LocalC(__int64 iContext, __int64 iTag, __int64 iPath, int iMode, __int64 iCallback);
};

namespace bnet {
namespace _impl {
template <class T, class E> class Observable { public: virtual ~Observable(); };
template <class T> class Observer {
public:
    ~Observer() { Release(); }
    void Release();
    T* pSource;
    uint64_t uiUnknown08;   // meaning unknown
    void* pSharedBlock;
};
}
typedef _impl::Observable<_impl::AsyncOperation, BNetError> OperationSource;

// src: PC_PDB_2019 0x1425917c0 (AsyncOperationProxy destructor)
class AsyncOperationProxy : public _impl::Observer<OperationSource> {
public:
    _impl::AsyncOperation* pValue;
};

template <class T> class UniquePtr {
public:
    ~UniquePtr()
    {
        if (pDeleter)
            pDeleter(pObject);
        pObject = 0;
    }
    T* pObject;
    void (*pDeleter)(T*);
};

class Network {
public:
    AsyncOperationProxy Push(UniquePtr<LocalC>& kRequest);
};
}

struct RequestTag {};   // guessed: empty argument passed by address to the request constructor

extern bnet::Network* bnet_g_bnet;   // bnet network singleton
bnet::UniquePtr<LocalC> bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(LocalC* pRequest);

typedef bnet::_impl::_detail::FixedString<char, 1024, true, true, bnet::_impl::StdAllocator<char> > UrlString;

// src: reasoned name 0x1425e36a0, from "/ugc-content/author-follow" and "?user_name=": queues a follow-author request
bnet::AsyncOperationProxy FollowUgcAuthor(__int64 iContext, const char* pUserName, __int64 iCallback)
{
    UrlString kPath("/ugc-content/author-follow");
    kPath.Append("?user_name=");
    kPath.Append(pUserName);
    const char* pPath = kPath.c_str();
    RequestTag kTag;
    return bnet_g_bnet->Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(new (bnet_impl_Memory_s_allocator(0x22668))
        LocalC(iContext, (__int64)&kTag, (__int64)pPath, 1, iCallback)));
}
}   // namespace ns_bnet_Ugc_FollowAuthorFromUsername

// @f4 0x1425e50d0
namespace ns_bnet_Ugc_UnfollowAuthorFromUserId {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);   // bnet allocation hook
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);     // bnet free hook
extern void* bnet_Logger_s_logFct;              // logger instance
extern int32_t bnet_Logger_s_minSeverity;            // minimum logged severity
extern int32_t bnet_Logger_s_maxDetail;            // meaning unknown, tested against 0 before logging

__int64 bnet_impl_StringUtil_CodePointLength_char(const char* pText);   // string length

namespace bnet_std { struct void_t; }

namespace bnet {
enum LoggerSeverity { severity4 = 4 };   // enumerator name unknown
class BdkMemoryLogT;
class Logger {
public:
    template <class T> static void Log(LoggerSeverity eSeverity, const char* pFormat, ...);
};

namespace _impl {
template <class T> class StdAllocator;

namespace _detail {
// Heap range of the string; used once the text outgrows the inline buffer.
struct CharVector {
    char* pFirst;
    char* pLast;
    char* pEnd;

    CharVector() : pFirst(0), pLast(0), pEnd(0) {}
    ~CharVector() { if (pFirst) bnet_impl_detail_ToValue_ctor_helper(pFirst); }
    size_t capacity() const { return pEnd - pFirst; }
};

template <class Char, uint32_t N, bool B1, bool B2, class Allocator>
class FixedString {
public:
    explicit FixedString(const Char* pText) : uiSize(0)
    {
        aStorage[0] = 0;
        (&kVector.pLast)[0] = (&kVector.pFirst)[0];
        Append(pText);
    }

    void Append(const Char* pText)
    {
        if (!pText) {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                Logger::Log<BdkMemoryLogT>(severity4,
                    "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.",
                    "Appending FixedString with nullptr");
        } else {
            __int64 len = bnet_impl_StringUtil_CodePointLength_char(pText);
            Append(pText, len);
        }
    }

    const Char* c_str() const { return kVector.capacity() > 0 ? kVector.pFirst : aStorage; }

private:
    void Append(const Char* pText, uint64_t uiLength);

    CharVector kVector;
    uint64_t uiSize;
    Char aStorage[N];   // real inline buffer
};
}
}

class Context {};   // used as the context argument to BaseHttpRequest
class User;
class HttpResponseInfo;
template <class T, class Info> class Callback;
typedef Callback<bnet_std::void_t, HttpResponseInfo> UgcCallback;
class AsyncOperationProxy {
public:
    ~AsyncOperationProxy();
};
}

// The map binds the UgcQueryRequest constructor under this alias.
class LocalC {
public:
    LocalC(__int64 user, __int64 context, __int64 path, int mode, __int64 callback);
};

namespace bnet {
typedef LocalC UgcQueryRequest;
class BaseHttpRequest;

template <class T> class UniquePtr {
public:
    ~UniquePtr()
    {
        if (deleter)
            deleter(object);
        object = 0;
    }
    T* object;
    void (*deleter)(T*);
};

class Network {
public:
    AsyncOperationProxy Push(UniquePtr<BaseHttpRequest>&& request);
};
}

bnet::UniquePtr<bnet::BaseHttpRequest> bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet::UgcQueryRequest* request);
extern bnet::Network* __restrict bnet_g_bnet;
typedef bnet::_impl::_detail::FixedString<char, 1024, true, true, bnet::_impl::StdAllocator<char> > UrlString;

// src: reasoned name 0x1425e50d0, from "/ugc-content/author-unfollow" and "?user_id="
bnet::AsyncOperationProxy UnfollowUgcAuthorById(bnet::User& user, const char* userId, const bnet::UgcCallback& callback)
{
    UrlString url("/ugc-content/author-unfollow");
    url.Append("?user_id=");
    const char* path;
    url.Append(userId);
    path = url.c_str();
    bnet::Context context;
    return bnet_g_bnet->Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(new (bnet_impl_Memory_s_allocator(0x22668))
        bnet::UgcQueryRequest((__int64)&user, (__int64)&context, (__int64)path, 3, (__int64)&callback)));
}
}   // namespace ns_bnet_Ugc_UnfollowAuthorFromUserId

// @f4 0x1425e5290
namespace ns_bnet_Ugc_UnfollowAuthorFromUsername {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);   // bnet allocation hook
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);     // bnet free hook
extern void* bnet_Logger_s_logFct;              // logger instance
extern int32_t bnet_Logger_s_minSeverity;            // minimum logged severity
extern int32_t bnet_Logger_s_maxDetail;            // meaning unknown, tested against 0 before logging

__int64 bnet_impl_StringUtil_CodePointLength_char(const char* pText);   // string length

namespace bnet_std { struct void_t; }

namespace bnet {
enum LoggerSeverity { severity4 = 4 };   // enumerator name unknown
class BdkMemoryLogT;
class Logger {
public:
    template <class T> static void Log(LoggerSeverity eSeverity, const char* pFormat, ...);
};

namespace _impl {
template <class T> class StdAllocator;

namespace _detail {
// Heap range of the string; used once the text outgrows the inline buffer.
struct CharVector {
    char* pFirst;
    char* pLast;
    char* pEnd;

    CharVector() : pFirst(0), pLast(0), pEnd(0) {}
    ~CharVector() { if (pFirst) bnet_impl_detail_ToValue_ctor_helper(pFirst); }
    size_t capacity() const { return pEnd - pFirst; }
};

template <class Char, uint32_t N, bool B1, bool B2, class Allocator>
class FixedString {
public:
    explicit FixedString(const Char* pText) : uiSize(0)
    {
        aStorage[0] = 0;
        (&kVector.pLast)[0] = (&kVector.pFirst)[0];
        Append(pText);
    }

    void Append(const Char* pText)
    {
        if (!pText) {
            if (bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                Logger::Log<BdkMemoryLogT>(severity4,
                    "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.",
                    "Appending FixedString with nullptr");
        } else {
            __int64 len = bnet_impl_StringUtil_CodePointLength_char(pText);
            Append(pText, len);
        }
    }

    const Char* c_str() const { return kVector.capacity() > 0 ? kVector.pFirst : aStorage; }

private:
    void Append(const Char* pText, uint64_t uiLength);

    CharVector kVector;
    uint64_t uiSize;
    Char aStorage[N];   // real inline buffer
};
}
}

class Context {};   // used as the context argument to BaseHttpRequest
class User;
class HttpResponseInfo;
template <class T, class Info> class Callback;
typedef Callback<bnet_std::void_t, HttpResponseInfo> UgcCallback;
class AsyncOperationProxy {
public:
    ~AsyncOperationProxy();
};
}

// The map binds the UgcQueryRequest constructor under this alias.
class LocalC {
public:
    LocalC(__int64 user, __int64 context, __int64 path, int mode, __int64 callback);
};

namespace bnet {
typedef LocalC UgcQueryRequest;
class BaseHttpRequest;

template <class T> class UniquePtr {
public:
    ~UniquePtr()
    {
        if (deleter)
            deleter(object);
        object = 0;
    }
    T* object;
    void (*deleter)(T*);
};

class Network {
public:
    AsyncOperationProxy Push(UniquePtr<BaseHttpRequest>&& request);
};
}

bnet::UniquePtr<bnet::BaseHttpRequest> bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet::UgcQueryRequest* request);
extern bnet::Network* __restrict bnet_g_bnet;
typedef bnet::_impl::_detail::FixedString<char, 1024, true, true, bnet::_impl::StdAllocator<char> > UrlString;

// src: reasoned name 0x1425e5290, from "/ugc-content/author-unfollow" and "?user_name="
bnet::AsyncOperationProxy UnfollowUgcAuthorByName(bnet::User& user, const char* userName, const bnet::UgcCallback& callback)
{
    UrlString url("/ugc-content/author-unfollow");
    url.Append("?user_name=");
    const char* path;
    url.Append(userName);
    path = url.c_str();
    bnet::Context context;
    return bnet_g_bnet->Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(new (bnet_impl_Memory_s_allocator(0x22668))
        bnet::UgcQueryRequest((__int64)&user, (__int64)&context, (__int64)path, 3, (__int64)&callback)));
}
}   // namespace ns_bnet_Ugc_UnfollowAuthorFromUsername
