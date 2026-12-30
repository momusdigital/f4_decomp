// Functions of bspathfinding/MovementStateTweener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "Setting.h"
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/MovementAgent.h"

// @f4 0x142b3ef00  bspathfinding/MovementStateTweener.cpp:26
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



extern "C" {
extern uint32_t S4_MovementStateTweener;
extern BSFixedString typeString_MovementStateTweener;
extern void* autoRegisterMovementStateTweener;
extern const void* AutoRegisterFactory_vftable_MovementStateTweener;
extern const void* AutoRegisterMovementAgentCreator_MovementStateTweener_vftable;
void atexit_MovementStateTweener_QClassAgentType_typeString();
void atexit_autoRegisterMovementStateTweener();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementStateTweener>.
// src: PC_PDB_2019 0x142b3ef00
int InitMovementStateTweenerCreator() {
    {
        if ((S4_MovementStateTweener & 1) == 0) {
            S4_MovementStateTweener |= 1;
            new (&typeString_MovementStateTweener) BSFixedString("Untweened Movement State");
            atexit(atexit_MovementStateTweener_QClassAgentType_typeString);
        }
        autoRegisterMovementStateTweener = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementStateTweener));
        void* creator = &autoRegisterMovementStateTweener;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementStateTweener, creator);
        autoRegisterMovementStateTweener = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_MovementStateTweener_vftable));
        MovementAgent::RegisterSaveType(1, typeString_MovementStateTweener);
    }
    return atexit(atexit_autoRegisterMovementStateTweener);
}
