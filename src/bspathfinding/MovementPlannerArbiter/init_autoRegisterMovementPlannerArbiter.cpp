#include "f4_common.h"
#include <new>
#include "shared/NoOpPreviousValueFunctor.h"

class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}

class MovementArbiter {
public:
    static void RegisterSaveType(uint8_t saveType, const BSFixedString& name);
};


struct BSTScatterTable {
    uint8_t pad[0x318];
    void* entries;
};

struct BSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
extern uint32_t S4_MovementPlannerArbiter;
extern BSFixedString typeString_MovementPlannerArbiter;
extern void* autoRegisterMovementPlannerArbiter;
extern const void* AutoRegisterFactory_vftable_MovementPlannerArbiter;
extern const void* AutoRegisterMovementArbiterCreator_MovementPlannerArbiter_vftable;
void atexit_MovementPlannerArbiter_QClassArbiterType_typeString();
void atexit_autoRegisterMovementPlannerArbiter();
int atexit(void (*func)(void));
BSTFactoryManager& BSTSingletonImplicit_QInstance_MovementArbiter();
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash_MovementArbiter(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerArbiter(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash_MovementArbiter(table);
    }
}

// Dynamic initializer for AutoRegisterMovementArbiterCreator<MovementPlannerArbiter>.
// src: PC_PDB_2019 0x142b3cc10
int InitMovementPlannerArbiterCreator() {
    {
        if ((S4_MovementPlannerArbiter & 1) == 0) {
            S4_MovementPlannerArbiter |= 1;
            new (&typeString_MovementPlannerArbiter) BSFixedString("Planner Arbiter");
            atexit(atexit_MovementPlannerArbiter_QClassArbiterType_typeString);
        }
        autoRegisterMovementPlannerArbiter = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementPlannerArbiter));
        void* creator = &autoRegisterMovementPlannerArbiter;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementArbiter();
        InsertEntry(&mgr.table, typeString_MovementPlannerArbiter, creator);
        autoRegisterMovementPlannerArbiter = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementArbiterCreator_MovementPlannerArbiter_vftable));
        MovementArbiter::RegisterSaveType(2, typeString_MovementPlannerArbiter);
    }
    return atexit(atexit_autoRegisterMovementPlannerArbiter);
}
