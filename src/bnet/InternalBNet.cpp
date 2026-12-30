// Functions of bnet/InternalBNet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <assert.h>
#include <intrin.h>
#include <type_traits>
#include <atomic>
#include <memory>
#include <chrono>
#include <vector>
#include <windows.h>
#include <utility>
#include <stdexcept>
#include <algorithm>
#include <cstring>
#include <bitset>
#include "enums/NV_COOLER_ACTIVITY_LEVEL.h"

// @f4 0x1425afa20
extern "C" {
extern const unsigned char bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable[];
typedef void (*ReleaseFn)(void*);
extern ReleaseFn bnet_impl_detail_ToValue_ctor_helper_address;
void bnet_detail_Composite_dtor(void*);
}

namespace bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job_Slot {
struct Slot {
    unsigned char data[0x40];
    ~Slot();
};
}

struct CompositeBase {
    unsigned char pad[0xe8];
    ~CompositeBase() { bnet_detail_Composite_dtor(this); }
};

struct QueueVft {
    const unsigned char* vftable;
    ~QueueVft() { vftable = bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable; }
};

struct QueueBody : QueueVft {
    unsigned __int64 unk08;
    bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job_Slot::Slot jobs[2];
    ~QueueBody() {}
};

struct UserQueueT : CompositeBase {
    QueueBody queue;
    ~UserQueueT() {}
};

struct SmartRef {
    void* ptr;
    void* unk08;
    void* unk10;
    ~SmartRef()
    {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper_address(ptr);
            ptr = 0;
            unk08 = 0;
            unk10 = 0;
        }
    }
};

namespace CryptLibrary_Hasher_160_dtor_Base {
struct HasherBase {
    ~HasherBase();
};
}

struct HasherT : CryptLibrary_Hasher_160_dtor_Base::HasherBase {
    unsigned char unk00[0x20];
    SmartRef ptr;
    unsigned char unk38[0x1400];
};

namespace bnet_Thread_dtor_Thread {
struct ThreadT {
    unsigned char unk00[0x660];
    ~ThreadT();
};
}

namespace bnet_Network_dtor_Network {
struct NetworkT {
    ~NetworkT();
};
}

namespace bnet {
struct InternalBNet : bnet_Network_dtor_Network::NetworkT {
    unsigned char unk00000[0x1a950];
    UserQueueT queueA;
    bnet_Thread_dtor_Thread::ThreadT thread;
    SmartRef handleA;
    unsigned char gapA[0x10];
    SmartRef handleB;
    unsigned char gapB[0x50];
    HasherT hasher;
    UserQueueT queueB;
    unsigned char gapC[0x8];
    SmartRef handleC;
    unsigned char gapD[0x50];
    SmartRef handleD;
    ~InternalBNet();
};
}

// src: PDB 1.10.155
bnet::InternalBNet::~InternalBNet()
{
}

// @f4 0x1425b02e0
namespace ns_bnet_InternalBNet_GetLanguage {
struct Object {
    uint8_t pad0[0x1b120];
    long value;
};

long bnet_InternalBNet_GetLanguage(Object* obj)
{
    return _InterlockedOr(&obj->value, 0);
}
}   // namespace ns_bnet_InternalBNet_GetLanguage

// @f4 0x1425b0320
void* bnet_InternalBNet_GetNetwork(void* value)
{
    return value;
}

// @f4 0x1425de030
namespace ns_bnet_InternalBNet_GetPlatform {
struct Obj {
    char m_pad_0x0[0x1c7d0];
    int m_value;
};

int bnet_InternalBNet_GetPlatform(Obj* self) { return self->m_value; }
}   // namespace ns_bnet_InternalBNet_GetPlatform

// @f4 0x1425df950
namespace ns_bnet_InternalBNet_GetProduct {
struct Obj { char m_pad[1]; };
Obj* bnet_InternalBNet_GetProduct(Obj* self) { return (Obj*)(self + 0x1aae8); }
}   // namespace ns_bnet_InternalBNet_GetProduct

// @f4 0x1425f5b90
extern "C" {
    extern void* imp_Xtime_get_ticks[];
}

struct GlobalState {
    uint8_t unk00[0x1c7b8];
    uint64_t ticks;
};

void bnet_InternalBNet_SetSuspendTimePoint(GlobalState* self) {
    uint64_t ticks = ((uint64_t (*)(void))imp_Xtime_get_ticks[0])();
    self->ticks = ticks;
}

// @f4 0x1425fa2a0
struct bnet_InternalBNet_AddUser_Owner;

struct bnet_InternalBNet_AddUser_Table
{
    void bnet_UserProcessorCollection_AddUser(void* key, bnet_InternalBNet_AddUser_Owner** owner);
};

// Reasoned: registers this object in its table under the key.
struct bnet_InternalBNet_AddUser_Owner
{
    void bnet_InternalBNet_AddUser(void* key);

    uint8_t             unk00000[0x1a950];
    bnet_InternalBNet_AddUser_Table table; // 0x1a950
};

void bnet_InternalBNet_AddUser_Owner::bnet_InternalBNet_AddUser(void* key)
{
    bnet_InternalBNet_AddUser_Owner* self = this;
    table.bnet_UserProcessorCollection_AddUser(key, &self);
}

// @f4 0x1425faa90
extern char str_empty;

struct StreamCursor
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint8_t unk20;
};

struct StreamHolder
{
    uint8_t unk00[0x1c7d8];
    StreamCursor cursor;
};

int bnet_impl_StringUtil_AsciiCaseCompare(void* buffer);
uint64_t bnet_impl_StringUtil_CodePointLength_char(char* name);
void bnet_impl_detail_FixedString_Append_40_uint64(StreamCursor* cursor, char* name, uint64_t value);

void bnet_InternalBNet_ClearUserBUID(StreamHolder* holder)
{
    StreamCursor* cursor = &holder->cursor;
    void* source = cursor->unk00;
    if (cursor->unk10 == source)
    {
        source = &cursor->unk20;
    }

    if (bnet_impl_StringUtil_AsciiCaseCompare(source) != 0)
    {
        return;
    }

    uint8_t* flag = &cursor->unk20;
    cursor->unk18 = 0;
    *flag = 0;
    cursor->unk08 = cursor->unk00;

    char* name = &str_empty;
    uint64_t hash = bnet_impl_StringUtil_CodePointLength_char(name);
    bnet_impl_detail_FixedString_Append_40_uint64(cursor, name, hash);
}

// @f4 0x1425fada0
extern int64_t bnet_InternalBNet_GetHeartbeatInterval_data;

struct bnet_InternalBNet_GetHeartbeatInterval_Seconds
{
    bnet_InternalBNet_GetHeartbeatInterval_Seconds() {}
    bnet_InternalBNet_GetHeartbeatInterval_Seconds(const bnet_InternalBNet_GetHeartbeatInterval_Seconds& o) : value(o.value) {}
    double value;
};

// Reasoned: the elapsed time in seconds (milliseconds / 1000).
struct bnet_InternalBNet_GetHeartbeatInterval_Clock
{
    bnet_InternalBNet_GetHeartbeatInterval_Seconds bnet_InternalBNet_GetHeartbeatInterval() const;
};

bnet_InternalBNet_GetHeartbeatInterval_Seconds bnet_InternalBNet_GetHeartbeatInterval_Clock::bnet_InternalBNet_GetHeartbeatInterval() const
{
    int64_t perSecond = 1000;
    bnet_InternalBNet_GetHeartbeatInterval_Seconds s;
    s.value = (double)bnet_InternalBNet_GetHeartbeatInterval_data / (double)perSecond;
    return s;
}

// @f4 0x1425fb030
class LoadQueue {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual bool IsDone();
};

struct WorldLoader {
    void bnet_Network_Pump();
    void bnet_Network_Terminate();
    void bnet_InternalBNet_State_TerminatingJobs();
    void bnet_InternalBNet_State_TerminatingUserProcessors();
    void bnet_InternalBNet_Pump();

    uint8_t unk00[0x1b260];
    uint32_t state;
    uint8_t unk1b264[0x138c];
    LoadQueue queue;
};

// Advances the loader state machine.
void WorldLoader::bnet_InternalBNet_Pump() {
    switch (state) {
    case 0:
    case 4:
        bnet_Network_Pump();
        break;
    case 1:
        bnet_InternalBNet_State_TerminatingUserProcessors();
        break;
    case 2:
        bnet_InternalBNet_State_TerminatingJobs();
        break;
    case 3:
        bnet_Network_Pump();
        if (queue.IsDone()) {
            state = 4;
            bnet_Network_Terminate();
        }
        break;
    }
}

// @f4 0x1425fb470
void bnet_impl_detail_FixedString_Append_char_40(void* __restrict apArg1) throw();
void bnet_InternalBNet_SetUserBUID(void* apArg1)
{
    if (*(void**)((char*)apArg1 + 0x1c7f0) != nullptr)
        return;

    auto t2 = (char*)apArg1;
    apArg1 = t2 + 0x1c7d8;
    *(void**)((char*)apArg1 + 24) = nullptr;
    auto t3 = (char*)apArg1;
    t3[0x20] = 0;
    auto t1 = apArg1;
    *(void**)((char*)apArg1 + 8) = (*(void**)(t1));
    bnet_impl_detail_FixedString_Append_char_40(apArg1);
}

// @f4 0x1425fb4b0
namespace ns_bnet_InternalBNet_ShutdownQueueThreads {
struct Object;

struct Object
{
    uint8_t pad0[0x1aac8];
    unsigned char m1aac8; // +0x1aac8
};

void bnet_Thread_Shutdown(void*);

void bnet_InternalBNet_ShutdownQueueThreads(Object* apArg1)
{
    bnet_Thread_Shutdown(&apArg1->m1aac8);
}
}   // namespace ns_bnet_InternalBNet_ShutdownQueueThreads

// @f4 0x1425fb4c0
void bnet_Network_Pump();

void bnet_InternalBNet_State_Running(void)
{
    bnet_Network_Pump();
    return;
}

// @f4 0x1425fb4d0
namespace ns_bnet_InternalBNet_State_TerminatingJobQueue {
uint64_t bnet_Network_Pump();
class DispatchInterface_18 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t bnet_Network_Terminate(uint64_t);

uint64_t bnet_InternalBNet_State_TerminatingJobQueue(uint64_t arg1)
{
    bnet_Network_Pump();
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_18*>(arg1 + 0x1c5f0)->Invoke();
    if (static_cast<uint8_t>(callResult2) == 0) {
        return callResult2;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x1b260) = 4;
    return bnet_Network_Terminate(arg1);
}
}   // namespace ns_bnet_InternalBNet_State_TerminatingJobQueue

// @f4 0x1425fb510
namespace ns_bnet_InternalBNet_State_TerminatingJobs {
extern "C" void bnet_Network_Pump(void* self);
extern "C" void bnet_Job_Abort(void* self);
extern "C" __declspec(dllimport) long long _Xtime_get_ticks();

struct Cls {
    uint8_t unk00[0x450];
    uint8_t unk450[0x1b260 - 0x450];
    uint32_t unk_1b260;
    uint8_t unk_1b264[0x1c5f0 - 0x1b264];
    uint8_t unk_1c5f0[0x1c628 - 0x1c5f0];
    long long unk_1c628;
    uint8_t unk_1c630[0x1c7c8 - 0x1c630];
    long long unk_1c7c8;
};

extern "C" void bnet_InternalBNet_State_TerminatingJobs(Cls* self)
{
    bnet_Network_Pump(self);

    void** vtbl = *reinterpret_cast<void***>(self->unk_1c5f0);
    void* obj = reinterpret_cast<void*(*)(void*)>(vtbl[7])(self->unk_1c5f0);

    long long base = self->unk_1c628;
    void** vtbl2 = *reinterpret_cast<void***>(obj);
    long long val = reinterpret_cast<long long(*)(void*)>(vtbl2[5])(obj);
    if (val + base != 0) {
        goto checkTime;
    }

    {
        void** vtbl3 = *reinterpret_cast<void***>(self->unk450);
        if (!reinterpret_cast<bool(*)(void*)>(vtbl3[4])(self->unk450)) {
            goto checkTime;
        }
        void** vtbl4 = *reinterpret_cast<void***>(self->unk450);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl4[2])(self->unk450);
        if (*reinterpret_cast<void**>(r) == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 8)) {
            goto doReset;
        }
    }

checkTime:
    if (self->unk_1c7c8 >= _Xtime_get_ticks()) {
        return;
    }

doReset:
    self->unk_1b260 = 3;
    bnet_Job_Abort(self->unk_1c5f0);
}
}   // namespace ns_bnet_InternalBNet_State_TerminatingJobs

// @f4 0x1425fb5d0
namespace ns_bnet_InternalBNet_State_TerminatingUserProcessors {
extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern int64_t bnet_InternalBNet_State_TerminatingUserProcessors_data;

class Peer {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool IsReady();     // 0x28
};

struct Client {
    char pad0[0x1a950];
    Peer peer;
    char pad1[0x1b260 - 0x1a950 - sizeof(Peer)];
    int state;
    char pad2[0x1c7c8 - 0x1b264];
    int64_t deadline;
};

void bnet_Network_Pump(Client* c);
void bnet_InternalBNet_LogTermination(Client* c);

void bnet_InternalBNet_State_TerminatingUserProcessors(Client* self) {
    bnet_Network_Pump(self);
    if (self->peer.IsReady()) {
        bnet_InternalBNet_LogTermination(self);
        self->state = 2;
        self->deadline = _Xtime_get_ticks() + bnet_InternalBNet_State_TerminatingUserProcessors_data * 10000;
    }
}
}   // namespace ns_bnet_InternalBNet_State_TerminatingUserProcessors

// @f4 0x1425fb630
namespace ns_bnet_InternalBNet_Terminate {
struct State { unsigned char unknown[0x910]; unsigned active; };
struct Owner { unsigned char unknown[0x1a950]; State state; };
void bnet_Job_Abort(State*);

void bnet_InternalBNet_Terminate(Owner* self)
{
    self->state.active = NVAPI_ACTIVE;
    bnet_Job_Abort(&self->state);
}
}   // namespace ns_bnet_InternalBNet_Terminate

// @f4 0x14264bae0
namespace ns_bnet_InternalBNet_GetBeamKey {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x1b150];
    Item* first;
    char unknown1b158[0x8];
    Item* other;
    char unknown1b168[0x8];
    Item storage;

    Item* bnet_InternalBNet_GetBeamKey();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_InternalBNet_GetBeamKey()
{
    return other != first ? first : &storage;
}
}   // namespace ns_bnet_InternalBNet_GetBeamKey

// @f4 0x14264bb40
namespace ns_bnet_InternalBNet_GetCountry {
struct Obj {
    char m_pad_0x0[0x1b124];
    int m_value;
};

int bnet_InternalBNet_GetCountry(Obj* self) { return self->m_value; }
}   // namespace ns_bnet_InternalBNet_GetCountry

// @f4 0x14264bb80
namespace ns_bnet_InternalBNet_GetDefaultLegalDocumentFormat {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x1b128];
    Item* first;
    char unknown1b130[0x8];
    Item* other;
    char unknown1b140[0x8];
    Item storage;

    Item* bnet_InternalBNet_GetDefaultLegalDocumentFormat();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_InternalBNet_GetDefaultLegalDocumentFormat()
{
    return other != first ? first : &storage;
}
}   // namespace ns_bnet_InternalBNet_GetDefaultLegalDocumentFormat

// @f4 0x14264bbc0
namespace ns_bnet_InternalBNet_GetFingerprint {
struct Object;

struct Object
{
    uint8_t pad0[0x1b1b8];
    unsigned char m1b1b8; // +0x1b1b8
};

void bnet_Fingerprint_c_str(void*);

void bnet_InternalBNet_GetFingerprint(Object* apArg1)
{
    bnet_Fingerprint_c_str(&apArg1->m1b1b8);
}
}   // namespace ns_bnet_InternalBNet_GetFingerprint

// @f4 0x14264bc30
namespace ns_bnet_InternalBNet_GetPlatformOptions {
struct Obj { char m_pad[1]; };
Obj* bnet_InternalBNet_GetPlatformOptions(Obj* self) { return (Obj*)(self + 0x1c5ec); }
}   // namespace ns_bnet_InternalBNet_GetPlatformOptions

// @f4 0x14264bc80
namespace ns_bnet_InternalBNet_GetSuspendTimePoint {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x1c7b8];
	unsigned __int64 u1c7b8;
};

struct Arg1
{
	unsigned __int64 u0;
};

Arg1* bnet_InternalBNet_GetSuspendTimePoint(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u1c7b8;
	return apArg1;
}
}   // namespace ns_bnet_InternalBNet_GetSuspendTimePoint

// @f4 0x14264bca0
namespace ns_bnet_InternalBNet_GetUserQueue {
struct Obj { char m_pad[1]; };
Obj* bnet_InternalBNet_GetUserQueue(Obj* self) { return (Obj*)(self + 0x1a950); }
}   // namespace ns_bnet_InternalBNet_GetUserQueue

// @f4 0x14264bd40
// src: REASONED compares the selected unsigned field with zero.
bool IsQwordAt1B140Positive(const uint64_t* fields) {
    return fields[13864] > 0;
}

// @f4 0x14264bdb0
namespace ns_bnet_InternalBNet_IsSystemActive {
struct Object
{
    bool bnet_InternalBNet_IsSystemActive(int position) const;

    uint8_t        unk00[0x1a948];
    std::bitset<20> flags; // 0x1a948
};

// Tests one of the object's 20 flags (throws out_of_range past the end).
bool Object::bnet_InternalBNet_IsSystemActive(int position) const
{
    return flags.test(position);
}
}   // namespace ns_bnet_InternalBNet_IsSystemActive
