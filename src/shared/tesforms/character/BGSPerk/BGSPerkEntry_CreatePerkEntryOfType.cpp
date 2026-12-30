// BGSPerkEntry::CreatePerkEntryOfType  // src: PDB 1.10.155 0x14056f3c0
// Class names and vtables from the RTTI symbols in the listing.

#include "f4_common.h"
#include "types/BGSEntryPointFunctionData.h"
#include "types/BGSPerk.h"
#include "enums/PERK_ENTRY_TYPE.h"

extern int MemoryManager_Instance_uiinitFence;   // MemoryManager::FlagsMemoryManager
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(char* a_state, int* a_flags);
void* MemoryManager_Allocate(void* a_manager, unsigned __int64 a_size, unsigned int a_alignment, bool a_zero);

void* operator new(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, a_size, 0, false);
}

class BGSPerkEntry
{
public:
    BGSPerkEntry() : unk08(0) {}

    virtual void CheckConditionFilters() {}
    virtual void GetFunction() {}
    virtual void GetFunctionData() {}
    virtual void Unk_03() {}
    virtual void GetType() {}
    virtual void ClearData() {}
    virtual void InitItem() {}
    virtual void Load() {}
    virtual void SetConditionParams() {}
    virtual void Initialize(void* a_arg) {}
    virtual ~BGSPerkEntry() {}

    uint16_t unk08;  // 0x08
};

class TESQuest;
class BGSQuestPerkEntry : public BGSPerkEntry
{
public:
    BGSQuestPerkEntry() : unk18(0) { unk10 = 0; }

    TESQuest* unk10;     // 0x10
    uint16_t unk18;  // 0x18
};

class SpellItem;
class BGSAbilityPerkEntry : public BGSPerkEntry
{
public:
    BGSAbilityPerkEntry() { unk10 = 0; }

    SpellItem* unk10;  // 0x10
};

class TESCondition;
class BGSEntryPointPerkEntry : public BGSPerkEntry
{
public:
    BGSEntryPointPerkEntry() : unk18(0), pConditionsArray(0), pParent(0)
    {
        unk10 = 0;
        Data_cNumConditions = 0;
    }

    uint16_t unk10;  // 0x10
    uint8_t Data_cNumConditions;   // 0x12
    BGSEntryPointFunctionData* unk18;     // 0x18
    TESCondition* pConditionsArray;     // 0x20
    BGSPerk* pParent;     // 0x28
};

BGSPerkEntry* BGSPerkEntry_CreatePerkEntryOfType(uint32_t aePerkEntryType, BGSPerk* apParent)
{
    BGSPerkEntry* entry = 0;
    switch (aePerkEntryType)
    {
    case PERK_ENTRY_TYPE_QUEST:
        entry = new BGSQuestPerkEntry;
        break;
    case PERK_ENTRY_TYPE_ABILITY:
        entry = new BGSAbilityPerkEntry;
        break;
    case PERK_ENTRY_TYPE_ENTRY_POINT:
        entry = new BGSEntryPointPerkEntry;
        break;
    }
    if (entry)
        entry->Initialize(apParent);
    return entry;
}
