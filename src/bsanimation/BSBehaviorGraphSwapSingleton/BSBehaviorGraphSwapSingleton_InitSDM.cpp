#include "f4_common.h"
#include "shared/IBehaviorGraphSwapSingleton.h"
#include "shared/IBehaviorGraphSymbolSwapSingleton.h"

inline void* operator new(size_t, void* p) throw() { return p; }



class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton
{
public:
    BSBehaviorGraphSwapSingleton() throw() {}
    virtual ~BSBehaviorGraphSwapSingleton();
    static void InitSDM();
};

extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;     // pinstanceS
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSBehaviorGraphSwapSingleton;                              // cBuffer
extern IBehaviorGraphSwapSingleton* IBehaviorGraphSwapSingleton_pInstance;
extern IBehaviorGraphSymbolSwapSingleton* IBehaviorGraphSymbolSwapSingleton_pInstance;
extern void* BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_GlobalTransitionDataQueuePolicy;
void* CleanupQueue_ctor_GlobalTransitionDataQueuePolicy(void* queue);

// src: PC_PDB_2019 0x1416f3270
void BSBehaviorGraphSwapSingleton::InitSDM()
{
    BSBehaviorGraphSwapSingleton* instance = BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;
    if (!instance)
    {
        instance = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BSBehaviorGraphSwapSingleton) BSBehaviorGraphSwapSingleton();
        BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton = instance;
    }
    IBehaviorGraphSwapSingleton_pInstance = instance;
    IBehaviorGraphSymbolSwapSingleton* sym = instance;
    IBehaviorGraphSymbolSwapSingleton_pInstance = sym;
    if (!BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_GlobalTransitionDataQueuePolicy = CleanupQueue_ctor_GlobalTransitionDataQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_GlobalTransitionDataQueuePolicy);
}
