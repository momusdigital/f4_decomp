// Functions of bspathfinding/MovementStateFollowPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/MovementAgent.h"

// @f4 0x142b3f0c0  bspathfinding/MovementStateFollowPath.cpp:27
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



extern "C" {
extern uint32_t S4_MovementStateFollowPath;
extern BSFixedString typeString_MovementStateFollowPath;
extern void* autoRegisterMovementStateFollowPath;
extern const void* AutoRegisterFactory_vftable_MovementStateFollowPath;
extern const void* AutoRegisterMovementAgentCreator_MovementStateFollowPath_vftable;
void atexit_MovementStateFollowPath_QClassAgentType_typeString();
void atexit_autoRegisterMovementStateFollowPath();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementStateFollowPath>.
// src: PC_PDB_2019 0x142b3f0c0
int InitMovementStateFollowPathCreator() {
    {
        if ((S4_MovementStateFollowPath & 1) == 0) {
            S4_MovementStateFollowPath |= 1;
            new (&typeString_MovementStateFollowPath) BSFixedString("Path Following Movement State");
            atexit(atexit_MovementStateFollowPath_QClassAgentType_typeString);
        }
        autoRegisterMovementStateFollowPath = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementStateFollowPath));
        void* creator = &autoRegisterMovementStateFollowPath;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementStateFollowPath, creator);
        autoRegisterMovementStateFollowPath = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_MovementStateFollowPath_vftable));
        MovementAgent::RegisterSaveType(0, typeString_MovementStateFollowPath);
    }
    return atexit(atexit_autoRegisterMovementStateFollowPath);
}
