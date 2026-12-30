#include "f4_common.h"
#include "BSFixedString.h"
typedef uint64_t vfunc_t(...);

class BGSLocation;
class MemoryManager;
enum UI_MESSAGE_TYPE {};
namespace InterfaceStrings { ::BSFixedString const & QLoadingMenu(); }
void SendLoadingMenuMessage(::UI_MESSAGE_TYPE aeType, ::BSFixedString const & arAction, ::BGSLocation * apLocation, bool abInterior);
class MemoryManager {
    friend void ::SendLoadingMenuMessage(::UI_MESSAGE_TYPE aeType, ::BSFixedString const & arAction, ::BGSLocation * apLocation, bool abInterior);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t LoadingMenuData_vftable;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern __declspec(thread) uint32_t etMemContextS;
void UIMessageQueue_AddMessage_LoadingMenuData(uint8_t *, uint8_t *, uint32_t, uint8_t *);

uint8_t BSFixedString_ctor(uint8_t *);
uint8_t * BSFixedString_operator_assign(uint8_t *, uint8_t *);

uint8_t UIMessage_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1412b9b70
void SendLoadingMenuMessage(::UI_MESSAGE_TYPE aeType, ::BSFixedString const & arAction, ::BGSLocation * apLocation, bool abInterior)
{
    uint32_t a1 = (uint32_t)aeType;
    uint8_t * a2 = (uint8_t *)&arAction;
    uint8_t * a3 = (uint8_t *)apLocation;
    uint8_t *self;
    uint8_t *this_00;
    uint8_t *v2;
    bool v4;
    uint8_t *pdata [2];

    v4 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue != (uint8_t *)0x0;
    MemoryContextScope ctx0(0x42);
    if (v4) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        this_00 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x30, 0, false)));
        if (this_00 != (uint8_t *)0x0) {
            UIMessage_ctor(this_00);
            *(uint8_t ***)this_00 = (uint8_t **)(&LoadingMenuData_vftable);
            BSFixedString_ctor((uint8_t *)(this_00 + 0x18));
        }
        else {
            this_00 = (uint8_t *)0x0;
        }
        pdata[0] = this_00;
        BSFixedString_operator_assign((uint8_t *)(this_00 + 0x18),a2);
        *(uint8_t **)(this_00 + 0x20) = a3;
        this_00[0x28] = (uint8_t)abInterior;
        self = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        v2 = ((uint8_t *)&(::InterfaceStrings::QLoadingMenu()));
        UIMessageQueue_AddMessage_LoadingMenuData (self,v2,a1, (uint8_t *)pdata);
        if (pdata[0] != (uint8_t *)0x0) {
            (*(vfunc_t *)**(uint64_t **)pdata[0])(pdata[0],1);
        }
    }
    return;
}
