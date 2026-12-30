#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "TESForm.h"
#include "types/GROUP_REACTION.h"

// src: PC_PDB_2019 0x140165be0
// Shared/FormComponents/TESReactionForm.cpp




extern "C"
{
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitState);
    void* MemoryManager_Allocate(char* apBuffer, unsigned long long auiSize, unsigned int auiAlign, bool abUnknown);
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

inline void* operator new(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, auiSize, 0, false);
}

class MemoryContext
{
public:
    MemoryContext(unsigned int auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~MemoryContext() { etMemContextS = m_uiPrevious; }

private:
    unsigned int m_uiPrevious;
};

class TESReactionForm : public BaseFormComponent
{
public:
    void SetFightReaction(TESForm* apForm, int aiFightReaction);

    BSSimpleList<GROUP_REACTION*> m_reactionList;   // 0x08
    unsigned char m_cGroupFormType;                 // 0x18
};

// Allocates one list node holding the new reaction, or returns null.
__forceinline BSSimpleList<GROUP_REACTION*>* NewReactionNode(GROUP_REACTION* apReaction)
{
    BSSimpleList<GROUP_REACTION*>* pNew = new BSSimpleList<GROUP_REACTION*>;
    if (pNew)
    {
        pNew->m_item = apReaction;
        pNew->m_pkNext = 0;
    }
    else
    {
        return 0;
    }
    return pNew;
}

void TESReactionForm::SetFightReaction(TESForm* apForm, int aiFightReaction)
{
    MemoryContext context(98);

    if (!apForm)
        return;

    BSSimpleList<GROUP_REACTION*>* pNode = &m_reactionList;
    while (pNode)
    {
        GROUP_REACTION* pReaction = pNode->m_item;
        if (!pReaction)
            break;
        if (pReaction->pForm == apForm)
        {
            pReaction->iFightReaction = aiFightReaction;
            return;
        }
        pNode = pNode->m_pkNext;
    }

    if (!aiFightReaction)
        return;

    GROUP_REACTION* pNewReaction = new GROUP_REACTION;
    pNewReaction->pForm = apForm;
    pNewReaction->iReaction = 0;
    pNewReaction->iFightReaction = aiFightReaction;

    BSSimpleList<GROUP_REACTION*>* pTail = &m_reactionList;
    while (pTail->m_pkNext)
        pTail = pTail->m_pkNext;

    if (pTail->m_item)
        pTail->m_pkNext = NewReactionNode(pNewReaction);
    else
        pTail->m_item = pNewReaction;
}
