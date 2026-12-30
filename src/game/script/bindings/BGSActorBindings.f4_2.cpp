// Functions of game/script/bindings/BGSActorBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x14138a330  game/script/bindings/BGSActorBindings.cpp:1976
class BSExtraData;
class ExtraDataList;
class TESFaction;

BSExtraData* GetFactionChangesExtraData(const ExtraDataList* list);

// src: symbol (?GetUsesLeveledTemplate@TESActorBaseData@@QEBA_NI@Z)
class TESActorBaseData
{
public:
    bool GetUsesLeveledTemplate(unsigned int depth) const;

    bool IsFlag5() const { return (flags >> 5) & 1; }

    void* vtable;
    uint32_t flags;
};

struct TESNPC_GameScript_mem_Actor_RemoveFromAllFactions
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    TESActorBaseData actorData;
};

struct FactionSource_GameScript_mem_Actor_RemoveFromAllFactions
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
};

class GameScript_mem_Actor_RemoveFromAllFactions_
{
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(uint32_t flags);

    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    ExtraDataList* extraList;
};

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

// The block of a small array: a flag in the capacity says the items sit in the local buffer.
struct FactionSmallAllocator
{
    // The top bit of the capacity says the items sit in the local buffer.
    TESFaction** Items() { return ((capacity & 0x80000000) != 0) ? local : data; }
    bool IsLocal() const { return (int32_t)capacity < 0; }

    uint32_t capacity;
    union {
        TESFaction** data;
        TESFaction* local[128];
    };
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(FactionSmallAllocator* allocator);

struct FactionSmallArray
{
    FactionSmallArray()
    {
        // Capacity 0, items in the local buffer.
        allocator.capacity &= 0x80000000;
        allocator.capacity |= 0x80000000;
        BSTArrayBase_ctor(&base);
    }
    ~FactionSmallArray()
    {
        TESFaction** items = allocator.IsLocal() ? allocator.local : allocator.data;
        if (items) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    TESFaction** begin()
    {
        return base.size <= 0 ? 0 : allocator.Items();
    }
    TESFaction** end()
    {
        return base.size <= 0 ? 0 : allocator.Items() + base.size;
    }

    FactionSmallAllocator allocator;
    BSTArrayBase base;
};

TESNPC_GameScript_mem_Actor_RemoveFromAllFactions* Actor_GetNPC(GameScript_mem_Actor_RemoveFromAllFactions_* actor);
FactionSource_GameScript_mem_Actor_RemoveFromAllFactions* Actor_GetActorBase(GameScript_mem_Actor_RemoveFromAllFactions_* actor);
void FactionUtil_CopyFactionArray(FactionSmallArray* array, uint64_t* source);
void TESActorBaseData_SetFactionRank(TESActorBaseData* data, TESFaction* faction, int8_t rank);
void ExtraDataList_AddFactionChangesExtra(ExtraDataList* list);
void ExtraFactionChanges_ExpelFromAllFactions(BSExtraData* extra, FactionSource_GameScript_mem_Actor_RemoveFromAllFactions* source);
void Actor_UpdateCachedFactionData(GameScript_mem_Actor_RemoveFromAllFactions_* actor);

void GameScript_mem_Actor_RemoveFromAllFactions(void* apVM, void* auiStackID, GameScript_mem_Actor_RemoveFromAllFactions_* apSelf)
{
    apSelf->AddChange(0x80000000);
    TESNPC_GameScript_mem_Actor_RemoveFromAllFactions* npc = Actor_GetNPC(apSelf);
    if (npc && npc->actorData.IsFlag5() && !npc->actorData.GetUsesLeveledTemplate(0xffffffff)) {
        FactionSource_GameScript_mem_Actor_RemoveFromAllFactions* source = Actor_GetActorBase(apSelf);
        FactionSmallArray myfactionsA;
        FactionUtil_CopyFactionArray(&myfactionsA, &source->unkB8);
        TESFaction** it = myfactionsA.begin();
        TESFaction** end = myfactionsA.end();
        for (; it != end; ++it)
            TESActorBaseData_SetFactionRank(&npc->actorData, *it, -1);
    } else {
        BSExtraData* extra = GetFactionChangesExtraData(apSelf->extraList);
        if (!extra) {
            ExtraDataList_AddFactionChangesExtra(apSelf->extraList);
            extra = GetFactionChangesExtraData(apSelf->extraList);
        }
        ExtraFactionChanges_ExpelFromAllFactions(extra, Actor_GetActorBase(apSelf));
    }
    return Actor_UpdateCachedFactionData(apSelf);
}
