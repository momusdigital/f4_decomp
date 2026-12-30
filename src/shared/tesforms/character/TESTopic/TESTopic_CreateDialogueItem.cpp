#include "f4_common.h"

class MemoryManager;
struct Obj;
uint8_t * TESTopic_CreateDialogueItem(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3,uint8_t *a4, uint8_t *a5);
class MemoryManager {
    friend uint8_t * ::TESTopic_CreateDialogueItem(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3,uint8_t *a4, uint8_t *a5);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
struct Obj {
public:
    ::Obj & assign(::Obj &);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;
bool TESTopic_InitDialogueItem(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
class DialogueItem {
public:
    DialogueItem();
    ~DialogueItem();
    uint8_t v[64];
};

uint8_t * TESTopic_CreateDialogueItem(uint8_t *self,uint8_t *apSpeaker,uint8_t *apTarget, uint8_t *apInfo,uint8_t *apPreviousTopic, uint8_t *apConversationList)
{
    bool v2;
    uint8_t *this_00;
    uint8_t *v3;

    DialogueItem item;
    v3 = (uint8_t *)0x0;
    v2 = TESTopic_InitDialogueItem(self,item.v,apSpeaker,apTarget,apInfo,apPreviousTopic,apConversationList);
    if (v2) {
        v2 = MemoryManager_Instance_uiinitFence != 2;
        MemoryContextScope ctx0(0x6c);
        if (v2) {
            ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        this_00 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x40, 0, false)));
        if (this_00 != (uint8_t *)0x0) {
            v3 = (uint8_t *)((uint64_t)&(((::Obj *)(this_00))->assign(*(::Obj *)(item.v))));
        }
    }
    return v3;
}
