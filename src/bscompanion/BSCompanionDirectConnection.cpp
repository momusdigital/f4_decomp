// Functions of bscompanion/BSCompanionDirectConnection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <memory>
#include <stdint.h>
#include "fields/BSCompanionDirectConnection.h"
#include "types/BSCompanionSocket.h"

// @f4 0x141b0cd30  bscompanion/BSCompanionDirectConnection.cpp:18
namespace ns_BSCompanionDirectConnection_ctor {
struct BSCompanionDirectConnection;


struct BSCompanionDirectConnection
{
	void** pVtable;
	char pad08[0x90];
	BSCompanionSocket Socket;
};

extern void* BSCompanionDirectConnection_vftable[];
void BSCompanionConnection_ctor();
void BSCompanionSocket_ctor(void*, unsigned __int64);

BSCompanionDirectConnection* BSCompanionDirectConnection_ctor(BSCompanionDirectConnection* apThis, unsigned __int64 socket)
{
	BSCompanionConnection_ctor();
	apThis->pVtable = BSCompanionDirectConnection_vftable;
	BSCompanionSocket_ctor(&apThis->Socket, socket);
	return apThis;
}
}   // namespace ns_BSCompanionDirectConnection_ctor

// @f4 0x141b0cd80  bscompanion/BSCompanionDirectConnection.cpp:23
namespace ns_BSCompanionDirectConnection_dtor {

struct BSCompanionDirectConnection
{
	void** pVtable;
	char pad08[0x90];
	BSCompanionSocket Socket;
};
extern void* BSCompanionDirectConnection_vftable[];
void BSCompanionSocket_dtor(void* apThis);
void BSCompanionConnection_dtor(BSCompanionDirectConnection* apThis);

void BSCompanionDirectConnection_dtor(BSCompanionDirectConnection* apThis)
{
	apThis->pVtable = BSCompanionDirectConnection_vftable;
	BSCompanionSocket_dtor(&apThis->Socket);
	BSCompanionConnection_dtor(apThis);
}
}   // namespace ns_BSCompanionDirectConnection_dtor

// @f4 0x141b0cdc0  bscompanion/BSCompanionDirectConnection.cpp:81
namespace ns_BSCompanionDirectConnection_RegisterOnDisconnect {
struct BSCompanionDirectConnection;

struct BSCompanionDirectConnection
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void BSCompanionSocket_RegisterOnDisconnect(void*);

void BSCompanionDirectConnection_RegisterOnDisconnect(BSCompanionDirectConnection* apArg1)
{
    BSCompanionSocket_RegisterOnDisconnect(&apArg1->m98);
}
}   // namespace ns_BSCompanionDirectConnection_RegisterOnDisconnect

// @f4 0x141b0cde0  bscompanion/BSCompanionDirectConnection.cpp:89
namespace ns_BSCompanionDirectConnection_UnregisterOnDisconnect {
struct BSCompanionDirectConnection;

struct BSCompanionDirectConnection
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void BSCompanionSocket_UnregisterOnDisconnect(void*);

void BSCompanionDirectConnection_UnregisterOnDisconnect(BSCompanionDirectConnection* apArg1)
{
    BSCompanionSocket_UnregisterOnDisconnect(&apArg1->m98);
}
}   // namespace ns_BSCompanionDirectConnection_UnregisterOnDisconnect

// @f4 0x141b0ce00  bscompanion/BSCompanionDirectConnection.cpp:30
namespace ns_BSCompanionDirectConnection_SendCore {
class BSCompanionSocket {
public:

    virtual uint64_t Send(uint64_t, uint64_t, uint64_t) = 0;
};
class BSCompanionDirectConnection {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t IsConnected() = 0;
};

extern uint32_t BSSocketError_NONE;

void BSCompanionDirectConnection_SendCore(uint64_t self, uint64_t apData, uint64_t aLength)
{
    uint32_t errorCode;
    if (!(apData == 0)) {
        if (!(aLength == 0)) {
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>((self + 0x98));
            reinterpret_cast<BSCompanionSocket*>((self + 0x98))->Send(reinterpret_cast<uintptr_t>(&errorCode), apData, aLength);
            const uint32_t value411 = errorCode;
            const uint32_t value451 = BSSocketError_NONE;
            if (!(value451 == value411)) {
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(self);
                reinterpret_cast<BSCompanionDirectConnection*>(self)->IsConnected();
            }
        }
    }
}
}   // namespace ns_BSCompanionDirectConnection_SendCore

// @f4 0x141b0ce50  bscompanion/BSCompanionDirectConnection.cpp:53
namespace ns_BSCompanionDirectConnection_ReceiveCore {
class BSCompanionSocket {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Receive(uint64_t, uint64_t, uint64_t, uint64_t) = 0;
};
class BSCompanionDirectConnection {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t IsConnected() = 0;
};

extern uint32_t BSSocketError_NONE;
extern uint32_t BSSocketError_TIMEDOUT;
extern uint32_t BSSocketError_WOULDBLOCK;

uint64_t BSCompanionDirectConnection_ReceiveCore(uint64_t self, uint64_t apData, uint64_t aLength, uint64_t arBytesReceived)
{
    uint32_t outputValue1;
    const uint64_t callResult1 = reinterpret_cast<BSCompanionSocket*>((self + 0x98))->Receive(reinterpret_cast<uintptr_t>(&outputValue1), apData, aLength, arBytesReceived);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arBytesReceived);
    if (value3 <= 0) {
        return callResult1;
    }
    const uint32_t value4 = outputValue1;
    const uint32_t value5 = BSSocketError_NONE;
    if (value5 == value4) {
        return static_cast<uint64_t>(value4);
    }
    const uint32_t value6 = BSSocketError_TIMEDOUT;
    if (value6 == value4) {
        return static_cast<uint64_t>(value4);
    }
    const uint32_t value7 = BSSocketError_WOULDBLOCK;
    if (value7 == value4) {
        return static_cast<uint64_t>(value4);
    }
    const uint64_t callResult2 = reinterpret_cast<BSCompanionDirectConnection*>(self)->IsConnected();
    return callResult2;
}
}   // namespace ns_BSCompanionDirectConnection_ReceiveCore

// @f4 0x141b0cec0  bscompanion/BSCompanionDirectConnection.cpp:74
namespace ns_BSCompanionDirectConnection_Disconnect {
struct BSCompanionDirectConnection;

struct BSCompanionDirectConnection
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void BSSocket_Disconnect(void*);

void BSCompanionDirectConnection_Disconnect(BSCompanionDirectConnection* apArg1)
{
    BSSocket_Disconnect(&apArg1->m98);
}
}   // namespace ns_BSCompanionDirectConnection_Disconnect

// @f4 0x141b0ced0
namespace ns_BSCompanionDirectConnection_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);


class Base_BSCompanionConnection_dtor
{
public:
    virtual ~Base_BSCompanionConnection_dtor() throw();

    uint8_t data[0x90];
};

class BSCompanionDirectConnection : public Base_BSCompanionConnection_dtor
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    virtual ~BSCompanionDirectConnection() throw() {}
    void* BSCompanionDirectConnection_scalar_deleting_dtor(uint32_t flags);

    BSCompanionSocket member;    // 0x98
};

void* BSCompanionDirectConnection::BSCompanionDirectConnection_scalar_deleting_dtor(uint32_t flags)
{
    this->BSCompanionDirectConnection::~BSCompanionDirectConnection();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSCompanionDirectConnection_scalar_deleting_dtor

// @f4 0x141b0cf50  bscompanion/BSCompanionDirectConnection.h:34
// movzx eax, byte ptr [rcx + 0x100]. // src: reasoned name

unsigned char BSCompanionDirectConnection_IsConnected(void* self, void* a2)
{
    return *(unsigned char *)&((fields::BSCompanionDirectConnection *)self)->Socket_bisConnected;
}

// @f4 0x141b0cf60  bscompanion/BSCompanionSocket.h:47
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint8_t unk68;
};

unsigned int BSCompanionSocket_QConnected(UnkObject* self) {
    return self->unk68;
}

// @f4 0x141b0cf70  bscompanion/BSCompanionDirectConnection.h:42
class BSCompanionDirectConnection;

bool BSCompanionDirectConnection_RequiresKeepAlive(const BSCompanionDirectConnection*)
{
    return true;
}
