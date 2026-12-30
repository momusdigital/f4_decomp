// Functions of bspathfinding/MovementTweenerAgentFixedDelta in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "Setting.h"
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "types/MovementAgent.h"

// @f4 0x142b3a380  bspathfinding/MovementTweenerAgentFixedDelta.cpp:41
class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}



extern "C" {
extern uint32_t S4_MovementTweenerAgentFixedDelta;
extern BSFixedString typeString_MovementTweenerAgentFixedDelta;
extern void* autoRegisterMovementTweenerAgentFixedDelta;
extern const void* AutoRegisterFactory_vftable_MovementTweenerAgentFixedDelta;
extern const void* AutoRegisterMovementAgentCreator_MovementTweenerAgentFixedDelta_vftable;
void atexit_MovementTweenerAgentFixedDelta_QClassAgentType_typeString();
void atexit_autoRegisterMovementTweenerAgentFixedDelta();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementTweenerAgentFixedDelta>.
// src: PC_PDB_2019 0x142b3a380
int InitMovementTweenerAgentFixedDeltaCreator() {
    {
        if ((S4_MovementTweenerAgentFixedDelta & 1) == 0) {
            S4_MovementTweenerAgentFixedDelta |= 1;
            new (&typeString_MovementTweenerAgentFixedDelta) BSFixedString("Fixed Delta");
            atexit(atexit_MovementTweenerAgentFixedDelta_QClassAgentType_typeString);
        }
        autoRegisterMovementTweenerAgentFixedDelta = const_cast<void*>(static_cast<const void*>(&AutoRegisterFactory_vftable_MovementTweenerAgentFixedDelta));
        void* creator = &autoRegisterMovementTweenerAgentFixedDelta;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_MovementAgent();
        InsertEntry(&mgr.table, typeString_MovementTweenerAgentFixedDelta, creator);
        autoRegisterMovementTweenerAgentFixedDelta = const_cast<void*>(static_cast<const void*>(&AutoRegisterMovementAgentCreator_MovementTweenerAgentFixedDelta_vftable));
        MovementAgent::RegisterSaveType(19, typeString_MovementTweenerAgentFixedDelta);
    }
    return atexit(atexit_autoRegisterMovementTweenerAgentFixedDelta);
}

// @f4 0x142c02670
// src: PC_PDB_2019 0x142b3a500: fTweenerAnimDurationOffsetS. One definition, two functions: its dynamic initializer 0x142b3a500 and its atexit
// destructor 0x142c02670.
SettingT<INISettingCollection> fTweenerAnimDurationOffsetS("fTweenerAnimDurationOffset:Pathfinding", 0.1f);
