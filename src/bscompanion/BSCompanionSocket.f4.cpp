// Functions of bscompanion/BSCompanionSocket in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x141b0cf80  bscompanion/BSCompanionSocket.cpp:20
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141b0cf80
extern char BSCompanionSocket_vftable;
void BSSocket_ctor(void* self);

struct PublicAllocator : public BSTArrayHeapAllocator
{
    PublicAllocator() {}
    ~PublicAllocator() {}
};
struct PublicArrayBase : public BSTArrayBase
{
    PublicArrayBase() {}
    ~PublicArrayBase() {}
};
struct EventArray
{
    PublicAllocator allocator;
    PublicArrayBase base;
};
struct PublicSpinLock : public BSSpinLock
{
    PublicSpinLock() { owningThread = 0; lockCount = 0; }
};
struct EventSource
{
    PublicSpinLock mLock;
    EventArray pSinksA;
    EventArray pPendingRegistersA;
    EventArray pPendingUnregistersA;
    uint8_t cNotifying;
    uint8_t pad[7];

    EventSource()
        : mLock(), pSinksA(), pPendingRegistersA(), pPendingUnregistersA(), cNotifying(0)
    {
    }
};
struct BSSocket
{
    void* vtable;
    uint64_t socket;
    BSSocket()
    {
        BSSocket_ctor(this);
        vtable = &BSCompanionSocket_vftable;
    }
};
class BSCompanionSocket : public BSSocket
{
public:
    EventSource onDisconnectedEventSource;
    volatile uint8_t bisConnected;
    uint8_t pad69[7];

    BSCompanionSocket(uint64_t socket);
};
BSCompanionSocket::BSCompanionSocket(uint64_t socket)
    : onDisconnectedEventSource()
{
    bisConnected = (socket != (uint64_t)-1);
    this->socket = socket;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
