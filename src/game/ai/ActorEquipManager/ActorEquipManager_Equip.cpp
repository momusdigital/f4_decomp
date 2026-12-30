#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include "Actor.h"
#include "AIProcess.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BGSEquipIndex.h"
#include "types/TBO_InstanceData.h"
#include "types/EquippedItemData.h"

class TESBoundObject;



// src: PDB 1.10.155 (class template over the kit's allocator and base: the constructor, the destructor, begin, end,
// the subscript, Add and Clear); the scrap-heap form, the kit's primary template has no members
template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    uint32_t Add(const T& arItem);

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            // Q14: the element count read once into a local
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (class template and the base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};


// src: PDB 1.10.155 (class, the members, the copy constructor and the destructor)
class BGSObjectInstance
{
public:
    struct InstanceDataPointer
    {
        ~InstanceDataPointer()
        {
            TBO_InstanceData* pObject = pPtr;
            if (pObject && pObject->DecRef() == 0)
                delete pObject;
        }

        TBO_InstanceData* pPtr;   // 0x0
    };

    BGSObjectInstance(const BGSObjectInstance& arObject);

    TESForm* pObject;   // 0x0
    InstanceDataPointer spInstanceData;   // 0x8
};

// src: PDB 1.10.155 (class template and the base)
template <class TObject>
class BGSObjectInstanceT : public BGSObjectInstance
{
};


// src: PDB 1.10.155 (class, the base and the members)
class BGSEquipSlot : public TESForm
{
public:
    bool UseAllParents() const { return (uiFlags >> 2) & 1; }

    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> ParentSlotsA;   // 0x20
    unsigned int uiFlags;   // 0x38
};


// src: PDB 1.10.155 (class and the members)
class EquippedItem
{
public:
    BGSObjectInstance item;   // 0x0
    const BGSEquipSlot* pEquipSlot;   // 0x10
    BGSEquipIndex equipIndex;   // 0x18
    NiPointer<EquippedItemData> spData;   // 0x20
};

// src: PDB 1.10.155 (class, the base, the virtual GetEquipSlot and the static cast helper)
class BGSEquipType : public BaseFormComponent
{
public:
    virtual const BGSEquipSlot* GetEquipSlot(const TBO_InstanceData* apInstanceData) const;

    static BGSEquipType* GetFormAsEquipType(TESForm* apForm);
};

// src: PDB 1.10.155 (class, the base and the flags member at its offset)
class TESRace : public TESForm
{
public:
    bool IsNoEquip() const { return (uiRaceFlags >> 19) & 1; }

    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058,
        unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098,
        unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8,
        unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118,
        unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158,
        unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198,
        unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0;
    unsigned int uiRaceFlags;   // 0x1d8
};

// src: PDB 1.10.155 (class, the base, the one-hand item members and the array at its offset)
class PlayerCharacter : public Actor
{
public:
    void ClearLastOneHandItems();
    void AddLastOneHandItem(const EquippedItem& arItem);

    uint64_t unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8, unk4c0, unk4c8,
        unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8, unk500, unk508,
        unk510, unk518, unk520, unk528, unk530, unk538, unk540, unk548,
        unk550, unk558, unk560, unk568, unk570, unk578, unk580, unk588,
        unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8, unk5c0, unk5c8,
        unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8, unk600, unk608,
        unk610, unk618, unk620, unk628, unk630, unk638, unk640, unk648,
        unk650, unk658, unk660, unk668, unk670, unk678, unk680, unk688,
        unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8, unk6c0, unk6c8,
        unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8, unk700, unk708,
        unk710, unk718, unk720, unk728, unk730, unk738, unk740, unk748,
        unk750, unk758, unk760, unk768, unk770, unk778, unk780, unk788,
        unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8, unk7c0, unk7c8,
        unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8, unk800, unk808,
        unk810, unk818, unk820, unk828, unk830, unk838, unk840, unk848,
        unk850, unk858, unk860, unk868, unk870, unk878, unk880, unk888,
        unk890, unk898, unk8a0, unk8a8, unk8b0, unk8b8, unk8c0, unk8c8,
        unk8d0, unk8d8, unk8e0, unk8e8, unk8f0, unk8f8, unk900, unk908,
        unk910, unk918, unk920, unk928, unk930, unk938, unk940, unk948,
        unk950, unk958, unk960, unk968, unk970, unk978, unk980, unk988,
        unk990, unk998, unk9a0, unk9a8, unk9b0, unk9b8, unk9c0, unk9c8,
        unk9d0, unk9d8, unk9e0, unk9e8, unk9f0, unk9f8, unka00, unka08,
        unka10, unka18, unka20, unka28, unka30, unka38, unka40, unka48,
        unka50, unka58, unka60, unka68, unka70, unka78, unka80, unka88,
        unka90, unka98, unkaa0, unkaa8, unkab0, unkab8, unkac0, unkac8,
        unkad0, unkad8, unkae0, unkae8, unkaf0, unkaf8, unkb00, unkb08,
        unkb10, unkb18, unkb20, unkb28, unkb30, unkb38, unkb40, unkb48,
        unkb50, unkb58, unkb60, unkb68, unkb70, unkb78, unkb80, unkb88,
        unkb90, unkb98, unkba0, unkba8, unkbb0, unkbb8, unkbc0, unkbc8,
        unkbd0, unkbd8, unkbe0, unkbe8, unkbf0, unkbf8, unkc00, unkc08,
        unkc10, unkc18, unkc20, unkc28, unkc30, unkc38, unkc40, unkc48,
        unkc50, unkc58, unkc60, unkc68, unkc70, unkc78, unkc80, unkc88,
        unkc90;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> LastOneHandItemsA;   // 0xc98
};

// src: PDB 1.10.155 (struct and the members)
struct ObjectEquipParams
{
    unsigned int uiStackID;   // 0x0
    unsigned int uiNumber;   // 0x4
    const BGSEquipSlot* pEquipSlot;   // 0x8
    const BGSEquipSlot* pSlotBeingReplaced;   // 0x10
    bool bQueueEquip;   // 0x18
    bool bForceEquip;   // 0x19
    bool bPlayEquipSounds;   // 0x1a
    bool bApplyNow;   // 0x1b
    bool bLocked;   // 0x1c
    bool bExtraWasDeleted;   // 0x1d
};

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apMessage, const char* apSound, bool abShowImmediately, bool abForce);
}

// Q14: the closures of the two lambdas BGSEquipSlot::ForEachBaseSlot is instantiated with
struct BaseSlotFilter
{
};

struct CrippledSlotCheck
{
    bool* pbcrippled;
    Actor** ppEquipper;
};

void BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510(const BGSEquipSlot* apSlot, const BaseSlotFilter& arFilter, const CrippledSlotCheck& arCheck);   // BGSEquipSlot::ForEachBaseSlot
bool TESObjectREFR_CanUnequipObject(const TESObjectREFR* apRef, const BGSObjectInstance& arObject, const BGSEquipSlot* apSlot);   // TESObjectREFR::CanUnequipObject
BGSEquipIndex* TESObjectREFR_GetEquipIndex(const TESObjectREFR* apRef, BGSEquipIndex* apResult, const BGSEquipSlot* apSlot);   // TESObjectREFR::GetEquipIndex
bool Actor_IsAttacking(const Actor* apActor, BGSEquipIndex aEquipIndex);   // Actor::IsAttacking
void Actor_InterruptAttack(Actor* apActor);   // Actor::InterruptAttack
void Actor_HandleItemEquip(Actor* apActor, bool abOneHand);   // Actor::HandleItemEquip
void Actor_ResetDamagePerSecond(Actor* apActor, Actor* apAttacker);   // Actor::ResetDamagePerSecond
void AIProcess_GetItemsInSlot(const AIProcess* apProcess, const BGSEquipSlot* apSlot, BSScrapArray<EquippedItem>& arItems);   // AIProcess::GetItemsInSlot
void AIProcess_SetEquippedItem(AIProcess* apProcess, Actor* apActor, const BGSObjectInstance& arObject, const BGSEquipSlot* apSlot);   // AIProcess::SetEquippedItem
const EquippedItem& PlayerCharacter_GetLastOneHandItem(const PlayerCharacter* apPlayer, uint32_t auiIndex);   // PlayerCharacter::GetLastOneHandItem

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;   // TESObjectREFR::pPlayerRefr
extern NiPointer<PlayerCharacter> pPlayer;
extern const char* sCantEquipAttackCondition_uValue_str;
extern const char* sCantUnequipGeneric_uValue_str;
static __declspec(thread) const BGSEquipSlot* pSlotCurrentlyBeingReplaced = 0;

// Q14: the instance data of an equip item, an inline helper taking the item by value
inline const TBO_InstanceData* GetEquipInstanceData(BGSObjectInstanceT<TESBoundObject> aItem)
{
    return aItem.spInstanceData.pPtr;
}

// Q14: the closure of the lambda that checks each item to unequip (it captures the result and the equipper)
struct CanUnequipItemCheck
{
    bool& rballowEquip;
    Actor*& rpEquipper;

    bool operator()(EquippedItem& arItem) const
    {
        rballowEquip = rballowEquip && TESObjectREFR_CanUnequipObject(rpEquipper, arItem.item, arItem.pEquipSlot);
        return rballowEquip;
    }
};

class ActorEquipManager
{
public:
    bool UnequipSlot(Actor* apActor, const BGSEquipSlot* apSlot, bool abQueueEquip, bool abForceEquip);

protected:
    template <class TItem, class TParams>
    bool Equip(Actor* apEquipper, TItem apEquipItem, TParams& arParams);
    template <class TItem, class TParams>
    void DoEquip(Actor* apEquipper, TItem apEquipItem, TParams& arParams) const;
    void RestoreLastOneHandItem(Actor* apActor, const BGSObjectInstance& arObject, const BGSEquipSlot* apSlot);
};

// src: PC_PDB_2019 0x140e1eb50
template <>
bool ActorEquipManager::Equip<BGSObjectInstanceT<TESBoundObject>, ObjectEquipParams>(Actor* apEquipper, BGSObjectInstanceT<TESBoundObject> apEquipItem, ObjectEquipParams& arParams)
{
    bool ballowEquip = true;
    BGSEquipType* pEquipType = BGSEquipType::GetFormAsEquipType(apEquipItem.pObject);
    const BGSEquipSlot* pEquipSlot = pEquipType ? pEquipType->GetEquipSlot(GetEquipInstanceData(apEquipItem)) : 0;
    AIProcess* pProcess = apEquipper->pCurrentProcess;

    if (pEquipSlot)
    {
        if (!apEquipper->pRace->IsNoEquip())
        {
            if (arParams.pEquipSlot)
            {
                pEquipSlot = arParams.pEquipSlot;
            }
            else
            {
                arParams.pEquipSlot = pEquipSlot;
            }

            bool bcrippled = false;
            CrippledSlotCheck check = { &bcrippled, &apEquipper };
            BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510(pEquipSlot, BaseSlotFilter(), check);
            if (bcrippled)
            {
                ballowEquip = false;
                if (apEquipper == TESObjectREFR_pPlayerRefr)
                {
                    SendHUDMessage::ShowHUDMessage(sCantEquipAttackCondition_uValue_str, 0, true, true);
                }
            }
        }

        if (ballowEquip && pEquipSlot && pProcess && !arParams.bForceEquip)
        {
            BSScrapArray<EquippedItem> itemsToUnequipA;
            AIProcess_GetItemsInSlot(pProcess, pEquipSlot, itemsToUnequipA);
            CanUnequipItemCheck checkItem = { ballowEquip, apEquipper };
            for (EquippedItem& rItem : itemsToUnequipA)
            {
                if (!checkItem(rItem))
                {
                    if (apEquipper == TESObjectREFR_pPlayerRefr)
                    {
                        SendHUDMessage::ShowHUDMessage(sCantUnequipGeneric_uValue_str, 0, true, true);
                    }
                    break;
                }
            }
        }
    }

    if (ballowEquip)
    {
        BGSEquipIndex equipIndex;
        TESObjectREFR_GetEquipIndex(apEquipper, &equipIndex, pEquipSlot);
        if (!arParams.bQueueEquip && Actor_IsAttacking(apEquipper, equipIndex))
        {
            const ENUM_FORM_ID eFormType = static_cast<ENUM_FORM_ID>(apEquipItem.pObject->cFormType);
            switch (eFormType)
            {
            case 0x19:
            case 0x1a:
            case 0x2b:
            case 0x2c:
                Actor_InterruptAttack(apEquipper);
                break;
            }
        }

        BSScrapArray<EquippedItem> restoreItemArray;
        if (pEquipSlot && pProcess)
        {
            BSScrapArray<EquippedItem> prevItemArray;
            if (apEquipper == TESObjectREFR_pPlayerRefr && pEquipSlot->UseAllParents() && pEquipSlot->ParentSlotsA.size > 1)
            {
                AIProcess_GetItemsInSlot(apEquipper->pCurrentProcess, pEquipSlot, prevItemArray);
            }

            pSlotCurrentlyBeingReplaced = pEquipSlot;
            UnequipSlot(apEquipper, pEquipSlot, arParams.bQueueEquip, arParams.bForceEquip);
            if (!arParams.bQueueEquip)
            {
                AIProcess_SetEquippedItem(pProcess, apEquipper, apEquipItem, pEquipSlot);
                if (apEquipper == TESObjectREFR_pPlayerRefr && pEquipSlot->UseAllParents())
                {
                    if (pEquipSlot->ParentSlotsA.size > 1)
                    {
                        pPlayer->ClearLastOneHandItems();
                        for (EquippedItem& rItem : prevItemArray)
                        {
                            pPlayer->AddLastOneHandItem(rItem);
                        }
                    }
                    else
                    {
                        for (uint32_t i = 0; i < pPlayer->LastOneHandItemsA.size; ++i)
                        {
                            const EquippedItem& rItem = PlayerCharacter_GetLastOneHandItem(pPlayer, i);
                            if (rItem.pEquipSlot != pEquipSlot)
                            {
                                restoreItemArray.Add(rItem);
                            }
                        }
                        pPlayer->ClearLastOneHandItems();
                    }
                }
            }
        }

        DoEquip(apEquipper, apEquipItem, arParams);

        pSlotCurrentlyBeingReplaced = 0;
        if (!arParams.bQueueEquip)
        {
            if (pEquipSlot)
            {
                if (pEquipSlot->UseAllParents())
                {
                    Actor_HandleItemEquip(apEquipper, true);
                }
                for (uint32_t i = 0; i < restoreItemArray.size; ++i)
                {
                    RestoreLastOneHandItem(apEquipper, restoreItemArray[i].item, restoreItemArray[i].pEquipSlot);
                }
            }
            Actor_ResetDamagePerSecond(apEquipper, 0);
        }
    }

    return ballowEquip;
}

