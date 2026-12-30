#include "f4_common.h"
#include "TESForm.h"
typedef uint64_t vfunc_t(...);

class TESDataHandler;
void CleanupQueue_CleanupNow_BaseObjectQueuePolicy(uint64_t a1,uint64_t *a2);
class TESDataHandler {
public:
    void ReleaseForm(::TESForm *);
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void CleanupQueue_CleanupNow_BaseObjectQueuePolicy(uint64_t a1,uint64_t *aItem)
{
    uint8_t *v2;
    uint8_t *self;

    self = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    MemoryContextScope ctx0(0x56);
    v2 = (uint8_t *)*aItem;
    ((::TESDataHandler *)(self))->ReleaseForm((::TESForm *)(v2));
    if (v2 != (uint8_t *)0x0) {
        (*(vfunc_t *)**(uint64_t **)v2)(v2,1);
    }
    return;
}
