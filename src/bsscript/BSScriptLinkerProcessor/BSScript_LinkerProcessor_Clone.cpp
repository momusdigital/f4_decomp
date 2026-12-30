#include "f4_common.h"

class MemoryManager;
namespace BSScript {
class IObjectProcessor;
class LinkerProcessor;
}
namespace BSScript {
class LinkerProcessor {
public:
    virtual ::BSScript::IObjectProcessor * Clone() const;
};
}
class MemoryManager {
    friend class ::BSScript::LinkerProcessor;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

uint64_t BSScript_LinkerProcessor_ctor(uint8_t *, uint8_t *, uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x142799a90
::BSScript::IObjectProcessor * BSScript::LinkerProcessor::Clone() const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *this_00;
    uint8_t *v2;
    bool v4;

    v4 = MemoryManager_Instance_uiinitFence != 2;
    MemoryContextScope ctx0(0x12);
    if (v4) {
        ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    this_00 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0xa0, 0, false)));
    if (this_00 != (uint8_t *)0x0) {
        v2 = (uint8_t *) BSScript_LinkerProcessor_ctor(this_00,*(uint8_t **)(self + 0x10), *(uint8_t **)(self + 0x90), *(uint8_t **)(self + 0x98));
    }
    else {
        v2 = (uint8_t *)0x0;
    }
    *(uint64_t *)(v2 + 0x18) = *(uint64_t *)(self + 0x18);
    return (::BSScript::IObjectProcessor *)(v2);
}
