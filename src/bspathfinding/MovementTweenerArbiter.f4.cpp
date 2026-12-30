// Functions of bspathfinding/MovementTweenerArbiter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "Setting.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/MovementArbiter.h"

// @f4 0x142b3a100  bspathfinding/MovementTweenerArbiter.cpp:73
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



struct BSTScatterTable {
    uint8_t pad[0x318];
    void* entries;
};

struct BSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
extern uint32_t S4_MovementTweenerArbiter;
extern BSFixedString typeString_MovementTweenerArbiter;
extern void* autoRegisterMovementTweenerArbiter;
extern const void* AutoRegisterFactory_vftable_MovementTweenerArbiter;
extern const void* AutoRegisterMovementArbiterCreator_MovementTweenerArbiter_vftable;
void atexit_MovementTweenerArbiter_QClassArbiterType_typeString();
void atexit_autoRegisterMovementTweenerArbiter();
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

// Dynamic initializer for AutoRegisterMovementArbiterCreator<MovementTweenerArbiter>.
// src: PC_PDB_2019 0x142b3a100
int InitMovementTweenerArbiterCreator() {
    {
        if ((S4_MovementTweenerArbiter & 1) == 0) {
            S4_MovementTweenerArbiter |= 1;
            new (&typeString_MovementTweenerArbiter) BSFixedString("Tweener Arbiter");
            atexit(atexit_MovementTweenerArbiter_QClassArbiterType_typeString);
        }
        autoRegisterMovementTweenerArbiter = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementTweenerArbiter));
        void* creator = &autoRegisterMovementTweenerArbiter;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementArbiter();
        InsertEntry(&mgr.table, typeString_MovementTweenerArbiter, creator);
        autoRegisterMovementTweenerArbiter = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementArbiterCreator_MovementTweenerArbiter_vftable));
        MovementArbiter::RegisterSaveType(4, typeString_MovementTweenerArbiter);
    }
    return atexit(atexit_autoRegisterMovementTweenerArbiter);
}
