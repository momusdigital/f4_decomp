#include "f4_common.h"
#include "MemoryManager.h"
#include "BaseFormComponent.h"

inline void* operator new[](size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

inline void operator delete[](void* memory)
{
    MemoryManager::Instance().Deallocate(memory, false);
}

class SpellItem;
class TESLevSpell;
class TESShout;


class TESSpellList : public BaseFormComponent
{
public:
    struct SpellData
    {
        SpellData() : pSpellsA(0), pLevSpellsA(0), pShoutsA(0), uiNumSpells(0), uiNumLevSpells(0), uiNumShouts(0) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }
        static void operator delete(void* memory)
        {
            MemoryManager::Instance().Deallocate(memory, false);
        }

        SpellItem** pSpellsA;
        TESLevSpell** pLevSpellsA;
        TESShout** pShoutsA;
        unsigned int uiNumSpells;
        unsigned int uiNumLevSpells;
        unsigned int uiNumShouts;
    };

    bool AddSpell(TESShout* apShoutIn);

    SpellData* pSpellData;
};

// src: PC_PDB_2019 0x140167660
bool TESSpellList::AddSpell(TESShout* apShoutIn)
{
    bool bAdded = false;
    if (apShoutIn)
    {
        bool found = false;
        if (pSpellData)
        {
            for (unsigned int i = 0; i < pSpellData->uiNumShouts; ++i)
            {
                if (apShoutIn == pSpellData->pShoutsA[i])
                {
                    found = true;
                    i = pSpellData->uiNumShouts;
                }
            }
        }
        if (!found)
        {
            if (!pSpellData)
                pSpellData = new SpellData;

            TESShout** pNewShouts = new TESShout*[pSpellData->uiNumShouts + 1];
            for (unsigned int i = 0; i < pSpellData->uiNumShouts; ++i)
                pNewShouts[i] = pSpellData->pShoutsA[i];
            pNewShouts[pSpellData->uiNumShouts] = apShoutIn;
            delete[] pSpellData->pShoutsA;
            pSpellData->pShoutsA = pNewShouts;
            ++pSpellData->uiNumShouts;
            bAdded = true;
        }
    }
    return bAdded;
}
