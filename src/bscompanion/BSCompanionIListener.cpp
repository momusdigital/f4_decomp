// Functions of bscompanion/BSCompanionIListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <cstring>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141b09b80  bscompanion/BSCompanionIListener.cpp:31
namespace ns_BSCompanionIListener_dtor {
// The destructor of BSCompanionIListener: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSCompanionIListener {
public:
    virtual ~BSCompanionIListener();
};

BSCompanionIListener::~BSCompanionIListener()
{
}
}   // namespace ns_BSCompanionIListener_dtor

// @f4 0x141b09ba0  bscompanion/BSCompanionIListener.cpp:36
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSCompanionDirectListener_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSCompanionIListener_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 48, 0, 0);
    if (result != 0) {
        BSCompanionDirectListener_ctor(result);
    }
}

// @f4 0x141b09bf0
namespace ns_BSCompanionIListener_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSCompanionIListener@@)
class BSCompanionIListener {
public:
    virtual ~BSCompanionIListener() {}
};

// src: RTTI (slot 0 of BSCompanionIListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSCompanionIListener* object, unsigned int flags)
{
    object->BSCompanionIListener::~BSCompanionIListener();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSCompanionIListener_scalar_deleting_dtor
