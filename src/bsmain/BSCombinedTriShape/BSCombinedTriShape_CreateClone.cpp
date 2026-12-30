#include "f4_common.h"
#include "NiObject.h"

class BSCombinedTriShape;
class MemoryManager;
class NiCloningProcess;
class BSCombinedTriShape {
public:
    virtual ::NiObject * CreateClone(::NiCloningProcess & kCloning);
    void CopyMembers(::BSCombinedTriShape *, ::NiCloningProcess &);
};
class MemoryManager {
    friend class ::BSCombinedTriShape;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

uint64_t BSCombinedTriShape_ctor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141cffa70
::NiObject * BSCombinedTriShape::CreateClone(::NiCloningProcess & kCloning)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&kCloning;
    uint8_t *v2;
    bool v4;

    v4 = MemoryManager_Instance_uiinitFence != 2;
    MemoryContextScope ctx0(0x3b);
    if (v4) {
        ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    v2 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x220, 0x10, true)));
    if (v2 != (uint8_t *)0x0) {
        v2 = (uint8_t *)BSCombinedTriShape_ctor(v2);
    }
    else {
        v2 = (uint8_t *)0x0;
    }
    ((::BSCombinedTriShape *)(self))->CopyMembers((::BSCombinedTriShape *)(v2), *(::NiCloningProcess *)(a1));
    return (::NiObject *)(v2);
}
