// Functions of bnet/DownloadFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <new>
#include <intrin.h>
#include <windows.h>
#include <vector>
#include <stdint.h>
#include <utility>

// @f4 0x14261b160
namespace ns_bnet_DownloadFlow_ctor {
// bnet_DownloadFlow_ctor: bnet::DownloadFlow constructor
// src: PDB 1.10.155

extern const unsigned char bnet_Callback_vftable_CdpFileInfoResult[];
extern const unsigned char bnet_CallbackBind_vftable_CdpFileInfoResult[];
extern void* (*bnet_impl_Memory_s_allocator)(unsigned int);
void bnet_impl_Mutex_ctor(void*);

void bnet_DownloadFlow_CompleteWithError(void*, __int64, void*);

void CryptLibrary_CompressorStream_ctor(void*);
void bnet_UserProvider_ctor_User(void*, void*);

void bnet_DownloadFlow_OnFileInfo();

struct CdpBranchIds { unsigned char data[0xb0]; };
struct Record { CdpBranchIds ids; Record(Record&&); ~Record(); };
struct CbBase {};
namespace bnet {
namespace ta { struct ThreadSafe; struct ErrorPropagation; }
class Job { public: virtual ~Job(); void* state[2]; };
class IJobCollection { public: virtual ~IJobCollection(); };
template<class T> class Composite : public Job, public IJobCollection
{
    unsigned char jobData[0x158];
public:
    Composite();
    virtual ~Composite();
};
template<class T, class E> class Sequence : public Composite<T>
{
public:
    Sequence() {}
    virtual ~Sequence();
};
enum BNetError : int;
namespace _impl {
class AsyncOperation;
template<class T, class E> class Observable
{
public:
    Observable();
    virtual ~Observable();
    void* operation;
    void* data[3];
};
}
class IDownloader { public: virtual ~IDownloader(); void* data; };
struct CallbackObject
{
    virtual ~CallbackObject();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void Copy(void*);
};
struct CallbackContext { void* data; void* operation; };

struct UserProviderMember
{
    unsigned char data[0x10];
    UserProviderMember(void* user);
    ~UserProviderMember();
};

struct CallbackTargetMember
{
    CallbackContext* data0;
    void* data8;
    CallbackTargetMember(CallbackObject* callback);
    ~CallbackTargetMember();
};

struct CompressorMember
{
    unsigned char data[0x40];
    CompressorMember()
    {
        CryptLibrary_CompressorStream_ctor(data);
    }
    ~CompressorMember();
};

struct Option { void* data; Option(void* arg) : data(arg) {} };
struct OwnedPointer
{
    void* pointer;
    void (*dispose)(void*);

    OwnedPointer() {}
    OwnedPointer(OwnedPointer*& result, OwnedPointer& handle, Option option);
    OwnedPointer(OwnedPointer*& result, void* request);
    ~OwnedPointer()
    {
        if (dispose != 0)
            dispose(pointer);
        pointer = 0;
    }
};

struct JobHandle { void* ptr; void* deleter; };
void bnet_detail_Composite_Push(void*, JobHandle&);
JobHandle& bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(JobHandle&, OwnedPointer&);
OwnedPointer& bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(OwnedPointer&, void*);
OwnedPointer& bnet_TransportFactory_Create(OwnedPointer&, OwnedPointer&, Option);
inline OwnedPointer::OwnedPointer(OwnedPointer*& result, void* request) { result = &bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(*this, request); }
inline OwnedPointer::OwnedPointer(OwnedPointer*& result, OwnedPointer& handle, Option option) { result = &bnet_TransportFactory_Create(*this, handle, option); }
namespace _impl {
class RefCount
{
public:
    virtual ~RefCount();
    std::atomic<long> count;
    RefCount() : count(0) { count.store(1); }
};
class SharedMutex : public RefCount
{
    unsigned char mutexData[0x28];
public:
    SharedMutex() { bnet_impl_Mutex_ctor(mutexData); }
    virtual ~SharedMutex();
    static void* operator new(size_t,void* ptr) { return ptr; }
};
}

struct DownloadFlowFunctor
{
    void* function;
    unsigned int data;
    unsigned int pad;
};

struct CallbackBindLocal : CbBase
{
    void* vtable;
    __int64 data8;
    unsigned char data10;
    unsigned char pad11[7];
    void* innerPointer;
    void (*innerDispose)(void*);
    void* data28;
    __int64 data30;
    unsigned char pad38[8];
    void* data40;
    unsigned char data48;
    unsigned char reserved49[0x250 - 0x49];
    void* data250;
    unsigned char data258;
    unsigned char reserved259[0x458 - 0x259];
    void* target;
    DownloadFlowFunctor functor;
    CallbackBindLocal() : vtable(0), data8(0), data10(0), innerPointer(0), innerDispose(0), data28(0), data30(0), data40(0), data48(0), data250(0), data258(0), target(0) {}
    ~CallbackBindLocal()
    {
        vtable = (void*)bnet_Callback_vftable_CdpFileInfoResult;
        if (innerDispose != 0)
            innerDispose(innerPointer);
    }
};

struct HttpResponseInfoLocal
{
    __int64 data0;
    __int64 data8;
    void* data10;
    unsigned char data18;
    unsigned char reserved19[0x220 - 0x19];
    void* extra;
    char text[0x208];
};

class CdpFileInfoRequest
{
public:
    unsigned char storage[0x22668];
    static void* operator new(size_t,void* ptr) { return ptr; }
    CdpFileInfoRequest(const void*, const void*, const CdpBranchIds&, unsigned int, const CbBase&);
};

struct Platform { unsigned int value; Platform() : value(0) {} };
class DownloadFlow : public Sequence<ta::ThreadSafe,ta::ErrorPropagation>,
                     public _impl::Observable<_impl::AsyncOperation,BNetError>, public IDownloader
{
public:
    virtual ~DownloadFlow();
    void* fixedWorkMemory;
    bool data1b8;
    bool data1b9;
    unsigned short pad1ba;
    void* httpConnectionProvider;
    UserProviderMember userProvider;
    Record cdpFileLocation;
    unsigned int platform;
    unsigned int pad28c;
    void* buffer;
    __int64 bufferSize;
    void* data2a0;
    void* onOperationCompletedData;
    CallbackTargetMember callbackTarget;
    unsigned int data2c0;
    unsigned int pad2c4;
    void* data2c8;
    void* data2d0;
    __int64 data2d8;
    void* data2e0;
    void* data2e8;
    unsigned char reserved2f0[0x14a8 - 0x2f0];
    void* data14a8;
    void* data14b0;
    void* data14b8;
    CompressorMember compressor;
    void* data1500;
    void* data1508;
    void* data1510;
    void* data1518;
    void* data1520;
    unsigned char reserved1528[0x101928 - 0x1528];
    void* dataAt101928;
    void* sharedMutex;
    unsigned char dataAt101938;

    DownloadFlow(void* globalInfo, void* fixedWorkMemoryValue, void* httpConnectionProviderValue, void* user, Record&& cdpFileLocationValue, Platform platformValue, void* bufferValue, __int64 bufferSizeValue, __int64 dataSizeValue, void* onOperationCompleted, CallbackObject* callback);
};

inline UserProviderMember::UserProviderMember(void* user)
{
    bnet_UserProvider_ctor_User(data, user);
}

inline CallbackTargetMember::CallbackTargetMember(CallbackObject* callback)
{
    callback->Copy(this);
}

DownloadFlow::DownloadFlow(void* globalInfo, void* fixedWorkMemoryValue, void* httpConnectionProviderValue, void* user, Record&& cdpFileLocationValue, Platform platformValue, void* bufferValue, __int64 bufferSizeValue, __int64 dataSizeValue, void* onOperationCompleted, CallbackObject* callback)
    : fixedWorkMemory(fixedWorkMemoryValue),
      data1b8(false), data1b9(false),
      httpConnectionProvider(httpConnectionProviderValue),
      userProvider(user),
      cdpFileLocation(static_cast<Record&&>(cdpFileLocationValue)),
      platform(platformValue.value),
      buffer(bufferValue),
      bufferSize(bufferSizeValue),
      data2a0(0),
      onOperationCompletedData(*(void**)onOperationCompleted),
      callbackTarget(callback),
      data2c0(0),
      data2c8(0),
      data2d0(0),
      data2d8(dataSizeValue),
      data2e0(0),
      data2e8(0),
      data14a8(0),
      data14b0(0),
      data14b8(0),
      data1500(0),
      data1508(0),
      data1510(0),
      data1518(0),
      data1520(0),
      dataAt101928(0)
{
    sharedMutex = new (bnet_impl_Memory_s_allocator(sizeof(_impl::SharedMutex))) _impl::SharedMutex;
    dataAt101938 = 0;
    void* currentOperation = operation;
    callbackTarget.data0->operation = currentOperation;

    if (!bufferSizeValue)
    {
        HttpResponseInfoLocal responseInfo;
        responseInfo.data0 = -1;
        responseInfo.data10 = 0;
        responseInfo.data18 = 0;
        responseInfo.extra = 0;
        responseInfo.text[0] = 0;
        bnet_DownloadFlow_CompleteWithError(this, 0x17000000000006LL, &responseInfo);
    }
    else
    {
        DownloadFlowFunctor functor;
        functor.function = (void*)&bnet_DownloadFlow_OnFileInfo;
        functor.data = 0;
        CallbackBindLocal callbackBind;

        callbackBind.data8 = -1;
        callbackBind.data10 = 0;
        callbackBind.innerPointer = 0;
        callbackBind.innerDispose = 0;
        callbackBind.data28 = 0;
        callbackBind.data30 = -1;
        callbackBind.data40 = 0;
        callbackBind.data48 = 0;
        callbackBind.data250 = 0;
        callbackBind.data258 = 0;
        callbackBind.vtable = (void*)bnet_CallbackBind_vftable_CdpFileInfoResult;
        callbackBind.target = this;
        callbackBind.functor = functor;
        CdpFileInfoRequest* request = new (bnet_impl_Memory_s_allocator(sizeof(CdpFileInfoRequest))) CdpFileInfoRequest(globalInfo,user,cdpFileLocation.ids,platformValue.value,callbackBind);
        OwnedPointer* handlePtr;
        OwnedPointer requestPtr(handlePtr, request);
        OwnedPointer& handle = *handlePtr;
        OwnedPointer* connectionPtr;
        OwnedPointer transport(connectionPtr, handle, 0);
        OwnedPointer& connection = *connectionPtr;
        JobHandle job;
        bnet_detail_Composite_Push(static_cast<IJobCollection*>(this), bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(job, connection));
    }
}
}
}   // namespace ns_bnet_DownloadFlow_ctor

// @f4 0x14261ca70
namespace ns_bnet_DownloadFlow_Decompress {

struct OverflowBuffer {
    uint8_t* data;
    uint8_t* dataEnd;
    uint64_t unk10;
    uint64_t bufferedSize;
    uint8_t inlineData[8];
};

struct StreamState {
    void* output;
    void* context;
};

struct State {
    uint8_t unk000[0x290];
    uint8_t* outputBuffer;
    uint64_t outputCapacity;
    uint64_t outputOffset;
    uint8_t unk2a8[0x1218];
    StreamState stream;
    uint8_t* streamData;
    uint64_t streamSize;
    uint8_t unk14e0[0x28];
    OverflowBuffer overflow;
    uint8_t unk1530[0x1003f8];
    uint64_t flushFlag;
};

extern "C" void bnet_impl_FixedVector_resize_uchar_1049600(OverflowBuffer* buffer, uint64_t size);
extern "C" void std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(OverflowBuffer* buffer, int mode);
extern "C" uint32_t CryptLibrary_Compressor_Decompress(StreamState* stream, bool initial, void* buffer, size_t capacity);

uint64_t bnet_DownloadFlow_Decompress(State* state, void* output, void* context)
{
    state->stream.output = output;
    state->stream.context = context;

    OverflowBuffer* overflow = &state->overflow;
    if (overflow->data != overflow->dataEnd) {
        std_vector_unsigned_char_bnet_impl_StdAllocator_unsigned_char_resize(overflow, 0);
        overflow->bufferedSize = overflow->dataEnd - overflow->data;
    } else {
        overflow->bufferedSize = 0;
    }

    uint8_t scratch[0x20000];
    state->flushFlag = 0;

    bool initial = true;
    for (;;) {
        uint64_t overflowSize = 0;
        uint32_t status = CryptLibrary_Compressor_Decompress(&state->stream, initial, &scratch[0], 0x20000);
        initial = false;
        if (status != 0)
            return 0x16000000000000ULL;

        uint64_t available = state->outputCapacity - state->outputOffset;
        uint64_t incoming = state->streamSize;
        if (incoming > available) {
            overflowSize = incoming - available;
            uint64_t buffered = state->overflow.bufferedSize;
            uint8_t* source = state->streamData + available;
            uint64_t reserveSize = buffered + overflowSize;
            incoming -= overflowSize;
            bnet_impl_FixedVector_resize_uchar_1049600(overflow, reserveSize);
            uint8_t* destination = overflow->data;
            if (destination == overflow->dataEnd)
                destination = overflow->inlineData;
            memcpy_s(destination + buffered, overflowSize, source, overflowSize);
        }
        memcpy_s(state->outputBuffer + state->outputOffset, available, state->streamData, incoming);
        state->outputOffset += incoming;
        if (incoming != 0)
            continue;
        if (overflowSize != 0)
            continue;
        return 0;
    }
}
}   // namespace ns_bnet_DownloadFlow_Decompress

// @f4 0x14261cd30
namespace ns_bnet_DownloadFlow_DoPump {
namespace bnet
{
// src: reasoned from the virtual query used to compute the total bytes.
class DownloadSink
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual uint64_t GetBytesWritten();
};

// src: reasoned from the transfer storage and one-time start flag.
struct DownloadRequest
{
    unsigned char transferBuffer[1024 * 1024];

    // The request metadata layout between the transfer buffer and start flag is unknown.
    uint64_t unknown100000;
    uint64_t unknown100008;
    uint64_t unknown100010;
    uint64_t unknown100018;
    uint64_t unknown100020;
    uint64_t unknown100028;
    uint64_t unknown100030;
    uint64_t unknown100038;
    uint64_t unknown100040;
    uint64_t unknown100048;
    uint64_t unknown100050;
    uint64_t unknown100058;
    uint64_t unknown100060;
    uint64_t unknown100068;
    uint64_t unknown100070;
    uint64_t unknown100078;
    uint64_t unknown100080;
    uint64_t unknown100088;
    uint64_t unknown100090;
    uint64_t unknown100098;
    uint64_t unknown1000A0;
    uint64_t unknown1000A8;
    uint64_t unknown1000B0;
    uint64_t unknown1000B8;
    uint64_t unknown1000C0;
    uint64_t unknown1000C8;
    uint64_t unknown1000D0;
    uint64_t unknown1000D8;
    uint64_t unknown1000E0;
    uint64_t unknown1000E8;
    uint64_t unknown1000F0;
    uint64_t unknown1000F8;
    uint64_t unknown100100;
    uint64_t unknown100108;
    uint64_t unknown100110;
    uint64_t unknown100118;
    uint64_t unknown100120;
    uint64_t unknown100128;
    uint64_t unknown100130;
    uint64_t unknown100138;
    uint64_t unknown100140;
    uint64_t unknown100148;
    uint64_t unknown100150;
    uint64_t unknown100158;
    uint64_t unknown100160;
    uint64_t unknown100168;
    uint64_t unknown100170;
    uint64_t unknown100178;
    uint64_t unknown100180;
    uint64_t unknown100188;
    uint64_t unknown100190;
    uint64_t unknown100198;
    uint64_t unknown1001A0;
    uint64_t unknown1001A8;
    uint64_t unknown1001B0;
    uint64_t unknown1001B8;
    uint64_t unknown1001C0;
    uint64_t unknown1001C8;
    uint64_t unknown1001D0;
    uint64_t unknown1001D8;
    uint64_t unknown1001E0;
    uint64_t unknown1001E8;
    uint64_t unknown1001F0;
    uint64_t unknown1001F8;
    uint64_t unknown100200;
    uint64_t unknown100208;
    uint64_t unknown100210;
    uint64_t unknown100218;
    uint64_t unknown100220;
    uint64_t unknown100228;
    uint64_t unknown100230;
    uint64_t unknown100238;
    uint64_t unknown100240;
    uint64_t unknown100248;
    uint64_t unknown100250;
    uint64_t unknown100258;
    uint64_t unknown100260;
    uint64_t unknown100268;
    uint64_t unknown100270;
    uint64_t unknown100278;
    uint64_t unknown100280;
    uint64_t unknown100288;
    uint64_t unknown100290;
    uint64_t unknown100298;
    uint64_t unknown1002A0;
    uint64_t unknown1002A8;
    uint64_t unknown1002B0;
    uint64_t unknown1002B8;
    uint64_t unknown1002C0;
    uint64_t unknown1002C8;
    uint64_t unknown1002D0;
    uint64_t unknown1002D8;
    uint64_t unknown1002E0;
    uint64_t unknown1002E8;
    uint64_t unknown1002F0;
    uint64_t unknown1002F8;
    uint64_t unknown100300;
    uint64_t unknown100308;
    uint64_t unknown100310;
    uint64_t unknown100318;
    uint64_t unknown100320;
    uint64_t unknown100328;
    uint64_t unknown100330;
    uint64_t unknown100338;
    uint64_t unknown100340;
    uint64_t unknown100348;
    uint64_t unknown100350;
    uint64_t unknown100358;
    uint64_t unknown100360;
    uint64_t unknown100368;
    uint64_t unknown100370;
    uint64_t unknown100378;
    uint64_t unknown100380;
    uint64_t unknown100388;
    uint64_t unknown100390;
    uint64_t unknown100398;
    uint64_t unknown1003A0;
    uint64_t unknown1003A8;
    uint64_t unknown1003B0;
    uint64_t unknown1003B8;
    uint64_t unknown1003C0;
    uint64_t unknown1003C8;
    uint64_t unknown1003D0;
    uint64_t unknown1003D8;
    uint64_t unknown1003E0;
    uint64_t unknown1003E8;
    uint64_t unknown1003F0;
    uint64_t unknown1003F8;
    bool started;

    struct StartResult
    {
        bool started;
    };

    StartResult TryStart()
    {
        if (started)
        {
            const StartResult result = {};
            return result;
        }

        started = true;
        const StartResult result = {true};
        return result;
    }
};

// src: reasoned from the length and terminator of each diagnostic string.
struct DownloadDiagnosticText
{
    size_t length;
    static const size_t MaxLength = 512;
    char text[MaxLength + 1];
};

// src: reasoned from the default identifier and the two empty diagnostic strings.
struct DownloadDiagnostic
{
    int64_t identifier;
    uint64_t unknown08;
    DownloadDiagnosticText message;
    DownloadDiagnosticText detail;
};

// src: RTTI
class DownloadFlow
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Update();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual DownloadSink* GetDownloadSink();

private:
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t bytesInOverflow;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    uint64_t unknownA8;
    uint64_t unknownB0;
    uint64_t unknownB8;
    uint64_t unknownC0;
    uint64_t unknownC8;
    uint64_t unknownD0;
    uint64_t unknownD8;
    uint64_t unknownE0;
    uint64_t unknownE8;
    uint64_t unknownF0;
    uint64_t unknownF8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1A0;
    uint64_t unknown1A8;
    DownloadRequest* request;
    bool requestStarted;
    bool requestPending;
    unsigned short unknown1BA;
    uint32_t unknown1BC;
    // src: CopyToOverflow and the request's inferred transfer capacity.
    unsigned char overflowBuffer[1024 * 1024];

    // The transfer metadata layout between the overflow buffer and completion flag is unknown.
    uint64_t unknown1001C0;
    uint64_t unknown1001C8;
    uint64_t unknown1001D0;
    uint64_t unknown1001D8;
    uint64_t unknown1001E0;
    uint64_t unknown1001E8;
    uint64_t unknown1001F0;
    uint64_t unknown1001F8;
    uint64_t unknown100200;
    uint64_t unknown100208;
    uint64_t unknown100210;
    uint64_t unknown100218;
    uint64_t unknown100220;
    uint64_t unknown100228;
    uint64_t unknown100230;
    uint64_t unknown100238;
    uint64_t unknown100240;
    uint64_t unknown100248;
    uint64_t unknown100250;
    uint64_t unknown100258;
    uint64_t unknown100260;
    uint64_t unknown100268;
    uint64_t unknown100270;
    uint64_t unknown100278;
    uint64_t unknown100280;
    uint64_t unknown100288;
    uint64_t unknown100290;
    uint64_t unknown100298;
    uint64_t unknown1002A0;
    uint64_t unknown1002A8;
    uint64_t unknown1002B0;
    uint64_t unknown1002B8;
    uint64_t unknown1002C0;
    uint64_t unknown1002C8;
    uint64_t unknown1002D0;
    uint64_t unknown1002D8;
    uint64_t unknown1002E0;
    uint64_t unknown1002E8;
    uint64_t unknown1002F0;
    uint64_t unknown1002F8;
    uint64_t unknown100300;
    uint64_t unknown100308;
    uint64_t unknown100310;
    uint64_t unknown100318;
    uint64_t unknown100320;
    uint64_t unknown100328;
    uint64_t unknown100330;
    uint64_t unknown100338;
    uint64_t unknown100340;
    uint64_t unknown100348;
    uint64_t unknown100350;
    uint64_t unknown100358;
    uint64_t unknown100360;
    uint64_t unknown100368;
    uint64_t unknown100370;
    uint64_t unknown100378;
    uint64_t unknown100380;
    uint64_t unknown100388;
    uint64_t unknown100390;
    uint64_t unknown100398;
    uint64_t unknown1003A0;
    uint64_t unknown1003A8;
    uint64_t unknown1003B0;
    uint64_t unknown1003B8;
    uint64_t unknown1003C0;
    uint64_t unknown1003C8;
    uint64_t unknown1003D0;
    uint64_t unknown1003D8;
    uint64_t unknown1003E0;
    uint64_t unknown1003E8;
    uint64_t unknown1003F0;
    uint64_t unknown1003F8;
    uint64_t unknown100400;
    uint64_t unknown100408;
    uint64_t unknown100410;
    uint64_t unknown100418;
    uint64_t unknown100420;
    uint64_t unknown100428;
    uint64_t unknown100430;
    uint64_t unknown100438;
    uint64_t unknown100440;
    uint64_t unknown100448;
    uint64_t unknown100450;
    uint64_t unknown100458;
    uint64_t unknown100460;
    uint64_t unknown100468;
    uint64_t unknown100470;
    uint64_t unknown100478;
    uint64_t unknown100480;
    uint64_t unknown100488;
    uint64_t unknown100490;
    uint64_t unknown100498;
    uint64_t unknown1004A0;
    uint64_t unknown1004A8;
    uint64_t unknown1004B0;
    uint64_t unknown1004B8;
    uint64_t unknown1004C0;
    uint64_t unknown1004C8;
    uint64_t unknown1004D0;
    uint64_t unknown1004D8;
    uint64_t unknown1004E0;
    uint64_t unknown1004E8;
    uint64_t unknown1004F0;
    uint64_t unknown1004F8;
    uint64_t unknown100500;
    uint64_t unknown100508;
    uint64_t unknown100510;
    uint64_t unknown100518;
    uint64_t unknown100520;
    uint64_t unknown100528;
    uint64_t unknown100530;
    uint64_t unknown100538;
    uint64_t unknown100540;
    uint64_t unknown100548;
    uint64_t unknown100550;
    uint64_t unknown100558;
    uint64_t unknown100560;
    uint64_t unknown100568;
    uint64_t unknown100570;
    uint64_t unknown100578;
    uint64_t unknown100580;
    uint64_t unknown100588;
    uint64_t unknown100590;
    uint64_t unknown100598;
    uint64_t unknown1005A0;
    uint64_t unknown1005A8;
    uint64_t unknown1005B0;
    uint64_t unknown1005B8;
    uint64_t unknown1005C0;
    uint64_t unknown1005C8;
    uint64_t unknown1005D0;
    uint64_t unknown1005D8;
    uint64_t unknown1005E0;
    uint64_t unknown1005E8;
    uint64_t unknown1005F0;
    uint64_t unknown1005F8;
    uint64_t unknown100600;
    uint64_t unknown100608;
    uint64_t unknown100610;
    uint64_t unknown100618;
    uint64_t unknown100620;
    uint64_t unknown100628;
    uint64_t unknown100630;
    uint64_t unknown100638;
    uint64_t unknown100640;
    uint64_t unknown100648;
    uint64_t unknown100650;
    uint64_t unknown100658;
    uint64_t unknown100660;
    uint64_t unknown100668;
    uint64_t unknown100670;
    uint64_t unknown100678;
    uint64_t unknown100680;
    uint64_t unknown100688;
    uint64_t unknown100690;
    uint64_t unknown100698;
    uint64_t unknown1006A0;
    uint64_t unknown1006A8;
    uint64_t unknown1006B0;
    uint64_t unknown1006B8;
    uint64_t unknown1006C0;
    uint64_t unknown1006C8;
    uint64_t unknown1006D0;
    uint64_t unknown1006D8;
    uint64_t unknown1006E0;
    uint64_t unknown1006E8;
    uint64_t unknown1006F0;
    uint64_t unknown1006F8;
    uint64_t unknown100700;
    uint64_t unknown100708;
    uint64_t unknown100710;
    uint64_t unknown100718;
    uint64_t unknown100720;
    uint64_t unknown100728;
    uint64_t unknown100730;
    uint64_t unknown100738;
    uint64_t unknown100740;
    uint64_t unknown100748;
    uint64_t unknown100750;
    uint64_t unknown100758;
    uint64_t unknown100760;
    uint64_t unknown100768;
    uint64_t unknown100770;
    uint64_t unknown100778;
    uint64_t unknown100780;
    uint64_t unknown100788;
    uint64_t unknown100790;
    uint64_t unknown100798;
    uint64_t unknown1007A0;
    uint64_t unknown1007A8;
    uint64_t unknown1007B0;
    uint64_t unknown1007B8;
    uint64_t unknown1007C0;
    uint64_t unknown1007C8;
    uint64_t unknown1007D0;
    uint64_t unknown1007D8;
    uint64_t unknown1007E0;
    uint64_t unknown1007E8;
    uint64_t unknown1007F0;
    uint64_t unknown1007F8;
    uint64_t unknown100800;
    uint64_t unknown100808;
    uint64_t unknown100810;
    uint64_t unknown100818;
    uint64_t unknown100820;
    uint64_t unknown100828;
    uint64_t unknown100830;
    uint64_t unknown100838;
    uint64_t unknown100840;
    uint64_t unknown100848;
    uint64_t unknown100850;
    uint64_t unknown100858;
    uint64_t unknown100860;
    uint64_t unknown100868;
    uint64_t unknown100870;
    uint64_t unknown100878;
    uint64_t unknown100880;
    uint64_t unknown100888;
    uint64_t unknown100890;
    uint64_t unknown100898;
    uint64_t unknown1008A0;
    uint64_t unknown1008A8;
    uint64_t unknown1008B0;
    uint64_t unknown1008B8;
    uint64_t unknown1008C0;
    uint64_t unknown1008C8;
    uint64_t unknown1008D0;
    uint64_t unknown1008D8;
    uint64_t unknown1008E0;
    uint64_t unknown1008E8;
    uint64_t unknown1008F0;
    uint64_t unknown1008F8;
    uint64_t unknown100900;
    uint64_t unknown100908;
    uint64_t unknown100910;
    uint64_t unknown100918;
    uint64_t unknown100920;
    uint64_t unknown100928;
    uint64_t unknown100930;
    uint64_t unknown100938;
    uint64_t unknown100940;
    uint64_t unknown100948;
    uint64_t unknown100950;
    uint64_t unknown100958;
    uint64_t unknown100960;
    uint64_t unknown100968;
    uint64_t unknown100970;
    uint64_t unknown100978;
    uint64_t unknown100980;
    uint64_t unknown100988;
    uint64_t unknown100990;
    uint64_t unknown100998;
    uint64_t unknown1009A0;
    uint64_t unknown1009A8;
    uint64_t unknown1009B0;
    uint64_t unknown1009B8;
    uint64_t unknown1009C0;
    uint64_t unknown1009C8;
    uint64_t unknown1009D0;
    uint64_t unknown1009D8;
    uint64_t unknown1009E0;
    uint64_t unknown1009E8;
    uint64_t unknown1009F0;
    uint64_t unknown1009F8;
    uint64_t unknown100A00;
    uint64_t unknown100A08;
    uint64_t unknown100A10;
    uint64_t unknown100A18;
    uint64_t unknown100A20;
    uint64_t unknown100A28;
    uint64_t unknown100A30;
    uint64_t unknown100A38;
    uint64_t unknown100A40;
    uint64_t unknown100A48;
    uint64_t unknown100A50;
    uint64_t unknown100A58;
    uint64_t unknown100A60;
    uint64_t unknown100A68;
    uint64_t unknown100A70;
    uint64_t unknown100A78;
    uint64_t unknown100A80;
    uint64_t unknown100A88;
    uint64_t unknown100A90;
    uint64_t unknown100A98;
    uint64_t unknown100AA0;
    uint64_t unknown100AA8;
    uint64_t unknown100AB0;
    uint64_t unknown100AB8;
    uint64_t unknown100AC0;
    uint64_t unknown100AC8;
    uint64_t unknown100AD0;
    uint64_t unknown100AD8;
    uint64_t unknown100AE0;
    uint64_t unknown100AE8;
    uint64_t unknown100AF0;
    uint64_t unknown100AF8;
    uint64_t unknown100B00;
    uint64_t unknown100B08;
    uint64_t unknown100B10;
    uint64_t unknown100B18;
    uint64_t unknown100B20;
    uint64_t unknown100B28;
    uint64_t unknown100B30;
    uint64_t unknown100B38;
    uint64_t unknown100B40;
    uint64_t unknown100B48;
    uint64_t unknown100B50;
    uint64_t unknown100B58;
    uint64_t unknown100B60;
    uint64_t unknown100B68;
    uint64_t unknown100B70;
    uint64_t unknown100B78;
    uint64_t unknown100B80;
    uint64_t unknown100B88;
    uint64_t unknown100B90;
    uint64_t unknown100B98;
    uint64_t unknown100BA0;
    uint64_t unknown100BA8;
    uint64_t unknown100BB0;
    uint64_t unknown100BB8;
    uint64_t unknown100BC0;
    uint64_t unknown100BC8;
    uint64_t unknown100BD0;
    uint64_t unknown100BD8;
    uint64_t unknown100BE0;
    uint64_t unknown100BE8;
    uint64_t unknown100BF0;
    uint64_t unknown100BF8;
    uint64_t unknown100C00;
    uint64_t unknown100C08;
    uint64_t unknown100C10;
    uint64_t unknown100C18;
    uint64_t unknown100C20;
    uint64_t unknown100C28;
    uint64_t unknown100C30;
    uint64_t unknown100C38;
    uint64_t unknown100C40;
    uint64_t unknown100C48;
    uint64_t unknown100C50;
    uint64_t unknown100C58;
    uint64_t unknown100C60;
    uint64_t unknown100C68;
    uint64_t unknown100C70;
    uint64_t unknown100C78;
    uint64_t unknown100C80;
    uint64_t unknown100C88;
    uint64_t unknown100C90;
    uint64_t unknown100C98;
    uint64_t unknown100CA0;
    uint64_t unknown100CA8;
    uint64_t unknown100CB0;
    uint64_t unknown100CB8;
    uint64_t unknown100CC0;
    uint64_t unknown100CC8;
    uint64_t unknown100CD0;
    uint64_t unknown100CD8;
    uint64_t unknown100CE0;
    uint64_t unknown100CE8;
    uint64_t unknown100CF0;
    uint64_t unknown100CF8;
    uint64_t unknown100D00;
    uint64_t unknown100D08;
    uint64_t unknown100D10;
    uint64_t unknown100D18;
    uint64_t unknown100D20;
    uint64_t unknown100D28;
    uint64_t unknown100D30;
    uint64_t unknown100D38;
    uint64_t unknown100D40;
    uint64_t unknown100D48;
    uint64_t unknown100D50;
    uint64_t unknown100D58;
    uint64_t unknown100D60;
    uint64_t unknown100D68;
    uint64_t unknown100D70;
    uint64_t unknown100D78;
    uint64_t unknown100D80;
    uint64_t unknown100D88;
    uint64_t unknown100D90;
    uint64_t unknown100D98;
    uint64_t unknown100DA0;
    uint64_t unknown100DA8;
    uint64_t unknown100DB0;
    uint64_t unknown100DB8;
    uint64_t unknown100DC0;
    uint64_t unknown100DC8;
    uint64_t unknown100DD0;
    uint64_t unknown100DD8;
    uint64_t unknown100DE0;
    uint64_t unknown100DE8;
    uint64_t unknown100DF0;
    uint64_t unknown100DF8;
    uint64_t unknown100E00;
    uint64_t unknown100E08;
    uint64_t unknown100E10;
    uint64_t unknown100E18;
    uint64_t unknown100E20;
    uint64_t unknown100E28;
    uint64_t unknown100E30;
    uint64_t unknown100E38;
    uint64_t unknown100E40;
    uint64_t unknown100E48;
    uint64_t unknown100E50;
    uint64_t unknown100E58;
    uint64_t unknown100E60;
    uint64_t unknown100E68;
    uint64_t unknown100E70;
    uint64_t unknown100E78;
    uint64_t unknown100E80;
    uint64_t unknown100E88;
    uint64_t unknown100E90;
    uint64_t unknown100E98;
    uint64_t unknown100EA0;
    uint64_t unknown100EA8;
    uint64_t unknown100EB0;
    uint64_t unknown100EB8;
    uint64_t unknown100EC0;
    uint64_t unknown100EC8;
    uint64_t unknown100ED0;
    uint64_t unknown100ED8;
    uint64_t unknown100EE0;
    uint64_t unknown100EE8;
    uint64_t unknown100EF0;
    uint64_t unknown100EF8;
    uint64_t unknown100F00;
    uint64_t unknown100F08;
    uint64_t unknown100F10;
    uint64_t unknown100F18;
    uint64_t unknown100F20;
    uint64_t unknown100F28;
    uint64_t unknown100F30;
    uint64_t unknown100F38;
    uint64_t unknown100F40;
    uint64_t unknown100F48;
    uint64_t unknown100F50;
    uint64_t unknown100F58;
    uint64_t unknown100F60;
    uint64_t unknown100F68;
    uint64_t unknown100F70;
    uint64_t unknown100F78;
    uint64_t unknown100F80;
    uint64_t unknown100F88;
    uint64_t unknown100F90;
    uint64_t unknown100F98;
    uint64_t unknown100FA0;
    uint64_t unknown100FA8;
    uint64_t unknown100FB0;
    uint64_t unknown100FB8;
    uint64_t unknown100FC0;
    uint64_t unknown100FC8;
    uint64_t unknown100FD0;
    uint64_t unknown100FD8;
    uint64_t unknown100FE0;
    uint64_t unknown100FE8;
    uint64_t unknown100FF0;
    uint64_t unknown100FF8;
    uint64_t unknown101000;
    uint64_t unknown101008;
    uint64_t unknown101010;
    uint64_t unknown101018;
    uint64_t unknown101020;
    uint64_t unknown101028;
    uint64_t unknown101030;
    uint64_t unknown101038;
    uint64_t unknown101040;
    uint64_t unknown101048;
    uint64_t unknown101050;
    uint64_t unknown101058;
    uint64_t unknown101060;
    uint64_t unknown101068;
    uint64_t unknown101070;
    uint64_t unknown101078;
    uint64_t unknown101080;
    uint64_t unknown101088;
    uint64_t unknown101090;
    uint64_t unknown101098;
    uint64_t unknown1010A0;
    uint64_t unknown1010A8;
    uint64_t unknown1010B0;
    uint64_t unknown1010B8;
    uint64_t unknown1010C0;
    uint64_t unknown1010C8;
    uint64_t unknown1010D0;
    uint64_t unknown1010D8;
    uint64_t unknown1010E0;
    uint64_t unknown1010E8;
    uint64_t unknown1010F0;
    uint64_t unknown1010F8;
    uint64_t unknown101100;
    uint64_t unknown101108;
    uint64_t unknown101110;
    uint64_t unknown101118;
    uint64_t unknown101120;
    uint64_t unknown101128;
    uint64_t unknown101130;
    uint64_t unknown101138;
    uint64_t unknown101140;
    uint64_t unknown101148;
    uint64_t unknown101150;
    uint64_t unknown101158;
    uint64_t unknown101160;
    uint64_t unknown101168;
    uint64_t unknown101170;
    uint64_t unknown101178;
    uint64_t unknown101180;
    uint64_t unknown101188;
    uint64_t unknown101190;
    uint64_t unknown101198;
    uint64_t unknown1011A0;
    uint64_t unknown1011A8;
    uint64_t unknown1011B0;
    uint64_t unknown1011B8;
    uint64_t unknown1011C0;
    uint64_t unknown1011C8;
    uint64_t unknown1011D0;
    uint64_t unknown1011D8;
    uint64_t unknown1011E0;
    uint64_t unknown1011E8;
    uint64_t unknown1011F0;
    uint64_t unknown1011F8;
    uint64_t unknown101200;
    uint64_t unknown101208;
    uint64_t unknown101210;
    uint64_t unknown101218;
    uint64_t unknown101220;
    uint64_t unknown101228;
    uint64_t unknown101230;
    uint64_t unknown101238;
    uint64_t unknown101240;
    uint64_t unknown101248;
    uint64_t unknown101250;
    uint64_t unknown101258;
    uint64_t unknown101260;
    uint64_t unknown101268;
    uint64_t unknown101270;
    uint64_t unknown101278;
    uint64_t unknown101280;
    uint64_t unknown101288;
    uint64_t unknown101290;
    uint64_t unknown101298;
    uint64_t unknown1012A0;
    uint64_t unknown1012A8;
    uint64_t unknown1012B0;
    uint64_t unknown1012B8;
    uint64_t unknown1012C0;
    uint64_t unknown1012C8;
    uint64_t unknown1012D0;
    uint64_t unknown1012D8;
    uint64_t unknown1012E0;
    uint64_t unknown1012E8;
    uint64_t unknown1012F0;
    uint64_t unknown1012F8;
    uint64_t unknown101300;
    uint64_t unknown101308;
    uint64_t unknown101310;
    uint64_t unknown101318;
    uint64_t unknown101320;
    uint64_t unknown101328;
    uint64_t unknown101330;
    uint64_t unknown101338;
    uint64_t unknown101340;
    uint64_t unknown101348;
    uint64_t unknown101350;
    uint64_t unknown101358;
    uint64_t unknown101360;
    uint64_t unknown101368;
    uint64_t unknown101370;
    uint64_t unknown101378;
    uint64_t unknown101380;
    uint64_t unknown101388;
    uint64_t unknown101390;
    uint64_t unknown101398;
    uint64_t unknown1013A0;
    uint64_t unknown1013A8;
    uint64_t unknown1013B0;
    uint64_t unknown1013B8;
    uint64_t unknown1013C0;
    uint64_t unknown1013C8;
    uint64_t unknown1013D0;
    uint64_t unknown1013D8;
    uint64_t unknown1013E0;
    uint64_t unknown1013E8;
    uint64_t unknown1013F0;
    uint64_t unknown1013F8;
    uint64_t unknown101400;
    uint64_t unknown101408;
    uint64_t unknown101410;
    uint64_t unknown101418;
    uint64_t unknown101420;
    uint64_t unknown101428;
    uint64_t unknown101430;
    uint64_t unknown101438;
    uint64_t unknown101440;
    uint64_t unknown101448;
    uint64_t unknown101450;
    uint64_t unknown101458;
    uint64_t unknown101460;
    uint64_t unknown101468;
    uint64_t unknown101470;
    uint64_t unknown101478;
    uint64_t unknown101480;
    uint64_t unknown101488;
    uint64_t unknown101490;
    uint64_t unknown101498;
    uint64_t unknown1014A0;
    uint64_t unknown1014A8;
    uint64_t unknown1014B0;
    uint64_t unknown1014B8;
    uint64_t unknown1014C0;
    uint64_t unknown1014C8;
    uint64_t unknown1014D0;
    uint64_t unknown1014D8;
    uint64_t unknown1014E0;
    uint64_t unknown1014E8;
    uint64_t unknown1014F0;
    uint64_t unknown1014F8;
    uint64_t unknown101500;
    uint64_t unknown101508;
    uint64_t unknown101510;
    uint64_t unknown101518;
    uint64_t unknown101520;
    uint64_t unknown101528;
    uint64_t unknown101530;
    uint64_t unknown101538;
    uint64_t unknown101540;
    uint64_t unknown101548;
    uint64_t unknown101550;
    uint64_t unknown101558;
    uint64_t unknown101560;
    uint64_t unknown101568;
    uint64_t unknown101570;
    uint64_t unknown101578;
    uint64_t unknown101580;
    uint64_t unknown101588;
    uint64_t unknown101590;
    uint64_t unknown101598;
    uint64_t unknown1015A0;
    uint64_t unknown1015A8;
    uint64_t unknown1015B0;
    uint64_t unknown1015B8;
    uint64_t unknown1015C0;
    uint64_t unknown1015C8;
    uint64_t unknown1015D0;
    uint64_t unknown1015D8;
    uint64_t unknown1015E0;
    uint64_t unknown1015E8;
    uint64_t unknown1015F0;
    uint64_t unknown1015F8;
    uint64_t unknown101600;
    uint64_t unknown101608;
    uint64_t unknown101610;
    uint64_t unknown101618;
    uint64_t unknown101620;
    uint64_t unknown101628;
    uint64_t unknown101630;
    uint64_t unknown101638;
    uint64_t unknown101640;
    uint64_t unknown101648;
    uint64_t unknown101650;
    uint64_t unknown101658;
    uint64_t unknown101660;
    uint64_t unknown101668;
    uint64_t unknown101670;
    uint64_t unknown101678;
    uint64_t unknown101680;
    uint64_t unknown101688;
    uint64_t unknown101690;
    uint64_t unknown101698;
    uint64_t unknown1016A0;
    uint64_t unknown1016A8;
    uint64_t unknown1016B0;
    uint64_t unknown1016B8;
    uint64_t unknown1016C0;
    uint64_t unknown1016C8;
    uint64_t unknown1016D0;
    uint64_t unknown1016D8;
    uint64_t unknown1016E0;
    uint64_t unknown1016E8;
    uint64_t unknown1016F0;
    uint64_t unknown1016F8;
    uint64_t unknown101700;
    uint64_t unknown101708;
    uint64_t unknown101710;
    uint64_t unknown101718;
    uint64_t unknown101720;
    uint64_t unknown101728;
    uint64_t unknown101730;
    uint64_t unknown101738;
    uint64_t unknown101740;
    uint64_t unknown101748;
    uint64_t unknown101750;
    uint64_t unknown101758;
    uint64_t unknown101760;
    uint64_t unknown101768;
    uint64_t unknown101770;
    uint64_t unknown101778;
    uint64_t unknown101780;
    uint64_t unknown101788;
    uint64_t unknown101790;
    uint64_t unknown101798;
    uint64_t unknown1017A0;
    uint64_t unknown1017A8;
    uint64_t unknown1017B0;
    uint64_t unknown1017B8;
    uint64_t unknown1017C0;
    uint64_t unknown1017C8;
    uint64_t unknown1017D0;
    uint64_t unknown1017D8;
    uint64_t unknown1017E0;
    uint64_t unknown1017E8;
    uint64_t unknown1017F0;
    uint64_t unknown1017F8;
    uint64_t unknown101800;
    uint64_t unknown101808;
    uint64_t unknown101810;
    uint64_t unknown101818;
    uint64_t unknown101820;
    uint64_t unknown101828;
    uint64_t unknown101830;
    uint64_t unknown101838;
    uint64_t unknown101840;
    uint64_t unknown101848;
    uint64_t unknown101850;
    uint64_t unknown101858;
    uint64_t unknown101860;
    uint64_t unknown101868;
    uint64_t unknown101870;
    uint64_t unknown101878;
    uint64_t unknown101880;
    uint64_t unknown101888;
    uint64_t unknown101890;
    uint64_t unknown101898;
    uint64_t unknown1018A0;
    uint64_t unknown1018A8;
    uint64_t unknown1018B0;
    uint64_t unknown1018B8;
    uint64_t unknown1018C0;
    uint64_t unknown1018C8;
    uint64_t unknown1018D0;
    uint64_t unknown1018D8;
    uint64_t unknown1018E0;
    uint64_t unknown1018E8;
    uint64_t unknown1018F0;
    uint64_t unknown1018F8;
    uint64_t unknown101900;
    uint64_t unknown101908;
    uint64_t unknown101910;
    uint64_t unknown101918;
    uint64_t unknown101920;
    uint64_t unknown101928;
    uint64_t unknown101930;
    bool checkForEmptyDownload;
};
}

extern "C" void bnet_Job_Abort(bnet::DownloadFlow* flow);
extern "C" void bnet_DownloadFlow_CompleteWithError(bnet::DownloadFlow* flow, uint64_t error,
                            const bnet::DownloadDiagnostic& diagnostic);
extern "C" void bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_DoPump(bnet::DownloadFlow* flow);
extern "C" void bnet_DownloadFlow_DownloadCdpChunk(bnet::DownloadFlow* flow);

// src: reasoned from the pending request dispatch and the related LogoutFlow::Update.
void bnet::DownloadFlow::Update()
{
    if (checkForEmptyDownload)
    {
        bnet_Job_Abort(this);
        DownloadSink* sink = GetDownloadSink();
        const uint64_t overflowBytes = bytesInOverflow;
        if (overflowBytes + sink->GetBytesWritten() == 0)
        {
            const uint64_t emptyDownloadError = 0x3000000000008ULL;
            DownloadDiagnostic diagnostic;
            diagnostic.identifier = -1;
            diagnostic.message.length = 0;
            diagnostic.message.text[0] = '\0';
            diagnostic.detail.length = 0;
            diagnostic.detail.text[0] = '\0';
            bnet_DownloadFlow_CompleteWithError(this, emptyDownloadError, diagnostic);
        }
    }

    bnet_Sequence_bnet_ta_ThreadSafe_bnet_ta_ErrorPropagation_DoPump(this);
    if (!requestPending)
        return;

    if (!requestStarted)
    {
        const bool started = request->TryStart().started;
        requestStarted = started;
        if (!started)
            return;
    }

    if (requestPending)
    {
        requestPending = false;
        bnet_DownloadFlow_DownloadCdpChunk(this);
    }
}
}   // namespace ns_bnet_DownloadFlow_DoPump

// @f4 0x14261ce40
namespace ns_bnet_DownloadFlow_DownloadCdpChunk {
extern void *(*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void *);
extern void *bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity, bnet_Logger_s_maxDetail;
extern const char str_Appending_FixedString_with_nullptr[], str_FixedString_Warning_s_Add_BNET_FIXED_STR[], str_empty_39[], str_d[];
extern void bnet_Logger_Log_bnet_BdkMemoryLogT(int, const char *, ...);
extern void bnet_impl_detail_FixedString_Append_128_uint64(void *, const char *, size_t);
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char *);

namespace bnet {
class CallbackBase { public: virtual ~CallbackBase() {} };
class FileChunk;
template <class T> class UniquePtr {
public:
  T *ptr;
  void (*destroy)(T *);
  UniquePtr() : ptr(0), destroy(0) {}
  ~UniquePtr() {
    if (destroy)
      destroy(ptr);
  }
};
struct FixedText {
  size_t length;
  char text[512];
  FixedText() : length(0) { text[0] = 0; }
};
class HttpResponseInfo {
public:
  int status, code;
  size_t headerCapacity;
  FixedText headers;
  size_t messageCapacity;
  FixedText message;
  HttpResponseInfo() : status(-1), code(-1) {}
};

template <class Result, class Info> class Callback : public CallbackBase {
public:
  long long id;
  bool enabled;
  Result result;
  void *pending;
  Info info;
  Callback() : id(-1), enabled(false), pending(0) {}
  virtual ~Callback() {}
};
template <class Base, class Flow> class CallbackBind : public Base {
public:
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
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

template <unsigned N> struct FixedString {
    std::vector<char, HeapAllocator<char> > heap;
    size_t length;
    char local[N];
    FixedString() : length(0) { local[0] = 0; heap.clear(); }
    explicit FixedString(const char *text) : length(0) {
        local[0] = 0;
        heap.clear();
        append(text);
    }
    const char *data() const { return heap.capacity() ? heap.data() : local; }
    void append(const char *text) {
        if (!text) {
            if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
                bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_Appending_FixedString_with_nullptr);
            return;
        }
        bnet_impl_detail_FixedString_Append_128_uint64(this, text, bnet_impl_StringUtil_CodePointLength_char(text));
    }
};

struct ChunkInfo {
    size_t length, offset;
    FixedString<64> name;
};
struct Manifest {
    unsigned version, fileId;
    char description[0x88];
    FixedString<224> basePath;
    ChunkInfo *first, *last, *limit;
    size_t count;
    ChunkInfo local[1];
};
struct Job { virtual ~Job(); char state[16]; };
struct JobHandle {
    void *ptr;
    void (*destroy)(void *);
};
struct IJobCollection { virtual void Add(JobHandle &&); };
struct Service {
    virtual void Release();
    virtual void Start();
    virtual void Stop();
    virtual void *GetContext();
};
class DownloadFlow : public Job, public IJobCollection {
public:
    char state[0x190];
    void *buffer;
    bool ownsBuffer, waiting;
    Service *service;
    char context[0x208-0x1c8];
    FixedString<128> prefix;
    char requestState[0x2c8-0x2a8];
    Manifest *manifest;
    char transferState[0x14a8-0x2d0];
    size_t chunkIndex;
    void *file;
    void OnCdpChunkDownloaded();
    void bnet_DownloadFlow_DownloadCdpChunk();
};
typedef CallbackBind<Callback<UniquePtr<FileChunk>, HttpResponseInfo>, DownloadFlow> ChunkCallback;
struct ChunkRequest_bnet_FileDownloader_ctor {
    char state[0x408];
    ChunkRequest_bnet_FileDownloader_ctor(const char *, void *, unsigned, size_t, const CallbackBase &, void *const &, void *);
    static void *operator new(size_t, void *storage) { return storage; }
};
extern void bnet_FileChunk_GetNextChunk(void *, void *, unsigned);
extern unsigned long long bnet_DownloadFlow_StartDecrypt(DownloadFlow *);
extern void bnet_DownloadFlow_CompleteWithError(DownloadFlow *, unsigned long long, const HttpResponseInfo &);
extern void bnet_impl_detail_FixedString_format_32_1(FixedString<32> *, const char *, ...);
extern JobHandle *bnet_impl_UniquePtrFactory_Create_bnet_Job(JobHandle *, ChunkRequest_bnet_FileDownloader_ctor *);

static __forceinline void QueueChunk(DownloadFlow *flow, const char *url, void *buffer, size_t count,
                             const ChunkCallback &callback) {
    void *options = 0;
    void *context = flow->service->GetContext();
    ChunkRequest_bnet_FileDownloader_ctor *request = new (bnet_impl_Memory_s_allocator(sizeof(ChunkRequest_bnet_FileDownloader_ctor)))
        ChunkRequest_bnet_FileDownloader_ctor(url, buffer, 0x100400, count, callback, options, context);
    JobHandle storage;
    JobHandle *owned = bnet_impl_UniquePtrFactory_Create_bnet_Job(&storage, request);
    flow->Add(static_cast<JobHandle &&>(*owned));
}

// src: RTTI bnet::DownloadFlow
void DownloadFlow::bnet_DownloadFlow_DownloadCdpChunk() {
    if (!ownsBuffer) {
        waiting = true;
        return;
    }
    if (file) {
        bnet_FileChunk_GetNextChunk(file, buffer, 0x100400);
        return;
    }
    if (unsigned long long error = bnet_DownloadFlow_StartDecrypt(this)) {
        HttpResponseInfo info;
        bnet_DownloadFlow_CompleteWithError(this, error, info);
        return;
    }
    Manifest *metadata = manifest;
    size_t index = chunkIndex;
    const ChunkInfo &chunk = metadata->first != metadata->last ?
        metadata->first[index] : metadata->local[index];
    const char *basePath = metadata->basePath.data();
    FixedString<128> path(basePath);
    bnet_impl_detail_FixedString_Append_128_uint64(&path, prefix.data(), prefix.length);
    path.append(str_empty_39);
    FixedString<32> id;
    bnet_impl_detail_FixedString_format_32_1(&id, str_d, manifest->fileId);
    path.append(id.data());
    path.append(str_empty_39);
    path.append(chunk.name.data());
    ChunkCallback::Method method = &DownloadFlow::OnCdpChunkDownloaded;
    size_t count = chunk.length;
    void *destination = buffer;
    const char *url = path.data();
    QueueChunk(this, url, destination, count, ChunkCallback(this, method));
}
}
}   // namespace ns_bnet_DownloadFlow_DownloadCdpChunk

// @f4 0x14261dbc0
namespace ns_bnet_DownloadFlow_OnFileInfo {
namespace bnet {
class CallbackBase { public: virtual ~CallbackBase() {} };
class CdpKeyResult;
template <class T> class UniquePtr {
public:
  T *ptr;
  void (*destroy)(T *);
  UniquePtr() : ptr(0), destroy(0) {}
  ~UniquePtr() {
    if (destroy)
      destroy(ptr);
  }
};
struct FixedText {
  size_t length;
  char text[512];
  FixedText() : length(0) { text[0] = 0; }
};
class HttpResponseInfo {
public:
  int status, code;
  size_t headerCapacity;
  FixedText headers;
  size_t messageCapacity;
  FixedText message;
  HttpResponseInfo() : status(-1), code(-1) {}
};

template <class Result, class Info> class Callback : public CallbackBase {
public:
  long long id;
  bool enabled;
  Result result;
  void *pending;
  Info info;
  Callback() : id(-1), enabled(false), pending(0) {}
  virtual ~Callback() {}
};
template <class Base, class Flow> class CallbackBind : public Base {
public:
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
struct OwnedRequest {
  void *job;
  void (*destroy)(void *);
  ~OwnedRequest() {
    if (destroy)
      destroy(job);
    job = 0;
  }
};

struct OwnedJob {
  void *job;
  void (*destroy)(void *);
  ~OwnedJob() {
    if (destroy)
      destroy(job);
    job = 0;
  }
};
struct JobOptions {
  void *context;
  JobOptions() : context(0) {}
};
struct JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport {
  JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(OwnedJob &&);

private:
  JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(const JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport &);

public:
  ~JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport() {
    if (destroy)
      destroy(job);
    job = 0;
  }
  void *job;
  void (*destroy)(void *);
};

struct Job { virtual ~Job(); char jobState[16]; };
struct IJobCollection { virtual void Add(JobHandle_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport); };
struct Counts {
    virtual void Destroy() = 0;
    virtual void Free() = 0;
    long strong, weak;
};
struct Session;
struct SessionRef {
    Session* session;
    Counts* counts;
    ~SessionRef() {
        Counts* c = counts;
        if (c && !_InterlockedDecrement(&c->strong)) {
            c->Destroy();
            if (!_InterlockedDecrement(&c->weak)) c->Free();
        }
    }
};
struct DownloadMetadata { char manifest[0x1a8]; size_t keyLength; };
struct OwnedMetadata { DownloadMetadata* metadata; void (*release)(void*); };
struct DownloadConnection { SessionRef bnet_UserProvider_GetUser(); char weakHandle[0x10]; };
struct DownloadContext { char settings[0xb0]; };
class DownloadFlow : public Job, public IJobCollection {
public:
    char state[0x1a8 - 0x20];
    char service[0x20];
    DownloadConnection connection;
    DownloadContext context;
    unsigned keyIndex;
    char keyState[0x34];
    unsigned phase;
    OwnedMetadata response;
    char transfer[0x101938 - 0x2d8];
    bool cancelled;
    void bnet_DownloadFlow_OnKeyInfo();
    void OnFileInfo(void*, OwnedMetadata&, unsigned long long, const HttpResponseInfo&);
};
typedef CallbackBind<Callback<UniquePtr<CdpKeyResult>, HttpResponseInfo>, DownloadFlow> KeyCallback;
extern void bnet_DownloadFlow_CompleteWithError(DownloadFlow*, unsigned long long, const HttpResponseInfo&);
extern OwnedMetadata* bnet_UniquePtr_bnet_CdpFileInfoResult_operator_assign(OwnedMetadata*, OwnedMetadata*);
extern void bnet_DownloadFlow_SetFileTransferCompleted(DownloadFlow*);
extern void bnet_DownloadFlow_SendChunk(DownloadFlow*);
extern void* bnet_impl_Memory_New_CdpKeyRequest(void*, Session*, DownloadContext&, const unsigned*, const KeyCallback&);
extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(void*);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest&&, JobOptions);

// src: RTTI bnet::DownloadFlow
void DownloadFlow::OnFileInfo(void*, OwnedMetadata& metadata, unsigned long long error, const HttpResponseInfo& info)
{
    if (error) {
        bnet_DownloadFlow_CompleteWithError(this, error, info);
        return;
    }
    if (cancelled) {
        bnet_DownloadFlow_CompleteWithError(this, 0x3000000000008ULL, HttpResponseInfo());
        return;
    }
    bnet_UniquePtr_bnet_CdpFileInfoResult_operator_assign(&response, &metadata);
    if (!response.metadata->keyLength) {
        phase = 3;
        bnet_DownloadFlow_SetFileTransferCompleted(this);
        bnet_DownloadFlow_SendChunk(this);
        return;
    }
    SessionRef session = connection.bnet_UserProvider_GetUser();
    if (session.session) {
        KeyCallback::Method method = &DownloadFlow::bnet_DownloadFlow_OnKeyInfo;
        Add(bnet_TransportFactory_Create(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
            bnet_impl_Memory_New_CdpKeyRequest(service, session.session, context, &keyIndex, KeyCallback(this, method))),
            JobOptions()));
    } else {
        bnet_DownloadFlow_CompleteWithError(this, 0x2000000000003ULL, info);
    }
}
}
}   // namespace ns_bnet_DownloadFlow_OnFileInfo

// @f4 0x14261de20
namespace ns_bnet_DownloadFlow_OnKeyInfo {
// src: reasoned from PC PDB neighbourhood f4blk (bnet DownloadFlow callback plumbing).

struct CallbackOwnedPointer {
    void* pointer;
    void* release;
};

CallbackOwnedPointer* __cdecl MoveCallbackOwnedPointer(
    CallbackOwnedPointer* dst, CallbackOwnedPointer* src);

extern "C" void bnet_DownloadFlow_CompleteWithError(void* flow, void* constVal, void* descriptor);

// The default descriptor local.  Fields written at offsets 0x00, 0x10, 0x18,
// 0x220, 0x228.  The struct's real extent is 0x430 bytes.
struct DefaultDescriptor {
    unsigned __int64 first;       // +0x00 = 0xffffffffffffffff
    unsigned char   pad[0x8];     // +0x08..+0x0f
    unsigned __int64 zero1;       // +0x10 = 0
    unsigned char   zeroByte;     // +0x18 = 0
    unsigned char   pad2[0x207];  // +0x19..+0x21f
    unsigned __int64 zero2;       // +0x220 = 0
    unsigned char   zeroByte2;    // +0x228 = 0
    unsigned char   rest[0x207];  // +0x229..+0x42f
};

// bnet DownloadFlow-like object.  Fields touched by this function, at real offsets.
struct Flow {
    unsigned char pad[0x1a0];
    void* vtable;                 // +0x1a0, virtual call slot 0
    unsigned char pad2[0xe8];     // -> +0x290
    void* arg2;                   // +0x290
    void* arg3;                   // +0x298
    unsigned char pad3[0x101938 - 0x2a0];
    unsigned char flag;           // +0x101938
};

void bnet_DownloadFlow_OnKeyInfo(Flow* flow, void* arg2, CallbackOwnedPointer* arg3,
                   CallbackOwnedPointer* owned, void* param5)
{
    Flow* rbx = flow;
    if (owned)
    {
        bnet_DownloadFlow_CompleteWithError(flow, owned, param5);
        return;
    }
    if (flow->flag)
    {
        DefaultDescriptor d;
        d.first = 0xffffffffffffffffULL;
        d.zero1 = 0;
        d.zeroByte = 0;
        d.zero2 = 0;
        d.zeroByte2 = 0;
        bnet_DownloadFlow_CompleteWithError(flow, (void*)0x3000000000008ULL, &d);
        return;
    }
    MoveCallbackOwnedPointer(
        (CallbackOwnedPointer*)((char*)flow + 0x2e0), arg3);
    void* vtable = *(void**)flow->vtable;
    ((void (__cdecl*)(Flow*, void*, void*))vtable)(
        (Flow*)((char*)flow + 0x1a0), flow->arg2, flow->arg3);
}
}   // namespace ns_bnet_DownloadFlow_OnKeyInfo

// @f4 0x14261dfa0
namespace ns_bnet_DownloadFlow_SendChunk {
extern void* (__cdecl *bnet_impl_Memory_s_allocator)(unsigned __int64);


namespace bnet
{
enum class BNetError : unsigned __int64 {};

struct HttpResponseText
{
    HttpResponseText() : uiLength(0) { text[0] = '\0'; }
    unsigned __int64 uiLength;
    char text[0x208];
};

struct HttpResponseInfo
{
    HttpResponseInfo() : iStatus(-1), unknown004(-1) {}
    int iStatus;
    int unknown004;
    uint8_t unknown008[0x10 - 0x8];
    HttpResponseText message;
    HttpResponseText context;
};

struct IDownloader { uint8_t unknown000[0xf0]; };

namespace _impl
{
struct Mutex { uint8_t m_criticalSection[0x28]; };
struct SharedMutex { uint8_t unknown000[0x10]; Mutex mutex; };
}
}

// src: reasoned from the placement allocation and constructor failure cleanup
namespace operator_delete_jsoncpp
{
struct PlacementAllocator
{
    static void* operator new(size_t, void* apMem) { return apMem; }
    static void operator delete(void* apPtr, void* apMem);
};
}

namespace bnet_FileChunk_ctor
{
struct FileChunk : operator_delete_jsoncpp::PlacementAllocator
{
    FileChunk(bnet::IDownloader* apDownloader, unsigned char* apBuffer, unsigned __int64 auiChunkSize, unsigned __int64 auiRemaining, bnet::_impl::SharedMutex* apSharedMutex);

    bnet::IDownloader* m_fileDownloader;
    bnet::_impl::SharedMutex* m_fileDownloaderMutex;
    unsigned char* m_buffer;
    unsigned __int64 m_bytesRead;
    unsigned __int64 m_bytesToRead;
    bool m_chunkRequested;
};
}

namespace bnet
{
using bnet_FileChunk_ctor::FileChunk;

class BaseCallback;

template <class ObjectType>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(0), m_deleter(0) {}
    UniquePtr(ObjectType* apPtr, void (*apDeleter)(ObjectType*)) : m_ptr(apPtr), m_deleter(apDeleter) {}
    ~UniquePtr() { if (m_deleter) m_deleter(m_ptr); }


    UniquePtr& operator=(UniquePtr&& arOther)
    {
        void (*pOldDeleter)(ObjectType*) = m_deleter;
        m_deleter = arOther.m_deleter;
        arOther.m_deleter = pOldDeleter;
        ObjectType* pOldObject = m_ptr;
        m_ptr = arOther.m_ptr;
        arOther.m_ptr = pOldObject;
        if (pOldDeleter)
            pOldDeleter(pOldObject);
        arOther.m_ptr = 0;
        return *this;
    }

    ObjectType* operator->() const { return m_ptr; }
    ObjectType* m_ptr;
    void (*m_deleter)(ObjectType*);
};

class BaseCallback
{
public:
    virtual ~BaseCallback();
    virtual void Call();
    virtual UniquePtr<BaseCallback> BaseClone() const;
    virtual BNetError GetError() const;
};

template <class Stored, class Argument>
class Callback : public BaseCallback
{
public:
    void SetResult(Stored&& arVal)
    {
        bHasStored = true;
        stored = std::move(arVal);
    }
    uint8_t unknown008[0x10 - 0x8];
    bool bHasStored;
    uint8_t unknown011[0x18 - 0x11];
    Stored stored;
};

class CallbackProvider
{
public:
    virtual ~CallbackProvider();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual UniquePtr<Callback<UniquePtr<FileChunk>, HttpResponseInfo>> unknownVirtual020();
};

class ChunkSender
{
public:
    virtual ~ChunkSender();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018(UniquePtr<BaseCallback>&&);
};

class DownloadFlow
{
    void SendChunk();

    uint8_t unknown000[0x1a0];
    IDownloader downloader;
    unsigned char* pBuffer;
    uint8_t unknown298[0x2a0 - 0x298];
    unsigned __int64 uiChunkSize;
    ChunkSender* pSender;
    CallbackProvider* pCallbackProvider;
    uint8_t unknown2b8[0x2d8 - 0x2b8];
    unsigned __int64 uiRemaining;
    uint8_t unknown2e0[0x1500 - 0x2e0];
    FileChunk* pCurrentChunk;
    uint8_t unknown1508[0x101930 - 0x1508];
    _impl::SharedMutex* pSharedMutex;
};
}

using namespace bnet;

void bnet_DownloadFlow_CompleteWithError(DownloadFlow* apFlow, BNetError aError, const HttpResponseInfo& arInfo);
void bnet_impl_Mutex_lock(_impl::Mutex* apMutex);
void bnet_impl_Mutex_unlock(_impl::Mutex* apMutex);
UniquePtr<BaseCallback> bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_FileChunk(UniquePtr<Callback<UniquePtr<FileChunk>, HttpResponseInfo>>&& arCallback);
void DefaultDeleteFileChunk(FileChunk* apChunk);

struct ScopedLock
{
    _impl::SharedMutex* m_mutex;
    explicit ScopedLock(_impl::SharedMutex* apMutex) : m_mutex(apMutex) { if (m_mutex) bnet_impl_Mutex_lock(&m_mutex->mutex); }
    ~ScopedLock() { if (m_mutex) bnet_impl_Mutex_unlock(&m_mutex->mutex); }
};

static inline void DispatchCallback(ChunkSender* apSender, UniquePtr<BaseCallback>&& arCallback)
{
    if (apSender)
        apSender->unknownVirtual018(std::move(arCallback));
    else
        arCallback->Call();
}

UniquePtr<FileChunk> bnet_impl_UniquePtrFactory_Create_bnet_FileChunk(FileChunk* apPtr)
{
    try
    {
        return UniquePtr<FileChunk>(apPtr, apPtr ? &DefaultDeleteFileChunk : 0);
    }
    catch (...)
    {
        if (apPtr)
            DefaultDeleteFileChunk(apPtr);
        throw;
    }
}

// src: PDB 1.10.155
void DownloadFlow::SendChunk()
{
    UniquePtr<Callback<UniquePtr<FileChunk>, HttpResponseInfo>> spCallback = pCallbackProvider->unknownVirtual020();
    if (uiRemaining < uiChunkSize)
    {
        HttpResponseInfo info;
        bnet_DownloadFlow_CompleteWithError(this, static_cast<BNetError>(0x17000000000005ULL), info);
        return;
    }

    uiRemaining -= uiChunkSize;
    {
        ScopedLock guard(pSharedMutex);
        if (pCurrentChunk)
            pCurrentChunk->m_fileDownloader = 0;
    }

    UniquePtr<FileChunk> spChunk = bnet_impl_UniquePtrFactory_Create_bnet_FileChunk(new (bnet_impl_Memory_s_allocator(sizeof(FileChunk))) FileChunk(&downloader, pBuffer, uiChunkSize, uiRemaining, pSharedMutex));

    pCurrentChunk = spChunk.m_ptr;
    spCallback->SetResult(std::move(spChunk));
    DispatchCallback(pSender, bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_FileChunk(std::move(spCallback)));
}
}   // namespace ns_bnet_DownloadFlow_SendChunk

// @f4 0x14261e1c0
namespace ns_bnet_DownloadFlow_SetFileTransferCompleted {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

namespace bnet_std {
struct void_t {};
}

namespace bnet {

// Length-prefixed string with inline storage.
template <int N>
struct FixedString {
    uint64_t length;                     // +0x00
    char text[N];                        // +0x08
    FixedString() : length(0) { text[0] = 0; }
};

// Status of an HTTP exchange handed to callbacks and error reports.
class HttpResponseInfo {
public:
    int32_t status;                      // +0x00
    int32_t error;                       // +0x04
    uint64_t unk08;                      // +0x08 not identified yet
    FixedString<0x208> message;          // +0x10
    FixedString<0x200> detail;           // +0x220
    HttpResponseInfo() : status(-1), error(-1) {}
};

// Reference-count block shared by the strong and weak pointers.
class RefCount {
public:
    virtual void Destroy();
    virtual void DeleteThis();
    long uses;                           // +0x08
    long weaks;                          // +0x0C
    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&weaks, -1) - 1 == 0)
            DeleteThis();
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&uses, -1) - 1 == 0)
        {
            Destroy();
            ReleaseWeak();
        }
    }
};

template <class T>
class SharedPtr {
public:
    T* object;                           // +0x00
    RefCount* count;                     // +0x08
    ~SharedPtr()
    {
        if (count)
            count->Release();
    }
};

template <class T>
class WeakPtr {
public:
    T* object;                           // +0x00
    RefCount* count;                     // +0x08
    SharedPtr<T> bnet_UserProvider_GetUser() const;  // lock
};

// Type-erased owner: an object and the function that destroys it.
struct OwnedRequest {
    void* object;                        // +0x00
    void (*destroy)(void*);              // +0x08
    ~OwnedRequest()
    {
        if (destroy)
            destroy(object);
    }
};

struct OwnedJob {
    void* object;                        // +0x00
    void (*destroy)(void*);              // +0x08
    ~OwnedJob()
    {
        if (destroy)
            destroy(object);
        object = 0;
    }
};

struct JobHandle {
    void* object;                        // +0x00
    void* owner;                         // +0x08
    JobHandle() {}
};

template <class R, class A>
class Callback {
public:
    int64_t id;                          // +0x08
    bool done;                           // +0x10
    uint64_t unk18;                      // +0x18 not identified yet
    A info;                              // +0x20
    Callback() : id(-1), done(false), unk18(0) {}
    virtual ~Callback() {}
    virtual void Invoke(const A& info) = 0;
};

template <class C, class T>
class CallbackBind : public C {
public:
    typedef void (T::*Method)(const HttpResponseInfo&);
    T* target;                           // +0x448
    Method method;                       // +0x450
    CallbackBind(T* t, Method m) : target(t), method(m) {}
    virtual void Invoke(const HttpResponseInfo& info) { (target->*method)(info); }
};

class Session;
class RequestContext;

}

// HTTP request job. The shared symbol map binds its constructor with integer
// parameters: session, request context, host, path, method, callback.
class LocalC {
public:
    LocalC(int64_t session, int64_t context, int64_t host, int64_t path, int method,
                int64_t callback);
    uint8_t unk00[0x22668];              // not identified yet
};

namespace bnet {


OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(LocalC* request);
struct JobOwner {
    void* object;                        // +0x00
    JobOwner() : object(0) {}
};
OwnedJob bnet_TransportFactory_Create(const OwnedRequest& request, JobOwner owner);
JobHandle bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(const OwnedJob& job);

class Job {
public:
    virtual void JobUnk0();
    uint64_t unk08[2];                   // +0x08 not identified yet
};

class IJobCollection {
public:
    virtual void Add(const JobHandle& job);
    void Queue(const JobHandle& job) { Add(job); }
    uint64_t unk08[0x31];                // +0x08 not identified yet
};

class RequestContext {
public:
    uint64_t unk00[4];                   // not identified yet
};

class DownloadFlow : public Job, public IJobCollection {
public:
    RequestContext context;              // +0x1A8
    WeakPtr<Session> session;            // +0x1C8
    const char* hostBegin;               // +0x1D8
    uint64_t unk1E0;                     // +0x1E0 not identified yet
    const char* hostEnd;                 // +0x1E8
    uint64_t unk1F0;                     // +0x1F0 not identified yet
    char hostEmpty[8];                   // +0x1F8

    const char* Host() const { return hostEnd == hostBegin ? hostEmpty : hostBegin; }
    void CompleteWithError(uint64_t code, HttpResponseInfo* info);
    void OnDownloadStatIncremented(const HttpResponseInfo& info);
    void SetFileTransferCompleted();
};

// Tells the server that the content was downloaded: posts
// /ugc-content/increment-downloads on the session and queues the request as a
// job of this flow; without a live session the flow fails with an error.
// src: SetFileTransferCompleted (class from RTTI bnet::DownloadFlow)
void DownloadFlow::SetFileTransferCompleted()
{
    SharedPtr<Session> live = session.bnet_UserProvider_GetUser();
    Session* active = live.object;
    if (active)
    {
        void (DownloadFlow::*method)(const HttpResponseInfo&) = &DownloadFlow::OnDownloadStatIncremented;
        const char* host = Host();
        CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, DownloadFlow> callback(this, method);
        void* memory = bnet_impl_Memory_s_allocator(sizeof(LocalC));
        Queue(bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(bnet_TransportFactory_Create(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
            new (memory) LocalC(
                reinterpret_cast<int64_t>(active), reinterpret_cast<int64_t>(&context),
                reinterpret_cast<int64_t>(host),
                reinterpret_cast<int64_t>("/ugc-content/increment-downloads"), 2,
                reinterpret_cast<int64_t>(&callback))), JobOwner())));
    }
    else
    {
        HttpResponseInfo info;
        CompleteWithError(0x2000000000003ULL, &info);
    }
}

}
}   // namespace ns_bnet_DownloadFlow_SetFileTransferCompleted

// @f4 0x14261e470
namespace ns_bnet_DownloadFlow_StartDecrypt {
// src: PC_PDB_2019 0x14261e470

extern "C" void (*bnet_impl_detail_ToValue_ctor_helper)(void* data);

struct SSOString
{
    uint8_t* data;
    uint8_t* end;
    uint64_t unk10;
    uint64_t size;
    uint8_t buffer[0x20];

    ~SSOString()
    {
        if (data != end)
            end = data;
        size = 0;
        if (data != 0)
            bnet_impl_detail_ToValue_ctor_helper(data);
    }
};

struct State
{
    SSOString first;
    SSOString second;
};

struct Owner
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
    State* state;
    uint64_t unk2e8;
    uint64_t output;
    uint64_t unk2f8;
};

void std_vector_operator_assign_uchar(SSOString* destination, SSOString* source);
int CryptLibrary_Encryptor_StartDecrypt(const uint8_t* first, uint64_t firstSize, const uint8_t* second, void* result);

uint64_t bnet_DownloadFlow_StartDecrypt(Owner* owner)
{
    State* state = owner->state;

    SSOString local;
    local.data = 0;
    local.end = 0;
    local.unk10 = 0;
    local.size = 0;

    SSOString& source = state->second;
    std_vector_operator_assign_uchar(&local, &source);

    if (source.data == source.end) {
        for (uint64_t i = 0; i < source.size; ++i) {
            uint8_t* destination = &local.buffer[0] + i;
            uint8_t* src = source.buffer;
            if (destination != 0)
                *destination = src[i];
        }
    }
    local.size = source.size;

    uint8_t* secondData = local.data != local.end ? local.data : local.buffer;

    SSOString& first = owner->state->first;
    uint64_t firstSize = first.size;
    uint8_t* firstData = first.data != first.end ? first.data : first.buffer;
    uint64_t result = CryptLibrary_Encryptor_StartDecrypt(firstData, firstSize, secondData, &owner->output) != 0 ? 0x15000000000000ull : 0;

    return result;
}
}   // namespace ns_bnet_DownloadFlow_StartDecrypt
