#include "f4_common.h"
#include "BSFixedString.h"
#include "enums/UI_MESSAGE_TYPE.h"
typedef uint64_t vfunc_t(...);

class MemoryManager;
void ** AssignStringHandle(void **, char const *);
namespace InterfaceStrings { ::BSFixedString const & QHUDMenu(); }
void GenerateHUDMessage_uint(uint8_t *a1,uint8_t a2,char *a3,uint32_t a4);
class MemoryManager {
    friend void ::GenerateHUDMessage_uint(uint8_t *a1,uint8_t a2,char *a3,uint32_t a4);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern __declspec(thread) uint32_t etMemContextS;
void UIMessageQueue_AddMessage_HUDData(uint8_t *, uint8_t *, uint32_t, uint8_t *);
uint64_t HUDData_ctor(uint8_t *);

uint8_t * BSFixedString_operator_assign(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void GenerateHUDMessage_uint(uint8_t *arType,uint8_t abFlag,char *apString,uint32_t auiValue)
{
    uint8_t *self;
    uint8_t *this_00;
    uint64_t *v2;
    uint8_t *v3;
    bool v5;
    uint64_t *phudData [2];

    v5 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue != (uint8_t *)0x0;
    MemoryContextScope ctx0(0x42);
    if (v5) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        this_00 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x50, 0, false)));
        if (this_00 != (uint8_t *)0x0) {
            v2 = (uint64_t *)HUDData_ctor(this_00);
        }
        else {
            v2 = (uint64_t *)0x0;
        }
        phudData[0] = v2;
        BSFixedString_operator_assign((uint8_t *)(v2 + 3),arType);
        *(uint8_t *)((int64_t)v2 + 0x3c) = abFlag;
        ::AssignStringHandle((void **)((uint8_t **)(v2 + 5)), (char const *)(apString));
        *(uint32_t *)(v2 + 8) = auiValue;
        self = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        v3 = ((uint8_t *)&(::InterfaceStrings::QHUDMenu()));
        UIMessageQueue_AddMessage_HUDData(self,v3,UIMT_UPDATE,(uint8_t *)phudData) ;
        if (phudData[0] != (uint64_t *)0x0) {
            (*(vfunc_t *)(*(vfunc_t **)*phudData[0]))(phudData[0],1);
        }
    }
    return;
}
