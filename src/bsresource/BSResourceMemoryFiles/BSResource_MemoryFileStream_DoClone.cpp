#include "f4_common.h"
#include <intrin.h>

class MemoryManager;
void BSResource_MemoryFileStream_DoClone(uint8_t *self, uint8_t *a1);
class MemoryManager {
    friend void ::BSResource_MemoryFileStream_DoClone(uint8_t *self, uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t BSResource_StreamBase_vftable;
extern uint8_t BSResource_MemoryFileStream_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;
uint8_t * BSTSmartPointer_operator_assign_BGSLocalizedString(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void BSResource_MemoryFileStream_DoClone(uint8_t *self, uint8_t *arspResult)
{
    int *v2;
    uint8_t *v3;
    bool v5;

    v5 = MemoryManager_Instance_uiinitFence != 2;
    MemoryContextScope ctx0(9);
    if (v5) {
        ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    v3 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x20, 0, false)));
    if (v3 != (uint8_t *)0x0) {
        *(uint8_t ***)v3 = (uint8_t **)(&BSResource_StreamBase_vftable);
        *(uint32_t *)(v3 + 8) = *(uint32_t *)(self + 8);
        *(uint32_t *)(v3 + 0xc) = *(uint32_t *)(self + 0xc) & 1;
        *(uint8_t ***)v3 = (uint8_t **)(&BSResource_MemoryFileStream_vftable);
        *(uint64_t *)(v3 + 0x10) = *(uint64_t *)(self + 0x10);
        v2 = *(int **)(self + 0x10);
        if (v2 != (int *)0x0) {
            _InterlockedIncrement((long *)&*v2);
        }
        *(uint64_t *)(v3 + 0x18) = 0;
    }
    BSTSmartPointer_operator_assign_BGSLocalizedString(arspResult,v3);
    return;
}
