// src: PC_PDB_2019 0x140e110f0 Actor::FindASpellToUse
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include "Actor.h"
#include "AIProcess.h"
#include <new>
#include "NiAVObject.h"
#include "types/TESWaterForm.h"
#include "types/BGSSoundDescriptorForm.h"
#include "NiPointer.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSStringT.h"
#include "types/TESObject.h"
#include "types/TESShout.h"

// src: PC_PDB_2019 PACKAGE_OBJECT_TYPE, MagicSystem and MEM_CONTEXT
enum PACKAGE_OBJECT_TYPE {
    POTYPE_SPELL = 21,
    POTYPE_SPELL_RANGED = 22,
    POTYPE_SPELL_TOUCH = 23,
    POTYPE_SPELL_SELF = 24
};

namespace MagicSystem {
    enum SpellType { DISEASE = 1, ABILITY = 4 };
    enum CastingType { CONSTANT_EFFECT, FIRE_AND_FORGET, CONCENTRATION };
    enum Delivery { SELF, TOUCH, AIMED, TARGET_ACTOR, TARGET_LOCATION };
    enum CannotCastReason {
        NOCAST_OK, NOCAST_MAGICKA, NOCAST_POWERUSED, NOCAST_RANGEDUNDERWATER,
        NOCAST_MULTIPLECAST, NOCAST_ITEM_CHARGE, NOCAST_CASTWHILESHOUTING,
        NOCAST_SHOUTWHILECASTING, NOCAST_SHOUTWHILERECOVERING, NOCAST_CUSTOMREASON_START = 100
    };
}

enum MEM_CONTEXT { MC_GAME_EFFECTS = 0x5c };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PC_PDB_2019 AutoMemContext, scope entry 0x1400078e0 and leave 0x140007bd0
class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT memContext) : iOldMemContext(etMemContextS)
    {
        etMemContextS = memContext;
    }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

class BGSVoiceType;
enum COMMAND_REFUSAL_TYPE : int;


class TESBoundObject : public TESObject {
public:
    virtual TBO_InstanceData* CreateInstanceData(const TBO_InstanceData*) const;
    virtual const TBO_InstanceData* GetBaseInstanceData() const;
    virtual bool GetAttachedMarkersVisible(NiAVObject*) const;
    virtual void SetAttachedMarkersVisible(NiAVObject*, bool);
    virtual bool QSupportsCountPerInstance() const;
    virtual void SetObjectVoiceType(BGSVoiceType*);
    virtual BGSVoiceType* GetObjectVoiceType() const;
    virtual BGSSoundDescriptorForm* GetSoundForTag(const BSFixedString&) const;
    virtual void Clone3D(TESObjectREFR*, NiPointer<NiAVObject>&);
    virtual bool ReplaceModel(const char*);
    virtual bool GetActivateText(TESObjectREFR*, BSStringT<char, -1, DynamicMemoryManagementPol>&);
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor*, bool, TESObjectREFR*, float) const;
    virtual void HandleRemoveItemFromContainer(TESObjectREFR*);
    virtual void OnRemove3D(NiAVObject*);
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();

private:
    uint8_t boundObjectData[0x68 - 0x20];
};

// src: PC_PDB_2019 SpellItem::GetSpellType 0x14007e850 and GetDelivery 0x14007d150
// Primary table 0x142c512e8, slots 103 and 107.
class MagicItem : public TESBoundObject {
public:
    virtual MagicSystem::SpellType GetSpellType() const;
    virtual void SetCastingType(MagicSystem::CastingType);
    virtual MagicSystem::CastingType GetCastingType() const;
    virtual void SetDelivery(MagicSystem::Delivery);
    virtual MagicSystem::Delivery GetDelivery() const;
};

class SpellItem : public MagicItem {
public:
    virtual MagicSystem::SpellType GetSpellType() const;
    virtual MagicSystem::Delivery GetDelivery() const;
};

class TESLevSpell;

// src: PC_PDB_2019 TESSpellList and TESSpellList::SpellData
class TESSpellList : public BaseFormComponent {
    struct SpellData {
        SpellItem** pSpellsA;
        TESLevSpell** pLevSpellsA;
        TESShout** pShoutsA;
        unsigned int uiNumSpells;
        unsigned int uiNumLevSpells;
        unsigned int uiNumShouts;
    };
    SpellData* pSpellData;

public:
    // @f4-second-body 0x140e1aee0
    unsigned int QSpellCount() const { return pSpellData ? pSpellData->uiNumSpells : 0; }

    // src: PC_PDB_2019 GetSpellItem, inlined at 0x140e111c8 and 0x140e11337
    SpellItem* GetSpellItem(unsigned int index) const
    {
        return pSpellData && index < pSpellData->uiNumSpells ? pSpellData->pSpellsA[index] : 0;
    }
};

// src: PC_PDB_2019 TESSpellList subobjects at 0xe8 and 0x48, respectively.
class TESActorBase : public TESBoundObject {
    uint8_t actorBaseDataAndContainer[0xe8 - 0x68];
public:
    TESSpellList spells;
};

class TESRace : public TESForm {
    uint8_t fullNameAndDescription[0x48 - 0x20];
public:
    TESSpellList spells;
};

// src: PC_PDB_2019 BSScrapArray<SpellItem*> and its BSTArray base
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    // @f4-second-body 0x140168740
    explicit BSScrapArray(unsigned int auiReserveSize)
    {
        this->InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiReserveSize, sizeof(T));
    }

    // @f4-second-body 0x140168a90
    ~BSScrapArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }

    // @f4-second-body 0x140168cc0
    unsigned int Add(const T& aValue)
    {
        unsigned int index = this->AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                                                    this->QAllocSize(), sizeof(T));
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->QBuffer()) + index) T(aValue);
        return index;
    }

    T& operator[](unsigned int index) { return static_cast<T*>(this->QBuffer())[index]; }
};

namespace {
    // src: PC_PDB_2019 0x140e168a0 SpellAddable
    // @f4-second-body 0x140e168a0
    inline bool SpellAddable(SpellItem* apItem, PACKAGE_OBJECT_TYPE aeSpellType)
    {
        return aeSpellType == POTYPE_SPELL ||
               (aeSpellType == POTYPE_SPELL_RANGED && apItem->GetDelivery() == MagicSystem::AIMED) ||
               (aeSpellType == POTYPE_SPELL_SELF && apItem->GetDelivery() == MagicSystem::SELF) ||
               (aeSpellType == POTYPE_SPELL_TOUCH && apItem->GetDelivery() == MagicSystem::TOUCH);
    }
}

// src: PC_PDB_2019 0x140e136c0 Actor::CheckCast, primary table 0x142d3f3b8
struct ActorSpellVTable {
    void* preceding[282];
    bool (*CheckCast)(Actor*, MagicItem*, bool, MagicSystem::CannotCastReason*);
};

// src: PC_PDB_2019 Actor::GetActorBase, AIProcess::GetLeveledSpells and SetCurrentPackageSpell
TESActorBase* Actor_GetActorBase(const Actor* actor);
BSSimpleList<SpellItem*>* AIProcess_GetLeveledSpells(AIProcess* process, Actor* apActor, bool abIncludeDiseases);
void AIProcess_SetCurrentPackageSpell(AIProcess* process, MagicItem* apSpell);

namespace BSRandom {
    unsigned int UnsignedInt(unsigned int aMin, unsigned int aMax);  // src: PC_PDB_2019 0x141b12d20
}

// src: PC_PDB_2019 0x140e110f0 Actor::FindASpellToUse
void FindASpellToUse(Actor* actor, PACKAGE_OBJECT_TYPE aeSpellType, bool abDualCast,
                     MagicSystem::CannotCastReason* apReason)
{
    AutoMemContext context(MC_GAME_EFFECTS);
    BSScrapArray<SpellItem*> collectedA(32);
    MagicSystem::CannotCastReason ereason = MagicSystem::NOCAST_OK;
    // Cast failures are ranked by unsigned reason code across all three lists.
    unsigned int bestReason = MagicSystem::NOCAST_ITEM_CHARGE;
    const ActorSpellVTable* const& methods = *reinterpret_cast<const ActorSpellVTable* const*>(actor);

    const unsigned int baseCount = Actor_GetActorBase(actor)->spells.QSpellCount();
    for (unsigned int i = 0; i < baseCount; ++i) {
        SpellItem* spell = Actor_GetActorBase(actor)->spells.GetSpellItem(i);
        if (spell && spell->GetSpellType() != MagicSystem::ABILITY &&
            spell->GetSpellType() != MagicSystem::DISEASE && SpellAddable(spell, aeSpellType) &&
            methods->CheckCast(actor, spell, abDualCast, &ereason)) {
            collectedA.Add(spell);
        }
        if (static_cast<unsigned int>(ereason) < bestReason)
            bestReason = ereason;
    }

    if (actor->pRace) {
        const unsigned int raceCount = actor->pRace->spells.QSpellCount();
        for (unsigned int i = 0; i < raceCount; ++i) {
            SpellItem* spell = actor->pRace->spells.GetSpellItem(i);
            if (spell && spell->GetSpellType() != MagicSystem::ABILITY &&
                spell->GetSpellType() != MagicSystem::DISEASE && SpellAddable(spell, aeSpellType) &&
                methods->CheckCast(actor, spell, abDualCast, &ereason)) {
                collectedA.Add(spell);
            }
            if (static_cast<unsigned int>(ereason) < bestReason)
                bestReason = ereason;
        }
    }

    // src: PC_PDB_2019 0x140e1a3d0 BSSimpleList<SpellItem*>::IsEmpty
    for (BSSimpleList<SpellItem*>* node = AIProcess_GetLeveledSpells(actor->pCurrentProcess, actor, false);
         node && (node->m_pkNext || node->m_item); node = node->m_pkNext) {
        SpellItem* spell = node->m_item;
        if (spell && SpellAddable(spell, aeSpellType) &&
            methods->CheckCast(actor, spell, abDualCast, &ereason)) {
            collectedA.Add(spell);
        }
        if (static_cast<unsigned int>(ereason) < bestReason)
            bestReason = ereason;
    }

    if (apReason)
        *apReason = static_cast<MagicSystem::CannotCastReason>(bestReason);
    if (collectedA.size) {
        unsigned int index = BSRandom::UnsignedInt(0, collectedA.size);
        AIProcess_SetCurrentPackageSpell(actor->pCurrentProcess, collectedA[index]);
    }
}
