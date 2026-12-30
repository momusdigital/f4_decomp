// src: PC_PDB_2019 0x1402a6bf0
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "shared/BGSLocalizedString.h"


namespace BGSCharacterTint {
enum EntrySlot { eSlotNone = 0 };
namespace Template {
class Entry {
public:
    static Entry* Create(::BGSCharacterTint::EntrySlot slot, unsigned short id, ::TESForm* owner);
    uint8_t pad0[8];
    BGSLocalizedString Name;
    uint8_t pad1[0x16];
};

class Group {
public:
    Entry* AddEntry(::BGSCharacterTint::EntrySlot slot, unsigned short id, ::TESForm* owner, const char* name);
    uint8_t pad0[0x10];
    struct EntriesArray {
        void* data;
        uint32_t capacity;
        uint32_t size;
        BSTArrayBase base;
    } EntriesA;
};
}
}

extern const char str_empty[];

using namespace BGSCharacterTint;
BGSCharacterTint::Template::Entry* BGSCharacterTint::Template::Group::AddEntry(
    EntrySlot aeSlot, unsigned short ausID, TESForm* apOwner, const char* apName)
{
    Entry* e = Entry::Create(aeSlot, ausID, apOwner);
    if (e != nullptr) {
        EntriesArray* arr = &EntriesA;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)arr);
        uint32_t idx = arr->base.AddUninitialized(functor, arr->capacity, 8);
        if (idx != 0xFFFFFFFF) {
            Entry** dst = (Entry**)arr->data + idx;
            if (dst != nullptr) *dst = e;
        }
        if (apName != nullptr) e->Name.SetString(apName);
        else e->Name.SetString(str_empty);
    }
    return e;
}
