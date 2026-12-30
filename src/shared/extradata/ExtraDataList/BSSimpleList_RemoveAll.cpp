#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class MemoryManager;
void BSSimpleList_RemoveAll(uint8_t *self, vfunc_t *a1,uint8_t *a2);
class MemoryManager {
    friend void ::BSSimpleList_RemoveAll(uint8_t *self, vfunc_t *a1,uint8_t *a2);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSSimpleList_RemoveAll(uint8_t *self, vfunc_t *apDeallocateFn,uint8_t *apArg)
{
    int64_t v1;
    uint8_t *this_00;

    if (*(int64_t *)(self + 8) != 0) {
        do {
            v1 = *(int64_t *)(*(int64_t *)(self + 8) + 8);
            *(uint64_t *)(*(int64_t *)(self + 8) + 8) = 0;
            if (apDeallocateFn != (vfunc_t *)0x0) {
                (*(vfunc_t *)(apDeallocateFn))(*(uint8_t **)(self + 8),apArg);
            }
            else {
                this_00 = *(uint8_t **)(self + 8);
                if (this_00 != (uint8_t *)0x0) {
                    BSSimpleList_RemoveAll(this_00,(vfunc_t *)0x0,(uint8_t *)0x0);
                    if (MemoryManager_Instance_uiinitFence != 2) {
                        ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
                    }
                    ((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(this_00), false);
                }
            }
            *(int64_t *)(self + 8) = v1;
        } while (v1 != 0);
        *(uint32_t *)self = 0;
        return;
    }
    *(uint32_t *)self = 0;
    return;
}
