#include "f4_common.h"
#include <intrin.h>
#include "fields/BGSProcedureRangeExecState.h"
#include "shared/BSPathingStreamRead.h"
#include "AITimeStamp.h"
#include "types/BGSLoadGameBuffer.h"
#include "BSPathingLocation.h"
typedef uint64_t vfunc_t(...);

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
uint8_t * BSActorPathingMessageQueue_scalar_deleting_dtor(uint8_t *, uint32_t);
bool BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(uint8_t *, uint8_t *);

uint8_t PathingStreamLoadGame_ctor(uint8_t *, uint8_t *);
void PathingStreamLoadGame_dtor(uint8_t *);

uint8_t BSTArrayBase_ctor(uint8_t *);

#include "BSSpinLock.h"
#include <new>

class MemoryManager;
void BGSProcedureRangeExecState_LoadGame(uint8_t *self,uint8_t *a1,uint8_t *a2);
class MemoryManager {
    friend void ::BGSProcedureRangeExecState_LoadGame(uint8_t *self,uint8_t *a1,uint8_t *a2);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
struct LockPart : BSSpinLock { LockPart() { owningThread = 0; lockCount = 0; } };
struct BasePart { uint32_t size; BasePart() { BSTArrayBase_ctor((uint8_t *)this); } };
struct RefCounted { RefCounted() : refCount(0) {} int refCount; uint32_t pad04; };
struct SmallAlloc { SmallAlloc() : cap(0x80000000) {} uint32_t cap; char buf[0x1c]; };
struct Queue : RefCounted {
    SmallAlloc alloc;
    BasePart base;
    uint32_t pad2c;
    LockPart lock;
};
void BGSProcedureRangeExecState_LoadGame(uint8_t *self,uint8_t *apLoadGameBuffer,uint8_t *a2)
{
    uint8_t *this_00;
    uint8_t v1;
    uint8_t *v2;
    float home_8;
    int64_t requestStream [2];

    PathingStreamLoadGame_ctor((uint8_t *)requestStream,apLoadGameBuffer);
    ((::BSPathingLocation *)((uint8_t *)(self + 0x18)))->Read(*(::BSPathingStreamRead *)(requestStream));
    (*(vfunc_t *)(*(vfunc_t **)(requestStream[0] + 0x68)))(requestStream,self + 0xa0);
    (*(vfunc_t *)(*(vfunc_t **)(requestStream[0] + 0x68)))(requestStream,self + 0xb8);
    if (((fields::BGSProcedureRangeExecState *)self)->eState - 1U <= 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        v2 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x38, 0, false)));
        v2 = v2 ? (uint8_t *)new (v2) Queue : 0;
        this_00 = *(uint8_t * *)&((fields::BGSProcedureRangeExecState *)self)->spMessageQueue_pPtr;
        if (v2 != this_00) {
            if (v2 != (uint8_t *)0x0) {
                _InterlockedIncrement((long *)&*v2);
            }
            *(uint8_t * *)&((fields::BGSProcedureRangeExecState *)self)->spMessageQueue_pPtr = v2;
            if (this_00 != (uint8_t *)0x0) {
                if (_InterlockedDecrement((long *)&*this_00) == 0) {
                    BSActorPathingMessageQueue_scalar_deleting_dtor(this_00,1);
                }
            }
        }
    }
    ((::BGSLoadGameBuffer *)(apLoadGameBuffer))->LoadDataEndian((void *)(self + 0xc0), 4, 4);
    ((::BGSLoadGameBuffer *)(apLoadGameBuffer))->LoadDataEndian((void *)(self + 0xc4), 4, 4);
    ((::AITimeStamp *)((uint8_t *)(self + 0xd8)))->LoadGame((::BGSLoadGameBuffer *)(apLoadGameBuffer));
    ((::AITimeStamp *)((uint8_t *)(self + 0xdc)))->LoadGame((::BGSLoadGameBuffer *)(apLoadGameBuffer));
    ((::BGSLoadGameBuffer *)(apLoadGameBuffer))->LoadDataEndian((void *)(self + 0xe4), 0xc, 4);
    ((::AITimeStamp *)((uint8_t *)(self + 0xe0)))->LoadGame((::BGSLoadGameBuffer *)(apLoadGameBuffer));
    ((::BGSLoadGameBuffer *)(apLoadGameBuffer))->LoadDataEndian((void *)(self + 0xf1), 1, 1);
    v1 = (uint8_t)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)apLoadGameBuffer + 8)))(apLoadGameBuffer));
    if (v1 < 0xe) {
        home_8 = -3.402823466e+38f;
        ((::AITimeStamp *)((uint8_t *)&home_8))->LoadGame((::BGSLoadGameBuffer *)(apLoadGameBuffer));
    }
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5 (apLoadGameBuffer, (uint8_t *)(self + 0x9c));
    ((::BGSLoadGameBuffer *)(apLoadGameBuffer))->LoadDataEndian((void *)(self + 0xf2), 1, 1);
    ((::BGSLoadGameBuffer *)(apLoadGameBuffer))->LoadDataEndian((void *)(self + 0xf3), 1, 1);
    PathingStreamLoadGame_dtor((uint8_t *)requestStream);
    return;
}
