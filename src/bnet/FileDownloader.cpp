// Functions of bnet/FileDownloader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <new>
#include <string.h>
#include <intrin.h>
#include <type_traits>
#include <algorithm>
#include <atomic>
#include <stdint.h>
#include <utility>
#include <windows.h>
#include <winhttp.h>
#include <memory>

// @f4 0x14261f260
namespace ns_bnet_FileDownloader_ctor {
extern unsigned char bnet_FileDownloader_vftable_Job[];
extern unsigned char bnet_FileDownloader_vftable_IJobCollection[];
extern unsigned char bnet_FileDownloader_vftable_Observable[];
extern unsigned char bnet_FileDownloader_vftable_IDownloader[];
void bnet_HttpConnection_ctor_2(__int64);
void bnet_BaseFileDownloader_ctor(__int64, __int64, __int64, __int64, __int64, __int64, __int64);

struct M0_bnet_BaseFileDownloader_dtor { __int64 d[1]; M0_bnet_BaseFileDownloader_dtor(__int64 p0, __int64 p1, __int64 p2, __int64 p3, __int64 p4, __int64 p5) { bnet_BaseFileDownloader_ctor((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_bnet_BaseFileDownloader_dtor(); };
struct LocalC {
    M0_bnet_BaseFileDownloader_dtor m0;
    unsigned char pad8[16];
    __int64 f18;
    unsigned char pad20[256];
    __int64 f120;
    unsigned char pad128[32];
    __int64 f148;
    unsigned char pad150[624];
    int f3c0;
    unsigned char pad3c4[28];
    __int64 f3e0;
    __int64 f3e8;
    unsigned char f3f0;
    LocalC(__int64 arg1, __int64 arg2, __int64 arg3, __int64 arg4, __int64 arg5, __int64 arg6);
};
LocalC::LocalC(__int64 arg1, __int64 arg2, __int64 arg3, __int64 arg4, __int64 arg5, __int64 arg6)
    : m0(arg1, arg2, arg3, arg4, arg5, arg6)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)bnet_FileDownloader_vftable_Job;
    f18 = (__int64)bnet_FileDownloader_vftable_IJobCollection;
    f120 = (__int64)bnet_FileDownloader_vftable_Observable;
    f148 = (__int64)bnet_FileDownloader_vftable_IDownloader;
    f3c0 = 1;
    bnet_HttpConnection_ctor_2(self + 968);
    f3e0 = 0;
    f3e8 = 0;
    f3f0 = 0;
    _InterlockedExchange((long*)(self + 0x3f4), (long)0);
    _InterlockedExchange((long*)(self + 0x3f8), (long)0);
    _InterlockedExchange((long*)(self + 0x3fc), (long)0);
}
}   // namespace ns_bnet_FileDownloader_ctor

// @f4 0x14261f320
namespace ns_bnet_FileDownloader_ctor_2 {
extern unsigned char bnet_FileDownloader_vftable_Job[];
extern unsigned char bnet_FileDownloader_vftable_IJobCollection[];
extern unsigned char bnet_FileDownloader_vftable_Observable[];
extern unsigned char bnet_FileDownloader_vftable_IDownloader[];
extern unsigned char bnet_BaseFileDownloader_UNKNOWN_SIZE[];
void bnet_HttpConnection_ctor_2(__int64);
void bnet_BaseFileDownloader_ctor(__int64, __int64, __int64, __int64, __int64, __int64, __int64);

struct M0_bnet_BaseFileDownloader_dtor { __int64 d[1]; M0_bnet_BaseFileDownloader_dtor(__int64 p0, __int64 p1, __int64 p2, __int64 p3, __int64 p4, __int64 p5) { bnet_BaseFileDownloader_ctor((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_bnet_BaseFileDownloader_dtor(); };
struct LocalC {
    M0_bnet_BaseFileDownloader_dtor m0;
    unsigned char pad8[16];
    __int64 f18;
    unsigned char pad20[256];
    __int64 f120;
    unsigned char pad128[32];
    __int64 f148;
    unsigned char pad150[624];
    int f3c0;
    unsigned char pad3c4[28];
    __int64 f3e0;
    __int64 f3e8;
    unsigned char f3f0;
    LocalC(__int64 arg1, __int64 arg2, __int64 arg3, __int64 arg4, __int64 arg5);
};
LocalC::LocalC(__int64 arg1, __int64 arg2, __int64 arg3, __int64 arg4, __int64 arg5)
    : m0(arg1, arg2, arg3, *(__int64*)bnet_BaseFileDownloader_UNKNOWN_SIZE, arg4, arg5)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)bnet_FileDownloader_vftable_Job;
    f18 = (__int64)bnet_FileDownloader_vftable_IJobCollection;
    f120 = (__int64)bnet_FileDownloader_vftable_Observable;
    f148 = (__int64)bnet_FileDownloader_vftable_IDownloader;
    f3c0 = 1;
    bnet_HttpConnection_ctor_2(self + 968);
    f3e0 = 0;
    f3e8 = 0;
    f3f0 = 0;
    _InterlockedExchange((long*)(self + 0x3f4), (long)0);
    _InterlockedExchange((long*)(self + 0x3f8), (long)0);
    _InterlockedExchange((long*)(self + 0x3fc), (long)0);
}
}   // namespace ns_bnet_FileDownloader_ctor_2

// @f4 0x14261f440
extern void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(void*);
extern void bnet_HttpConnection_Close(void*);
extern void bnet_HttpConnection_dtor(void*);
extern void FUN_14269e660(void*);
struct JobStorage {virtual ~JobStorage(); __int64 field08; unsigned __int64 field10;};
struct JobCollectionStorage {virtual ~JobCollectionStorage(); unsigned __int64 field020[32];};
struct OperationStorage {virtual ~OperationStorage(); unsigned __int64 field128,field130,field138,field140;};
struct DownloaderInterface {virtual ~DownloaderInterface(); unsigned __int64 field150[79];};
struct Downloader_bnet_BaseFileDownloader_dtor:JobStorage,JobCollectionStorage,OperationStorage,DownloaderInterface {virtual ~Downloader_bnet_BaseFileDownloader_dtor();};
struct FileContainerBase {unsigned __int64 field00,field08,field10; ~FileContainerBase(){bnet_HttpConnection_dtor(this);}};
struct FileContainer:FileContainerBase {};
class bnet_FileDownloader_dtor:public Downloader_bnet_BaseFileDownloader_dtor {public: FileContainer files; virtual ~bnet_FileDownloader_dtor();};
// src: RTTI FileDownloader destructor, 0x14261f440
bnet_FileDownloader_dtor::~bnet_FileDownloader_dtor()
{
    field140=static_cast<unsigned __int64>(_InterlockedOr64(&field08,0));
    bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(static_cast<OperationStorage*>(this));
    bnet_HttpConnection_Close(&files);
}

// @f4 0x14261f5a0
namespace ns_bnet_FileDownloader_AbortRequest {
typedef void* HINTERNET;
typedef unsigned long DWORD;
extern "C" __declspec(dllimport) int __stdcall WinHttpCloseHandle(HINTERNET handle);
extern "C" __declspec(dllimport) DWORD __stdcall GetLastError();

struct HttpRequest {
    std::aligned_storage<0x3e0, 8>::type requestState;
    HINTERNET handle;
    uint32_t requestStatus;
    DWORD error;
    uint32_t callbackStatus;
    volatile long closeStarted;
    volatile long callbackPending;

    void bnet_FileDownloader_AbortRequest();
};

void HttpRequest::bnet_FileDownloader_AbortRequest()
{
    if (handle && _InterlockedExchange(&closeStarted, 1) == 0) {
        if (!WinHttpCloseHandle(handle)) {
            DWORD closeError = GetLastError();
            if (error == 0 && closeError != 0) {
                error = closeError;
                bnet_FileDownloader_AbortRequest();
            }
            _InterlockedExchange(&callbackPending, 0);
        }
    }
}
}   // namespace ns_bnet_FileDownloader_AbortRequest

// @f4 0x14261f880
namespace ns_bnet_FileDownloader_Cancel {
extern "C" void bnet_FileDownloader_AbortRequest(void* self);

struct Obj {
    uint64_t unk000;
    uint8_t unk008[0x3e4];
    uint32_t unk3ec;
};

extern "C" void bnet_FileDownloader_Cancel(void* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x120;
    Obj* obj = reinterpret_cast<Obj*>(base);
    if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x2CC) == 0) {
        obj->unk3ec = 0x2EF1;
        bnet_FileDownloader_AbortRequest(base);
    }
    uint64_t* vtable = *reinterpret_cast<uint64_t**>(base);
    typedef void (*Fn)(void*, uint64_t);
    Fn fn = reinterpret_cast<Fn>(vtable[4]);
    fn(base, 0x3000000000008ULL);
}
}   // namespace ns_bnet_FileDownloader_Cancel

// @f4 0x14261f8d0
namespace ns_bnet_FileDownloader_DoAbort {
extern "C" void bnet_FileDownloader_AbortRequest(void* self);
extern "C" void bnet_detail_Composite_DoAbort(void* self);

struct Cls {
    void* vtable;
    uint8_t unk08[0x3B8];
    volatile long unk3C0;
};

extern "C" void bnet_FileDownloader_DoAbort(Cls* self)
{
    bool result = reinterpret_cast<bool(__fastcall*)(Cls*)>(
        reinterpret_cast<void**>(self->vtable)[5])(self);
    if (result) {
        return;
    }
    _InterlockedExchange(&self->unk3C0, 2);
    bnet_FileDownloader_AbortRequest(self);
    bnet_detail_Composite_DoAbort(self);
}
}   // namespace ns_bnet_FileDownloader_DoAbort

// @f4 0x14261f910
namespace ns_bnet_FileDownloader_DoGetNextChunk {
// src: RTTI (bnet::FileDownloader, virtual slot 9); Resume is a reasoned name.
// It refuses with the "cancelled" result (code 8 in category 3, the result the cancel path posts after
// ERROR_WINHTTP_OPERATION_CANCELLED) once the download was cancelled; otherwise marks it running again, reads the next
// chunk ("Reading file: %ls") and returns the current result.
namespace bnet {

// A result packs its category into the top 16 bits and its code into the low dword.
typedef unsigned long long Result;

inline Result MakeResult(unsigned int auiCategory, unsigned int auiCode)
{
    return ((Result)auiCategory << 48) | auiCode;
}

class FileDownloader;
}

void bnet_FileDownloader_Read(bnet::FileDownloader* apDownloader);

namespace bnet {

class FileDownloader
{
public:
    enum State
    {
        kState_Idle = 0,
        kState_Running = 1,
        kState_Cancelled = 2
    };

    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Cancel();
    virtual void SetResult(Result aResult);
    virtual bool IsDone();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual Result Resume();

    void ReadNextChunk() { bnet_FileDownloader_Read(this); }   // "Reading file: %ls"

    std::atomic<Result> kResult;   // 008
    char pad010[0x3c0 - 0x10];
    std::atomic<int> iState;       // 3c0
};

Result FileDownloader::Resume()
{
    if (iState == kState_Cancelled)
        return MakeResult(3, 8);
    iState = kState_Running;
    ReadNextChunk();
    return kResult;
}

}
}   // namespace ns_bnet_FileDownloader_DoGetNextChunk

// @f4 0x14261f990
namespace ns_bnet_FileDownloader_DoIsCompleted {
// bnet::FileDownloader, from the RTTI class key and its vtable. src: RTTI.
//
// Only the members this function touches are named; the run in between is the
// rest of the downloader's state. The counters and the transfer state are atomics,
// which is why they are read with a compare-exchange load.
namespace bnet {

struct FileDownloader {
    void** vtable;                           // 0x000
    std::atomic<uint64_t> transferState;     // 0x008
    uint8_t unk010[0x150];                   // 0x010
    std::atomic<uint32_t> transferLockOwner; // 0x160
    uint8_t unk164[0x25C];                   // 0x164
    uint32_t state3C0;                       // 0x3C0
    uint8_t unk3C4[0x28];                    // 0x3C4
    uint32_t state3EC;                       // 0x3EC
    uint8_t flag3F0;                         // 0x3F0
    uint8_t unk3F1[3];                       // 0x3F1
    std::atomic<uint32_t> idleFlag3F4;       // 0x3F4
    std::atomic<uint32_t> active3F8;         // 0x3F8
    std::atomic<uint32_t> active3FC;         // 0x3FC

    bool IsIdle();
};

}

bool bnet_detail_Composite_DoIsCompleted(bnet::FileDownloader* self);

// True while the base downloader has work and this one has no transfer left to
// run. src: reasoned name; the idle test its own Stop() (virtual slot 3) consults.
bool bnet::FileDownloader::IsIdle()
{
    bool unlocked = (transferState.load() != 0 || state3EC != 0)
        && transferLockOwner.load() == 0;
    return bnet_detail_Composite_DoIsCompleted(this)
        && flag3F0
        && active3F8.load() == 0
        && active3FC.load() == 0
        && !unlocked;
}
}   // namespace ns_bnet_FileDownloader_DoIsCompleted

// @f4 0x14261fb00
namespace ns_bnet_FileDownloader_DoPump {
namespace bnet {

// A value read and written only with interlocked operations (a read is an interlocked OR with 0).
template <class T> class Atomic;

template <>
class Atomic<int>
{
public:
    int Load() { return _InterlockedOr(&value, 0); }
    void Store(int v) { _InterlockedExchange(&value, v); }
    int Exchange(int v) { return _InterlockedExchange(&value, v); }

    long value;
};

template <class T>
class Atomic<T*>
{
public:
    T* Load() { return reinterpret_cast<T*>(_InterlockedOr64(&value, 0)); }

    __int64 value;   // a T*
};

namespace ta {
struct NonThreadSafe;
struct ErrorPropagation;
}

class Error;

Error* bnet_WindowsToSDKError_GetError(int code);

extern void* (*bnet_impl_Memory_s_allocator)(size_t size);   // allocation function pointer (the Request's memory comes from it)
extern void* bnet_FileChunk_UNKNOWN_SIZE;

template <class ThreadPolicy, class ErrorPolicy>
class Parallel
{
public:
    virtual ~Parallel();
    virtual void Unknown1();   // slot 1, name unknown
    virtual void Execute();
    virtual void Unknown3();   // slot 3, name unknown
    virtual void SetError(Error* error);   // slot 4; name guessed from its use

    Atomic<Error*> mError;   // 0x08
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0A0;   // 0x0a0
    void* unk0A8;   // 0x0a8
    void* unk0B0;   // 0x0b0
    void* unk0B8;   // 0x0b8
    void* unk0C0;   // 0x0c0
    void* unk0C8;   // 0x0c8
    void* unk0D0;   // 0x0d0
    void* unk0D8;   // 0x0d8
    void* unk0E0;   // 0x0e0
    void* unk0E8;   // 0x0e8
    void* unk0F0;   // 0x0f0
    void* unk0F8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    void* unk120;   // 0x120
    void* unk128;   // 0x128
    void* unk130;   // 0x130
    void* unk138;   // 0x138
    void* unk140;   // 0x140
};

class RequestListener;

// The object FileDownloader creates for each download (constructor 0x1425de040; name unknown).
class Request_bnet_FileChunk_ctor
{
public:
    Request_bnet_FileChunk_ctor(RequestListener* listener, void* arg2, size_t arg3, void* arg4, void* arg5);

    bool Succeeded() const   // name guessed: true when the status is clear
    {
        if (pCategory == bnet_FileChunk_UNKNOWN_SIZE)
            return status == 0;
        return pCategory == 0;
    }

    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* status;            // 0x18
    void* pCategory;         // 0x20
    void* unk028;            // 0x28
};

// A callback handed to FileDownloader's completion step; the release function runs on destruction.
class Callback
{
public:
    ~Callback()
    {
        if (pRelease)
            pRelease(pContext);
    }

    void* pContext;               // 0x00
    void (*pRelease)(void*);      // 0x08
    void* unk10;                  // 0x10
};

Callback bnet_impl_UniquePtrFactory_Create_bnet_FileChunk(Request_bnet_FileChunk_ctor* request);

// The interface the request reports back through (a second base class of FileDownloader, at 0x148).
class RequestListener
{
public:
    virtual void Unknown0();   // slot 0, name unknown
};

class FileDownloader : public Parallel<ta::NonThreadSafe, ta::ErrorPropagation>, public RequestListener
{
public:
    virtual void Execute();

    void bnet_FileDownloader_AbortRequest();
    void bnet_BaseFileDownloader_OnChunkReady(const Callback& callback);
    void bnet_BaseFileDownloader_OnFailure(Error* error);
    void bnet_BaseFileDownloader_UnsetFromChunk();

    Request_bnet_FileChunk_ctor* mRequest; // 0x150
    void* mArg5;                     // 0x158
    void* unk160;   // 0x160
    void* unk168;   // 0x168
    void* unk170;   // 0x170
    void* unk178;   // 0x178
    void* unk180;   // 0x180
    void* unk188;   // 0x188
    void* unk190;   // 0x190
    void* unk198;   // 0x198
    void* unk1A0;   // 0x1a0
    void* unk1A8;   // 0x1a8
    void* unk1B0;   // 0x1b0
    void* unk1B8;   // 0x1b8
    void* unk1C0;   // 0x1c0
    void* unk1C8;   // 0x1c8
    void* unk1D0;   // 0x1d0
    void* unk1D8;   // 0x1d8
    void* unk1E0;   // 0x1e0
    void* unk1E8;   // 0x1e8
    void* unk1F0;   // 0x1f0
    void* unk1F8;   // 0x1f8
    void* unk200;   // 0x200
    void* unk208;   // 0x208
    void* unk210;   // 0x210
    void* unk218;   // 0x218
    void* unk220;   // 0x220
    void* unk228;   // 0x228
    void* unk230;   // 0x230
    void* unk238;   // 0x238
    void* unk240;   // 0x240
    void* unk248;   // 0x248
    void* unk250;   // 0x250
    void* unk258;   // 0x258
    void* unk260;   // 0x260
    void* unk268;   // 0x268
    void* unk270;   // 0x270
    void* unk278;   // 0x278
    void* unk280;   // 0x280
    void* unk288;   // 0x288
    void* unk290;   // 0x290
    void* unk298;   // 0x298
    void* unk2A0;   // 0x2a0
    void* unk2A8;   // 0x2a8
    void* unk2B0;   // 0x2b0
    void* unk2B8;   // 0x2b8
    void* unk2C0;   // 0x2c0
    void* unk2C8;   // 0x2c8
    void* unk2D0;   // 0x2d0
    void* unk2D8;   // 0x2d8
    void* unk2E0;   // 0x2e0
    void* unk2E8;   // 0x2e8
    void* unk2F0;   // 0x2f0
    void* unk2F8;   // 0x2f8
    void* unk300;   // 0x300
    void* unk308;   // 0x308
    void* unk310;   // 0x310
    void* unk318;   // 0x318
    void* unk320;   // 0x320
    void* unk328;   // 0x328
    void* unk330;   // 0x330
    void* unk338;   // 0x338
    void* unk340;   // 0x340
    void* unk348;   // 0x348
    void* unk350;   // 0x350
    void* unk358;   // 0x358
    void* unk360;   // 0x360
    void* unk368;   // 0x368
    void* unk370;   // 0x370
    void* unk378;   // 0x378
    void* unk380;   // 0x380
    void* mArg2;                     // 0x388
    void* unk390;                    // 0x390
    void* mArg4;                     // 0x398
    void* unk3A0;   // 0x3a0
    void* unk3A8;   // 0x3a8
    void* unk3B0;   // 0x3b0
    void* unk3B8;   // 0x3b8
    Atomic<int> mState;              // 0x3c0
    int unk3C4;   // 0x3c4
    void* unk3C8;   // 0x3c8
    void* unk3D0;   // 0x3d0
    void* unk3D8;   // 0x3d8
    void* unk3E0;   // 0x3e0
    unsigned mArg3;                  // 0x3e8
    int mErrorCode;                  // 0x3ec
    void* unk3f0;                    // 0x3f0
    Atomic<int> mStarted;            // 0x3f8
    Atomic<int> mPending;            // 0x3fc
};

// src: reasoned name (FileDownloader's virtual slot 2; it overrides Parallel::Execute and calls it first)
void FileDownloader::Execute()
{
    Parallel<ta::NonThreadSafe, ta::ErrorPropagation>::Execute();

    if (mStarted.Load() == 0)
    {
        if (mErrorCode != 0 && mError.Load() == 0)
        {
            Error* error = bnet_WindowsToSDKError_GetError(mErrorCode);
            SetError(error);
        }
        if (mError.Load() != 0)
        {
            bnet_BaseFileDownloader_OnFailure(mError.Load());
            return;
        }
    }

    if (mState.Load() == 2)
        return;
    if (mPending.Exchange(0) == 0)
        return;

    bnet_BaseFileDownloader_UnsetFromChunk();
    void* arg4 = mArg4;
    void* arg2 = mArg2;
    void* memory = bnet_impl_Memory_s_allocator(sizeof(Request_bnet_FileChunk_ctor));
    mRequest = new (memory) Request_bnet_FileChunk_ctor(this, arg2, mArg3, arg4, mArg5);
    mArg3 = 0;
    if (mRequest->Succeeded())
    {
        mState.Store(3);
        bnet_FileDownloader_AbortRequest();
    }
    else
        mState.Store(0);
    bnet_BaseFileDownloader_OnChunkReady(bnet_impl_UniquePtrFactory_Create_bnet_FileChunk(mRequest));
}

}
}   // namespace ns_bnet_FileDownloader_DoPump

// @f4 0x142620100
namespace ns_bnet_FileDownloader_GetStatus {
struct Object {
    uint8_t pad0[0x3c0];
    long value;
};

long bnet_FileDownloader_GetStatus(Object* obj)
{
    return _InterlockedOr(&obj->value, 0);
}
}   // namespace ns_bnet_FileDownloader_GetStatus

// @f4 0x1426202a0
namespace ns_bnet_FileDownloader_OnDataAvailable {
extern "C" __declspec(dllimport) int __stdcall WinHttpReadData(void* request, void* buffer, unsigned long toRead, unsigned long* bytesRead);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

struct HttpRequest;
void bnet_FileDownloader_AbortRequest(HttpRequest* self);

static const uint32_t& Min(const uint32_t& a, const uint32_t& b)
{
    return a < b ? a : b;
}

struct HttpRequest
{
    char pad0[0x388];
    char* buffer;           // 0x388
    uint32_t expected;      // 0x390
    char pad1[0x3e0 - 0x394];
    void* request;          // 0x3e0
    uint32_t received;      // 0x3e8
    uint32_t error;         // 0x3ec

    void bnet_FileDownloader_OnDataAvailable(uint32_t count);
};

void HttpRequest::bnet_FileDownloader_OnDataAvailable(uint32_t count)
{
    if (expected - received != 0)
    {
        uint32_t remaining = expected - received;
        if (!WinHttpReadData(request, buffer + received, Min(remaining, count), 0))
        {
            unsigned long err = GetLastError();
            if (error == 0 && err != 0)
            {
                error = err;
                bnet_FileDownloader_AbortRequest(this);
            }
        }
    }
}
}   // namespace ns_bnet_FileDownloader_OnDataAvailable

// @f4 0x142620460
namespace ns_bnet_FileDownloader_OnHeadersAvailable {
struct Object;

struct Object
{
    uint8_t pad0[0x3e0];
    void* m3e0; // +0x3e0
    uint8_t pad3e8[0x4];
    int m3ec; // +0x3ec
};

void bnet_FileDownloader_AbortRequest(void*);
extern "C" __declspec(dllimport) int __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall WinHttpQueryDataAvailable(void*, int);

void bnet_FileDownloader_OnHeadersAvailable(Object* apArg1)
{
    int result = WinHttpQueryDataAvailable(apArg1->m3e0, 0);
    if (result == 0)
    {
        int result2 = GetLastError();
        if (apArg1->m3ec == 0 && result2 != 0)
        {
            apArg1->m3ec = result2;
            bnet_FileDownloader_AbortRequest(apArg1);
            return;
        }
    }
}
}   // namespace ns_bnet_FileDownloader_OnHeadersAvailable

// @f4 0x1426204b0
namespace ns_bnet_FileDownloader_OnReadComplete {
extern "C" __declspec(dllimport) int __stdcall WinHttpQueryDataAvailable(void* request, unsigned long* bytes);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

extern uint64_t bnet_BaseFileDownloader_UNKNOWN_SIZE;

struct HttpRequest;
void bnet_FileDownloader_AbortRequest(HttpRequest* self);
void bnet_BaseFileDownloader_OnFailure(HttpRequest* self, uint64_t code);
void bnet_BaseFileDownloader_SubstractBytesRead(HttpRequest* self, uint64_t count);

struct HttpRequest
{
    char pad0[0x390];
    uint32_t expected;      // 0x390
    char pad1[4];
    uint64_t pending;       // 0x398
    uint64_t owner;         // 0x3a0
    char pad2[0x3c0 - 0x3a8];
    long state;             // 0x3c0
    char pad3[0x3e0 - 0x3c4];
    void* request;          // 0x3e0
    uint32_t received;      // 0x3e8
    uint32_t error;         // 0x3ec
    char pad5[0x3fc - 0x3f0];
    long done;              // 0x3fc

    void bnet_FileDownloader_OnReadComplete(uint32_t count);
};

void HttpRequest::bnet_FileDownloader_OnReadComplete(uint32_t count)
{
    if (count != 0)
    {
        received += count;
        bnet_BaseFileDownloader_SubstractBytesRead(this, count);
        if (expected - received != 0)
        {
            if (!WinHttpQueryDataAvailable(request, 0))
            {
                unsigned long err = GetLastError();
                if (error == 0 && err != 0)
                {
                    error = err;
                    bnet_FileDownloader_AbortRequest(this);
                }
            }
        }
        else
        {
            _InterlockedExchange(&done, 1);
            if (pending == 0)
            {
                _InterlockedExchange(&state, 4);
                bnet_FileDownloader_AbortRequest(this);
            }
        }
    }
    else if (owner == bnet_BaseFileDownloader_UNKNOWN_SIZE)
    {
        pending = received;
        _InterlockedExchange(&done, 1);
    }
    else if (pending > 0)
    {
        bnet_BaseFileDownloader_OnFailure(this, 0x17000000000005ULL);
    }
    else
    {
        _InterlockedExchange(&done, 1);
    }
}
}   // namespace ns_bnet_FileDownloader_OnReadComplete

// @f4 0x1426205b0
namespace ns_bnet_FileDownloader_OnSendRequestComplete {
typedef void* HINTERNET;
extern "C" __declspec(dllimport) int __stdcall WinHttpReceiveResponse(HINTERNET hRequest, void* lpReserved);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

namespace bnet {

// src: PDB 1.10.155
class FileDownloader {
public:
    void bnet_FileDownloader_AbortRequest();

private:
    void OnSendRequestComplete();

    char pad[0x3e0];
    HINTERNET m_hRequest;       // src: reasoned
    char pad2[4];
    unsigned long m_errorCode;  // src: reasoned
};

void FileDownloader::OnSendRequestComplete()
{
    if (!WinHttpReceiveResponse(m_hRequest, NULL)) {
        unsigned long error = GetLastError();
        if (m_errorCode == 0 && error != 0) {
            m_errorCode = error;
            bnet_FileDownloader_AbortRequest();
        }
    }
}

}
}   // namespace ns_bnet_FileDownloader_OnSendRequestComplete

// @f4 0x142620600
namespace ns_bnet_FileDownloader_Read {
extern "C" __declspec(dllimport) int __stdcall WinHttpQueryDataAvailable(void* request, unsigned long* bytesAvailable);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

extern void* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;

// Logs a formatted message on the "BDK Network" channel.
void bnet_Logger_Log_bnet_BdkNetworkLogT_wchar_t(int level, const wchar_t* format, ...);

// L"Reading file: %ls"
extern const wchar_t str_Reading_file_ls[];

// Wide-character buffer with its storage range.
struct WideBuffer
{
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;

    size_t Capacity() const { return end - first; }
};

class HttpFileRequest
{
public:
    virtual ~HttpFileRequest();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Fail(uint64_t error);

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
    WideBuffer path;
    uint64_t unk180;
    wchar_t emptyPath[4];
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
    void* file;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    void* request;
    uint32_t unk3e8;
    uint32_t lastError;
    uint32_t unk3f0;
    long closing;
    long unk3f8;

    // Closes the request handle once.
    void bnet_FileDownloader_AbortRequest();

    const wchar_t* GetPath() const { return path.Capacity() > 0 ? path.first : emptyPath; }

    void SetError(unsigned long error)
    {
        if (lastError == 0 && error != 0)
        {
            lastError = error;
            bnet_FileDownloader_AbortRequest();
        }
    }

    void bnet_FileDownloader_Read();
};

// Starts reading the response data, logging the file name; fails when no file is open.
void HttpFileRequest::bnet_FileDownloader_Read()
{
    if (!file)
    {
        Fail(0x17000000000002);
        return;
    }
    if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 2 && bnet_Logger_s_maxDetail >= 1)
        bnet_Logger_Log_bnet_BdkNetworkLogT_wchar_t(2, str_Reading_file_ls, GetPath());
    if (!WinHttpQueryDataAvailable(request, 0))
        SetError(GetLastError());
}
}   // namespace ns_bnet_FileDownloader_Read

// @f4 0x142620900
namespace ns_bnet_FileDownloader_StatusCallback {
namespace bnet {

class FileDownloader
{
public:
    static void CALLBACK StatusCallback(HINTERNET internet, DWORD_PTR context, DWORD status, LPVOID information, DWORD informationLength);

private:
    void OnSendRequestComplete();
    void bnet_FileDownloader_OnDataAvailable(uint32_t bytesAvailable);
    void bnet_FileDownloader_OnHeadersAvailable();
    void bnet_FileDownloader_OnReadComplete(uint32_t bytesRead);
    void bnet_FileDownloader_AbortRequest();

    void Fail(uint32_t newError)
    {
        if (!error && newError)
        {
            error = newError;
            bnet_FileDownloader_AbortRequest();
        }
    }

    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380;
    uint8_t* buffer;                // 0x388
    uint32_t bufferSize;            // 0x390
    uint32_t unk394;
    uint64_t unk398, unk3a0, unk3a8, unk3b0, unk3b8, unk3c0, unk3c8;
    HINTERNET connection;           // 0x3d0
    uint64_t unk3d8;
    HINTERNET request;              // 0x3e0
    uint32_t bytesReceived;         // 0x3e8
    uint32_t error;                 // 0x3ec
    uint32_t unk3f0;
    volatile long closing;          // 0x3f4
    volatile long busy;             // 0x3f8
};

// Status callback of the download's HTTP request (set with WinHttpSetStatusCallback).
void CALLBACK FileDownloader::StatusCallback(HINTERNET, DWORD_PTR context, DWORD status, LPVOID information, DWORD informationLength)
{
    FileDownloader* downloader = reinterpret_cast<FileDownloader*>(context);
    switch (status)
    {
    case WINHTTP_CALLBACK_STATUS_SENDREQUEST_COMPLETE:
        downloader->OnSendRequestComplete();
        break;
    case WINHTTP_CALLBACK_STATUS_HEADERS_AVAILABLE:
        downloader->bnet_FileDownloader_OnHeadersAvailable();
        break;
    case WINHTTP_CALLBACK_STATUS_DATA_AVAILABLE:
        downloader->bnet_FileDownloader_OnDataAvailable(*static_cast<DWORD*>(information));
        break;
    case WINHTTP_CALLBACK_STATUS_READ_COMPLETE:
        downloader->bnet_FileDownloader_OnReadComplete(informationLength);
        break;
    case WINHTTP_CALLBACK_STATUS_REQUEST_ERROR:
        downloader->Fail(static_cast<WINHTTP_ASYNC_RESULT*>(information)->dwError);
        break;
    case WINHTTP_CALLBACK_STATUS_HANDLE_CLOSING:
        if (*static_cast<HINTERNET*>(information) == downloader->request)
        {
            _InterlockedExchange(&downloader->busy, 0);
            downloader->request = NULL;
        }
        break;
    }
}

}
}   // namespace ns_bnet_FileDownloader_StatusCallback
