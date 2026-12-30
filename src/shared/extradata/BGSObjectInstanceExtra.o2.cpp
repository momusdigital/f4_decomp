// Functions of shared/extradata/BGSObjectInstanceExtra in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "types/BGSKeyword.h"

// @f4 0x14003e510  shared/extradata/BGSObjectInstanceExtra.cpp:771
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* apAllocator) throw();   // BSScrapArrayAllocator::Deallocate; Q14: nothrow

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { if (this->data) { BSScrapArrayAllocator_Deallocate(this); size = 0; } }
    T& operator[](uint32_t i) { return ((T*)this->data)[i]; }
    uint32_t GetIndex(const T& aItem) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (((T*)this->data)[i] == aItem)
                uiIndex = i;
        }
        return uiIndex;
    }
    void Remove(uint32_t auiIndex, uint32_t auiCount);
};

enum KeywordType { KT_NONE = 0, KT_COMPONENT_TECH_LEVEL = 1, KT_ATTACH_POINT = 2 };
BGSKeyword* BGSKeyword_GetTypedKeywordByIndex(KeywordType aeType, uint16_t ausIndex);   // BGSKeyword::GetTypedKeywordByIndex
TESForm* TESForm_GetFormByNumericID(uint32_t auiFormID);                       // TESForm::GetFormByNumericID

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

namespace BSCRC32 { void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t auiSeed); }

namespace BGSMod { namespace Attachment {
class Mod : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint16_t usAttachPoint;   // c0
};
} }

class BGSAttachParentArray
{
public:
    bool GetParentGroup(BGSKeyword* apKeyword, BSScrapArray<BGSKeyword*>& arGroup) const throw();   // Q14: nothrow
};

template <class T, class A, class U>
bool RemoveFirstEqual(BSTArray<T, A>& arArray, const U& arItem) throw();   // Q14: nothrow

class BGSObjectInstanceExtra
{
public:
    uint32_t RemoveMod(const BGSMod::Attachment::Mod* apMod, uint8_t aucIndex);
    struct Data
    {
        uint32_t uiFormID;   // 00
        uint8_t ucIndex;     // 04
    };
};

struct ParentEntry
{
    BGSKeyword* pKey;                 // 00
    BGSAttachParentArray* pValue;     // 08
    ParentEntry* pNext;               // 10
};

struct ParentMap
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;   // 0c
    uint32_t uiFree;       // 10
    uint32_t uiGrow;       // 14
    ParentEntry* pSentinel;   // 18
    uint64_t unk20;
    ParentEntry* pEntries;    // 28

    bool GetValue(BGSKeyword* const& arKey, BGSAttachParentArray*& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, (uint64_t)arKey, 0);
        ParentEntry* pFound = 0;
        if (pEntries)
        {
            ParentEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->pKey == arKey) { pFound = pEntry; break; }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->pValue;
        return bFound;
    }
};

namespace BSContainer { enum ForEachResult { STOP = 0, CONTINUE = 1 }; }

struct RemoveLambda
{
    BSTArray<const BGSKeyword*, BSScrapArrayAllocator>* pKeywords;   // 00
    BGSObjectInstanceExtra* pThis;    // 08
    uint32_t* pRemoved;               // 10
    bool* pDone;                      // 18
    ParentMap* pParents;              // 20

    BSContainer::ForEachResult BGSObjectInstanceExtra_lambda_77bb5691_operator_call(const BGSObjectInstanceExtra::Data& arData) const;
};

// src: PC_PDB_2019 0x14003e510
BSContainer::ForEachResult RemoveLambda::BGSObjectInstanceExtra_lambda_77bb5691_operator_call(const BGSObjectInstanceExtra::Data& arData) const
{
    TESForm* pForm = TESForm_GetFormByNumericID(arData.uiFormID);
    if (pForm && pForm->cFormType == 0x90 && !(bool)((pForm->iFormFlags >> 7) & 1))
    {
        BGSMod::Attachment::Mod* pMod = (BGSMod::Attachment::Mod*)pForm;
        BGSKeyword* pKeyword = BGSKeyword_GetTypedKeywordByIndex(KT_ATTACH_POINT, pMod->usAttachPoint);
        if (pKeyword)
        {
            uint32_t uiIndex = pKeywords->GetIndex(pKeyword);
            if (uiIndex != 0xFFFFFFFF)
            {
                pKeywords->Remove(uiIndex, 1);
                BGSAttachParentArray* pParent;
                if (pParents->GetValue(pKeyword, pParent) && pParent)
                {
                    BSScrapArray<BGSKeyword*> groupA;
                    if (pParent->GetParentGroup(pKeyword, groupA))
                    {
                        for (uint32_t i = 0; i < groupA.size; ++i)
                            RemoveFirstEqual(*pKeywords, groupA[i]);
                    }
                }
            }
            else
            {
                pThis->RemoveMod(pMod, arData.ucIndex);
                ++*pRemoved;
                *pDone = true;
            }
        }
    }
    return *pDone ? BSContainer::STOP : BSContainer::CONTINUE;
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
