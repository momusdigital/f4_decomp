// Functions of bspathfinding/MovementHandlerAgentStandard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/MovementAgent.h"

// @f4 0x142b3f6c0  bspathfinding/MovementHandlerAgentStandard.cpp:58
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



extern "C" {
extern uint32_t S7_MovementHandlerAgentStandard;
extern BSFixedString typeString_MovementHandlerAgentStandard;
extern void* autoRegisterMovementHandlerAgentStandard;
extern const void* AutoRegisterFactory_vftable_MovementHandlerAgentStandard;
extern const void* AutoRegisterMovementAgentCreator_MovementHandlerAgentStandard_vftable;
void atexit_MovementHandlerAgentStandard_QClassAgentType_typeString();
void atexit_autoRegisterMovementHandlerAgentStandard();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentStandard>.
// src: PC_PDB_2019 0x142b3f6c0
int InitMovementHandlerAgentStandardCreator() {
    {
        if ((S7_MovementHandlerAgentStandard & 1) == 0) {
            S7_MovementHandlerAgentStandard |= 1;
            new (&typeString_MovementHandlerAgentStandard) BSFixedString("Standard Handler Agent");
            atexit(atexit_MovementHandlerAgentStandard_QClassAgentType_typeString);
        }
        autoRegisterMovementHandlerAgentStandard = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementHandlerAgentStandard));
        void* creator = &autoRegisterMovementHandlerAgentStandard;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementHandlerAgentStandard, creator);
        autoRegisterMovementHandlerAgentStandard = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_MovementHandlerAgentStandard_vftable));
        MovementAgent::RegisterSaveType(22, typeString_MovementHandlerAgentStandard);
    }
    return atexit(atexit_autoRegisterMovementHandlerAgentStandard);
}
