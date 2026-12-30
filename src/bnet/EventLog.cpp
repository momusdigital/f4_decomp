// Functions of bnet/EventLog in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <algorithm>
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <vector>
#include <stdarg.h>
#include <cstdarg>
#include "shared/CbBase.h"

// @f4 0x142607670
// Returns the short name of a Bethesda.net environment ("dev", "test", "int", "lt", "lt2", "cert", "stg", "prod");
// an empty string for anything else.

const char* bnet_EventLog_BnetEnvironmentEnumToString(uint8_t a_environment)
{
	switch (a_environment) {
	case 0:
		return "dev";
	case 1:
		return "test";
	case 2:
		return "int";
	case 6:
		return "lt";
	case 7:
		return "lt2";
	case 4:
		return "cert";
	case 3:
		return "stg";
	case 5:
		return "prod";
	case 8:
		return "";
	}
	return "";
}

// @f4 0x142607700
namespace ns_bnet_EventLog_DoLogEvent {
extern "C" __declspec(dllimport) uint64_t __stdcall _Xtime_get_ticks(void);

void bnet_EventLog_DoLogEvent_chrono(__int64, __int64, __int64, __int64, __int64, __int64, __int64);

struct Scratch {
    volatile uint32_t zero; // +0x0
    uint8_t rest[12];
};

__int64 bnet_EventLog_DoLogEvent(__int64 a0, __int64 a1, __int64 a2, __int64 a3, __int64 a4, __int64 a5)
{
    Scratch scratch;
    scratch.zero = 0;
    uint64_t ticks = _Xtime_get_ticks();
    bnet_EventLog_DoLogEvent_chrono(a0, a1, a2, (__int64)ticks, a3, a4, a5);
    return a0;
}
}   // namespace ns_bnet_EventLog_DoLogEvent

// @f4 0x142607980
extern const char str_empty[];

const char* bnet_EventLog_EventTypeEnumToLoggingString(uint64_t index)
{
    switch (index)
    {
    case 0:
        return "game_start";
    case 1:
        return "game_stop";
    case 2:
        return "login";
    case 3:
        return "logout";
    case 4:
        return "game_heartbeat";
    default:
        return str_empty;
    }
}

// @f4 0x1426079d0
namespace ns_bnet_EventLog_GetBILoggingPlatform {
// The object whose dword at 0x630 is read; the earlier bytes are named by
// offset so the field lands at the right place.
struct SomeData {
    uint64_t data000;  // 0x000
    uint64_t data008;  // 0x008
    uint64_t data010;  // 0x010
    uint64_t data018;  // 0x018
    uint64_t data020;  // 0x020
    uint64_t data028;  // 0x028
    uint64_t data030;  // 0x030
    uint64_t data038;  // 0x038
    uint64_t data040;  // 0x040
    uint64_t data048;  // 0x048
    uint64_t data050;  // 0x050
    uint64_t data058;  // 0x058
    uint64_t data060;  // 0x060
    uint64_t data068;  // 0x068
    uint64_t data070;  // 0x070
    uint64_t data078;  // 0x078
    uint64_t data080;  // 0x080
    uint64_t data088;  // 0x088
    uint64_t data090;  // 0x090
    uint64_t data098;  // 0x098
    uint64_t data0a0;  // 0x0a0
    uint64_t data0a8;  // 0x0a8
    uint64_t data0b0;  // 0x0b0
    uint64_t data0b8;  // 0x0b8
    uint64_t data0c0;  // 0x0c0
    uint64_t data0c8;  // 0x0c8
    uint64_t data0d0;  // 0x0d0
    uint64_t data0d8;  // 0x0d8
    uint64_t data0e0;  // 0x0e0
    uint64_t data0e8;  // 0x0e8
    uint64_t data0f0;  // 0x0f0
    uint64_t data0f8;  // 0x0f8
    uint64_t data100;  // 0x100
    uint64_t data108;  // 0x108
    uint64_t data110;  // 0x110
    uint64_t data118;  // 0x118
    uint64_t data120;  // 0x120
    uint64_t data128;  // 0x128
    uint64_t data130;  // 0x130
    uint64_t data138;  // 0x138
    uint64_t data140;  // 0x140
    uint64_t data148;  // 0x148
    uint64_t data150;  // 0x150
    uint64_t data158;  // 0x158
    uint64_t data160;  // 0x160
    uint64_t data168;  // 0x168
    uint64_t data170;  // 0x170
    uint64_t data178;  // 0x178
    uint64_t data180;  // 0x180
    uint64_t data188;  // 0x188
    uint64_t data190;  // 0x190
    uint64_t data198;  // 0x198
    uint64_t data1a0;  // 0x1a0
    uint64_t data1a8;  // 0x1a8
    uint64_t data1b0;  // 0x1b0
    uint64_t data1b8;  // 0x1b8
    uint64_t data1c0;  // 0x1c0
    uint64_t data1c8;  // 0x1c8
    uint64_t data1d0;  // 0x1d0
    uint64_t data1d8;  // 0x1d8
    uint64_t data1e0;  // 0x1e0
    uint64_t data1e8;  // 0x1e8
    uint64_t data1f0;  // 0x1f0
    uint64_t data1f8;  // 0x1f8
    uint64_t data200;  // 0x200
    uint64_t data208;  // 0x208
    uint64_t data210;  // 0x210
    uint64_t data218;  // 0x218
    uint64_t data220;  // 0x220
    uint64_t data228;  // 0x228
    uint64_t data230;  // 0x230
    uint64_t data238;  // 0x238
    uint64_t data240;  // 0x240
    uint64_t data248;  // 0x248
    uint64_t data250;  // 0x250
    uint64_t data258;  // 0x258
    uint64_t data260;  // 0x260
    uint64_t data268;  // 0x268
    uint64_t data270;  // 0x270
    uint64_t data278;  // 0x278
    uint64_t data280;  // 0x280
    uint64_t data288;  // 0x288
    uint64_t data290;  // 0x290
    uint64_t data298;  // 0x298
    uint64_t data2a0;  // 0x2a0
    uint64_t data2a8;  // 0x2a8
    uint64_t data2b0;  // 0x2b0
    uint64_t data2b8;  // 0x2b8
    uint64_t data2c0;  // 0x2c0
    uint64_t data2c8;  // 0x2c8
    uint64_t data2d0;  // 0x2d0
    uint64_t data2d8;  // 0x2d8
    uint64_t data2e0;  // 0x2e0
    uint64_t data2e8;  // 0x2e8
    uint64_t data2f0;  // 0x2f0
    uint64_t data2f8;  // 0x2f8
    uint64_t data300;  // 0x300
    uint64_t data308;  // 0x308
    uint64_t data310;  // 0x310
    uint64_t data318;  // 0x318
    uint64_t data320;  // 0x320
    uint64_t data328;  // 0x328
    uint64_t data330;  // 0x330
    uint64_t data338;  // 0x338
    uint64_t data340;  // 0x340
    uint64_t data348;  // 0x348
    uint64_t data350;  // 0x350
    uint64_t data358;  // 0x358
    uint64_t data360;  // 0x360
    uint64_t data368;  // 0x368
    uint64_t data370;  // 0x370
    uint64_t data378;  // 0x378
    uint64_t data380;  // 0x380
    uint64_t data388;  // 0x388
    uint64_t data390;  // 0x390
    uint64_t data398;  // 0x398
    uint64_t data3a0;  // 0x3a0
    uint64_t data3a8;  // 0x3a8
    uint64_t data3b0;  // 0x3b0
    uint64_t data3b8;  // 0x3b8
    uint64_t data3c0;  // 0x3c0
    uint64_t data3c8;  // 0x3c8
    uint64_t data3d0;  // 0x3d0
    uint64_t data3d8;  // 0x3d8
    uint64_t data3e0;  // 0x3e0
    uint64_t data3e8;  // 0x3e8
    uint64_t data3f0;  // 0x3f0
    uint64_t data3f8;  // 0x3f8
    uint64_t data400;  // 0x400
    uint64_t data408;  // 0x408
    uint64_t data410;  // 0x410
    uint64_t data418;  // 0x418
    uint64_t data420;  // 0x420
    uint64_t data428;  // 0x428
    uint64_t data430;  // 0x430
    uint64_t data438;  // 0x438
    uint64_t data440;  // 0x440
    uint64_t data448;  // 0x448
    uint64_t data450;  // 0x450
    uint64_t data458;  // 0x458
    uint64_t data460;  // 0x460
    uint64_t data468;  // 0x468
    uint64_t data470;  // 0x470
    uint64_t data478;  // 0x478
    uint64_t data480;  // 0x480
    uint64_t data488;  // 0x488
    uint64_t data490;  // 0x490
    uint64_t data498;  // 0x498
    uint64_t data4a0;  // 0x4a0
    uint64_t data4a8;  // 0x4a8
    uint64_t data4b0;  // 0x4b0
    uint64_t data4b8;  // 0x4b8
    uint64_t data4c0;  // 0x4c0
    uint64_t data4c8;  // 0x4c8
    uint64_t data4d0;  // 0x4d0
    uint64_t data4d8;  // 0x4d8
    uint64_t data4e0;  // 0x4e0
    uint64_t data4e8;  // 0x4e8
    uint64_t data4f0;  // 0x4f0
    uint64_t data4f8;  // 0x4f8
    uint64_t data500;  // 0x500
    uint64_t data508;  // 0x508
    uint64_t data510;  // 0x510
    uint64_t data518;  // 0x518
    uint64_t data520;  // 0x520
    uint64_t data528;  // 0x528
    uint64_t data530;  // 0x530
    uint64_t data538;  // 0x538
    uint64_t data540;  // 0x540
    uint64_t data548;  // 0x548
    uint64_t data550;  // 0x550
    uint64_t data558;  // 0x558
    uint64_t data560;  // 0x560
    uint64_t data568;  // 0x568
    uint64_t data570;  // 0x570
    uint64_t data578;  // 0x578
    uint64_t data580;  // 0x580
    uint64_t data588;  // 0x588
    uint64_t data590;  // 0x590
    uint64_t data598;  // 0x598
    uint64_t data5a0;  // 0x5a0
    uint64_t data5a8;  // 0x5a8
    uint64_t data5b0;  // 0x5b0
    uint64_t data5b8;  // 0x5b8
    uint64_t data5c0;  // 0x5c0
    uint64_t data5c8;  // 0x5c8
    uint64_t data5d0;  // 0x5d0
    uint64_t data5d8;  // 0x5d8
    uint64_t data5e0;  // 0x5e0
    uint64_t data5e8;  // 0x5e8
    uint64_t data5f0;  // 0x5f0
    uint64_t data5f8;  // 0x5f8
    uint64_t data600;  // 0x600
    uint64_t data608;  // 0x608
    uint64_t data610;  // 0x610
    uint64_t data618;  // 0x618
    uint64_t data620;  // 0x620
    uint64_t data628;  // 0x628
    uint32_t field630;  // 0x630
};

struct Some;

SomeData* bnet_GlobalInfo_GetProduct(Some* self);

int bnet_EventLog_GetBILoggingPlatform(Some* self)
{
    SomeData* p = bnet_GlobalInfo_GetProduct(self);
    if (p->field630 != 0) {
        p = bnet_GlobalInfo_GetProduct(self);
        return p->field630;
    }
    return 1;
}
}   // namespace ns_bnet_EventLog_GetBILoggingPlatform

// @f4 0x142607b00
namespace ns_bnet_EventLog_LogDelayedGameStartEvent {
struct Object
{
    ~Object();

    void* data;
};

extern const char str_empty;

Object bnet_EventLog_DoLogEvent_chrono(void* owner, void* arg1, void* arg2,
                               const char* name1, const char* name2, void* arg3);

Object bnet_EventLog_LogDelayedGameStartEvent(void* arg1, void* arg2, void* arg3)
{
    return bnet_EventLog_DoLogEvent_chrono(0, arg1, arg2, &str_empty, &str_empty, arg3);
}
}   // namespace ns_bnet_EventLog_LogDelayedGameStartEvent

// @f4 0x142607b40
namespace ns_bnet_EventLog_LogDelayedGameStopEvent {
extern unsigned char str_empty[];

void bnet_EventLog_DoLogEvent_chrono(__int64, __int64, __int64, __int64, __int64, __int64, __int64);

struct ZeroCell
{
    volatile uint32_t value;
    uint8_t rest[12];
};

uint64_t bnet_EventLog_LogDelayedGameStopEvent(uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4)
{
    ZeroCell cell;
    (&cell.value)[0] = 0;
    bnet_EventLog_DoLogEvent_chrono((__int64)a1, 1, (__int64)a2, (__int64)a3,
                  (__int64)(uint64_t)&str_empty,
                  (__int64)(uint64_t)&str_empty, (__int64)a4);
    return a1;
}
}   // namespace ns_bnet_EventLog_LogDelayedGameStopEvent

// @f4 0x142607b80
namespace ns_bnet_EventLog_LogDelayedUserEvent_char {
__int64 bnet_User_GetId(__int64);
void bnet_EventLog_DoLogEvent_chrono(__int64, __int64, __int64, __int64, __int64, __int64, __int64);

struct Scratch {
    volatile uint32_t zero;
    uint8_t rest[12];
};

__int64 bnet_EventLog_LogDelayedUserEvent_char(__int64 a0, __int64 a1, __int64 a2, uint8_t a3, __int64 a4, __int64 a5)
{
    Scratch scratch;
    scratch.zero = 0;
    __int64 v = bnet_User_GetId(a1);
    bnet_EventLog_DoLogEvent_chrono(a0, ((a3 != 0) ? (__int64)-1 : (__int64)0) + 3, 0, a4, v, a2, a5);
    return a0;
}
}   // namespace ns_bnet_EventLog_LogDelayedUserEvent_char

// @f4 0x142607bf0
namespace ns_bnet_EventLog_LogDelayedUserEvent {
extern const char str_empty[];

struct Source;
void* bnet_User_GetId(Source* source);

// A value wrapped in a class, passed along as it is.
struct Wrapped {
    void* value;
};

// The object this function returns.  bnet_EventLog_DoLogEvent_chrono fills it in from a kind, a described value, a text and the
// two values the caller passed.
struct Built {
    Built(uint64_t kind, Wrapped data, void* described, const char* text, void* extra)
    {
        bnet_EventLog_DoLogEvent_chrono(kind, 0, data, described, text, extra);
    }
    ~Built();

    void bnet_EventLog_DoLogEvent_chrono(uint64_t kind, uint64_t unused, Wrapped data, void* described, const char* text, void* extra);

    void* content;
};

Built bnet_EventLog_LogDelayedUserEvent(Source* source, bool flag, Wrapped data, void* extra)
{
    Built built(flag ? 2 : 3, data, bnet_User_GetId(source), str_empty, extra);
    return built;
}
}   // namespace ns_bnet_EventLog_LogDelayedUserEvent

// @f4 0x142607c60
namespace ns_bnet_EventLog_LogGameStartEvent {
extern unsigned char str_empty[];

uint64_t bnet_EventLog_DoLogEvent(uint64_t, uint32_t, int64_t, uint64_t, uint64_t, uint64_t) throw();

struct ZeroCell
{
    volatile uint32_t value; // +0x0
    uint8_t rest[12]; // +0x4
};

int64_t bnet_EventLog_LogGameStartEvent(uint64_t a1, uint64_t a2, int64_t a3)
{
    ZeroCell cell;
    (&cell.value)[0] = 0;
    bnet_EventLog_DoLogEvent(a1, 0, a2, (uint64_t)&str_empty, (uint64_t)&str_empty, a3);
    return a1;
}
}   // namespace ns_bnet_EventLog_LogGameStartEvent

// @f4 0x142607ca0
namespace ns_bnet_EventLog_LogGameStopEvent {
extern unsigned char str_empty[];

uint64_t bnet_EventLog_DoLogEvent(uint64_t, uint32_t, int64_t, uint64_t, uint64_t, uint64_t) throw();

struct ZeroCell
{
    volatile uint32_t value; // +0x0
    uint8_t rest[12]; // +0x4
};

int64_t bnet_EventLog_LogGameStopEvent(uint64_t a1, uint64_t a2, int64_t a3)
{
    ZeroCell cell;
    (&cell.value)[0] = 0;
    bnet_EventLog_DoLogEvent(a1, 1, a2, (uint64_t)&str_empty, (uint64_t)&str_empty, a3);
    return a1;
}
}   // namespace ns_bnet_EventLog_LogGameStopEvent

// @f4 0x142607ce0
namespace ns_bnet_EventLog_LogHeartbeat {
extern unsigned char str_empty[];

uint64_t bnet_EventLog_DoLogEvent(uint64_t, uint32_t, uint64_t, uint64_t, uint64_t, uint64_t) throw();

struct ZeroCell
{
    volatile uint32_t value; // +0x0
    uint8_t rest[12]; // +0x4
};

uint64_t bnet_EventLog_LogHeartbeat(uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4)
{
    ZeroCell cell;
    (&cell.value)[0] = 0;
    bnet_EventLog_DoLogEvent(a1, 4, a2, a3, (uint64_t)&str_empty, a4);
    return a1;
}
}   // namespace ns_bnet_EventLog_LogHeartbeat

// @f4 0x142607d20
namespace ns_bnet_EventLog_LogUserEvent_char {
// src: PDB 1.10.155
namespace bnet
{
class User;
class HttpResponseInfo;

// src: PDB 1.10.155
template <class Result, class Info>
class Callback;

// src: PDB 1.10.155
struct AsyncOperationObserver
{
    void* m_observable;
    int m_terminationState;
    void* m_mutex;
};

// src: PDB 1.10.155
class AsyncOperationProxy
{
public:
    AsyncOperationObserver m_observer;
    unsigned __int64 m_operationId;

    // Non-trivial class: it is returned in the caller's buffer.
    ~AsyncOperationProxy();
};

// src: PDB 1.10.155
enum EventType
{
    UserLogin = 2,
    UserLogout = 3
};

// src: PDB 1.10.155
class EventLog
{
public:
    static AsyncOperationProxy LogUserEvent(User& user, char* pName, bool bLogin,
                                            Callback<void, HttpResponseInfo>& callback);
};

const char* bnet_User_GetId(User& user);

AsyncOperationProxy bnet_EventLog_DoLogEvent(const __int64 eventType, const unsigned __int64 flags,
                                  const char* pUserId, char* pName,
                                  Callback<void, HttpResponseInfo>& callback);

// src: PDB 1.10.155
AsyncOperationProxy EventLog::LogUserEvent(User& user, char* pName, bool bLogin,
                                           Callback<void, HttpResponseInfo>& callback)
{
    return bnet_EventLog_DoLogEvent(bLogin ? UserLogin : UserLogout, 0, bnet_User_GetId(user), pName, callback);
}
}
}   // namespace ns_bnet_EventLog_LogUserEvent_char

// @f4 0x142607d90
namespace ns_bnet_EventLog_LogUserEvent {
struct LogEntry {
    uint64_t unk00;
    uint64_t unk08;
    ~LogEntry();
};

extern const char str_empty[];

extern void* bnet_User_GetId(void* context);
extern LogEntry bnet_EventLog_DoLogEvent(
    uint64_t level,
    uint32_t zero,
    void* value,
    const char* name,
    void* data);

LogEntry bnet_EventLog_LogUserEvent(void* context, bool flag, void* data)
{
    return bnet_EventLog_DoLogEvent(
        flag ? 2ULL : 3ULL,
        0,
        bnet_User_GetId(context),
        str_empty,
        data);
}
}   // namespace ns_bnet_EventLog_LogUserEvent

// @f4 0x14260c900
void bnet_EventLog_CollectErrorRequest_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_EventLog_CollectErrorRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_EventLog_CollectErrorRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x14260c930
void bnet_EventLog_CollectLogRequest_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_EventLog_CollectLogBatchRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_EventLog_CollectLogRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x14260c960
void bnet_EventLog_CollectLogRequest_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_EventLog_CollectLogRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_EventLog_CollectLogRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x14260e330
namespace ns_bnet_EventLog_DoCollectErrorData {
// The SDK's block allocator hook and the network singleton.
extern unsigned __int64 bnet_impl_Memory_s_allocator;
extern unsigned __int64 bnet_g_bnet;

namespace bnet
{
struct HttpResponseInfo;

class Product;
class GlobalInfo;

// The base of every request object.
class BaseHttpRequest
{
public:
    unsigned char m_storage[1];
};

// The session a request is built for.
class Session
{
public:
    Session() {}
};

// A request handed to the network: the object and the call that releases it.
template <class T>
class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (m_pfnRelease)
            m_pfnRelease(m_p);
    }

    T* m_p;
    void (*m_pfnRelease)(T*);
};

// The handle an issued operation is tracked through.
class AsyncOperationProxy
{
public:
    AsyncOperationProxy(void* apOperation);
    ~AsyncOperationProxy();

    void* m_pOperation;
    void* m_pContext;
};

template <class Result, class Info>
class Callback
{
public:
    void* m_vptr;
};

// The product data a request is built from.  // src: reasoned
class Product
{
public:
    char m_pad000[0x590];
    unsigned __int64 m_productId;
    char m_pad598[0x10];
    char m_productPath[0x100];
};

// The per-network state a request is built against.  // src: reasoned
class GlobalInfo
{
public:
    unsigned char m_marker;
};

// The error report request of the event log.  // src: PDB 1.10.155
// The constructor is not in the shared symbol map; this wrapper namespace binds its call to 0x14260b1f0.
namespace bnet_EventLog_CollectErrorRequest_ctor {
class CollectErrorRequest : public BaseHttpRequest
{
public:
    static void* operator new(size_t, void* apMemory) { return apMemory; }
    static void operator delete(void*, void*) {}

    CollectErrorRequest(const GlobalInfo& arInfo, unsigned __int64 productId, const char* apPath,
                        const char* apMessage, const Callback<void, HttpResponseInfo>& arCallback);

    unsigned char m_body[0x23627];

};
}  // namespace bnet_EventLog_CollectErrorRequest_ctor
using bnet_EventLog_CollectErrorRequest_ctor::CollectErrorRequest;

class EventLog
{
public:
    static AsyncOperationProxy DoCollectErrorData(char* apMessage, const Callback<void, HttpResponseInfo>& arCallback);
};

class Network
{
public:
    AsyncOperationProxy bnet_Network_Push(UniquePtr<BaseHttpRequest>&& arRequest);
};
}  // namespace bnet

bnet::Product* bnet_GlobalInfo_GetProduct(const bnet::Session& arSession);
void bnet_impl_StringUtil_CodePointLength_char(char* apText);
bnet::UniquePtr<bnet::BaseHttpRequest> bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet::BaseHttpRequest* apRequest);

// src: PDB 1.10.155
bnet::AsyncOperationProxy bnet::EventLog::DoCollectErrorData(char* apMessage, const bnet::Callback<void, bnet::HttpResponseInfo>& arCallback)
{
    bnet::GlobalInfo globalInfo;
    bnet::Product* product = bnet_GlobalInfo_GetProduct(bnet::Session());
    unsigned __int64 productId = product->m_productId;
    char* productPath = product->m_productPath;
    bnet_impl_StringUtil_CodePointLength_char(productPath);

    return ((bnet::Network*)bnet_g_bnet)->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
        new ((void*)((void* (*)(size_t))bnet_impl_Memory_s_allocator)(0x23628))
            bnet::CollectErrorRequest(globalInfo, productId, productPath, apMessage, arCallback)));
}
}   // namespace ns_bnet_EventLog_DoCollectErrorData

// @f4 0x14260e410
namespace ns_bnet_EventLog_DoCollectLogData {
namespace bnet {
class AsyncOperationProxy {
public:
    void* pSource;
    void* pNetwork;
    void* pSubscription;
    void* pId;
    ~AsyncOperationProxy();
};
}

// The game's allocation hooks: the request objects of this unit are built in memory they hand out.
extern void* (*bnet_impl_Memory_s_allocator)(size_t uiSize);

inline void* operator new(size_t, void* pPlace)
{
    return pPlace;
}

inline void operator delete(void*, void*)
{
}


namespace bnet
{
class BaseHttpRequest;
class HttpResponseInfo;
class Network;
class Product;

template<class T> class UniquePtr;

template<class Result, class Info> class Callback;

namespace _impl
{
// src: PDB 1.10.155 bnet::_impl::StdAllocator: the stateless allocator bnet hands to its containers
template<class T> class StdAllocator
{
};
}

namespace EventLogType
{
// src: PDB 1.10.155 bnet::EventLogType::Environment: the environment an event is reported for
enum Environment : int
{
    DEV = 0,
    LIVE = 1
};
}
}

namespace bnet_std
{
struct void_t
{
};
}

// src: PDB 1.10.155 bnet::AsyncOperationProxy: the operation handle the request queue hands back


namespace bnet
{
// src: PDB 1.10.155 bnet::UniquePtr: an owned pointer and the function that releases it
template<class T> class UniquePtr
{
public:
    ~UniquePtr()
    {
        if (m_pDeleter)
            m_pDeleter(m_pObject);
    }

    T* m_pObject;
    void (*m_pDeleter)(T*);
};

// src: PDB 1.10.155 bnet::BaseHttpRequest: the request base the factory wraps
class BaseHttpRequest
{
};

// src: PDB 1.10.155 bnet::Callback: the response handler a request calls back into
template<class Result, class Info> class Callback : public CbBase
{
};

// src: PDB 1.10.155 bnet::GlobalInfo: the process-wide bnet state handle
class GlobalInfo
{
};

// src: PDB 1.10.155 bnet::Product: the product block of the global info
class Product
{
public:
    char m_unknown000[0x590];
    char const* pszProductId;
    char m_unknown598[0x10];
    char szName[1];
};

// src: PDB 1.10.155 bnet::Network: the request queue a new request is pushed to
class Network
{
public:
    bnet::AsyncOperationProxy bnet_Network_Push(UniquePtr<BaseHttpRequest>&& arRequest);
};

// src: PDB 1.10.155 bnet::Network instance
extern Network* bnet_g_bnet;

// src: PDB 1.10.155 bnet::GlobalInfo::GetProduct
extern Product* bnet_GlobalInfo_GetProduct(GlobalInfo* pInfo);

// src: PDB 1.10.155 bnet::_impl::StringUtil::CodePointLength
extern size_t bnet_impl_StringUtil_CodePointLength_char(char* pszText);

// src: PDB 1.10.155 bnet::_impl::UniquePtrFactory::Create<bnet::BaseHttpRequest>
extern UniquePtr<BaseHttpRequest> bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(BaseHttpRequest* pRequest);

namespace EventLog
{
namespace
{

// src: PDB 1.10.155 bnet::EventLog::CollectLogRequest: the queued request that reports one event batch
struct CollectLogRequest : BaseHttpRequest
{
    CollectLogRequest(void const* pAllocator, char const* pszProductId, void const* pProductName,
        char const* pszEventData, int environment, char const* pszDataA, char const* pszDataB,
        CbBase const& arCallback);

    char m_body[0x23628];
};

// src: PDB 1.10.155 bnet::EventLog::DoCollectLogData
bnet::AsyncOperationProxy DoCollectLogData(char* pszEventData, EventLogType::Environment environment, char* pszDataA,
    char* pszDataB, Callback<bnet_std::void_t, HttpResponseInfo>& arCallback)
{
    GlobalInfo kInfo;
    _impl::StdAllocator<char> kAllocator;
    Product* pProduct = bnet_GlobalInfo_GetProduct(&kInfo);
    char const* pszProductId = pProduct->pszProductId;
    char* pszProductName = pProduct->szName;
    bnet_impl_StringUtil_CodePointLength_char(pszProductName);
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
        new (bnet_impl_Memory_s_allocator(sizeof(CollectLogRequest))) CollectLogRequest(&kAllocator, pszProductId,
            pszProductName, pszEventData, environment, pszDataA, pszDataB, arCallback)));
}
}
}
}
}   // namespace ns_bnet_EventLog_DoCollectLogData

// @f4 0x14260e520
namespace ns_bnet_EventLog_DoCollectLogDataBatch {
namespace bnet {
class AsyncOperationProxy {
public:
    void* source;
    ~AsyncOperationProxy();
};

namespace EventLog {
struct BatchRange { uint64_t first, last; };
struct RequestTag { RequestTag() {} };
struct Environment {
    char reserved[0x590];
    void* endpoint;
    char reservedAfterEndpoint[0x10];
    char name[1];
};
extern Environment* bnet_GlobalInfo_GetProduct(const RequestTag&);
extern size_t bnet_impl_StringUtil_CodePointLength_char(const char*);
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
struct bnet_EventLog_CollectLogBatchRequest_ctor_ {
    char storage[0x23628];
    bnet_EventLog_CollectLogBatchRequest_ctor_(const RequestTag&, void*, const char*, unsigned, BatchRange, void*);
};
typedef bnet_EventLog_CollectLogBatchRequest_ctor_ Request;
struct OwnedRequest {
    Request* request;
    void (*release)(Request*);
    ~OwnedRequest() { if (release) release(request); request = 0; }
};
extern OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(Request*);
struct Client { AsyncOperationProxy bnet_Network_Push(const OwnedRequest&); };
extern Client* bnet_g_bnet;

// src: reasoned from the CollectLogBatchRequest vtable and client dispatch.
AsyncOperationProxy SubmitLogBatch(unsigned count, const BatchRange& range, void* callback)
{
    Environment* env = bnet_GlobalInfo_GetProduct(RequestTag());
    void* endpoint = env->endpoint;
    const char* name = env->name;
    bnet_impl_StringUtil_CodePointLength_char(name);
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
        new (bnet_impl_Memory_s_allocator(sizeof(Request))) Request(RequestTag(), endpoint, name, count, range, callback)));
}
}
}
}   // namespace ns_bnet_EventLog_DoCollectLogDataBatch

// @f4 0x142677000
void bnet_EventLog_LogEventRequest_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_EventLog_LogEventRequest_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_EventLog_LogEventRequest_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x142677110
namespace ns_bnet_EventLog_BuildUrl {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor_char(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace EventLog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CollectLogDataFile
{
// src: PDB 1.10.155 0x142677110
Url BuildUrl(const char* signatureHash, const char* productId)
{
    Url url("/log/v3/collect_logdata");
    bnet_Url_AppendQuery(&url, "signature_hash", signatureHash);
    if (productId && *productId)
        bnet_Url_AppendQuery(&url, "product_id", productId);
    return url;
}
}
}
}
}   // namespace ns_bnet_EventLog_BuildUrl
