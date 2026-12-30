// Functions of bscompanion/BSCompanionThread in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <cstring>
#include <stdint.h>
#include "BSFixedString.h"
#include "types/BSThread.h"

// @f4 0x141b09c40  bscompanion/BSCompanionThread.cpp:22
extern const void* const BSCompanionThread_vftable[];
extern uint8_t* BSThread_ctor(uint8_t*);

// src: REASONED invokes the base constructor, installs the class dispatch identified by RTTI, and clears the state.
uint8_t* InitializeBSCompanionThread(uint8_t* fields) {
    BSThread_ctor(fields);
    *reinterpret_cast<const void* const**>(fields) = BSCompanionThread_vftable;
    *reinterpret_cast<uint64_t*>(fields + 0x50) = 0;
    *reinterpret_cast<uint64_t*>(fields + 0x58) = 0;
    return fields;
}

// @f4 0x141b09c80  bscompanion/BSCompanionThread.cpp:28
// src: reasoned layout: a worker thread with its function and context at +0x50
struct Thread {
    char unk00[0x50];
    void* function;  // 50
    void* context;   // 58
};

void* BSThread_Initialize(void* thread, unsigned int stackSize, const char* name);

// src: reasoned; stores the thread function and context, then starts it with a 16 KB stack. Name unknown.
void* BSCompanionThread_Start(void* thread, void* apThreadFuncCb, void* apThreadFuncArg, const char* apName)
{
    Thread* t = static_cast<Thread*>(thread);
    t->function = apThreadFuncCb;
    t->context = apThreadFuncArg;
    return BSThread_Initialize(thread, BSThread::SS_16K, apName);
}

// @f4 0x141b09ca0  bscompanion/BSCompanionThread.cpp:38
struct P8 { int a; int b; };
struct S {
    void* u0;
    void* u8;
    void* u10;
    void* u18;
    void* u20;
    void* u28;
    void* u30;
    void* u38;
    P8 f40;
};
void BSThread_Close(void* p);
void BSCompanionThread_Close(S* self) {
    BSThread_Close(self);
    memset(&self->f40, 0, 8);
}

// @f4 0x141b09cd0
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSCompanionThread;

void BSThread_dtor(BSCompanionThread* object);  // BSCompanionThread's destructor

// src: RTTI (slot 0 of BSCompanionThread's vtable, .?AVBSCompanionThread@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSCompanionThread* object, unsigned int flags)
{
    BSThread_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}

// @f4 0x141b09d30  bscompanion/BSCompanionThread.h:39
struct BSCompanionThread
{
    void BSCompanionThread_ThreadProc();

    uint8_t unk00[0x50];
    void (*callback)(void* context); // 0x50
    void* pThreadFuncArg; // 0x58
};

// Calls the callback with the context.
void BSCompanionThread::BSCompanionThread_ThreadProc()
{
    callback(pThreadFuncArg);
}
