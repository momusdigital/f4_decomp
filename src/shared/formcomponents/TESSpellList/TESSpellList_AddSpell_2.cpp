#include <stddef.h>
class SpellItem;
class TESLevSpell;
class TESShout;
struct SpellMemory {
    void MemoryManager_Deallocate(void* block, bool aligned);
    void MemoryManager_UpdateInitState(unsigned* state);
};
extern SpellMemory MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
static SpellMemory& spellMemory() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}
void* AllocateDefaultAlignedBytes(size_t auiBytes);
void* operator new[](size_t auiBytes);
struct SpellData {
    SpellItem** spells;
    TESLevSpell** leveled;
    TESShout** shouts;
    unsigned count, leveledCount, shoutCount;
    SpellData() : spells(0), leveled(0), shouts(0), count(0), leveledCount(0), shoutCount(0) {}
    static void* operator new(size_t size) {
        return AllocateDefaultAlignedBytes(size);
    }
};
class TESSpellList {
public:
    void* vtable;
    SpellData* pSpellData;
    bool AddSpell(TESLevSpell* apSpellIn);
};
class TESActorBase {
public:
    char pad[0xe8];
    TESSpellList spellList;
};
class Actor {
public:
    TESActorBase* GetActorBase() const;
};
extern Actor* pPlayer_2;
static inline TESSpellList* GetPlayerSpellList() {
    TESActorBase* base = pPlayer_2->GetActorBase();
    return base ? &base->spellList : 0;
}

// src: PC_PDB_2019 0x1401674b0
bool TESSpellList::AddSpell(TESLevSpell* apSpellIn) {
    if (apSpellIn) {
        bool found = false;
        if (pSpellData) {
            for (unsigned i = 0; i < pSpellData->leveledCount; ++i) {
                if (pSpellData->leveled[i] == apSpellIn) {
                    found = true;
                    i = pSpellData->leveledCount;
                }
            }
        }
        if (found || this == GetPlayerSpellList())
            return false;
        if (!pSpellData)
            pSpellData = new SpellData();
        TESLevSpell** slots = new TESLevSpell*[pSpellData->leveledCount + 1];
        for (unsigned i = 0; i < pSpellData->leveledCount; ++i)
            slots[i] = pSpellData->leveled[i];
        slots[pSpellData->leveledCount] = apSpellIn;
        TESLevSpell** old = pSpellData->leveled;
        spellMemory().MemoryManager_Deallocate(old, false);
        pSpellData->leveled = slots;
        ++pSpellData->leveledCount;
        return true;
    }
    return false;
}
