// Functions of game/magic/DualValueModifierEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

class Actor;
class EffectItem;
class MagicItem;
// @f4 0x140c5cc80  game/magic/DualValueModifierEffect.cpp:71
// DualValueModifierEffect_Instantiate: 173 bytes.
// Allocates a 0xb8-byte object through the memory manager, constructs it with
// the three given arguments, and returns it.  The allocation runs under the
// engine's 0x5c memory context.

extern __declspec(thread) int etMemContextS;

extern MemoryManager MemoryManager_Instance_cbuffer;      // MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;           // MemoryManager::FlagsMemoryManager
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* flags);
extern void* DualValueModifierEffect_ctor(void* object, void* owner, void* value, void* extra);

// Allocation context scope: stores the previous tag and restores it on exit.
struct AllocationTagScope
{
    int previous;

    AllocationTagScope(int tag)
    {
        previous = etMemContextS;
        etMemContextS = tag;
    }

    ~AllocationTagScope()
    {
        etMemContextS = previous;
    }
};

void* DualValueModifierEffect_Instantiate(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    AllocationTagScope scope(0x5c);

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* memory = MemoryManager_Instance_cbuffer.Allocate(0xb8, 0, false);
    if (memory) {
        memory = DualValueModifierEffect_ctor(memory, apCaster, apSpell, apEffect);
    }

    return memory;
}
