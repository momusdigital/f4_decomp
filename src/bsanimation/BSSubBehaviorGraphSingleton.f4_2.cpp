// Functions of bsanimation/BSSubBehaviorGraphSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141715f20  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSSubBehaviorGraphSingleton {
// addr: 0x141715fb0
// src: public symbol names (singleton teardown)

extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();
extern void BSTScatterTableBase_dtor_SubgraphHandle(void*) throw();

struct Table
{
    ~Table() { BSTScatterTableBase_dtor_SubgraphHandle(this); }
    uint8_t unk00[0x28];
};

struct AllocHolder : BSTArrayHeapAllocator
{
    ~AllocHolder() { BSTArrayHeapAllocator_dtor(this); }
};

struct BaseHolder : BSTArrayBase
{
    ~BaseHolder() { BSTArrayBase_dtor(this); }
};

struct Array : AllocHolder, BaseHolder
{
    ~Array()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct Singleton
{
    uint8_t unk00[0x10];
    Table table;
    Array array;
};

extern Singleton* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;

void BSTSingletonSDM_KillSDM_BSSubBehaviorGraphSingleton()
{
    Singleton* instance = BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;
    if (instance)
    {
        instance->~Singleton();
        BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSSubBehaviorGraphSingleton

// @f4 0x141715fb0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSSubBehaviorGraphSingleton {
// addr: 0x141715fb0
// src: public symbol names (singleton teardown)

extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();
extern void BSTScatterTableBase_dtor_SubgraphHandle(void*) throw();

struct Table
{
    ~Table() { BSTScatterTableBase_dtor_SubgraphHandle(this); }
    uint8_t unk00[0x28];
};

struct AllocHolder : BSTArrayHeapAllocator
{
    ~AllocHolder() { BSTArrayHeapAllocator_dtor(this); }
};

struct BaseHolder : BSTArrayBase
{
    ~BaseHolder() { BSTArrayBase_dtor(this); }
};

struct Array : AllocHolder, BaseHolder
{
    ~Array()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct Singleton
{
    uint8_t unk00[0x10];
    Table table;
    Array array;
};

extern Singleton* BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;

void BSTSingletonSDMBase_KillSDM_BSSubBehaviorGraphSingleton()
{
    Singleton* instance = BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton;
    if (instance)
    {
        instance->~Singleton();
        BSTSingletonSDMBase_pinstanceS_BSSubBehaviorGraphSingleton = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSSubBehaviorGraphSingleton
