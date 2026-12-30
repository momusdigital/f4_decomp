#include "f4_common.h"
#include <new>
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/BSTScatterTable.h"
#include "shared/BSTFactoryManager.h"

class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}

class MovementAgent {
public:
    static void RegisterSaveType(uint8_t saveType, const BSFixedString& name);
};




extern "C" {
extern uint32_t S4_MovementPathManagerAgentLoadedAreaMonito;
extern BSFixedString typeString_MovementPathManagerAgentLoadedAreaMonito;
extern void* autoRegisterMovementPathManagerAgentLoadedAreaMonitor;
extern const void* AutoRegisterFactory_vftable_MovementPathManagerAgentLoadedAreaMonitor;
extern const void* AutoRegisterMovementAgentCreator_vftable_MovementPathManagerAgentLoadedAreaMonitor;
void atexit_MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType_typeString();
void atexit_autoRegisterMovementPathManagerAgentLoadedAreaMonitor();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementPathManagerAgentLoadedAreaMonitor>.
// src: PC_PDB_2019 0x142b3cf80
int InitMovementPathManagerAgentLoadedAreaMonitorCreator() {
    {
        if ((S4_MovementPathManagerAgentLoadedAreaMonito & 1) == 0) {
            S4_MovementPathManagerAgentLoadedAreaMonito |= 1;
            new (&typeString_MovementPathManagerAgentLoadedAreaMonito) BSFixedString("Loaded Area Monitor");
            atexit(atexit_MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType_typeString);
        }
        autoRegisterMovementPathManagerAgentLoadedAreaMonitor = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementPathManagerAgentLoadedAreaMonitor));
        void* creator = &autoRegisterMovementPathManagerAgentLoadedAreaMonitor;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementPathManagerAgentLoadedAreaMonito, creator);
        autoRegisterMovementPathManagerAgentLoadedAreaMonitor = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_vftable_MovementPathManagerAgentLoadedAreaMonitor));
        MovementAgent::RegisterSaveType(17, typeString_MovementPathManagerAgentLoadedAreaMonito);
    }
    return atexit(atexit_autoRegisterMovementPathManagerAgentLoadedAreaMonitor);
}
