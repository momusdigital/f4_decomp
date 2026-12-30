#include <new>
#include <stddef.h>
class SpellItem;
class TESLevSpell;
class TESShout;
struct SpellMemory {
    void* MemoryManager_Allocate(size_t size, unsigned alignment, bool aligned);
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
struct SpellData {
    SpellItem** spells;
    TESLevSpell** leveled;
    TESShout** shouts;
    unsigned count, leveledCount, shoutCount;
    SpellData() : spells(0), leveled(0), shouts(0), count(0), leveledCount(0), shoutCount(0) {}
    static void* operator new(size_t size) {
        return spellMemory().MemoryManager_Allocate(size, 0, false);
    }
};
enum SpellAllocation { spellArray };
inline void* operator new[](size_t size, SpellAllocation) {
    return spellMemory().MemoryManager_Allocate(size, 0, false);
}
struct TESSpellList {
    void* vtable;
    SpellData* data;
    bool AddSpell(SpellItem* spell);
};
bool TESSpellList::AddSpell(SpellItem* apSpellIn) {
    if (apSpellIn) {
        bool found = false;
        if (data) {
            for (unsigned i = 0; i < data->count; ++i) {
                if (data->spells[i] == apSpellIn) {
                    found = true;
                    i = data->count;
                }
            }
        }
        if (found)
            return false;
        bool append = true;
        if (!data)
            data = new SpellData();
        else if (data->spells) {
            for (unsigned i = 0; i < data->count; ++i) {
                if (!data->spells[i]) {
                    data->spells[i] = apSpellIn;
                    i = data->count;
                    append = false;
                }
            }
        }
        if (append) {
            SpellItem** slots = new (spellArray) SpellItem*[data->count + 1];
            if (data->spells) {
                for (unsigned i = 0; i < data->count; ++i)
                    slots[i] = data->spells[i];
            }
            slots[data->count] = apSpellIn;
            SpellItem** old = data->spells;
            spellMemory().MemoryManager_Deallocate(old, false);
            data->spells = slots;
            ++data->count;
        }
        return true;
    }
    return false;
}
