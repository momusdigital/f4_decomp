// Functions of game/magic/CureEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "Actor.h"
#include "types/EffectItem.h"

// @f4 0x140c59080  game/magic/CureEffect.cpp:76
namespace ns_CureEffect_InstantiateCureDisease {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MagicItem;

class ActiveEffect
{
public:
    ActiveEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    virtual ~ActiveEffect();

    char pad08[0x98 - 8];
};

// src: RTTI (class name)
class CureEffect : public ActiveEffect
{
public:
    CureEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
        : ActiveEffect(apCaster, apSpell, apEffect), eSpellType(1), eArchetypeID(-1) {}
    virtual ~CureEffect();

    static ActiveEffect* InstantiateCureDisease(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);

    int eSpellType;                 // 0x98
    int eArchetypeID;               // 0x9c
};

// src: PC_PDB_2019 0x140c59080
ActiveEffect* CureEffect::InstantiateCureDisease(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ScopedMemoryContext scope(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0xa0, 0, false);
    return memory ? new (memory) CureEffect(apCaster, apSpell, apEffect) : 0;
}
}   // namespace ns_CureEffect_InstantiateCureDisease

// @f4 0x140c59160  game/magic/CureEffect.cpp:88
namespace ns_CureEffect_InstantiateCureParalysis {
// Creates the active effect that cures paralysis.

// The thread's current memory context (allocations are filed under it).
extern __declspec(thread) uint32_t etMemContextS;

// Files the thread's allocations under one memory context for the life of the object.  src: reasoned name
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) { previous = etMemContextS; etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = previous; }

    uint32_t previous;
};

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

class MagicItem;

// src: PC_PDB_2019 (class name)
class ActiveEffect {
public:
    // src: PC_PDB_2019 0x140c4e360
    ActiveEffect(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c4e550
    virtual ~ActiveEffect();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t HitEffectController_pEffect;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t spSourceNode_m_pObject;
    uint64_t pSpell;
    uint64_t pEffect;
    uint64_t pTarget;
    uint64_t pSource;
    uint64_t pHitEffects;
    uint64_t pDisplacementSpell;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

// src: PC_PDB_2019 (class name)
class CureEffect : public ActiveEffect {
public:
    CureEffect(Actor* target, MagicItem* item, EffectItem* effect, uint32_t cureType)
        : ActiveEffect(target, item, effect), eSpellType(0), cureType(cureType) {}

    // src: PC_PDB_2019 0x140c59080
    static ActiveEffect* InstantiateCureDisease(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c59160
    static ActiveEffect* InstantiateCureParalysis(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c59320
    static ActiveEffect* InstantiateCurePoison(Actor* target, MagicItem* item, EffectItem* effect);

    uint32_t eSpellType;
    uint32_t cureType;  // src: reasoned name
};

// src: PC_PDB_2019 0x140c59160
ActiveEffect* CureEffect::InstantiateCureParalysis(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ScopedMemoryContext context(0x5C);
    return new (MemoryManager::Instance().Allocate(sizeof(CureEffect), 0, false)) CureEffect(apCaster, apSpell, apEffect, 0x15);
}
}   // namespace ns_CureEffect_InstantiateCureParalysis

// @f4 0x140c59320  game/magic/CureEffect.cpp:112
namespace ns_CureEffect_InstantiateCurePoison {
// Creates the active effect that cures poison.

// The thread's current memory context (allocations are filed under it).
extern __declspec(thread) uint32_t etMemContextS;

// Files the thread's allocations under one memory context for the life of the object.  src: reasoned name
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) { previous = etMemContextS; etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = previous; }

    uint32_t previous;
};

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

class MagicItem;

// src: PC_PDB_2019 (class name)
class ActiveEffect {
public:
    // src: PC_PDB_2019 0x140c4e360
    ActiveEffect(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c4e550
    virtual ~ActiveEffect();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t HitEffectController_pEffect;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t spSourceNode_m_pObject;
    uint64_t pSpell;
    uint64_t pEffect;
    uint64_t pTarget;
    uint64_t pSource;
    uint64_t pHitEffects;
    uint64_t pDisplacementSpell;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
};

// src: PC_PDB_2019 (class name)
class CureEffect : public ActiveEffect {
public:
    CureEffect(Actor* target, MagicItem* item, EffectItem* effect, uint32_t value98, uint32_t cureType)
        : ActiveEffect(target, item, effect), eSpellType(value98), cureType(cureType) {}

    // src: PC_PDB_2019 0x140c59080
    static ActiveEffect* InstantiateCureDisease(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c59160
    static ActiveEffect* InstantiateCureParalysis(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c59320
    static ActiveEffect* InstantiateCurePoison(Actor* target, MagicItem* item, EffectItem* effect);

    uint32_t eSpellType;
    uint32_t cureType;  // src: reasoned name
};

// src: PC_PDB_2019 0x140c59320
ActiveEffect* CureEffect::InstantiateCurePoison(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ScopedMemoryContext context(0x5C);
    return new (MemoryManager::Instance().Allocate(sizeof(CureEffect), 0, false)) CureEffect(apCaster, apSpell, apEffect, 5, 0xFFFFFFFF);
}
}   // namespace ns_CureEffect_InstantiateCurePoison
