#include "f4_common.h"
#include "AIProcess.h"
#include "TESObjectREFR.h"

// src: PDB 1.10.155, the reference handle at the start of an acquire entry.
struct ObjectstoAcquire
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
};

extern unsigned char MemoryManager_Instance_cbuffer[];   // MemoryManager::Instance's cached buffer
extern unsigned MemoryManager_Instance_uiinitFence;   // MemoryManager::Instance's init fence

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apHandle, TESObjectREFR*& apOut) throw(); // Q14: Retains the reference cleanup order.   // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
void BSSimpleList_TESObjectREFR_dtor(BSSimpleList<TESObjectREFR*>* apNode) throw(); // Q14: Retains the reference cleanup order.   // BSSimpleList<TESObjectREFR *>::~BSSimpleList<TESObjectREFR *>  // src: PDB 1.10.155
void ObjectstoAcquire_scalar_deleting_dtor(ObjectstoAcquire* apObject, int aiFlags) throw(); // Q14: Retains the reference cleanup order.   // ObjectstoAcquire::`scalar deleting destructor'  // src: PDB 1.10.155
void BSSimpleList_ObjectstoAcquire_RemoveAll(BSSimpleList<ObjectstoAcquire*>* apNode, void* apArg1, void* apArg2) throw(); // Q14: Retains the reference cleanup order.   // BSSimpleList<ObjectstoAcquire *>::RemoveAll  // src: PDB 1.10.155
void MemoryManager_Deallocate(unsigned char* apBuffer, void* apMemory, bool abFlag) throw(); // Q14: Retains the reference cleanup order.   // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* apBuffer, unsigned int* apFence) throw(); // Q14: Retains the reference cleanup order.   // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// src: The resolved handle owns one reference until the operation is complete.
class ResolvedReference
{
public:
    explicit ResolvedReference(TESObjectREFR* ref) : m_object(ref) {}

    ~ResolvedReference() throw()
    {
        if (m_object)
            m_object->DecRefCount();
    }

private:
    TESObjectREFR* m_object;
};

// AIProcess::ClearObjectFromAcquireList - drops everything the process wanted to pick up that
// belongs to the supplied form ID, including matching references in the generic location list.
// src: PC_PDB_2019 0x140e2b010
void AIProcess::ClearObjectFromAcquireList(unsigned int aID)
{
    ObjectstoAcquire* pAcquire = pAcquireObject;
    if (pAcquire != nullptr)
    {
        TESObjectREFR* spref = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&pAcquire->hRef, spref);

        TESObjectREFR* pAcquireRef = spref;
        ResolvedReference resolved(pAcquireRef);
        if (pAcquireRef != nullptr)
        {
            if (pAcquireRef->iFormID == aID)
            {
                if (pAcquireObject != nullptr)
                    ObjectstoAcquire_scalar_deleting_dtor(pAcquireObject, 1);
                pAcquireObject = nullptr;
            }
        }
    }

    ObjectstoAcquire* pSaved = pSavedAcquireObject;
    if (pSaved != nullptr)
    {
        TESObjectREFR* spSaved = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&pSaved->hRef, spSaved);

        TESObjectREFR* pSavedRef = spSaved;
        ResolvedReference resolved(pSavedRef);
        if (pSavedRef->iFormID == aID)
        {
            if (pSavedAcquireObject != nullptr)
                ObjectstoAcquire_scalar_deleting_dtor(pSavedAcquireObject, 1);
            pSavedAcquireObject = nullptr;
        }
    }

    BSSimpleList<ObjectstoAcquire*>* pAcquireList = &ObjectList;
    BSSimpleList<ObjectstoAcquire*>* pNode = pAcquireList;
    if (pNode != nullptr)
    {
        do
        {
            ObjectstoAcquire* pItem = pNode->m_item;
            if (pItem == nullptr)
                break;
            pNode = pNode->m_pkNext;

            TESObjectREFR* spItem = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&pItem->hRef, spItem);

            TESObjectREFR* pItemRef = spItem;
            ResolvedReference resolved(pItemRef);
            if (pItemRef != nullptr)
            {
                if (pItemRef->iFormID == aID)
                {
                    BSSimpleList<ObjectstoAcquire*>* pFirst = pAcquireList->m_pkNext;
                    if (pFirst != nullptr || pAcquireList->m_item != nullptr)
                    {
                        // Q14: The iterator starts at the embedded list head.
                        BSSimpleList<ObjectstoAcquire*>* pCur = &ObjectList;
                        BSSimpleList<ObjectstoAcquire*>* pPrev = pAcquireList;
                        while (pCur != nullptr && pCur->m_item != pItem)
                        {
                            pPrev = pCur;
                            pCur = pCur->m_pkNext;
                        }
                        if (pCur != nullptr)
                        {
                            if (pCur == pAcquireList)
                            {
                                if (pFirst != nullptr)
                                {
                                    pAcquireList->m_pkNext = pFirst->m_pkNext;
                                    pAcquireList->m_item = pFirst->m_item;
                                    pFirst->m_pkNext = nullptr;
                                    BSSimpleList_ObjectstoAcquire_RemoveAll(pFirst, nullptr, nullptr);
                                    if (MemoryManager_Instance_uiinitFence != 2)
                                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pFirst, false);
                                }
                                else
                                {
                                    pAcquireList->m_item = nullptr;
                                }
                            }
                            else
                            {
                                pPrev->m_pkNext = pCur->m_pkNext;
                                pCur->m_pkNext = nullptr;
                                BSSimpleList_ObjectstoAcquire_RemoveAll(pCur, nullptr, nullptr);
                                if (MemoryManager_Instance_uiinitFence != 2)
                                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pCur, false);
                            }
                        }
                    }
                    ObjectstoAcquire_scalar_deleting_dtor(pItem, 1);
                }
            }
        } while (pNode != nullptr);
    }

    BSSimpleList<TESObjectREFR*>* pLocationList = &GenericLocationsList;
    BSSimpleList<TESObjectREFR*>* pPrevLocation = nullptr;
    if (pLocationList != nullptr)
    {
        do
        {
            TESObjectREFR* pLocation = pLocationList->m_item;
            if (pLocation == nullptr)
                return;
            if (pLocation->iFormID == aID)
            {
                if (pPrevLocation != nullptr)
                {
                    BSSimpleList<TESObjectREFR*>* pNext = pPrevLocation->m_pkNext;
                    if (pNext != nullptr || pPrevLocation->m_item != nullptr)
                    {
                        BSSimpleList<TESObjectREFR*>* pCur = pPrevLocation;
                        BSSimpleList<TESObjectREFR*>* pPrev = pCur;
                        while (pCur != nullptr && pCur->m_item != pLocation)
                        {
                            pPrev = pCur;
                            pCur = pCur->m_pkNext;
                        }
                        if (pCur != nullptr)
                        {
                            if (pCur == pPrevLocation)
                            {
                                if (pNext != nullptr)
                                {
                                    pPrevLocation->m_pkNext = pNext->m_pkNext;
                                    pPrevLocation->m_item = pNext->m_item;
                                    pNext->m_pkNext = nullptr;
                                    BSSimpleList_TESObjectREFR_dtor(pNext);
                                    if (MemoryManager_Instance_uiinitFence != 2)
                                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pNext, false);
                                }
                                else
                                {
                                    pPrevLocation->m_item = nullptr;
                                }
                            }
                            else
                            {
                                pPrev->m_pkNext = pCur->m_pkNext;
                                pCur->m_pkNext = nullptr;
                                BSSimpleList_TESObjectREFR_dtor(pCur);
                                if (MemoryManager_Instance_uiinitFence != 2)
                                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pCur, false);
                            }
                        }
                    }
                    pLocationList = pPrevLocation->m_pkNext;
                }
                else
                {
                    BSSimpleList<TESObjectREFR*>* pFirst = pLocationList->m_pkNext;
                    if (pFirst != nullptr)
                    {
                        pLocationList->m_pkNext = pFirst->m_pkNext;
                        pLocationList->m_item = pFirst->m_item;
                        pFirst->m_pkNext = nullptr;
                        BSSimpleList_TESObjectREFR_dtor(pFirst);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pFirst, false);
                    }
                    else
                    {
                        pLocationList->m_item = nullptr;
                    }
                }
            }
            else
            {
                pPrevLocation = pLocationList;
                pLocationList = pLocationList->m_pkNext;
            }
        } while (pLocationList != nullptr);
    }
}
