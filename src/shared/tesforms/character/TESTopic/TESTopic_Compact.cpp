#include "f4_common.h"
#include "BaseFormComponent.h"
#include "TESFileContainer.h"
#include "TESForm.h"
#include "shared/BGSLocalizedString.h"
#include "types/TESFullName.h"
#include "types/BGSDialogueBranch.h"
#include "types/TESTopicInfo.h"
#include "types/DIALOGUE_DATA.h"

extern char MemoryManager_Instance_cbuffer[]; // cbuffer
extern unsigned MemoryManager_Instance_uiinitFence; // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t, unsigned, bool);
    void Deallocate(void*, bool);
protected:
    static void UpdateInitState(char*, unsigned*);
};

inline void* operator new[](size_t size)
{
    return MemoryManager::GetSingleton().Allocate(size, 0, false);
}

inline void operator delete[](void* ptr)
{
    MemoryManager::GetSingleton().Deallocate(ptr, false);
}

class TESFileArray;

class BSStringPool { public: class Entry; };
class BSFixedStringCS { BSStringPool::Entry* pData; };

class TESQuest;
class BGSKeyword;

class TESTopic : public TESForm, public TESFullName
{
    class InfoTree;
    DIALOGUE_DATA m_Data;
    unsigned m_uiPriorityAndJournalIndex;
    BGSDialogueBranch* pOwnerBranch;
    TESQuest* pOwnerQuest;
    BGSKeyword* pSubtypeKeyword;
    TESTopicInfo** pTopicInfosA;
    InfoTree* pInfoTree;
    unsigned uiNumTopicInfos;
    unsigned uiTopicInfoAllocSize;

    void Compact(bool abForceReallocate);
};

// src: PC_PDB_2019 0x14061bf50
void TESTopic::Compact(bool abForceReallocate)
{
    const unsigned invalidIndex = ~0u;
    unsigned firstFree = invalidIndex;
    unsigned count = 0;
    for (unsigned i = 0; i < uiNumTopicInfos && firstFree == invalidIndex; ++i)
    {
        if (!pTopicInfosA[i])
            firstFree = i;
        else
            ++count;
    }
    if (firstFree != invalidIndex)
    {
        for (unsigned i = firstFree + 1; i < uiNumTopicInfos; ++i)
        {
            TESTopicInfo* info = pTopicInfosA[i];
            if (info)
            {
                pTopicInfosA[firstFree++] = info;
                ++count;
            }
        }
        uiNumTopicInfos = count;
        abForceReallocate |= count <= uiTopicInfoAllocSize / 2;
    }
    if (abForceReallocate && count < uiTopicInfoAllocSize)
    {
        uiTopicInfoAllocSize = count;
        TESTopicInfo** infos = 0;
        if (count)
        {
            infos = new TESTopicInfo*[count];
            for (unsigned i = 0; i < count; ++i)
                infos[i] = pTopicInfosA[i];
        }
        delete[] pTopicInfosA;
        pTopicInfosA = infos;
    }
}
