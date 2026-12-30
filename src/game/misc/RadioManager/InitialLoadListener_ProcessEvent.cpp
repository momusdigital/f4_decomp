#include "f4_common.h"
#include "enums/BSEventNotifyControl.h"

namespace RadioManager { void Reset(bool); }
uint64_t InitialLoadListener_ProcessEvent(uint64_t a1,int *a2);

extern uint8_t ThePlayerCellListener;
extern uint8_t TheWorkshopListener;
extern int64_t pPlayer_2;
extern __declspec(thread) uint32_t etMemContextS;
uint8_t Workshop_RegisterForItemDestroyed(uint8_t * *);
void BSTEventSource_BGSActorCellEvent_RegisterSink(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
uint64_t InitialLoadListener_ProcessEvent(uint64_t self,int *akEvent)
{

    MemoryContextScope ctx0(0x2f);
    if (*akEvent == 2) {
        ::RadioManager::Reset(false);
        BSTEventSource_BGSActorCellEvent_RegisterSink((uint8_t *)(pPlayer_2 + 0x4c8), (uint8_t *)&ThePlayerCellListener);
        Workshop_RegisterForItemDestroyed((uint8_t **)(&TheWorkshopListener));
    }
    return Continue;
}
