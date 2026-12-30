// src: PC_PDB_2019 0x1404efb60
#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESForm.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSTArrayIterator.h"
#include "types/TESContainer.h"
#include "AIProcess.h"

typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;

namespace BSContainer {
    enum ForEachResult {
        ForEachResult_Stop = 0,
        ForEachResult_Continue = 1
    };
}


template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    BSTArray(uint32_t aInitialSize)
    {
        BSTArrayAllocatorFunctor<A> functor(this);
        InitialReserve(functor, aInitialSize, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    void Add(const T& item)
    {
        uint32_t idx = AddUninitialized(BSTArrayAllocatorFunctor<A>(this), this->capacity, sizeof(T));
        if (idx != 0xffffffff) {
            T* p = static_cast<T*>(this->data) + idx;
            if (p)
                *p = item;
        }
    }
};

class BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocatorCore()
    {
        capacity = 0;
        local = 1;
    }
    void Deallocate();
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void* heap;
        uint64_t localQword;
    };
};

template <int SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    uint64_t extraLocal;
};

template <class T, int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (this->local || this->heap) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class TESBoundObject : public TESForm {};
enum ITEM_REMOVE_REASON { ITEM_REMOVE_REASON_REMOVE = 0 };

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* pStack;
    static BGSInventoryItem& GetScratchItem();
};

class BGSInventoryList {
public:
    uint64_t m00;
    uint64_t pSinksA_pBuffer;
    uint64_t m10;
    uint64_t m18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t m28;
    uint64_t m30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t m40;
    uint64_t m48;
    uint64_t m50;
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data;
    uint64_t m70;
    BSReadWriteLock rwLock;
};

struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR* apActionRef);
    uint64_t pActionRef;
    uint64_t pTargetRef;
    uint64_t pScopeQuest;
    uint64_t pScopeEvent;
    uint64_t pScopeActor;
    uint64_t pRunningPackageData;
    uint64_t pObjectTemplateItem;
    uint64_t m38;
    uint64_t m40;
    uint64_t m48;
    uint64_t m50;
    uint64_t m58;
    uint64_t m60;
};

class Actor;


class MagicTarget {
public:
    void Dispel(TESBoundObject* apObj, bool abNoEvent);
    uint64_t m00;
    uint64_t pPostUpdateDispelList;
    uint64_t m10;
};

class TESObjectREFR : public TESForm {
public:
    class FindLeveledItemObjectFunctor {
    public:
        FindLeveledItemObjectFunctor(uint32_t auiFormID)
            : uiFormID(auiFormID), pFound(0), pFoundStack(0), uiLevel(0xffffffff), uiUnk1C(0)
        {}
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);
        uint32_t uiFormID;
        TESBoundObject* pFound;
        void* pFoundStack;
        uint32_t uiLevel;
        uint32_t uiUnk1C;
    };

    struct RemoveItemData {
        RemoveItemData(TESBoundObject* apItem, int aiCount, ITEM_REMOVE_REASON aeReason, uint32_t auiStackIdx,
                       TESObjectREFR* apOther, const NiPoint3* apDropLoc, const NiPoint3* apDropRot);
        RemoveItemData(TESBoundObject* apItem, int aiCount, ITEM_REMOVE_REASON aeReason = ITEM_REMOVE_REASON_REMOVE,
                       TESObjectREFR* apOther = 0, const NiPoint3* apDropLoc = 0, const NiPoint3* apDropRot = 0)
            : pItem(apItem), iCount(aiCount), eReason(aeReason), pOther(apOther), pDropLoc(apDropLoc), pDropRot(apDropRot)
        {}
        BSTSmallArray<uint32_t, 4> stackData;
        TESBoundObject* pItem;
        int iCount;
        ITEM_REMOVE_REASON eReason;
        TESObjectREFR* pOther;
        const NiPoint3* pDropLoc;
        const NiPoint3* pDropRot;
    };

    virtual void Predestroy() = 0;
    virtual void PreModelLoaderQueueing() = 0;
    virtual void v260() = 0;
    virtual void v268() = 0;
    virtual void IsTalking() = 0;
    virtual void ForceEditorLocation() = 0;
    virtual void Update3DPosition() = 0;
    virtual void UpdateSoundCallBack() = 0;
    virtual void SetDialoguewithPlayer() = 0;
    virtual void AddDynamicIdleCRC() = 0;
    virtual void GetPreviousDynamicIdleCRCS() = 0;
    virtual void GetFullLODRef() = 0;
    virtual void SetFullLODRef() = 0;
    virtual void GetSequencer() = 0;
    virtual void QCanUpdateSync() = 0;
    virtual void GetAllowPromoteToPersistent() = 0;
    virtual void DoesFloat() = 0;
    virtual void CheckForCurrentAliasPackage() = 0;
    virtual void GetCurrentScene() = 0;
    virtual void SetCurrentScene() = 0;
    virtual void UpdateInDialogue() = 0;
    virtual void GetExclusiveBranch() = 0;
    virtual void SetExclusiveBranch() = 0;
    virtual void StopCurrentDialogue() = 0;
    virtual void FadeCurrentDialogue() = 0;
    virtual void PauseCurrentDialogue() = 0;
    virtual void ResumeCurrentDialogue() = 0;
    virtual void SetActorCause() = 0;
    virtual void GetActorCause() = 0;
    virtual void GetActorWidthOrRefDiameter() = 0;
    virtual void GetActorHeightOrRefBound() = 0;
    virtual void GetStartingAngle() = 0;
    virtual void GetStartingLocation() = 0;
    virtual void SetStartingPosition() = 0;
    virtual void UpdateRefLight() = 0;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(RemoveItemData& arData) = 0;
    virtual void AddWornOutfitImpl() = 0;
    virtual void AddWornItem() = 0;
    virtual void v380() = 0;
    virtual void v388() = 0;
    virtual void UnequipItem(TESBoundObject* apItem, int aiFlags) = 0;
    virtual void SendContainerChangedEvent() = 0;
    virtual void UnequipArmorFromSlot() = 0;
    virtual void RemoveAllObjectsWorn() = 0;
    virtual void PostRemoveWornObject() = 0;
    virtual void Set3DUpdateFlag() = 0;
    virtual void ClearAll3DUpdateFlags() = 0;
    virtual void AdjustItemWeight() = 0;
    virtual void AddObjecttoContainer() = 0;
    virtual void GetLookingAtLocation() = 0;
    virtual void GetMagicCaster() = 0;
    virtual void GetMagicTarget() = 0;
    virtual void IsChild() = 0;
    virtual void GetTemplateActorBase() = 0;
    virtual void SetTemplateActorBase() = 0;
    virtual void GetFaceNodeSkinned() = 0;
    virtual void GetFaceNode() = 0;
    virtual void ClampToGround() = 0;
    virtual void DetachHavok() = 0;
    virtual void InitHavok() = 0;
    virtual void Load3D() = 0;
    virtual void Release3DRelatedData() = 0;
    virtual void Set3D() = 0;
    virtual void ShouldBackgroundClone() = 0;
    virtual void IsReadyForAttach() = 0;
    virtual void v458() = 0;
    virtual void* GetBiped() = 0;

    bool WearingObject(TESBoundObject* apObj, uint32_t* apStackIdx) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    static TESObjectREFR* QPlayerRefr() { return pPlayerRefr; }

private:
    static TESObjectREFR* pPlayerRefr;

public:

    uint64_t r20; uint64_t r28; uint64_t r30; uint64_t r38;
    uint64_t r40; uint64_t r48; uint64_t r50; uint64_t r58;
    uint64_t r60; uint64_t r68; uint64_t r70; uint64_t r78;
    uint64_t r80; uint64_t r88; uint64_t r90; uint64_t r98;
    uint64_t ra0; uint64_t ra8; uint64_t rb0; uint64_t rb8;
    uint64_t rc0; uint64_t rc8; uint64_t rd0; uint64_t rd8;
    uint64_t re0; uint64_t re8; uint64_t rf0;
    BGSInventoryList* pInventoryList;
    uint64_t r100;
    uint64_t r108;
};

class Actor : public TESObjectREFR, public MagicTarget {
public:
    uint64_t a128; uint64_t a130; uint64_t a138; uint64_t a140;
    uint64_t a148; uint64_t a150; uint64_t a158; uint64_t a160;
    uint64_t a168; uint64_t a170; uint64_t a178; uint64_t a180;
    uint64_t a188; uint64_t a190; uint64_t a198; uint64_t a1a0;
    uint64_t a1a8; uint64_t a1b0; uint64_t a1b8; uint64_t a1c0;
    uint64_t a1c8; uint64_t a1d0; uint64_t a1d8; uint64_t a1e0;
    uint64_t a1e8; uint64_t a1f0; uint64_t a1f8; uint64_t a200;
    uint64_t a208; uint64_t a210; uint64_t a218; uint64_t a220;
    uint64_t a228; uint64_t a230; uint64_t a238; uint64_t a240;
    uint64_t a248; uint64_t a250; uint64_t a258; uint64_t a260;
    uint64_t a268; uint64_t a270; uint64_t a278; uint64_t a280;
    uint64_t a288; uint64_t a290; uint64_t a298; uint64_t a2a0;
    uint64_t a2a8; uint64_t a2b0; uint64_t a2b8; uint64_t a2c0;
    uint64_t a2c8; uint64_t a2d0; uint64_t a2d8; uint64_t a2e0;
    uint64_t a2e8; uint64_t a2f0; uint64_t a2f8;
    AIProcess* pCurrentProcess;
};

namespace {
struct AddToRemoveAFunctor {
    BSTArray<TESBoundObject*, BSTArrayHeapAllocator>* pArray;
};
}

class BGSListForm : public TESForm {
public:
    template <class T>
    void ForEachInList(T& arFunctor);
};

struct ContainerSearchClosure {
    BGSInventoryItem* pScratch;
    TESObjectREFR::FindLeveledItemObjectFunctor* pFunctor;
};

TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);
void TESContainer_ForEachContainerObject_lambda_d01d8ca1(TESContainer* apContainer, ContainerSearchClosure* apClosure);

namespace SendUIMessage {
    void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle, const TESBoundObject* apItem);
}

class Script : public TESForm {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool GetItemCountConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afResult);
    static bool RemoveItemFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                   Script* apScript, ScriptLocals* apScriptLocals,
                                   float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1404efb60
bool Script::RemoveItemFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals,
                                float& afReturnValue, unsigned int& auiOffset)
{
    TESForm* pform = 0;
    int isilent = 0;
    int icount = 1;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pform, &icount, &isilent))
        return false;
    if (!apRefObject || !pform)
        return true;

    BSTArray<TESBoundObject*, BSTArrayHeapAllocator> removeA(0x20);
    TESBoundObject* pObj = pform->IsBoundObject() ? static_cast<TESBoundObject*>(pform) : 0;
    if (pform->cFormType == 0x38) {
        TESObjectREFR::FindLeveledItemObjectFunctor findIt(pform->GetFormID());
        BGSInventoryList* pList = apRefObject->pInventoryList;
        if (pList) {
            BSAutoReadLock lock(pList->rwLock);
            for (const BGSInventoryItem& item : pList->data) {
                if (findIt(item) != BSContainer::ForEachResult_Continue)
                    break;
            }
        } else {
            TESContainer* pContainer = TESObjectREFR_HasContainer(apRefObject);
            if (pContainer) {
                ContainerSearchClosure func = { &BGSInventoryItem::GetScratchItem(), &findIt };
                TESContainer_ForEachContainerObject_lambda_d01d8ca1(pContainer, &func);
            }
        }
        pObj = findIt.pFound;
    }
    if (pObj) {
        removeA.Add(pObj);
    } else if (pform->cFormType == 0x5e) {
        AddToRemoveAFunctor func = { &removeA };
        static_cast<BGSListForm*>(pform)->ForEachInList(func);
    }

    Actor* actor = (apRefObject->cFormType == 0x41) ? static_cast<Actor*>(apRefObject) : 0;
    for (TESBoundObject* item : removeA) {
        int iActualCount = icount;
        if (actor) {
            float fCount = static_cast<float>(iActualCount);
            ConditionCheckParams params(apRefObject);
            GetItemCountConditionFunction(params, item, 0, fCount);
            if (!(fCount >= static_cast<float>(iActualCount)))
                iActualCount = static_cast<int>(fCount);
            uint32_t uiequippedStackIdx = 0;
            bool worn = actor->WearingObject(item, &uiequippedStackIdx);
            if (worn)
                apRefObject->UnequipItem(item, 0);
            if (iActualCount > 0) {
                if (worn)
                    actor->Dispel(item, true);
                TESObjectREFR::RemoveItemData kdata(item, iActualCount, ITEM_REMOVE_REASON_REMOVE, uiequippedStackIdx, 0, 0, 0);
                actor->RemoveItem(kdata);
                if (actor != TESObjectREFR::QPlayerRefr() && worn && actor->pCurrentProcess && actor->GetBiped())
                    actor->pCurrentProcess->ProcessRemoveWorn(actor, false);
            }
        } else {
            TESObjectREFR::RemoveItemData data(item, iActualCount);
            apRefObject->RemoveItem(data);
        }
    }
    SendUIMessage::SendInventoryUpdateMessage(apRefObject->GetHandle(), 0);
    return true;
}
