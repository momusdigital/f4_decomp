// Functions of bscompanion/BSCompanionDirectListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include <memory>
#include <stdint.h>
#include "shared/Member8_Object.h"

// @f4 0x141b0cb80  bscompanion/BSCompanionDirectListener.cpp:36
uint64_t BSSocket_Disconnect(uint64_t);
uint64_t BSSocket_Close(uint64_t);
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSCompanionIListener_dtor(uint64_t);

extern unsigned char BSCompanionDirectListener_vftable[];

uint64_t BSCompanionDirectListener_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 8) - 0x8) = reinterpret_cast<uintptr_t>(BSCompanionDirectListener_vftable);
    BSSocket_Disconnect((self + 8));
    BSSocket_Close(self + 0x8);
    BSFixedString_dtor(self + 0x18);
    return BSCompanionIListener_dtor(self);
}

// @f4 0x141b0cbd0  bscompanion/BSCompanionDirectListener.cpp:44
namespace ns_BSCompanionDirectListener_Accept {
struct BSCompanionDirectListener;
struct Local10;
struct Local8;
struct Arg1;

struct BSCompanionDirectListener
{
	char pad00[0x8];
	Member8_Object k8;
};

struct Local10
{
	unsigned __int64 u0;
};

struct Local8
{
	unsigned int u0;
};

struct Arg1
{
	unsigned char u0;
};

extern unsigned int BSSocketError_NONE;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int BSSocketError_INACTIVEDISABLED;
void BSListenSocket_Accept(void*, void*, void*);
void MemoryManager_UpdateInitState(void*, void*);
unsigned int BSCompanionDirectConnection_ctor(unsigned __int64, unsigned __int64);
void BSListenSocket_Renew(void*);

unsigned int BSCompanionDirectListener_Accept(BSCompanionDirectListener* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	Local10 kLocal10;
	kLocal10.u0 = 0xffffffffffffffff;
	BSListenSocket_Accept(&apThis->k8, &kLocal8, &kLocal10);
	unsigned int v0 = kLocal8.u0;
	apArg1->u0 = 0;
	if (BSSocketError_NONE == v0)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x108, 0, false);
	if (!r2)
	{
	return 0;
	}
	unsigned int r3 = BSCompanionDirectConnection_ctor(r2, kLocal10.u0);
	return (unsigned int)r3;
	}
	if (BSSocketError_INACTIVEDISABLED == v0)
	{
	BSListenSocket_Renew(&apThis->k8);
	apArg1->u0 = 1;
	}
	return 0;
}
}   // namespace ns_BSCompanionDirectListener_Accept

// @f4 0x141b0cca0
namespace ns_BSCompanionDirectListener_scalar_deleting_dtor {
struct BSCompanionDirectListener;

struct BSCompanionDirectListener
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    unsigned char m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSCompanionDirectListener_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSCompanionIListener_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSSocket_Disconnect(void*, int);
void* BSSocket_Close(void*);

void* BSCompanionDirectListener_scalar_deleting_dtor(BSCompanionDirectListener* apArg1, int apArg2)
{
    apArg1->m0 = BSCompanionDirectListener_vftable;
    BSSocket_Disconnect(&apArg1->m8, apArg2);
    BSSocket_Close(&apArg1->m8);
    BSFixedString_dtor(&apArg1->m18);
    BSCompanionIListener_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSCompanionDirectListener_scalar_deleting_dtor
