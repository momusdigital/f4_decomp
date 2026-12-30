#define BSSIMPLELIST_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AIProcess.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>
#include <type_traits>
#include "Actor.h"
#include "types/HighProcessData.h"

// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

class SpellItem;
typedef BSSimpleList<SpellItem*> SpellList;

// src: PC_PDB_2019 0x14031eb20
class TESLevSpell {
public:
    SpellList* GetLeveledSpells(Actor* actor);
};

// src: modding community (actor base spell-list storage)
struct SpellData {
    SpellItem** pSpellsA;
    TESLevSpell** pLevSpellsA;
    class TESShout** pShoutsA;
    unsigned int uiNumSpells;
    unsigned int uiNumLevSpells;
};

class TESActorBase {
public:
    // src: PC_PDB_2019 TESActorBase: TESSpellList is at 0xe8, and its pSpellData is at +8.
    std::aligned_storage<0xf0, 8>::type precedingComponents;
    SpellData* pSpellData;

    TESLevSpell* GetLeveledSpell(size_t index) const
    {
        return pSpellData && static_cast<unsigned int>(index) < pSpellData->uiNumLevSpells
                   ? pSpellData->pLevSpellsA[index]
                   : 0;
    }
};


// src: modding community (spell type values)
enum SpellType {
    Disease = 1,
    Ability = 4
};

class SpellItem : public TESForm {
public:
    virtual void UnresolvedSlot74();
    virtual void UnresolvedSlot75();
    virtual void UnresolvedSlot76();
    virtual void UnresolvedSlot77();
    virtual void UnresolvedSlot78();
    virtual void UnresolvedSlot79();
    virtual void UnresolvedSlot80();
    virtual void UnresolvedSlot81();
    virtual void UnresolvedSlot82();
    virtual void UnresolvedSlot83();
    virtual void UnresolvedSlot84();
    virtual void UnresolvedSlot85();
    virtual void UnresolvedSlot86();
    virtual void UnresolvedSlot87();
    virtual void UnresolvedSlot88();
    virtual void UnresolvedSlot89();
    virtual void UnresolvedSlot90();
    virtual void UnresolvedSlot91();
    virtual void UnresolvedSlot92();
    virtual void UnresolvedSlot93();
    virtual void UnresolvedSlot94();
    virtual void UnresolvedSlot95();
    virtual void UnresolvedSlot96();
    virtual void UnresolvedSlot97();
    virtual void UnresolvedSlot98();
    virtual void UnresolvedSlot99();
    virtual void UnresolvedSlot100();
    virtual void UnresolvedSlot101();
    virtual void UnresolvedSlot102();
    virtual SpellType GetSpellType() const; // src: modding community
};

TESActorBase* Actor_GetActorBase(const Actor* actor);
void BSSimpleList_SpellItem_dtor(SpellList* list);

// src: PC_PDB_2019 0x140e44500 (AIProcess::GetLeveledSpells)
SpellList*AIProcess::GetLeveledSpells(Actor* apActor, bool abIncludeDiseases)
{
    if (!pHigh || !apActor || !Actor_GetActorBase(apActor))
        return 0;

    if (!pHigh->pLeveledSpellList) {
        for (size_t index = 0;
             TESLevSpell* leveled = Actor_GetActorBase(apActor)->GetLeveledSpell(index);
             index = static_cast<unsigned int>(index + 1)) {
            SpellList* node = leveled->GetLeveledSpells(apActor);
            SpellList* spells = node;
            if (spells) {
                do {
                    if (!node->m_pkNext && !node->m_item)
                        break;

                    SpellItem* spell = node->m_item;
                    if (spell && spell->GetSpellType() != Ability &&
                        (spell->GetSpellType() != Disease || abIncludeDiseases)) {
                        if (!pHigh->pLeveledSpellList) {
                            pHigh->pLeveledSpellList = new SpellList(nullptr);
                        }

                        pHigh->pLeveledSpellList->AddHead(spell, nullptr, nullptr);
                    }
                    node = node->m_pkNext;
                } while (node);

                while (spells->m_pkNext) {
                    SpellList* following = spells->m_pkNext->m_pkNext;
                    spells->m_pkNext->m_pkNext = 0;
                    SpellList* discard = spells->m_pkNext;
                    if (discard) {
                        BSSimpleList_SpellItem_dtor(discard);
                        MemoryManager::Instance().Deallocate(discard, false);
                    }
                    spells->m_pkNext = following;
                }
                spells->m_item = 0;
                BSSimpleList_SpellItem_dtor(spells);
                MemoryManager::Instance().Deallocate(spells, false);
            }
        }
    }
    return pHigh->pLeveledSpellList;
}


