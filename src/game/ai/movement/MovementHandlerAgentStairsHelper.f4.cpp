// Functions of game/ai/movement/MovementHandlerAgentStairsHelper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "Setting.h"
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/MovementAgent.h"

// @f4 0x142aaf3f0  game/ai/movement/MovementHandlerAgentStairsHelper.cpp:31
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



extern "C" {
extern uint32_t S2_MovementHandlerAgentStairsHelper;
extern BSFixedString typeString_MovementHandlerAgentStairsHelper;
extern void* autoRegisterMovementHandlerAgentStairsHelper;
extern const void* AutoRegisterFactory_vftable_MovementHandlerAgentStairsHelper;
extern const void* AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentStairsHelper;
void atexit_MovementHandlerAgentStairsHelper_QClassAgentType_typeString();
void atexit_autoRegisterMovementHandlerAgentStairsHelper();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>.
// src: PC_PDB_2019 0x142aaf3f0
int InitMovementHandlerAgentStairsHelperCreator() {
    {
        if ((S2_MovementHandlerAgentStairsHelper & 1) == 0) {
            S2_MovementHandlerAgentStairsHelper |= 1;
            new (&typeString_MovementHandlerAgentStairsHelper) BSFixedString("Stairs Helper");
            atexit(atexit_MovementHandlerAgentStairsHelper_QClassAgentType_typeString);
        }
        autoRegisterMovementHandlerAgentStairsHelper = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementHandlerAgentStairsHelper));
        void* creator = &autoRegisterMovementHandlerAgentStairsHelper;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementHandlerAgentStairsHelper, creator);
        autoRegisterMovementHandlerAgentStairsHelper = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentStairsHelper));
        MovementAgent::RegisterSaveType(135, typeString_MovementHandlerAgentStairsHelper);
    }
    return atexit(atexit_autoRegisterMovementHandlerAgentStairsHelper);
}

// @f4 0x142be5460
// src: PC_PDB_2019 0x142aaf550: fMinStairSpeedSC. One definition, two functions: its dynamic initializer 0x142aaf550 and its atexit
// destructor 0x142be5460.
SettingT<INISettingCollection> fMinStairSpeedSC("fMinStairSpeed:Pathfinding", 80.0f);
