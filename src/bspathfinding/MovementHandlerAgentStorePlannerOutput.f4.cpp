// Functions of bspathfinding/MovementHandlerAgentStorePlannerOutput in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/MovementAgent.h"

// @f4 0x142b3f4c0  bspathfinding/MovementHandlerAgentStorePlannerOutput.cpp:20
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



extern "C" {
extern uint32_t S4_MovementHandlerAgentStorePlannerOutput;
extern BSFixedString typeString_MovementHandlerAgentStorePlannerOutput;
extern void* autoRegisterMovementHandlerAgentStorePlannerOutput;
extern const void* AutoRegisterFactory_vftable_MovementHandlerAgentStorePlannerOutput;
extern const void* AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentStorePlannerOutput;
void atexit_MovementHandlerAgentStorePlannerOutput_QClassAgentType_typeString();
void atexit_autoRegisterMovementHandlerAgentStorePlannerOutput();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentStorePlannerOutput>.
// src: PC_PDB_2019 0x142b3f4c0
int InitMovementHandlerAgentStorePlannerOutputCreator() {
    {
        if ((S4_MovementHandlerAgentStorePlannerOutput & 1) == 0) {
            S4_MovementHandlerAgentStorePlannerOutput |= 1;
            new (&typeString_MovementHandlerAgentStorePlannerOutput) BSFixedString("Store Planner Output");
            atexit(atexit_MovementHandlerAgentStorePlannerOutput_QClassAgentType_typeString);
        }
        autoRegisterMovementHandlerAgentStorePlannerOutput = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementHandlerAgentStorePlannerOutput));
        void* creator = &autoRegisterMovementHandlerAgentStorePlannerOutput;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementHandlerAgentStorePlannerOutput, creator);
        autoRegisterMovementHandlerAgentStorePlannerOutput = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentStorePlannerOutput));
        MovementAgent::RegisterSaveType(21, typeString_MovementHandlerAgentStorePlannerOutput);
    }
    return atexit(atexit_autoRegisterMovementHandlerAgentStorePlannerOutput);
}
