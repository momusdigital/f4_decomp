#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSReadWriteLock.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "types/BGSInventoryItem.h"
#include "types/BaseExtraList.h"
#include "enums/IO_TASK_PRIORITY.h"

class NiAVObject;
class TESActorBase;
class TESContainer;
class ModelLoader;

extern "C" {
// Q14: This call does not unwind through the read lock.
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();   // BSReadWriteLock::LockForRead
// Q14: This call does not unwind through the read lock.
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();   // BSReadWriteLock::UnlockRead
}

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock() throw()
    {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }

    BSReadWriteLock* pLock;
};


// src: reasoned (ExtraDataList layout)
class ExtraDataList
{
public:
    uint64_t uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: reasoned (ExtraLeveledCreature, extra data type 0x2D)
struct ExtraLeveledCreature : BSExtraData
{
    TESActorBase* pOriginalBase;
    TESActorBase* pTemplateBase;
};


// src: PC_PDB_2019 (BSTArrayIterator)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* item) : pItem(item) {}
    T& operator*() const { return *pItem; }
    bool operator!=(const BSTArrayIterator& other) const { return pItem != other.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }

private:
    T* pItem;
};

// src: PDB 1.10.155 (BGSInventoryList)
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
    float fCachedWeight;
    unsigned int hOwner;
    BSReadWriteLock RWLock;

    typedef BSTArrayIterator<const BGSInventoryItem> ConstIterator;

    ConstIterator begin() const
    {
        if (DataA.size == 0)
            return ConstIterator(0);
        return ConstIterator(static_cast<const BGSInventoryItem*>(DataA.data));
    }

    const BGSInventoryItem* end() const
    {
        if (DataA.size == 0)
            return 0;
        return static_cast<const BGSInventoryItem*>(DataA.data) + DataA.size;
    }
};

// src: PDB 1.10.155 (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ReferenceHandle& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);   // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer

template <class ManagerInterface>
class BSPointerHandleSmartPointer;

// src: PDB 1.10.155 (BSPointerHandleSmartPointer: a smart pointer resolved from a handle)
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > : public NiPointer<TESObjectREFR>
{
public:
    explicit BSPointerHandleSmartPointer(const ReferenceHandle& arHandle) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, *this); }
};

// src: PDB 1.10.155 (lambda captures, from the callees' decorated names)
struct lambda_bef55f2874fde1f3d369167179eab1ed
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >* spplacedref;
    Actor** pactor;
};

// src: PDB 1.10.155 (stack visitor captures)
struct lambda_370534308edc92bbeaeaa17d993f7d04
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >* spplacedref;
    const BGSInventoryItem* arItem;
    Actor** pactor;
    unsigned int* uistack;
};

// src: PDB 1.10.155 (container visitor captures)
struct lambda_bbe79b56fdd75d9a764b319c8ad399e3
{
    BGSInventoryItem* ritem;
    const lambda_bef55f2874fde1f3d369167179eab1ed* arFunctor;
};

// src: reasoned (reference virtual calls beyond the shared declaration)
class TESObjectREFRVirtuals : public TESObjectREFR
{
public:
    virtual void UnknownVirtual250(); virtual void UnknownVirtual258(); virtual void UnknownVirtual260(); virtual void UnknownVirtual268();
    virtual void UnknownVirtual270(); virtual void UnknownVirtual278(); virtual void UnknownVirtual280(); virtual void UnknownVirtual288();
    virtual void UnknownVirtual290(); virtual void UnknownVirtual298(); virtual void UnknownVirtual2A0(); virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(); virtual void UnknownVirtual2B8(); virtual void UnknownVirtual2C0(); virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0(); virtual void UnknownVirtual2D8(); virtual void UnknownVirtual2E0(); virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0(); virtual void UnknownVirtual2F8(); virtual void UnknownVirtual300(); virtual void UnknownVirtual308();
    virtual void UnknownVirtual310(); virtual void UnknownVirtual318(); virtual void UnknownVirtual320(); virtual void UnknownVirtual328();
    virtual void UnknownVirtual330(); virtual void UnknownVirtual338(); virtual void UnknownVirtual340(); virtual void UnknownVirtual348();
    virtual void UnknownVirtual350(); virtual void UnknownVirtual358(); virtual void UnknownVirtual360(); virtual void UnknownVirtual368();
    virtual void UnknownVirtual370(); virtual void UnknownVirtual378(); virtual void UnknownVirtual380(); virtual void UnknownVirtual388();
    virtual void UnknownVirtual390(); virtual void UnknownVirtual398(); virtual void UnknownVirtual3A0(); virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0(); virtual void UnknownVirtual3B8(); virtual void UnknownVirtual3C0(); virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(); virtual void UnknownVirtual3D8(); virtual void UnknownVirtual3E0(); virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0(); virtual void UnknownVirtual3F8(); virtual void UnknownVirtual400(); virtual void UnknownVirtual408();
    virtual void UnknownVirtual410(); virtual void UnknownVirtual418(); virtual void UnknownVirtual420(); virtual void UnknownVirtual428();
    virtual void UnknownVirtual430(); virtual void UnknownVirtual438();
    virtual void Set3D(NiAVObject* apObject, bool abQueueReplacement);   // +0x440
};

// src: reasoned (actor virtual calls beyond the shared declaration)
class PlayerCharacter : public Actor
{
public:
    virtual void UnknownVirtual250(); virtual void UnknownVirtual258(); virtual void UnknownVirtual260(); virtual void UnknownVirtual268();
    virtual void UnknownVirtual270(); virtual void UnknownVirtual278(); virtual void UnknownVirtual280(); virtual void UnknownVirtual288();
    virtual void UnknownVirtual290(); virtual void UnknownVirtual298(); virtual void UnknownVirtual2A0(); virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(); virtual void UnknownVirtual2B8(); virtual void UnknownVirtual2C0(); virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0(); virtual void UnknownVirtual2D8(); virtual void UnknownVirtual2E0(); virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0(); virtual void UnknownVirtual2F8(); virtual void UnknownVirtual300(); virtual void UnknownVirtual308();
    virtual void UnknownVirtual310(); virtual void UnknownVirtual318(); virtual void UnknownVirtual320(); virtual void UnknownVirtual328();
    virtual void UnknownVirtual330(); virtual void UnknownVirtual338(); virtual void UnknownVirtual340(); virtual void UnknownVirtual348();
    virtual void UnknownVirtual350(); virtual void UnknownVirtual358(); virtual void UnknownVirtual360(); virtual void UnknownVirtual368();
    virtual void UnknownVirtual370(); virtual void UnknownVirtual378(); virtual void UnknownVirtual380(); virtual void UnknownVirtual388();
    virtual void UnknownVirtual390(); virtual void UnknownVirtual398(); virtual void UnknownVirtual3A0(); virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0(); virtual void UnknownVirtual3B8(); virtual void UnknownVirtual3C0(); virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(); virtual void UnknownVirtual3D8(); virtual void UnknownVirtual3E0(); virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0(); virtual void UnknownVirtual3F8(); virtual void UnknownVirtual400(); virtual void UnknownVirtual408();
    virtual void UnknownVirtual410(); virtual void UnknownVirtual418(); virtual void UnknownVirtual420(); virtual void UnknownVirtual428();
    virtual void UnknownVirtual430(); virtual void UnknownVirtual438(); virtual void UnknownVirtual440(); virtual void UnknownVirtual448();
    virtual void UnknownVirtual450(); virtual void UnknownVirtual458(); virtual void UnknownVirtual460(); virtual void UnknownVirtual468();
    virtual void UnknownVirtual470(); virtual void UnknownVirtual478(); virtual void UnknownVirtual480(); virtual void UnknownVirtual488();
    virtual void UnknownVirtual490(); virtual void UnknownVirtual498(); virtual void UnknownVirtual4A0(); virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0(); virtual void UnknownVirtual4B8(); virtual void UnknownVirtual4C0(); virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0(); virtual void UnknownVirtual4D8(); virtual void UnknownVirtual4E0(); virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0(); virtual void UnknownVirtual4F8(); virtual void UnknownVirtual500(); virtual void UnknownVirtual508();
    virtual void UnknownVirtual510(); virtual void UnknownVirtual518(); virtual void UnknownVirtual520(); virtual void UnknownVirtual528();
    virtual void UnknownVirtual530(); virtual void UnknownVirtual538(); virtual void UnknownVirtual540(); virtual void UnknownVirtual548();
    virtual void UnknownVirtual550(); virtual void UnknownVirtual558(); virtual void UnknownVirtual560(); virtual void UnknownVirtual568();
    virtual void UnknownVirtual570(); virtual void UnknownVirtual578(); virtual void UnknownVirtual580(); virtual void UnknownVirtual588();
    virtual void UnknownVirtual590(); virtual void UnknownVirtual598(); virtual void UnknownVirtual5A0(); virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0(); virtual void UnknownVirtual5B8(); virtual void UnknownVirtual5C0(); virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0(); virtual void UnknownVirtual5D8(); virtual void UnknownVirtual5E0(); virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0(); virtual void UnknownVirtual5F8(); virtual void UnknownVirtual600(); virtual void UnknownVirtual608();
    virtual void UnknownVirtual610(); virtual void UnknownVirtual618(); virtual void UnknownVirtual620(); virtual void UnknownVirtual628();
    virtual void UnknownVirtual630(); virtual void UnknownVirtual638(); virtual void UnknownVirtual640(); virtual void UnknownVirtual648();
    virtual void UnknownVirtual650(); virtual void UnknownVirtual658(); virtual void UnknownVirtual660(); virtual void UnknownVirtual668();
    virtual void UnknownVirtual670(); virtual void UnknownVirtual678(); virtual void UnknownVirtual680(); virtual void UnknownVirtual688();
    virtual void UnknownVirtual690(); virtual void UnknownVirtual698(); virtual void UnknownVirtual6A0(); virtual void UnknownVirtual6A8();
    virtual void UnknownVirtual6B0(); virtual void UnknownVirtual6B8(); virtual void UnknownVirtual6C0(); virtual void UnknownVirtual6C8();
    virtual void UnknownVirtual6D0(); virtual void UnknownVirtual6D8(); virtual void UnknownVirtual6E0(); virtual void UnknownVirtual6E8();
    virtual void UnknownVirtual6F0(); virtual void UnknownVirtual6F8(); virtual void UnknownVirtual700(); virtual void UnknownVirtual708();
    virtual void UnknownVirtual710(); virtual void UnknownVirtual718(); virtual void UnknownVirtual720(); virtual void UnknownVirtual728();
    virtual void UnknownVirtual730();
    virtual void GetEyeVector(NiPoint3& arOrigin, NiPoint3& arDirection, bool abIncludeCameraOffset) const;   // +0x738
};

// src: PC_PDB_2019 (Script : TESForm)
class Script : public TESForm
{
public:
    static bool SpawnDupeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
        ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

extern "C" {
extern Actor* pPlayer_2;            // src: reasoned, the player
extern const float real_43800000;       // src: reasoned, spawn distance along the eye vector
extern const float real_3f800000;       // src: reasoned, spawn scale
extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;      // src: PC_PDB_2019 (ModelLoader pinstanceS)
}

// Q14: This call does not unwind through the read lock.
BSExtraData* BaseExtraList_GetExtraData(BaseExtraList* apList, unsigned char aeType) throw();                          // BaseExtraList::GetExtraData
TESActorBase* TESActorBaseData_CreateTemplateActorBase(TESActorBase* apOriginalBase, TESActorBase** appTemplateBase);       // TESActorBaseData::CreateTemplateActorBase
ReferenceHandle ScriptUtil_PlaceAtMeFunctionBase_uint(TESObjectREFR* apTarget, TESActorBase* apBase, unsigned int auiCount,
    const NiPoint3& arOrigin, const NiPoint3& arAngle, float afScale, bool abForcePersist,
    bool abInitiallyDisabled);                                                                      // ScriptUtil::PlaceAtMeFunctionBase
void Script_PutNumericIDInFloat(const unsigned int& auiFormID, float& afResult);                             // Script::GetNumericIDFromFloat
void BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler_2(void* apSmartPointer, ExtraDataList* apList);                                // BSTSmartPointer<ExtraDataList>::operator=
void ExtraDataList_SetLeveledCreature(ExtraDataList* apList, TESActorBase* apOriginalBase, TESActorBase** appTemplateBase);   // ExtraDataList::SetLeveledCreature
bool TESObjectREFR_MakeInventoryChanges(TESObjectREFR* apRef);                                                       // TESObjectREFR::MakeInventoryChanges
void TESObjectREFR_RemoveInventoryChanges(TESObjectREFR* apRef);                                                       // TESObjectREFR::RemoveInventoryChanges
TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);                                              // TESObjectREFR::HasContainer
BGSInventoryItem& BGSInventoryItem_GetScratchItem();                                                              // BGSInventoryItem::GetScratchItem
// Q14: This call does not unwind through the read lock.
void BGSInventoryItem_ForEachStack_lambda_37053430(const BGSInventoryItem* apItem, const lambda_370534308edc92bbeaeaa17d993f7d04& arFunctor) throw();   // BGSInventoryItem::ForEachStack
void TESContainer_ForEachContainerObject_lambda_bbe79b56(const TESContainer* apContainer, const lambda_bbe79b56fdd75d9a764b319c8ad399e3& arFunctor); // TESContainer::ForEachContainerObject
void ModelLoader_QueueReference(ModelLoader* apLoader, TESObjectREFR* apRef, int aePriority, bool abBackground);   // ModelLoader::QueueReference

// src: PC_PDB_2019 0x14052c270
bool Script::SpawnDupeFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    // Q14: The result is set when a source reference was supplied.
    bool bResult = false;
    if (apRefObject)
    {
        ExtraDataList* pExtraList = apRefObject->spExtraList.pPtr;
        TESActorBase* pBase = reinterpret_cast<TESActorBase*>(apRefObject->data.pObjectReference);
        ExtraLeveledCreature* pLeveledCreature;
        {
            BSAutoReadLock locker(&pExtraList->ExtraRWLock);
            pLeveledCreature = static_cast<ExtraLeveledCreature*>(BaseExtraList_GetExtraData(&pExtraList->ExtraData, 0x2D));
        }
        if (pLeveledCreature)
            pBase = TESActorBaseData_CreateTemplateActorBase(pLeveledCreature->pOriginalBase, &pLeveledCreature->pTemplateBase);

        NiPoint3 origin;
        NiPoint3 direction;
        static_cast<PlayerCharacter*>(pPlayer_2)->GetEyeVector(origin, direction, true);
        origin += direction * real_43800000;

        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spplacedref(
            ScriptUtil_PlaceAtMeFunctionBase_uint(pPlayer_2, pBase, 1, origin, pPlayer_2->data.Angle, real_3f800000, false, false));
        if (spplacedref.m_pObject)
        {
            unsigned int iid = spplacedref.m_pObject->iFormID;
            Script_PutNumericIDInFloat(iid, afReturnValue);
            static_cast<TESObjectREFRVirtuals*>(spplacedref.m_pObject)->Set3D(0, true);
            BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler_2(&spplacedref.m_pObject->spExtraList, apRefObject->spExtraList.pPtr);
            if (pLeveledCreature)
                ExtraDataList_SetLeveledCreature(spplacedref.m_pObject->spExtraList.pPtr, pLeveledCreature->pOriginalBase,
                    &pLeveledCreature->pTemplateBase);

            if (TESObjectREFR_MakeInventoryChanges(apRefObject))
            {
                TESObjectREFR_RemoveInventoryChanges(spplacedref.m_pObject);
                BGSInventoryList* pInventoryList = apRefObject->pInventoryList;
                Actor* pactor = spplacedref.m_pObject->cFormType == 'A' ? static_cast<Actor*>(spplacedref.m_pObject) : 0;
                lambda_bef55f2874fde1f3d369167179eab1ed copyItem = {&spplacedref, &pactor};

                if (pInventoryList)
                {
                    BSAutoReadLock locker(&pInventoryList->RWLock);
                    for (BGSInventoryList::ConstIterator item = pInventoryList->begin(), end = BGSInventoryList::ConstIterator(pInventoryList->end()); item != end; ++item)
                    {
                        const BGSInventoryItem& arItem = *item;
                        unsigned int stackIndex = 0;
                        lambda_370534308edc92bbeaeaa17d993f7d04 copyStack = {copyItem.spplacedref, &arItem, copyItem.pactor, &stackIndex};
                        BGSInventoryItem_ForEachStack_lambda_37053430(&arItem, copyStack);
                    }
                }
                else
                {
                    TESContainer* pContainer = TESObjectREFR_HasContainer(apRefObject);
                    if (pContainer)
                    {
                        lambda_bbe79b56fdd75d9a764b319c8ad399e3 copyObject = {&BGSInventoryItem_GetScratchItem(), &copyItem};
                        TESContainer_ForEachContainerObject_lambda_bbe79b56(pContainer, copyObject);
                    }
                }
            }
            ModelLoader_QueueReference(BSTSingletonSDMBase_pinstanceS_ModelLoader, spplacedref.m_pObject, IO_TASK_PRIORITY_CRITICAL, false);
        }
        bResult = true;
        if (spplacedref.m_pObject)
            spplacedref.m_pObject->DecRefCount();
    }
    return bResult;
}
