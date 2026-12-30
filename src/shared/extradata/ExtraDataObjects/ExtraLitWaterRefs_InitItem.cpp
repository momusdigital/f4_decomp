#include "f4_common.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include "Setting.h"

#include <typeinfo>
#include "BSExtraData.h"
extern "C" void* __cdecl __RTDynamicCast(void* inptr, long VfDelta, void* SrcType, void* TargetType, int isReference) throw();
class TESFile;

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager::Instance cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager::Instance uiinitFence
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence) throw();                              // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* apManager, uint64_t auiSize, uint32_t auiAlign, bool abAligned) throw();   // MemoryManager::Allocate
void MemoryManager_Deallocate(void* apManager, void* apMemory, bool abAligned) throw();                        // MemoryManager::Deallocate

__forceinline void* GetMemoryManager() throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}
class ExtraDataList;

class TESObjectREFR : public TESForm
{
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t data_pObjectReference;
    uint64_t unke8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    ExtraDataList* pExtraList;   // 100
};

class ExtraDataList
{
public:
    void SetWaterLightRef(TESObjectREFR* apRef, bool abAdd) throw();
};

TESFile* TESForm_GetFile(TESForm* apForm, int aiIndex) throw();              // TESForm::GetFile
void TESForm_AddCompileIndex(unsigned int& arFormID, TESFile* apFile) throw();       // TESForm::AddCompileIndex
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID) throw();                    // TESForm::GetFormByNumericID
bool TESObjectREFR_GetRefPersists(TESObjectREFR* apRef) throw();                          // TESObjectREFR::GetPersistFlagValue
void BSSimpleList_TESObjectREFR_RemoveAll(BSSimpleList<TESObjectREFR*>* apList, void (*apfn)(BSSimpleList<TESObjectREFR*>*, void*), void* apData) throw();   // BSSimpleList::RemoveAll

template <class T>
__forceinline void ListAddHead(BSSimpleList<T>* apList, const T& aItem)
{
    if (apList->m_item)
    {
        void* pMem = MemoryManager_Allocate(GetMemoryManager(), sizeof(BSSimpleList<T>), 0, false);
        BSSimpleList<T>* pNode;
        if (pMem)
        {
            pNode = (BSSimpleList<T>*)pMem;
            pNode->m_item = apList->m_item;
            pNode->m_pkNext = 0;
        }
        else
            pNode = 0;
        pNode->m_pkNext = apList->m_pkNext;
        apList->m_pkNext = pNode;
        apList->m_item = aItem;
    }
    else
        apList->m_item = aItem;
}

template <class T>
__forceinline void ListRemoveAll(BSSimpleList<T>* apList)
{
    while (apList->m_pkNext)
    {
        BSSimpleList<T>* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = 0;
        BSSimpleList<T>* pNode = apList->m_pkNext;
        if (pNode)
        {
            BSSimpleList_TESObjectREFR_RemoveAll(pNode, 0, 0);
            MemoryManager_Deallocate(GetMemoryManager(), pNode, false);
        }
        apList->m_pkNext = pNext;
    }
    apList->m_item = 0;
}

struct RefrList : public BSSimpleList<TESObjectREFR*>
{
    __forceinline RefrList() throw() { m_item = 0; m_pkNext = 0; }
    __forceinline ~RefrList() throw() { ListRemoveAll(this); }
};

struct ScopedMemoryContext
{
    __forceinline ScopedMemoryContext(uint32_t auiContext) throw() : uiOld(etMemContextS) { etMemContextS = auiContext; }
    __forceinline ~ScopedMemoryContext() throw() { etMemContextS = uiOld; }
    uint32_t uiOld;
};

class ExtraLitWaterRefs
{
public:
    virtual ~ExtraLitWaterRefs();
    void InitItem(TESForm* apOwner);

    BSExtraData* pNext;                                 // 08
    uint8_t ucType;                              // 10
    BSSimpleList<TESObjectREFR*> RefList;        // 18
};

// src: PC_PDB_2019 0x1400bbcf0
void ExtraLitWaterRefs::InitItem(TESForm* apOwner)
{
    ScopedMemoryContext kContext(0x5e);
    BSSimpleList<TESObjectREFR*>* pIter = &RefList;
    RefrList newlist;

    for (; pIter; pIter = pIter->m_pkNext)
    {
        if (!pIter->m_pkNext && !pIter->m_item)
            break;
        unsigned int tempint = (unsigned int)(uintptr_t)pIter->m_item;
        TESForm_AddCompileIndex(tempint, TESForm_GetFile(apOwner, -1));
        TESObjectREFR* pRef = (TESObjectREFR*)__RTDynamicCast(TESForm_GetFormByNumericID(tempint), 0, (void*)&typeid(TESForm), (void*)&typeid(TESObjectREFR), 0);
        if (pRef && TESObjectREFR_GetRefPersists(pRef))
        {
            pRef->pExtraList->SetWaterLightRef((TESObjectREFR*)apOwner, true);
            ListAddHead(&newlist, pRef);
        }
    }

    ListRemoveAll(&RefList);
    for (pIter = &newlist; pIter && pIter->m_item; pIter = pIter->m_pkNext)
        ListAddHead(&RefList, pIter->m_item);

    ListRemoveAll(&newlist);

}