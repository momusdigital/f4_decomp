// Functions of bsdevices/BSInputEvent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <stdint.h>
#include "types/InputEvent.h"
#include "types/BSInputEventQueue.h"

// @f4 0x141b2d300  bsdevices/BSInputEvent.cpp:296
extern "C" {
void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);
void* BSInputEventQueue_GetQueueHead(void*, int32_t*);
}


struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct BSInputEventReceiver {
    virtual void ProcessEvent(void*);
    int32_t iLastEventTime;
};


// src: PC_PDB_2019 0x141b2d300
void LocalFn(BSInputEventQueue* self, BSInputEventReceiver& arReceiver) {
    BSAutoReadLock guard(&self->InputLock);
    if (arReceiver.iLastEventTime == -1) {
        BSAutoReadLock inner(&self->InputLock);
        arReceiver.iLastEventTime = (int32_t)self->uiEventTimeCounter;
    } else {
        arReceiver.ProcessEvent(BSInputEventQueue_GetQueueHead(self, &arReceiver.iLastEventTime));
    }
}
