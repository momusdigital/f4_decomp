// Functions of bspathfinding/MovementHandlerAgentDirectionPassThrough in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "Setting.h"
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/MovementAgent.h"

// @f4 0x142b3e580  bspathfinding/MovementHandlerAgentDirectionPassThrough.cpp:17
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



extern "C" {
extern uint32_t S4_MovementHandlerAgentDirectionPassThrough;
extern BSFixedString typeString_MovementHandlerAgentDirectionPassThrough;
extern void* autoRegisterMovementHandlerAgentDirectionPassThrough;
extern const void* AutoRegisterFactory_vftable_MovementHandlerAgentDirectionPassThrough;
extern const void* AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentDirectionPassThrough;
void atexit_MovementHandlerAgentDirectionPassThrough_QClassAgentType_typeString();
void atexit_autoRegisterMovementHandlerAgentDirectionPassThrough();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectionPassThrough>.
// src: PC_PDB_2019 0x142b3e580
int InitMovementHandlerAgentDirectionPassThroughCreator() {
    {
        if ((S4_MovementHandlerAgentDirectionPassThrough & 1) == 0) {
            S4_MovementHandlerAgentDirectionPassThrough |= 1;
            new (&typeString_MovementHandlerAgentDirectionPassThrough) BSFixedString("Direction Pass Through");
            atexit(atexit_MovementHandlerAgentDirectionPassThrough_QClassAgentType_typeString);
        }
        autoRegisterMovementHandlerAgentDirectionPassThrough = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementHandlerAgentDirectionPassThrough));
        void* creator = &autoRegisterMovementHandlerAgentDirectionPassThrough;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementHandlerAgentDirectionPassThrough, creator);
        autoRegisterMovementHandlerAgentDirectionPassThrough = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentDirectionPassThrough));
        MovementAgent::RegisterSaveType(5, typeString_MovementHandlerAgentDirectionPassThrough);
    }
    return atexit(atexit_autoRegisterMovementHandlerAgentDirectionPassThrough);
}
