// Functions of shared/pathfinding/movement/MovementHandlerAgentAnimationDriven in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "MemoryManager.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "shared/IBSTCreator.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/MovementAgent.h"

// @f4 0x140282210  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentAnimationDriven {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class MovementController;
struct MovementAgent {
    const void* vtable;
    unsigned refCount;
    MovementController* movementController;
};
struct IMovementHandlerAgent {
    const void* vtable;
};
struct MovementHandlerAgent : MovementAgent, IMovementHandlerAgent {};
extern void MovementHandlerAgent_ctor(MovementHandlerAgent*);
extern const void* const MovementHandlerAgentAnimationDriven_vftable_MovementAgent[];
extern const void* const MovementHandlerAgentAnimationDriven_vftable_IMovementHandlerAgent[];

class MovementHandlerAgentAnimationDriven : public MovementHandlerAgent {
    struct StateData {
        unsigned flags;
        float vectors[4][3];
        void MovementHandlerAgentAnimationDriven_StateData_ctor();
    };
    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
    unsigned hRefr;
public:
    MovementHandlerAgentAnimationDriven()
    {
        MovementHandlerAgent_ctor(this);
        MovementAgent::vtable = MovementHandlerAgentAnimationDriven_vftable_MovementAgent;
        IMovementHandlerAgent::vtable = MovementHandlerAgentAnimationDriven_vftable_IMovementHandlerAgent;
        State.MovementHandlerAgentAnimationDriven_StateData_ctor();
        pRegisterInterface = 0;
        hRefr = 0;
    }
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x140282210
MovementAgent* BSTDerivedCreator<MovementHandlerAgentAnimationDriven, MovementAgent>::Create() const
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(MovementHandlerAgentAnimationDriven), 0, false);
    return new (storage) MovementHandlerAgentAnimationDriven;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementHandlerAgentAnimationDriven

// @f4 0x1429be800  shared/pathfinding/movement/MovementHandlerAgentAnimationDriven.cpp:33
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



extern "C" {
extern uint32_t S2_MovementHandlerAgentAnimationDriven;
extern BSFixedString typeString_MovementHandlerAgentAnimationDriven;
extern void* autoRegisterMovementHandlerAgentAnimationDriven;
extern const void* AutoRegisterFactory_vftable_MovementHandlerAgentAnimationDriven;
extern const void* AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentAnimationDriven;
void atexit_MovementHandlerAgentAnimationDriven_QClassAgentType_typeString();
void atexit_autoRegisterMovementHandlerAgentAnimationDriven();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance_MovementAgent();
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash_MovementAgent(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash_MovementAgent(table);
    }
}

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentAnimationDriven>.
// src: PC_PDB_2019 0x1429be800
int InitMovementHandlerAgentAnimationDrivenCreator() {
    {
        if ((S2_MovementHandlerAgentAnimationDriven & 1) == 0) {
            S2_MovementHandlerAgentAnimationDriven |= 1;
            new (&typeString_MovementHandlerAgentAnimationDriven) BSFixedString("Animation Driven Handler Agent");
            atexit(atexit_MovementHandlerAgentAnimationDriven_QClassAgentType_typeString);
        }
        autoRegisterMovementHandlerAgentAnimationDriven = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementHandlerAgentAnimationDriven));
        void* creator = &autoRegisterMovementHandlerAgentAnimationDriven;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementHandlerAgentAnimationDriven, creator);
        autoRegisterMovementHandlerAgentAnimationDriven = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentAnimationDriven));
        MovementAgent::RegisterSaveType(130, typeString_MovementHandlerAgentAnimationDriven);
    }
    return atexit(atexit_autoRegisterMovementHandlerAgentAnimationDriven);
}
