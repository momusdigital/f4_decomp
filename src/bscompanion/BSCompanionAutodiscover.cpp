// Functions of bscompanion/BSCompanionAutodiscover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <cstring>
#include <stdint.h>
#include "BSFixedString.h"
#include <winsock2.h>
#include <string.h>
#include <functional>
#include "BSSpinLock.h"
#include "Setting.h"
#include <new>
#include <utility>
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "shared/Member18_Object.h"
#include "types/BSSocketError.h"
#include "types/BSUDPSocket.h"
#include "enums/Json.h"

// @f4 0x141b09d40  bscompanion/BSCompanionAutodiscover.cpp:39
namespace ns_BSCompanionAutodiscover_ctor {
extern "C" void* BSCompanionAutodiscover_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;
extern "C" void BSUDPSocket_ctor(void* self);
extern "C" void BSCompanionThread_ctor(void* self);

struct BSCompanionAutodiscover {
    void* vtable;
    uint64_t unk08;
    uint64_t Socket_Socket;
    uint64_t unk18[12];
    uint8_t bShouldRun;
};

extern "C" BSCompanionAutodiscover* BSCompanionAutodiscover_ctor(BSCompanionAutodiscover* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover = p - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover = nullptr;
    }
    self->vtable = &BSCompanionAutodiscover_vftable;
    BSUDPSocket_ctor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSCompanionThread_ctor(reinterpret_cast<uint8_t*>(self) + 0x18);
    self->bShouldRun = 0;
    return self;
}
}   // namespace ns_BSCompanionAutodiscover_ctor

// @f4 0x141b09da0  bscompanion/BSCompanionAutodiscover.cpp:42
namespace ns_BSCompanionAutodiscover_dtor {
struct BSCompanionAutodiscover;

struct BSCompanionAutodiscover
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;
extern void* BSCompanionAutodiscover_vftable[];
unsigned __int64 BSThread_dtor(void*);

void BSCompanionAutodiscover_dtor(BSCompanionAutodiscover* apThis)
{
	apThis->pVtable = BSCompanionAutodiscover_vftable;
	unsigned __int64 k182 = BSThread_dtor(&apThis->k18);
	unsigned __int64 v0 = k182;
	BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover = 0;
}
}   // namespace ns_BSCompanionAutodiscover_dtor

// @f4 0x141b09dd0  bscompanion/BSCompanionAutodiscover.cpp:24
namespace ns_BSCompanionAutodiscover_InitSDM {
struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    uint8_t unk78;
};

extern Object* BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;
extern Object BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer;
extern void* cBuffer_16_BSCompanionAutodiscover;
extern void* cBuffer_24_BSCompanionAutodiscover;
extern uint8_t cBuffer_120;
extern void* BSCompanionAutodiscover_vftable;
extern const char str_Auto_discover;

void BSUDPSocket_ctor(void* arg);
void* BSCompanionThread_ctor(uint8_t* arg);
void BSCompanionAutodiscover_sRun();
void BSCompanionThread_Start(void* a, void* b, void* c, const char* name);

void BSCompanionAutodiscover_InitSDM()
{
    Object* obj = BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;
    if (obj == 0)
    {
        void* vtable = &BSCompanionAutodiscover_vftable;
        obj = &BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer;
        void* p80 = &cBuffer_16_BSCompanionAutodiscover;
        BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover = obj;
        BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer.unk00 = vtable;
        BSUDPSocket_ctor(p80);
        BSCompanionThread_ctor((uint8_t*)&cBuffer_24_BSCompanionAutodiscover);
        cBuffer_120 = 0;
        BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover = obj;
    }
    obj->unk78 = 1;
    BSCompanionThread_Start((char*)obj + 0x18, (void*)&BSCompanionAutodiscover_sRun, obj, &str_Auto_discover);
}
}   // namespace ns_BSCompanionAutodiscover_InitSDM

// @f4 0x141b09e50  bscompanion/BSCompanionAutodiscover.cpp:31
namespace ns_BSCompanionAutodiscover_KillSDM {
uint64_t BSCompanionThread_Close(uint64_t);
class BSCompanionAutodiscover {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;

uint64_t BSCompanionAutodiscover_KillSDM()
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;
    *reinterpret_cast<uint8_t*>((value1 + 0x18) + 0x60) = 0;
    const uint64_t callResult1 = BSCompanionThread_Close((value1 + 0x18));
    const uint64_t value4 = BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;
    if (value4 == 0) {
        return callResult1;
    }
    const uint64_t callResult2 = reinterpret_cast<BSCompanionAutodiscover*>(value4)->Invoke(0);
    BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover = 0;
    return callResult2;
}
}   // namespace ns_BSCompanionAutodiscover_KillSDM

// @f4 0x141b09ea0  bscompanion/BSCompanionAutodiscover.cpp:148
namespace ns_BSCompanionAutodiscover_SetIsBusy {
// src: reasoned; the global at 0x145aa46f0 keeps a flag byte at +0x79
struct Manager {
    char unk00[0x79];
    char flag;  // 79
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;

// src: reasoned; sets the global manager flag byte when the manager exists. Name unknown.
void BSCompanionAutodiscover_SetIsBusy(bool aIsBusy)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;
    if (manager) {
        manager->flag = aIsBusy;
    }
}
}   // namespace ns_BSCompanionAutodiscover_SetIsBusy

// @f4 0x141b09ec0  bscompanion/BSCompanionAutodiscover.cpp:46
namespace ns_BSCompanionAutodiscover_Initialize {
void* BSCompanionThread_Start(void* thread, void* function, void* context, const char* name);
void BSCompanionAutodiscover_sRun();

// src: reasoned layout: the discovery object (thread at +0x18, running flag at +0x78)
struct BSCompanionAutodiscover {
    char unk00[0x18];
    char thread[0x60];  // 18
    bool bShouldRun;       // 78
    void* Initialize();
};

// src: a string in the executable ("Auto-discover"); starts the discovery thread. Name unknown.
void* BSCompanionAutodiscover::Initialize()
{
    bShouldRun = true;
    return BSCompanionThread_Start(thread, BSCompanionAutodiscover_sRun, this, "Auto-discover");
}
}   // namespace ns_BSCompanionAutodiscover_Initialize

// @f4 0x141b09ef0  bscompanion/BSCompanionAutodiscover.cpp:53
namespace ns_BSCompanionAutodiscover_Shutdown {
void BSCompanionThread_Close(void* thread);

// src: reasoned layout: the discovery object (thread at +0x18, running flag at +0x78)
struct BSCompanionAutodiscover {
    char unk00[0x18];
    char thread[0x60];  // 18
    bool bShouldRun;       // 78
    void Shutdown();
};

// src: reasoned; clears the running flag and stops the discovery thread. Name unknown.
void BSCompanionAutodiscover::Shutdown()
{
    bShouldRun = false;
    BSCompanionThread_Close(thread);
}
}   // namespace ns_BSCompanionAutodiscover_Shutdown

// @f4 0x141b09f10  bscompanion/BSCompanionAutodiscover.cpp:60
namespace ns_BSCompanionAutodiscover_WaitForRequest {
struct Message {
    uint64_t data[2];
};

extern uint32_t BSSocketError_NONE;  // the message that is always handled
extern uint32_t BSSocketError_WOULDBLOCK;  // ignored messages
extern uint32_t BSSocketError_TIMEDOUT;
extern uint32_t BSSocketError_CONNRESET;

// Wait for the next message on a queue; returns the message id.
uint32_t* BSUDPSocket_Receive(void* queue, uint32_t* key, void* buffer, uint32_t bufferSize, uint64_t* timeout, Message* message);

struct BSCompanionAutodiscover {
    void* vftable;     // 00
    char pad08[8];
    char queue[0x68];  // 10
    bool running;      // 78

    void BSCompanionAutodiscover_WaitForRequest();
};
// Handle one message.
void BSCompanionAutodiscover_RespondToRequest(BSCompanionAutodiscover* thread, Message* message);

// Wait for the next message, skipping the ignored ones, and handle it while the thread runs.
void BSCompanionAutodiscover::BSCompanionAutodiscover_WaitForRequest()
{
    uint32_t key;
    uint64_t uiBytesReceived = 0;
    for (;;)
    {
        char bufA[0x80];
        Message clientAddr;
        uint32_t id = *BSUDPSocket_Receive(queue, &key, bufA, sizeof(bufA), &uiBytesReceived, &clientAddr);
        if (!running)
        {
            return;
        }
        if (BSSocketError_NONE != id && (BSSocketError_WOULDBLOCK == id || BSSocketError_TIMEDOUT == id || BSSocketError_CONNRESET == id))
        {
            continue;
        }
        if (running)
        {
            BSCompanionAutodiscover_RespondToRequest(this, &clientAddr);
        }
        return;
    }
}
}   // namespace ns_BSCompanionAutodiscover_WaitForRequest

// @f4 0x141b09fc0  bscompanion/BSCompanionAutodiscover.cpp:83
namespace ns_BSCompanionAutodiscover_RespondToRequest {
// src: PDB 1.10.155 - the reply is built as a JSON object and written to a string
struct JsonValue
{
    unsigned __int64 data[5];
};

struct JsonWriter;

// src: PDB 1.10.155
struct JsonStyledWriter
{
    void* vtable;
    unsigned __int64 data[13];
};

// src: PDB 1.10.155
struct sockaddr_in
{
    unsigned short sin_family;
    unsigned short sin_port;
    unsigned int sin_addr;
    char sin_zero[8];
};


extern BSFixedString BSCompanionAutodiscover_IS_BUSY_KEY;   // IS_BUSY_KEY  // src: PDB 1.10.155
extern BSFixedString BSCompanionAutodiscover_MACHINE_TYPE_KEY;   // MACHINE_TYPE_KEY  // src: PDB 1.10.155
extern const char str_PC[];    // "PC"
extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager buffer  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;        // MemoryManager init fence  // src: PDB 1.10.155

extern "C" void* Json_Value_ctor_ValueType(void* value, int type);
extern "C" void* Json_Value_ctor_bool(void* value, bool valueBool);
extern "C" void* Json_Value_ctor_char_jsoncpp_2(void* value, const char* text);
extern "C" void* Json_Value_operator_index_char_jsoncpp(void* value, const char* key);
extern "C" void* Json_Value_operator_assign(void* destination, void* source);
extern "C" void Json_Value_dtor(void* value);
extern "C" void* Json_StyledWriter_ctor(void* writer);
extern "C" void Json_StyledWriter_dtor(void* writer);
extern "C" const char* BSFixedString_QString(const void* key);
extern "C" void MemoryManager_Deallocate(void* manager, void* block, bool clear);
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
extern "C" void BSUDPSocket_Send(const void* socket, void* error, const char* data, int length, sockaddr_in address);

// Short replies live inline; long ones come from the game heap.
struct ReplyString
{
    union
    {
        char buffer[16];
        char* ptr;
    };
    unsigned __int64 length;
    unsigned __int64 capacity;
};


// src: PDB 1.10.155
class BSCompanionAutodiscover
{
public:
    void RespondToRequest(const sockaddr_in& clientAddr) const; // src: PC_PDB_2019 0x141b09fc0

private:
    char reserved0[0x10];
    BSUDPSocket Socket;
    char reserved1[0x60];
    bool bShouldRun;
    bool bIsBusy;
};

void BSCompanionAutodiscover::RespondToRequest(const sockaddr_in& clientAddr) const
{
    JsonValue jsonReply;
    ReplyString reply;
    JsonValue busyValue;
    JsonValue machineValue;
    sockaddr_in remoteAddr;
    JsonStyledWriter writer;
    BSSocketError error;

    Json_Value_ctor_ValueType(&jsonReply, Json::nullValue);
    bool isBusy = bIsBusy;
    const char* busyKey = BSFixedString_QString(&BSCompanionAutodiscover_IS_BUSY_KEY);
    void* busy = Json_Value_ctor_bool(&busyValue, isBusy);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(&jsonReply, busyKey), busy);

    const char* machineKey = BSFixedString_QString(&BSCompanionAutodiscover_MACHINE_TYPE_KEY);
    void* machine = Json_Value_ctor_char_jsoncpp_2(&machineValue, str_PC);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(&jsonReply, machineKey), machine);

    void* writerThis = Json_StyledWriter_ctor(&writer);
    void* vtable = *reinterpret_cast<void**>(writerThis);
    typedef void (__fastcall *WriteFn)(void*, char*, const void*);
    WriteFn writeFn = (reinterpret_cast<WriteFn*>(vtable))[1];
    writeFn(writerThis, reply.buffer, &jsonReply);
    Json_StyledWriter_dtor(&writer);

    remoteAddr = clientAddr;
    char* data = reply.capacity >= 16 ? reply.ptr : reply.buffer;
    BSUDPSocket_Send(&Socket, &error, data, static_cast<int>(reply.length), remoteAddr);

    if (reply.capacity >= 16)
    {
        char* block = reply.ptr;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, false);
    }
    reply.capacity = 15;
    reply.length = 0;
    reply.buffer[0] = 0;

    Json_Value_dtor(&jsonReply);
}
}   // namespace ns_BSCompanionAutodiscover_RespondToRequest

// @f4 0x141b0a150  bscompanion/BSCompanionAutodiscover.cpp:105
extern unsigned BSSocketError_WOULDBLOCK;  // BSSocketError::WOULDBLOCK.PlatformCode
extern unsigned BSSocketError_CONNRESET;  // BSSocketError::CONNRESET.PlatformCode
extern unsigned BSSocketError_TIMEDOUT;  // BSSocketError::TIMEDOUT.PlatformCode
extern unsigned BSSocketError_NONE;  // BSSocketError::NONE.PlatformCode



// src: PC_PDB_2019 0x141b0a150
class BSCompanionAutodiscover
{
public:
    void Run();
    void RespondToRequest(const sockaddr_in& clientAddr) const;

private:
    void* m_vftable;            // 0x00
    char m_singleton[8];        // 0x08
    BSUDPSocket Socket;         // 0x10
    char m_thread[0x60];        // 0x18
    bool bShouldRun;            // 0x78
    volatile bool bIsBusy;      // 0x79
};

void BSCompanionAutodiscover::Run()
{
    if (!bShouldRun)
        return;

    sockaddr_in clientAddr;
    char buffer[128];
    unsigned __int64 bytesReceived;

    while (bShouldRun)
    {
        bytesReceived = 0;

        int platformCode;

        do
        {
            platformCode = Socket.Receive(buffer, 128, bytesReceived, clientAddr).PlatformCode;

            if (!bShouldRun)
                return;
        }
        while (BSSocketError_NONE != platformCode
               && (BSSocketError_WOULDBLOCK == platformCode || BSSocketError_TIMEDOUT == platformCode
                   || BSSocketError_CONNRESET == platformCode));

        if (!bShouldRun)
            return;

        RespondToRequest(clientAddr);
    }
}

// @f4 0x141b0a220  bscompanion/BSCompanionAutodiscover.cpp:116
namespace ns_BSCompanionAutodiscover_sRun {
void BSCompanionAutodiscover_Run();

int BSCompanionAutodiscover_sRun()
{
    BSCompanionAutodiscover_Run();
    return 0;
}
}   // namespace ns_BSCompanionAutodiscover_sRun

// @f4 0x141b0a320
namespace ns_BSCompanionAutodiscover_scalar_deleting_dtor {
extern "C" void* BSCompanionAutodiscover_vftable;
extern "C" void BSThread_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;

struct BSCompanionAutodiscover {
    void* vtable;
    uint64_t unk08[2];
    uint64_t unk18;
};

extern "C" BSCompanionAutodiscover* BSCompanionAutodiscover_scalar_deleting_dtor(BSCompanionAutodiscover* self, uint32_t flags)
{
    self->vtable = &BSCompanionAutodiscover_vftable;
    BSThread_dtor(&self->unk18);
    BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSCompanionAutodiscover_scalar_deleting_dtor

// @f4 0x141b0a390  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_Create {
extern const unsigned char BSCompanionAutodiscover_vftable[];
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer[];
extern unsigned char cBuffer_16_BSCompanionAutodiscover[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover[];
extern unsigned char cBuffer_24_BSCompanionAutodiscover[];
extern unsigned char cBuffer_120[];

void BSUDPSocket_ctor(void*);
unsigned char* BSCompanionThread_ctor(unsigned char*);

void* BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_Create(void* apArg1)
{
    void* __restrict instance = BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer;
    void* vftable = const_cast<unsigned char*>(BSCompanionAutodiscover_vftable);
    void* __restrict threadData = cBuffer_16_BSCompanionAutodiscover;
    *reinterpret_cast<void**>(BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover) = instance;
    *reinterpret_cast<void**>(instance) = vftable;
    BSUDPSocket_ctor(threadData);
    BSCompanionThread_ctor(cBuffer_24_BSCompanionAutodiscover);
    *cBuffer_120 = 0;
    return instance;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_Create

// @f4 0x141b0a3f0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSCompanionAutodiscover {
extern "C" void* BSCompanionAutodiscover_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;
extern "C" void* BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer;
extern "C" char cBuffer_16_BSCompanionAutodiscover;
extern "C" char cBuffer_24_BSCompanionAutodiscover;
extern "C" uint8_t cBuffer_120;
extern "C" void BSUDPSocket_ctor(void* self);
extern "C" void BSCompanionThread_ctor(void* self);

extern "C" void BSTSingletonSDM_InitSDM_BSCompanionAutodiscover()
{
    if (BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover != nullptr) {
        return;
    }
    void* rbx = &BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer;
    BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover = rbx;
    BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer = &BSCompanionAutodiscover_vftable;
    BSUDPSocket_ctor(&cBuffer_16_BSCompanionAutodiscover);
    BSCompanionThread_ctor(&cBuffer_24_BSCompanionAutodiscover);
    BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover = rbx;
    cBuffer_120 = 0;
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSCompanionAutodiscover

// @f4 0x141b0a450  bscore/bstsingleton.h:101
extern "C" void* BSCompanionAutodiscover_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;
extern "C" void* BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer;
extern "C" char cBuffer_16_BSCompanionAutodiscover;
extern "C" char cBuffer_24_BSCompanionAutodiscover;
extern "C" uint8_t cBuffer_120;
extern "C" void BSUDPSocket_ctor(void* self);
extern "C" void BSCompanionThread_ctor(void* self);

extern "C" void BSTSingletonSDMBase_InitSDM_BSCompanionAutodiscover()
{
    if (BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover != nullptr) {
        return;
    }
    void* rbx = &BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer;
    BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover = rbx;
    BSTSingletonSDMOpStaticBuffer_BSCompanionAutodiscover_QBuffer_cBuffer = &BSCompanionAutodiscover_vftable;
    BSUDPSocket_ctor(&cBuffer_16_BSCompanionAutodiscover);
    BSCompanionThread_ctor(&cBuffer_24_BSCompanionAutodiscover);
    BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover = rbx;
    cBuffer_120 = 0;
}

// @f4 0x141b0a4b0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSCompanionAutodiscover {
class BSCompanionAutodiscover {
public:
    virtual void Destroy(bool releaseStorage);
};
extern BSCompanionAutodiscover* BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_BSCompanionAutodiscover() {
    if (BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover) {
        BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSCompanionAutodiscover

// @f4 0x141b0a4e0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSCompanionAutodiscover {
// BSCompanionAutodiscover: the singleton object (destroyed through its virtual destructor).
class BSCompanionAutodiscover {
public:
    virtual ~BSCompanionAutodiscover();
};

extern BSCompanionAutodiscover* BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSCompanionAutodiscover,BSTSingletonSDMOpStaticBuffer<BSCompanionAutodiscover>>>
struct BSCompanionAutodiscoverSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSCompanionAutodiscoverSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover_global) {
        BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover_global->~BSCompanionAutodiscover();
        BSTSingletonSDMBase_pinstanceS_BSCompanionAutodiscover_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSCompanionAutodiscover

// @f4 0x142aec770  bscompanion/BSCompanionAutodiscover.cpp:19
namespace ns_init_BSCompanionAutodiscover_IS_BUSY_KEY {
class BSFixedString;

extern BSFixedString BSCompanionAutodiscover_IS_BUSY_KEY;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSCompanionAutodiscover_IS_BUSY_KEY();

// src: The initializer's string literal supplies the name.
void InitializeIsBusyFixedString()
{
    BSFixedString_ctor_char(&BSCompanionAutodiscover_IS_BUSY_KEY, "IsBusy");
    atexit_atonexit(atexit_BSCompanionAutodiscover_IS_BUSY_KEY);
}
}   // namespace ns_init_BSCompanionAutodiscover_IS_BUSY_KEY

// @f4 0x142aec7a0  bscompanion/BSCompanionAutodiscover.cpp:20
namespace ns_init_BSCompanionAutodiscover_MACHINE_TYPE_KEY {
class BSFixedString;

extern BSFixedString BSCompanionAutodiscover_MACHINE_TYPE_KEY;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSCompanionAutodiscover_MACHINE_TYPE_KEY();

// src: The initializer's string literal supplies the name.
void InitializeMachineTypeFixedString()
{
    BSFixedString_ctor_char(&BSCompanionAutodiscover_MACHINE_TYPE_KEY, "MachineType");
    atexit_atonexit(atexit_BSCompanionAutodiscover_MACHINE_TYPE_KEY);
}
}   // namespace ns_init_BSCompanionAutodiscover_MACHINE_TYPE_KEY

// @f4 0x142bfd130
namespace ns_atexit_BSCompanionAutodiscover_IS_BUSY_KEY {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSCompanionAutodiscover_IS_BUSY_KEY;
void BSFixedString_dtor(void *object);

void atexit_BSCompanionAutodiscover_IS_BUSY_KEY() { BSFixedString_dtor(&BSCompanionAutodiscover_IS_BUSY_KEY); }
}   // namespace ns_atexit_BSCompanionAutodiscover_IS_BUSY_KEY

// @f4 0x142bfd140
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSCompanionAutodiscover_MACHINE_TYPE_KEY;
void BSFixedString_dtor(void *object);

void atexit_BSCompanionAutodiscover_MACHINE_TYPE_KEY() { BSFixedString_dtor(&BSCompanionAutodiscover_MACHINE_TYPE_KEY); }
