// Functions of shared/pathfinding/builders/PathBuilderSafeStraightLine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/Handler.h"
#include "types/BSPathingSolution.h"

// @f4 0x1407a6c60  bspathfinding/BSPathfind.h:563

struct HeapManager {
    uint32_t field_00;
};

extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool flag);
void BSPathingSolution_dtor(void* block);


struct SharedBlockRef {
    BSPathingSolution* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->uiRefCount));
    }

    ~SharedBlockRef()
    {
        BSPathingSolution* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
        }
    }
};
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    virtual uint32_t GetTypeId();
    int32_t uiRefCount;
};

struct CountedRef {
    BSPathingRequest* object;
};


uint32_t PathingRequestSafeStraightLine_GetClassType();
bool PathBuilderSafeStraightLine_BuildPathToSafeStraightLine(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestSafeStraightLine(Handler* handler, const CountedRef& request, SharedBlockRef aspRetSolution)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == PathingRequestSafeStraightLine_GetClassType()) {
        BSPathingRequest* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        handled = PathBuilderSafeStraightLine_BuildPathToSafeStraightLine(&copy, &aspRetSolution);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


