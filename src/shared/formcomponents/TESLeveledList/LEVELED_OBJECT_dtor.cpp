#include "f4_common.h"

class MemoryManager;
void LEVELED_OBJECT_dtor(uint8_t *self);
class MemoryManager {
    friend void ::LEVELED_OBJECT_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;
void ContainerItemExtra_dtor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void LEVELED_OBJECT_dtor(uint8_t *self)
{
    uint8_t *this_00;

    MemoryContextScope ctx0(0x62);
    this_00 = *(uint8_t **)(self + 8);
    if (this_00 != (uint8_t *)0x0) {
        ContainerItemExtra_dtor(this_00);
        if (MemoryManager_Instance_uiinitFence != 2) {
            ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        ((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(this_00), false);
    }
    return;
}
