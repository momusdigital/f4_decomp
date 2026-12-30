// Functions of bspathfinding/MovementTweenerAgentTargetPosAndVel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/MovementAgent.h"

// @f4 0x142b3f280  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:48
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



extern "C" {
extern uint32_t S4_MovementTweenerAgentTargetPosAndVel;
extern BSFixedString typeString_MovementTweenerAgentTargetPosAndVel;
extern void* autoRegisterMovementTweenerAgentTargetPosAndVel;
extern const void* AutoRegisterFactory_vftable_MovementTweenerAgentTargetPosAndVel;
extern const void* AutoRegisterMovementAgentCreator_vftable_MovementTweenerAgentTargetPosAndVel;
void atexit_MovementTweenerAgentTargetPosAndVel_QClassAgentType_typeString();
void atexit_autoRegisterMovementTweenerAgentTargetPosAndVel();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementTweenerAgentTargetPosAndVel>.
// src: PC_PDB_2019 0x142b3f280
int InitMovementTweenerAgentTargetPosAndVelCreator() {
    {
        if ((S4_MovementTweenerAgentTargetPosAndVel & 1) == 0) {
            S4_MovementTweenerAgentTargetPosAndVel |= 1;
            new (&typeString_MovementTweenerAgentTargetPosAndVel) BSFixedString("Target Pos and Vel");
            atexit(atexit_MovementTweenerAgentTargetPosAndVel_QClassAgentType_typeString);
        }
        autoRegisterMovementTweenerAgentTargetPosAndVel = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementTweenerAgentTargetPosAndVel));
        void* creator = &autoRegisterMovementTweenerAgentTargetPosAndVel;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementTweenerAgentTargetPosAndVel, creator);
        autoRegisterMovementTweenerAgentTargetPosAndVel = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_MovementTweenerAgentTargetPosAndVel));
        MovementAgent::RegisterSaveType(20, typeString_MovementTweenerAgentTargetPosAndVel);
    }
    return atexit(atexit_autoRegisterMovementTweenerAgentTargetPosAndVel);
}
