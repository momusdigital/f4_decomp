#include <new>
#include <stddef.h>
#include "BaseFormComponent.h"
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
inline SpellMemory& spellMemory() {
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

class TESSpellList : public BaseFormComponent {
public:
    SpellData* data;
    void CopyComponent(BaseFormComponent* source);
};
extern void TESSpellList_FreeSpellList(TESSpellList*);
extern void operator_delete_array(void*);
extern void* operator_new_array(size_t);
enum FormAllocation { formArray };
inline void* operator new[](size_t bytes, FormAllocation) {
    return operator_new_array(bytes);
}
// src: TESSpellList RTTI and the component copy virtual.
void TESSpellList::CopyComponent(BaseFormComponent* apCopyFC) {
    TESSpellList* from = dynamic_cast<TESSpellList*>(apCopyFC);
    if (from) {
        if (from->data) {
            if (!data)
                data = new SpellData();
            if (from->data->count != data->count) {
                operator_delete_array(data->spells);
                data->spells = 0;
            }
            if (from->data->count) {
                if (from->data->count != data->count) {
                    data->spells = new (formArray) SpellItem*[from->data->count];
                    data->count = from->data->count;
                }
                for (unsigned i = 0; i < from->data->count; ++i)
                    data->spells[i] = from->data->spells[i];
            } else {
                data->count = 0;
            }
            if (from->data->leveledCount != data->leveledCount) {
                void* old = data->leveled;
                spellMemory().MemoryManager_Deallocate(old, false);
                data->leveled = 0;
            }
            if (from->data->leveledCount) {
                if (from->data->leveledCount != data->leveledCount) {
                    data->leveled = new (spellArray) TESLevSpell*[from->data->leveledCount];
                    data->leveledCount = from->data->leveledCount;
                }
                for (unsigned i = 0; i < from->data->leveledCount; ++i)
                    data->leveled[i] = from->data->leveled[i];
            } else {
                data->leveledCount = 0;
            }
            if (from->data->shoutCount != data->shoutCount) {
                void* old = data->shouts;
                spellMemory().MemoryManager_Deallocate(old, false);
                data->shouts = 0;
            }
            if (from->data->shoutCount) {
                if (from->data->shoutCount != data->shoutCount) {
                    data->shouts = new (spellArray) TESShout*[from->data->shoutCount];
                    data->shoutCount = from->data->shoutCount;
                }
                for (unsigned i = 0; i < from->data->shoutCount; ++i)
                    data->shouts[i] = from->data->shouts[i];
            } else {
                data->shoutCount = 0;
            }
        } else {
            TESSpellList_FreeSpellList(this);
        }
    }
}
