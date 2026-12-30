// Functions of game/ai/combat/CombatBehaviorFlight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1411566b0  game/ai/combat/CombatBehaviorStack.inl:138
struct CombatBehaviorPerchAttack
{
    void** vtable;
    long refCount;
};

struct CombatBehaviorStackEntry
{
    CombatBehaviorPerchAttack* first;
    CombatBehaviorPerchAttack* second;
};

class CombatBehaviorStack
{
public:
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    void Deallocate();
};

// src: PC_PDB_2019 0x1411566b0
void CombatBehaviorStack::Deallocate()
{
    uint32_t offset = uiSize - 0x20;
    CombatBehaviorStack* self = this;
    CombatBehaviorStackEntry* entry = (CombatBehaviorStackEntry*)(pBuffer + offset);

    CombatBehaviorPerchAttack* second = entry->second;
    if (second != 0 && _InterlockedDecrement(&second->refCount) == 0)
    {
        void** vtable = second->vtable;
        ((void (__stdcall *)(CombatBehaviorPerchAttack*))vtable[1])(second);
    }

    CombatBehaviorPerchAttack* first = entry->first;
    if (first != 0 && _InterlockedDecrement(&first->refCount) == 0)
    {
        void** vtable = first->vtable;
        ((void (__stdcall *)(CombatBehaviorPerchAttack*))vtable[1])(first);
    }

    self->uiSize += 0xffffffe0;
    char pad[8];
    pad[0] = 0;
}
