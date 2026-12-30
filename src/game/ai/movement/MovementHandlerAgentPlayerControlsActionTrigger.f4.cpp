// Functions of game/ai/movement/MovementHandlerAgentPlayerControlsActionTrigger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/MovementAgent.h"

// @f4 0x142aaed20  game/ai/movement/MovementHandlerAgentPlayerControlsActionTrigger.cpp:19
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



extern "C" {
extern uint32_t S2_MovementHandlerAgentPlayerControlsAction;
extern BSFixedString typeString_MovementHandlerAgentPlayerControlsAction;
extern void* autoRegisterMovementHandlerAgentPlayerControlsActionTrigger;
extern const void* AutoRegisterFactory_vftable_MovementHandlerAgentPlayerControlsActionTrigger;
extern const void* AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentPlayerControlsActionTrigger;
void atexit_MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType_typeString();
void atexit_autoRegisterMovementHandlerAgentPlayerControlsActionTrigger();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>.
// src: PC_PDB_2019 0x142aaed20
int InitMovementHandlerAgentPlayerControlsActionTriggerCreator() {
    {
        if ((S2_MovementHandlerAgentPlayerControlsAction & 1) == 0) {
            S2_MovementHandlerAgentPlayerControlsAction |= 1;
            new (&typeString_MovementHandlerAgentPlayerControlsAction) BSFixedString("Player Controls Actions Trigger");
            atexit(atexit_MovementHandlerAgentPlayerControlsActionTrigger_QClassAgentType_typeString);
        }
        autoRegisterMovementHandlerAgentPlayerControlsActionTrigger = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementHandlerAgentPlayerControlsActionTrigger));
        void* creator = &autoRegisterMovementHandlerAgentPlayerControlsActionTrigger;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementHandlerAgentPlayerControlsAction, creator);
        autoRegisterMovementHandlerAgentPlayerControlsActionTrigger = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentPlayerControlsActionTrigger));
        MovementAgent::RegisterSaveType(133, typeString_MovementHandlerAgentPlayerControlsAction);
    }
    return atexit(atexit_autoRegisterMovementHandlerAgentPlayerControlsActionTrigger);
}
