// Functions of game/misc/TaskQueueInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>
#include <cstdint>
#include <cstring>

// @f4 0x140d5fdd0  game/misc/TaskQueueInterface.cpp:2480
// The object that owns the receiver.  src: reasoned name
struct MessageTarget {
    uint8_t pad00[0x10];
    void* receiver; // +0x10
};

// A message handed to the engine's dispatcher: a type word, then the payload.
// src: reasoned name
struct EngineMessage {
    uint32_t type;  // +0x00
    uint32_t pad04;
    uint32_t value; // +0x08
    uint8_t pad0c[0x80 - 0x0c];
};

// Set while messages are moved to the owner thread.  src: reasoned name
extern "C" uint8_t TaskQueueInterface_bActive;

// The thread that owns the message queue.  src: reasoned name
extern "C" uint32_t TaskQueueInterface_ThreadID;

// The queue's message lock.  src: reasoned name
extern "C" BSSpinLock ActiveQueueLock;

// Takes the lock.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);

// Processes a message on the calling thread.  src: reasoned name
extern "C" void TaskQueueInterface_TaskUnpackFunc(void* message);

extern "C" __declspec(dllimport) uint32_t GetCurrentThreadId();

typedef bool (*ReceiveFn)(void* receiver, void* message);

// Hands a message to the receiver on the owning thread, or processes it here
// when the queue is off or the caller already is the owning thread.
// src: reasoned name
void SendMessage(void* holder, uint32_t* ahRef)
{
    EngineMessage task;
    memset(&task, 0, sizeof(task));
    task.type = 0x88;
    task.value = *ahRef;

    if (TaskQueueInterface_bActive != 0) {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            BSSpinLock_Lock(&ActiveQueueLock, 0);

            void* receiver = ((MessageTarget*)holder)->receiver;
            bool handled = ((ReceiveFn)(*(void***)receiver)[1])(receiver, &task);

            uint32_t count = ActiveQueueLock.lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                ActiveQueueLock.owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&ActiveQueueLock.lockCount,
                                            (long)remaining, (long)count);
            } else {
                _InterlockedDecrement((long*)&ActiveQueueLock.lockCount);
            }

            if (handled)
                return;
        }
    }

    TaskQueueInterface_TaskUnpackFunc(&task);
}
